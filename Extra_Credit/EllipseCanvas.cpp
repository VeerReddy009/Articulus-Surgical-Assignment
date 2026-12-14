#include "EllipseCanvas.h"

#include "BestFitEllipse.h"

#include <iostream>

EllipseCanvas::EllipseCanvas()
    : _fittedEllipse(), _hasFittedEllipse(false)
{
}

EllipseCanvas::~EllipseCanvas()
{
}

void EllipseCanvas::display()
{
    _grid.resize(_width, _height);
    clear();

    const std::vector<GridPoint>& points = _grid.points();
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const GLubyte red = points[i].selected ? 30 : 150;
        const GLubyte green = points[i].selected ? 90 : 150;
        const GLubyte blue = points[i].selected ? 230 : 150;
        drawPoint(points[i].position.x, points[i].position.y, red, green, blue);
    }

    if (_hasFittedEllipse)
    {
        glLineWidth(2.0f);
        drawEllipse(_fittedEllipse.center.x, _fittedEllipse.center.y,
            _fittedEllipse.majorRadius, _fittedEllipse.minorRadius,
            _fittedEllipse.rotationRadians, 220, 30, 30);
        glLineWidth(1.0f);
    }

    swapBuffers();
}

void EllipseCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        const int nearestPoint = _grid.findNearestPoint(x, y);
        if (nearestPoint >= 0)
        {
            _grid.toggleSelection(static_cast<std::size_t>(nearestPoint));
            _hasFittedEllipse = false;
        }
        refresh();
    }
}

void EllipseCanvas::onMouseMotion(int x, int y)
{
    (void)x;
    (void)y;
}

void EllipseCanvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key == 27)
    {
        exit(0);
    }

    if (key == 'e' || key == 'E')
    {
        _hasFittedEllipse = false;
        std::string errorMessage;
        const std::vector<GeometryUtils::Point2D> selected = _grid.selectedPositions();
        if (BestFitEllipse::fit(selected, _fittedEllipse, errorMessage))
        {
            _hasFittedEllipse = true;
            const double degrees = _fittedEllipse.rotationRadians *
                180.0 / 3.14159265358979323846;
            std::cout << "Best-fit ellipse: center=(" << _fittedEllipse.center.x
                << ", " << _fittedEllipse.center.y << "), major radius="
                << _fittedEllipse.majorRadius << ", minor radius="
                << _fittedEllipse.minorRadius << ", rotation="
                << degrees << " degrees" << std::endl;
        }
        else
        {
            std::cout << "Cannot generate best-fit ellipse: "
                << errorMessage << std::endl;
        }
        refresh();
    }
    else if (key == 'c' || key == 'C')
    {
        _grid.clearSelection();
        _hasFittedEllipse = false;
        refresh();
    }
}
