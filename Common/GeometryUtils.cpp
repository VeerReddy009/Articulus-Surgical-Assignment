#include "GeometryUtils.h"

#include <cmath>
#include <limits>

namespace GeometryUtils
{
    double distanceSquared(const Point2D& first, const Point2D& second)
    {
        const double dx = first.x - second.x;
        const double dy = first.y - second.y;
        return dx * dx + dy * dy;
    }

    double distance(const Point2D& first, const Point2D& second)
    {
        return std::sqrt(distanceSquared(first, second));
    }

    bool isFinite(double value)
    {
        return value == value &&
            value <= (std::numeric_limits<double>::max)() &&
            value >= -(std::numeric_limits<double>::max)();
    }
}