#include "CircleRasterizer.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace
{
    const double Pi = 3.14159265358979323846;
    const double RadialToleranceInGridSpacings = 0.72;
    const int MinimumSectors = 12;
    const int MaximumSectors = 72;

    double normalizedAngle(double angle)
    {
        const double fullTurn = 2.0 * Pi;
        while (angle < 0.0)
        {
            angle += fullTurn;
        }
        while (angle >= fullTurn)
        {
            angle -= fullTurn;
        }
        return angle;
    }
}

RasterizedCircle CircleRasterizer::rasterize(
    const GeometryUtils::Point2D& center,
    double radius,
    const GridModel& grid)
{
    RasterizedCircle result;
    if (!GeometryUtils::isFinite(center.x) || !GeometryUtils::isFinite(center.y) ||
        !GeometryUtils::isFinite(radius) || radius < 0.0)
    {
        return result;
    }

    const std::vector<GridPoint>& points = grid.points();
    if (points.empty())
    {
        return result;
    }

    const double spacing = std::max(1.0, grid.spacing());
    const double radialTolerance = spacing * RadialToleranceInGridSpacings;

    if (radius == 0.0)
    {
        std::size_t nearestIndex = 0;
        double nearestDistance = (std::numeric_limits<double>::max)();
        for (std::size_t i = 0; i < points.size(); ++i)
        {
            const double pointDistance = GeometryUtils::distance(center, points[i].position);
            if (pointDistance < nearestDistance)
            {
                nearestDistance = pointDistance;
                nearestIndex = i;
            }
        }
        if (nearestDistance <= radialTolerance)
        {
            result.pointIndices.push_back(nearestIndex);
        }
    }
    else
    {
        const double circumference = 2.0 * Pi * radius;
        int sectors = MaximumSectors;
        if (GeometryUtils::isFinite(circumference) &&
            circumference < spacing * MaximumSectors)
        {
            sectors = std::max(MinimumSectors,
                static_cast<int>(std::ceil(circumference / spacing)));
        }
        std::vector<int> bestPointForSector(sectors, -1);
        std::vector<double> bestErrorForSector(
            sectors, (std::numeric_limits<double>::max)());

        for (std::size_t i = 0; i < points.size(); ++i)
        {
            const double dx = points[i].position.x - center.x;
            const double dy = points[i].position.y - center.y;
            const double pointDistance = std::sqrt(dx * dx + dy * dy);
            const double radialError = std::fabs(pointDistance - radius);
            if (radialError > radialTolerance)
            {
                continue;
            }

            const double angle = normalizedAngle(std::atan2(dy, dx));
            const int sector = std::min(sectors - 1,
                static_cast<int>(angle / (2.0 * Pi) * sectors));
            if (radialError < bestErrorForSector[sector])
            {
                bestErrorForSector[sector] = radialError;
                bestPointForSector[sector] = static_cast<int>(i);
            }
        }

        for (std::size_t i = 0; i < bestPointForSector.size(); ++i)
        {
            if (bestPointForSector[i] >= 0)
            {
                result.pointIndices.push_back(
                    static_cast<std::size_t>(bestPointForSector[i]));
            }
        }
    }

    if (!result.pointIndices.empty())
    {
        result.innerRadius = (std::numeric_limits<double>::max)();
        result.outerRadius = 0.0;
        for (std::size_t i = 0; i < result.pointIndices.size(); ++i)
        {
            const double pointDistance =
                GeometryUtils::distance(center, points[result.pointIndices[i]].position);
            result.innerRadius = std::min(result.innerRadius, pointDistance);
            result.outerRadius = std::max(result.outerRadius, pointDistance);
        }
        result.hasBounds = true;
    }

    return result;
}