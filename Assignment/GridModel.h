#ifndef GridModel_h
#define GridModel_h

#include <vector>

struct GridPoint
{
    double x = 0.0;
    double y = 0.0;
    bool selected = false;
};

class GridModel
{
public:
    GridModel(int width, int height, double spacing = 20.0);

    std::vector<GridPoint>& points();
    const std::vector<GridPoint>& points() const;

    double getGridSpacing() const;
    void clearSelection();
    int findNearestPoint(double x, double y, double maxDistance) const;

private:
    double _spacing = 20.0;
    std::vector<GridPoint> _points;
};

#endif // GridModel_h