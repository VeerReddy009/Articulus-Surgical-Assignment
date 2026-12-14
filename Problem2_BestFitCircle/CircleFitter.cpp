#include "CircleFitter.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
    const int MatrixSize = 3;
    const double PivotTolerance = 1.0e-10;

    bool solveLinearSystem(double matrix[MatrixSize][MatrixSize + 1], double solution[MatrixSize])
    {
        double matrixScale = 0.0;
        for (int row = 0; row < MatrixSize; ++row)
        {
            for (int column = 0; column < MatrixSize; ++column)
            {
                matrixScale = std::max(matrixScale, std::fabs(matrix[row][column]));
            }
        }
        if (matrixScale == 0.0 || !GeometryUtils::isFinite(matrixScale))
        {
            return false;
        }

        for (int column = 0; column < MatrixSize; ++column)
        {
            int pivotRow = column;
            for (int row = column + 1; row < MatrixSize; ++row)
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
                for (int entry = column; entry <= MatrixSize; ++entry)
                {
                    std::swap(matrix[column][entry], matrix[pivotRow][entry]);
                }
            }

            const double pivot = matrix[column][column];
            for (int entry = column; entry <= MatrixSize; ++entry)
            {
                matrix[column][entry] /= pivot;
            }

            for (int row = 0; row < MatrixSize; ++row)
            {
                if (row == column)
                {
                    continue;
                }
                const double factor = matrix[row][column];
                for (int entry = column; entry <= MatrixSize; ++entry)
                {
                    matrix[row][entry] -= factor * matrix[column][entry];
                }
            }
        }

        for (int row = 0; row < MatrixSize; ++row)
        {
            solution[row] = matrix[row][MatrixSize];
            if (!GeometryUtils::isFinite(solution[row]))
            {
                return false;
            }
        }
        return true;
    }
}

bool CircleFitter::fit(
    const std::vector<GeometryUtils::Point2D>& points,
    GeometryUtils::Circle& circle,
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

        bool isDuplicate = false;
        for (std::size_t j = 0; j < uniquePoints.size(); ++j)
        {
            if (points[i].x == uniquePoints[j].x && points[i].y == uniquePoints[j].y)
            {
                isDuplicate = true;
                break;
            }
        }
        if (!isDuplicate)
        {
            uniquePoints.push_back(points[i]);
        }
    }

    if (uniquePoints.size() < 3)
    {
        errorMessage = "Select at least three distinct points to fit a circle.";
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
        errorMessage = "The selected points do not define a stable circle.";
        return false;
    }

    double matrix[MatrixSize][MatrixSize + 1] = {};
    for (std::size_t i = 0; i < uniquePoints.size(); ++i)
    {
        const double x = (uniquePoints[i].x - meanX) / scale;
        const double y = (uniquePoints[i].y - meanY) / scale;
        const double squaredRadius = x * x + y * y;

        matrix[0][0] += x * x;
        matrix[0][1] += x * y;
        matrix[0][2] += x;
        matrix[0][3] -= x * squaredRadius;

        matrix[1][0] += x * y;
        matrix[1][1] += y * y;
        matrix[1][2] += y;
        matrix[1][3] -= y * squaredRadius;

        matrix[2][0] += x;
        matrix[2][1] += y;
        matrix[2][2] += 1.0;
        matrix[2][3] -= squaredRadius;
    }

    double parameters[MatrixSize] = {};
    if (!solveLinearSystem(matrix, parameters))
    {
        errorMessage = "The selected points are collinear or too close to collinear.";
        return false;
    }

    const double localCenterX = -parameters[0] * 0.5;
    const double localCenterY = -parameters[1] * 0.5;
    const double radiusSquared =
        (parameters[0] * parameters[0] + parameters[1] * parameters[1]) * 0.25 -
        parameters[2];
    if (!GeometryUtils::isFinite(radiusSquared) || radiusSquared <= 0.0)
    {
        errorMessage = "The selected points do not produce a valid circle.";
        return false;
    }

    const double fittedRadius = scale * std::sqrt(radiusSquared);
    const GeometryUtils::Point2D fittedCenter(
        meanX + scale * localCenterX,
        meanY + scale * localCenterY);
    if (!GeometryUtils::isFinite(fittedCenter.x) ||
        !GeometryUtils::isFinite(fittedCenter.y) ||
        !GeometryUtils::isFinite(fittedRadius) ||
        fittedRadius <= 0.0)
    {
        errorMessage = "The calculated circle is outside the valid numeric range.";
        return false;
    }

    circle.center = fittedCenter;
    circle.radius = fittedRadius;
    return true;
}