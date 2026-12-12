#include "CircleFitter.h"
#include <cmath>

FittedCircle CircleFitter::fit(const std::vector<std::pair<double, double>>& points)
{
    FittedCircle result;
    if (points.size() < 3) {
        return result;
    }

    double meanX = 0.0;
    double meanY = 0.0;
    for (const auto& p : points) {
        meanX += p.first;
        meanY += p.second;
    }
    meanX /= static_cast<double>(points.size());
    meanY /= static_cast<double>(points.size());

    double suu = 0.0, suv = 0.0, svv = 0.0, suuu = 0.0, svvv = 0.0, suvv = 0.0, svuu = 0.0;
    for (const auto& p : points) {
        const double u = p.first - meanX;
        const double v = p.second - meanY;
        const double u2 = u * u;
        const double v2 = v * v;
        suu += u2;
        suv += u * v;
        svv += v2;
        suuu += u2 * u;
        svvv += v2 * v;
        suvv += u * v2;
        svuu += v * u2;
    }

    const double det = suu * svv - suv * suv;
    if (std::abs(det) < 1e-9) {
        return result;
    }

    const double rhsU = 0.5 * (suuu + suvv);
    const double rhsV = 0.5 * (svvv + svuu);
    const double uc = (rhsU * svv - rhsV * suv) / det;
    const double vc = (suu * rhsV - suv * rhsU) / det;

    const double cx = meanX + uc;
    const double cy = meanY + vc;
    const double rSq = uc * uc + vc * vc + (suu + svv) / static_cast<double>(points.size());
    if (rSq <= 1e-9) {
        return result;
    }

    result.centerX = cx;
    result.centerY = cy;
    result.radius = std::sqrt(rSq);
    result.valid = std::isfinite(result.centerX) && std::isfinite(result.centerY) && std::isfinite(result.radius);
    return result;
}