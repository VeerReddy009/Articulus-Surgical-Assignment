#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "GeometryUtils.h"
#include "GridModel.h"

#include <cstddef>
#include <vector>

struct RasterizedCircle
{
    std::vector<std::size_t> pointIndices;
    double innerRadius;
    double outerRadius;
    bool hasBounds;

    RasterizedCircle()
        : innerRadius(0.0), outerRadius(0.0), hasBounds(false)
    {
    }
};

class CircleRasterizer
{
public:
    static RasterizedCircle rasterize(
        const GeometryUtils::Point2D& center,
        double radius,
        const GridModel& grid);
};

#endif
