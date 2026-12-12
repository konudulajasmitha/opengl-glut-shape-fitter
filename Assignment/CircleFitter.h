#ifndef CircleFitter_h
#define CircleFitter_h

#include <utility>
#include <vector>

struct FittedCircle
{
    bool valid = false;
    double centerX = 0.0;
    double centerY = 0.0;
    double radius = 0.0;
};

class CircleFitter
{
public:
    static FittedCircle fit(const std::vector<std::pair<double, double>>& points);
};

#endif // CircleFitter_h