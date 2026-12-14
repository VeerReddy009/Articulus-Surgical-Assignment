#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include "GeometryUtils.h"

#include <cstddef>
#include <vector>

struct GridPoint
{
    int row;
    int column;
    GeometryUtils::Point2D position;
    bool selected;

    GridPoint(int rowValue = 0, int columnValue = 0,
        const GeometryUtils::Point2D& positionValue = GeometryUtils::Point2D(),
        bool selectedValue = false)
        : row(rowValue), column(columnValue), position(positionValue), selected(selectedValue)
    {
    }
};

class GridModel
{
public:
    enum { RowCount = 20, ColumnCount = 20 };

    GridModel();

    void resize(unsigned int width, unsigned int height);
    const std::vector<GridPoint>& points() const;
    int findNearestPoint(double x, double y) const;
    bool toggleSelection(std::size_t index);
    void clearSelection();
    std::vector<GeometryUtils::Point2D> selectedPositions() const;
    double spacing() const;

private:
    std::vector<GridPoint> _points;
    double _spacing;
};

#endif