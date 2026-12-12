#ifndef EllipseFitter_h
#define EllipseFitter_h

#include <utility>
#include <vector>

struct FittedEllipse
{
    bool valid = false;
    double centerX = 0.0;
    double centerY = 0.0;
    double semiMajor = 0.0;
    double semiMinor = 0.0;
    double angleRad = 0.0;
};

class EllipseFitter
{
public:
    static FittedEllipse fit(const std::vector<std::pair<double, double>>& points);
};

#endif // EllipseFitter_h