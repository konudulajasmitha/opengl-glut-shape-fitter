#include "GridModel.h"
#include <cmath>
#include <limits>

GridModel::GridModel(int width, int height, double spacing)
    : _spacing(spacing > 0.0 ? spacing : 20.0)
{
    for (double y = _spacing; y < static_cast<double>(height); y += _spacing) {
        for (double x = _spacing; x < static_cast<double>(width); x += _spacing) {
            _points.push_back(GridPoint{ x, y, false });
        }
    }
}

std::vector<GridPoint>& GridModel::points()
{
    return _points;
}

const std::vector<GridPoint>& GridModel::points() const
{
    return _points;
}

double GridModel::getGridSpacing() const
{
    return _spacing;
}

void GridModel::clearSelection()
{
    for (auto& pt : _points) {
        pt.selected = false;
    }
}

int GridModel::findNearestPoint(double x, double y, double maxDistance) const
{
    const double maxDistSq = maxDistance * maxDistance;
    double bestDistSq = std::numeric_limits<double>::infinity();
    int bestIndex = -1;

    for (int i = 0; i < static_cast<int>(_points.size()); ++i) {
        const double dx = _points[i].x - x;
        const double dy = _points[i].y - y;
        const double distSq = dx * dx + dy * dy;
        if (distSq <= maxDistSq && distSq < bestDistSq) {
            bestDistSq = distSq;
            bestIndex = i;
        }
    }

    return bestIndex;
}