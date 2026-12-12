#include "EllipseFitter.h"
#include <algorithm>
#include <cmath>

namespace {

bool solveLinearSystem(int n, std::vector<std::vector<double>>& a, std::vector<double>& b, std::vector<double>& x)
{
    x.assign(n, 0.0);
    for (int col = 0; col < n; ++col) {
        int pivot = col;
        double maxVal = std::abs(a[col][col]);
        for (int row = col + 1; row < n; ++row) {
            const double val = std::abs(a[row][col]);
            if (val > maxVal) {
                maxVal = val;
                pivot = row;
            }
        }
        if (maxVal < 1e-12) {
            return false;
        }
        if (pivot != col) {
            std::swap(a[col], a[pivot]);
            std::swap(b[col], b[pivot]);
        }
        for (int row = col + 1; row < n; ++row) {
            const double factor = a[row][col] / a[col][col];
            for (int k = col; k < n; ++k) {
                a[row][k] -= factor * a[col][k];
            }
            b[row] -= factor * b[col];
        }
    }

    for (int row = n - 1; row >= 0; --row) {
        double sum = b[row];
        for (int col = row + 1; col < n; ++col) {
            sum -= a[row][col] * x[col];
        }
        x[row] = sum / a[row][row];
    }
    return true;
}

} // namespace

FittedEllipse EllipseFitter::fit(const std::vector<std::pair<double, double>>& points)
{
    FittedEllipse result;
    if (points.size() < 6) {
        return result;
    }

    double mx = 0.0;
    double my = 0.0;
    for (const auto& p : points) {
        mx += p.first;
        my += p.second;
    }
    mx /= static_cast<double>(points.size());
    my /= static_cast<double>(points.size());

    // Fit normalized conic: x'^2 + B*x'*y' + C*y'^2 + D*x' + E*y' + F = 0
    std::vector<std::vector<double>> ata(5, std::vector<double>(5, 0.0));
    std::vector<double> atb(5, 0.0);

    for (const auto& p : points) {
        const double x = p.first - mx;
        const double y = p.second - my;
        const double x2 = x * x;
        const double rhs = -x2;
        const double row[5] = { x * y, y * y, x, y, 1.0 };

        for (int i = 0; i < 5; ++i) {
            atb[i] += row[i] * rhs;
            for (int j = 0; j < 5; ++j) {
                ata[i][j] += row[i] * row[j];
            }
        }
    }

    std::vector<double> params;
    if (!solveLinearSystem(5, ata, atb, params)) {
        return result;
    }

    const double A = 1.0;
    const double B = params[0];
    const double C = params[1];
    const double D = params[2];
    const double E = params[3];
    const double F = params[4];

    const double disc = B * B - 4.0 * A * C;
    if (disc >= -1e-9) {
        return result;
    }

    const double denom = B * B - 4.0 * A * C;
    const double cxLocal = (2.0 * C * D - B * E) / denom;
    const double cyLocal = (2.0 * A * E - B * D) / denom;

    const double num = 2.0 * (A * E * E + C * D * D + F * B * B - 2.0 * B * D * E - A * C * F);
    const double term1 = A + C;
    const double term2 = std::sqrt((A - C) * (A - C) + B * B);

    const double lambda1 = (term1 + term2) * 0.5;
    const double lambda2 = (term1 - term2) * 0.5;

    if (std::abs(lambda1) < 1e-12 || std::abs(lambda2) < 1e-12) {
        return result;
    }

    const double r1Sq = num / (denom * lambda1);
    const double r2Sq = num / (denom * lambda2);
    if (r1Sq <= 1e-6 || r2Sq <= 1e-6) {
        return result;
    }

    double aAxis = std::sqrt(r1Sq);
    double bAxis = std::sqrt(r2Sq);
    double angle = 0.5 * std::atan2(B, A - C);

    if (aAxis < bAxis) {
        std::swap(aAxis, bAxis);
        angle += 1.57079632679489661923;
    }

    result.centerX = mx + cxLocal;
    result.centerY = my + cyLocal;
    result.semiMajor = aAxis;
    result.semiMinor = bAxis;
    result.angleRad = angle;
    result.valid = std::isfinite(result.centerX) && std::isfinite(result.centerY) &&
                   std::isfinite(result.semiMajor) && std::isfinite(result.semiMinor) &&
                   std::isfinite(result.angleRad);
    return result;
}