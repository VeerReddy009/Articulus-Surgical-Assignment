#include "GridModel.h"

#include <algorithm>

namespace
{
    const double GridMargin = 24.0;
    const double SelectionDistanceFactor = 0.45;
}

GridModel::GridModel()
    : _spacing(1.0)
{
}

void GridModel::resize(unsigned int width, unsigned int height)
{
    const double usableWidth = std::max(1.0, static_cast<double>(width) - 2.0 * GridMargin);
    const double usableHeight = std::max(1.0, static_cast<double>(height) - 2.0 * GridMargin);
    const double horizontalSpacing = usableWidth / (ColumnCount - 1);
    const double verticalSpacing = usableHeight / (RowCount - 1);
    _spacing = std::max(1.0, std::min(horizontalSpacing, verticalSpacing));

    const double gridWidth = _spacing * (ColumnCount - 1);
    const double gridHeight = _spacing * (RowCount - 1);
    const double startX = (static_cast<double>(width) - gridWidth) * 0.5;
    const double startY = (static_cast<double>(height) - gridHeight) * 0.5;

    if (_points.size() != RowCount * ColumnCount)
    {
        _points.clear();
        _points.reserve(RowCount * ColumnCount);
        for (int row = 0; row < RowCount; ++row)
        {
            for (int column = 0; column < ColumnCount; ++column)
            {
                _points.push_back(GridPoint(row, column));
            }
        }
    }

    for (std::size_t i = 0; i < _points.size(); ++i)
    {
        GridPoint& point = _points[i];
        point.position.x = startX + point.column * _spacing;
        point.position.y = startY + point.row * _spacing;
    }
}

const std::vector<GridPoint>& GridModel::points() const
{
    return _points;
}

int GridModel::findNearestPoint(double x, double y) const
{
    const GeometryUtils::Point2D mousePosition(x, y);
    const double maximumDistanceSquared =
        _spacing * _spacing * SelectionDistanceFactor * SelectionDistanceFactor;
    double nearestDistanceSquared = maximumDistanceSquared;
    int nearestIndex = -1;

    for (std::size_t i = 0; i < _points.size(); ++i)
    {
        const double candidateDistanceSquared =
            GeometryUtils::distanceSquared(mousePosition, _points[i].position);
        if (candidateDistanceSquared <= nearestDistanceSquared)
        {
            nearestDistanceSquared = candidateDistanceSquared;
            nearestIndex = static_cast<int>(i);
        }
    }

    return nearestIndex;
}

bool GridModel::toggleSelection(std::size_t index)
{
    if (index >= _points.size())
    {
        return false;
    }

    _points[index].selected = !_points[index].selected;
    return true;
}

void GridModel::clearSelection()
{
    for (std::size_t i = 0; i < _points.size(); ++i)
    {
        _points[i].selected = false;
    }
}

std::vector<GeometryUtils::Point2D> GridModel::selectedPositions() const
{
    std::vector<GeometryUtils::Point2D> selected;
    for (std::size_t i = 0; i < _points.size(); ++i)
    {
        if (_points[i].selected)
        {
            selected.push_back(_points[i].position);
        }
    }
    return selected;
}

double GridModel::spacing() const
{
    return _spacing;
}