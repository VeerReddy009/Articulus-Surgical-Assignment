#include "BestFitEllipse.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
    const int UnknownCount = 5;
    const double PivotTolerance = 1.0e-10;
    const double EllipseTolerance = 1.0e-12;

    bool solveNormalEquations(
        double matrix[UnknownCount][UnknownCount + 1],
        double solution[UnknownCount])
    {
        double matrixScale = 0.0;
        for (int row = 0; row < UnknownCount; ++row)
        {
            for (int column = 0; column < UnknownCount; ++column)
            {
                matrixScale = std::max(matrixScale, std::fabs(matrix[row][column]));
            }
        }
        if (matrixScale == 0.0 || !GeometryUtils::isFinite(matrixScale))
        {
            return false;
        }

        for (int column = 0; column < UnknownCount; ++column)
        {
            int pivotRow = column;
            for (int row = column + 1; row < UnknownCount; ++row)
            {
                if (std::fabs(matrix[row][column]) > std::fabs(matrix[pivotRow][column]))
                {
                    pivotRow = row;
                }
            }

            if (std::fabs(matrix[pivotRow][column]) < PivotTolerance * matrixScale)
            {
                return false;
            }

            if (pivotRow != column)
            {
                for (int entry = column; entry <= UnknownCount; ++entry)
                {
                    std::swap(matrix[column][entry], matrix[pivotRow][entry]);
                }
            }

            const double pivot = matrix[column][column];
            for (int entry = column; entry <= UnknownCount; ++entry)
            {
                matrix[column][entry] /= pivot;
            }

            for (int row = 0; row < UnknownCount; ++row)
            {
                if (row == column)
                {
                    continue;
                }
                const double factor = matrix[row][column];
                for (int entry = column; entry <= UnknownCount; ++entry)
                {
                    matrix[row][entry] -= factor * matrix[column][entry];
                }
            }
        }

        for (int row = 0; row < UnknownCount; ++row)
        {
            solution[row] = matrix[row][UnknownCount];
            if (!GeometryUtils::isFinite(solution[row]))
            {
                return false;
            }
        }
        return true;
    }
}

bool BestFitEllipse::fit(
    const std::vector<GeometryUtils::Point2D>& points,
    GeometryUtils::Ellipse& ellipse,
    std::string& errorMessage)
{
    errorMessage.clear();

    std::vector<GeometryUtils::Point2D> uniquePoints;
    uniquePoints.reserve(points.size());
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        if (!GeometryUtils::isFinite(points[i].x) || !GeometryUtils::isFinite(points[i].y))
        {
            errorMessage = "The selected points contain non-finite coordinates.";
            return false;
        }

        bool duplicate = false;
        for (std::size_t j = 0; j < uniquePoints.size(); ++j)
        {
            if (points[i].x == uniquePoints[j].x && points[i].y == uniquePoints[j].y)
            {
                duplicate = true;
                break;
            }
        }
        if (!duplicate)
        {
            uniquePoints.push_back(points[i]);
        }
    }

    if (uniquePoints.size() < UnknownCount)
    {
        errorMessage = "Select at least five distinct points to fit an ellipse.";
        return false;
    }

    double meanX = 0.0;
    double meanY = 0.0;
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        meanX += uniquePoints[i].x;
        meanY += uniquePoints[i].y;
    }
    meanX /= static_cast<double>(uniquePoints.size());
    meanY /= static_cast<double>(uniquePoints.size());

    double scale = 0.0;
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        scale = std::max(scale, std::fabs(uniquePoints[i].x - meanX));
        scale = std::max(scale, std::fabs(uniquePoints[i].y - meanY));
    }
    if (scale == 0.0 || !GeometryUtils::isFinite(scale))
    {
        errorMessage = "The selected points do not define a stable ellipse.";
        return false;
    }

    double normal[UnknownCount][UnknownCount + 1] = {};
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        const double x = (uniquePoints[i].x - meanX) / scale;
        const double y = (uniquePoints[i].y - meanY) / scale;
        const double features[UnknownCount] = { x * x, x * y, y * y, x, y };

        for (int row = 0; row < UnknownCount; ++row)
        {
            for (int column = 0; column < UnknownCount; ++column)
            {
                normal[row][column] += features[row] * features[column];
            }
            normal[row][UnknownCount] -= features[row];
        }
    }

    double parameters[UnknownCount] = {};
    if (!solveNormalEquations(normal, parameters))
    {
        errorMessage = "The selected points are too few, too clustered, or nearly collinear.";
        return false;
    }

    double a = parameters[0];
    double b = parameters[1];
    double c = parameters[2];
    double d = parameters[3];
    double e = parameters[4];
    double f = 1.0;

    double determinant = a * c - b * b * 0.25;
    double trace = a + c;
    if (determinant < 0.0 || !GeometryUtils::isFinite(determinant) ||
        !GeometryUtils::isFinite(trace))
    {
        errorMessage = "The fitted conic is not an ellipse.";
        return false;
    }

    if (trace < 0.0)
    {
        a = -a;
        b = -b;
        c = -c;
        d = -d;
        e = -e;
        f = -f;
        determinant = a * c - b * b * 0.25;
        trace = a + c;
    }

    if (determinant <= EllipseTolerance * trace * trace)
    {
        errorMessage = "The fitted ellipse is degenerate or too close to a line.";
        return false;
    }

    const double halfB = b * 0.5;
    const double centerX = -0.5 * (c * d - halfB * e) / determinant;
    const double centerY = -0.5 * (a * e - halfB * d) / determinant;
    const double centerValue =
        a * centerX * centerX + b * centerX * centerY + c * centerY * centerY +
        d * centerX + e * centerY + f;

    const double eigenvalueDifference = std::sqrt((a - c) * (a - c) + b * b);
    const double smallerEigenvalue = 0.5 * (trace - eigenvalueDifference);
    const double largerEigenvalue = 0.5 * (trace + eigenvalueDifference);

    if (!GeometryUtils::isFinite(centerX) || !GeometryUtils::isFinite(centerY) ||
        !GeometryUtils::isFinite(centerValue) || centerValue >= 0.0 ||
        !GeometryUtils::isFinite(smallerEigenvalue) ||
        !GeometryUtils::isFinite(largerEigenvalue) ||
        smallerEigenvalue <= EllipseTolerance * largerEigenvalue)
    {
        errorMessage = "The selected points do not produce a real, stable ellipse.";
        return false;
    }

    const double majorRadius = scale * std::sqrt(-centerValue / smallerEigenvalue);
    const double minorRadius = scale * std::sqrt(-centerValue / largerEigenvalue);
    const GeometryUtils::Point2D fittedCenter(
        meanX + scale * centerX,
        meanY + scale * centerY);
    const double rotation = 0.5 * std::atan2(-b, c - a);

    if (!GeometryUtils::isFinite(fittedCenter.x) ||
        !GeometryUtils::isFinite(fittedCenter.y) ||
        !GeometryUtils::isFinite(majorRadius) ||
        !GeometryUtils::isFinite(minorRadius) ||
        !GeometryUtils::isFinite(rotation) ||
        majorRadius <= 0.0 || minorRadius <= 0.0)
    {
        errorMessage = "The calculated ellipse is outside the valid numeric range.";
        return false;
    }

    ellipse.center = fittedCenter;
    ellipse.majorRadius = majorRadius;
    ellipse.minorRadius = minorRadius;
    ellipse.rotationRadians = rotation;
    return true;
}