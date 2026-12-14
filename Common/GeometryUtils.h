#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

namespace GeometryUtils
{
    struct Point2D
    {
        double x;
        double y;

        Point2D(double xValue = 0.0, double yValue = 0.0)
            : x(xValue), y(yValue)
        {
        }
    };

    struct Circle
    {
        Point2D center;
        double radius;

        Circle(const Point2D& centerValue = Point2D(), double radiusValue = 0.0)
            : center(centerValue), radius(radiusValue)
        {
        }
    };

    struct Ellipse
    {
        Point2D center;
        double majorRadius;
        double minorRadius;
        double rotationRadians;

        Ellipse(
            const Point2D& centerValue = Point2D(),
            double majorRadiusValue = 0.0,
            double minorRadiusValue = 0.0,
            double rotationRadiansValue = 0.0)
            : center(centerValue),
              majorRadius(majorRadiusValue),
              minorRadius(minorRadiusValue),
              rotationRadians(rotationRadiansValue)
        {
        }
    };

    double distanceSquared(const Point2D& first, const Point2D& second);
    double distance(const Point2D& first, const Point2D& second);
    bool isFinite(double value);
}

#endif