
#include "MyCanvas.h"

#include "CircleFitter.h"

#include <iostream>

MyCanvas::MyCanvas()
    : _fittedCircle(), _hasFittedCircle(false)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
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

    if (_hasFittedCircle)
    {
        glLineWidth(2.0f);
        drawCircle(_fittedCircle.center.x, _fittedCircle.center.y,
            _fittedCircle.radius, 220, 30, 30);
        glLineWidth(1.0f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        const int nearestPoint = _grid.findNearestPoint(x, y);
        if (nearestPoint >= 0)
        {
            _grid.toggleSelection(static_cast<std::size_t>(nearestPoint));
            _hasFittedCircle = false;
        }
        refresh();
    }
}

void MyCanvas::onMouseMotion(int x, int y)
{
    (void)x;
    (void)y;
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    if (key == 27)
    {
        exit(0);
    }

    if (key == 'g' || key == 'G')
    {
        _hasFittedCircle = false;
        std::string errorMessage;
        const std::vector<GeometryUtils::Point2D> selected = _grid.selectedPositions();
        if (CircleFitter::fit(selected, _fittedCircle, errorMessage))
        {
            _hasFittedCircle = true;
            std::cout << "Best-fit circle: center=(" << _fittedCircle.center.x
                << ", " << _fittedCircle.center.y << "), radius="
                << _fittedCircle.radius << std::endl;
        }
        else
        {
            std::cout << "Cannot generate best-fit circle: " << errorMessage << std::endl;
        }
        refresh();
    }
    else if (key == 'c' || key == 'C')
    {
        _grid.clearSelection();
        _hasFittedCircle = false;
        refresh();
    }
}
