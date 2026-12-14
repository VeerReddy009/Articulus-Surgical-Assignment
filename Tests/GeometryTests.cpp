#include "..\Common\GridModel.h"
#include "..\Extra_Credit\BestFitEllipse.h"
#include "..\Problem1_CircleRasterization\CircleRasterizer.h"
#include "..\Problem2_BestFitCircle\CircleFitter.h"

#include <cassert>
#include <cmath>
#include <string>
#include <vector>

namespace
{
    bool nearlyEqual(double actual, double expected, double tolerance)
    {
        return std::fabs(actual - expected) <= tolerance;
    }

    void testGridAndSelection()
    {
        GridModel grid;
        grid.resize(600, 600);
        assert(grid.points().size() == 400);

        const GeometryUtils::Point2D point = grid.points()[123].position;
        const int nearest = grid.findNearestPoint(point.x, point.y);
        assert(nearest == 123);
        assert(grid.toggleSelection(static_cast<std::size_t>(nearest)));
        assert(grid.points()[nearest].selected);
        assert(grid.toggleSelection(static_cast<std::size_t>(nearest)));
        assert(!grid.points()[nearest].selected);
        assert(grid.findNearestPoint(-1000.0, -1000.0) == -1);
    }

    void testCircleRasterization()
    {
        GridModel grid;
        grid.resize(600, 600);
        const RasterizedCircle rasterized = CircleRasterizer::rasterize(
            GeometryUtils::Point2D(300.0, 300.0), 120.0, grid);

        assert(rasterized.hasBounds);
        assert(!rasterized.pointIndices.empty());
        assert(rasterized.innerRadius <= rasterized.outerRadius);
        assert(rasterized.outerRadius - rasterized.innerRadius <= 2.0 * grid.spacing());

        const RasterizedCircle zeroRadius = CircleRasterizer::rasterize(
            grid.points()[0].position, 0.0, grid);
        assert(zeroRadius.hasBounds);
        assert(zeroRadius.pointIndices.size() == 1);
    }

    void testCircleFitting()
    {
        const GeometryUtils::Point2D expectedCenter(100.0, 80.0);
        const double expectedRadius = 50.0;
        std::vector<GeometryUtils::Point2D> points;
        points.push_back(GeometryUtils::Point2D(150.0, 80.0));
        points.push_back(GeometryUtils::Point2D(100.0, 130.0));
        points.push_back(GeometryUtils::Point2D(50.0, 80.0));
        points.push_back(GeometryUtils::Point2D(100.0, 30.0));
        points.push_back(GeometryUtils::Point2D(135.3553390593, 115.3553390593));

        GeometryUtils::Circle fitted;
        std::string errorMessage;
        assert(CircleFitter::fit(points, fitted, errorMessage));
        assert(nearlyEqual(fitted.center.x, expectedCenter.x, 1.0e-7));
        assert(nearlyEqual(fitted.center.y, expectedCenter.y, 1.0e-7));
        assert(nearlyEqual(fitted.radius, expectedRadius, 1.0e-7));

        std::vector<GeometryUtils::Point2D> tooFew;
        tooFew.push_back(GeometryUtils::Point2D(0.0, 0.0));
        tooFew.push_back(GeometryUtils::Point2D(1.0, 1.0));
        assert(!CircleFitter::fit(tooFew, fitted, errorMessage));
        assert(!errorMessage.empty());

        std::vector<GeometryUtils::Point2D> collinear;
        collinear.push_back(GeometryUtils::Point2D(0.0, 0.0));
        collinear.push_back(GeometryUtils::Point2D(1.0, 1.0));
        collinear.push_back(GeometryUtils::Point2D(2.0, 2.0));
        assert(!CircleFitter::fit(collinear, fitted, errorMessage));

        std::vector<GeometryUtils::Point2D> repeated;
        repeated.push_back(GeometryUtils::Point2D(1.0, 1.0));
        repeated.push_back(GeometryUtils::Point2D(1.0, 1.0));
        repeated.push_back(GeometryUtils::Point2D(1.0, 1.0));
        assert(!CircleFitter::fit(repeated, fitted, errorMessage));
    }

    void testEllipseFitting()
    {
        const GeometryUtils::Point2D expectedCenter(260.0, 240.0);
        const double expectedMajorRadius = 145.0;
        const double expectedMinorRadius = 65.0;
        const double expectedRotation = 32.0 * 3.14159265358979323846 / 180.0;
        const double cosineRotation = std::cos(expectedRotation);
        const double sineRotation = std::sin(expectedRotation);
        std::vector<GeometryUtils::Point2D> points;

        for (int i = 0; i < 48; ++i)
        {
            const double angle = 2.0 * 3.14159265358979323846 * i / 48.0;
            const double localX = expectedMajorRadius * std::cos(angle);
            const double localY = expectedMinorRadius * std::sin(angle);
            points.push_back(GeometryUtils::Point2D(
                expectedCenter.x + localX * cosineRotation - localY * sineRotation,
                expectedCenter.y + localX * sineRotation + localY * cosineRotation));
        }

        GeometryUtils::Ellipse fitted;
        std::string errorMessage;
        assert(BestFitEllipse::fit(points, fitted, errorMessage));
        assert(nearlyEqual(fitted.center.x, expectedCenter.x, 1.0e-7));
        assert(nearlyEqual(fitted.center.y, expectedCenter.y, 1.0e-7));
        assert(nearlyEqual(fitted.majorRadius, expectedMajorRadius, 1.0e-7));
        assert(nearlyEqual(fitted.minorRadius, expectedMinorRadius, 1.0e-7));
        assert(nearlyEqual(fitted.rotationRadians, expectedRotation, 1.0e-7));

        std::vector<GeometryUtils::Point2D> collinear;
        collinear.push_back(GeometryUtils::Point2D(0.0, 0.0));
        collinear.push_back(GeometryUtils::Point2D(1.0, 1.0));
        collinear.push_back(GeometryUtils::Point2D(2.0, 2.0));
        collinear.push_back(GeometryUtils::Point2D(3.0, 3.0));
        collinear.push_back(GeometryUtils::Point2D(4.0, 4.0));
        assert(!BestFitEllipse::fit(collinear, fitted, errorMessage));
        assert(!errorMessage.empty());
    }
}

int main()
{
    testGridAndSelection();
    testCircleRasterization();
    testCircleFitting();
    testEllipseFitting();
    return 0;
}
