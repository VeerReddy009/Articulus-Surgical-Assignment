
#include "MyCanvas.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
    void drawText(GLdouble x, GLdouble y, const std::string& text)
    {
        glColor3ub(35, 35, 35);
        glRasterPos2d(x, y);
        for (std::size_t i = 0; i < text.size(); ++i)
        {
            glutBitmapCharacter(GLUT_BITMAP_8_BY_13,
                static_cast<unsigned char>(text[i]));
        }
    }

    std::string radiusLabel(const char* label, double radius)
    {
        std::ostringstream text;
        text << label << std::fixed << std::setprecision(1) << radius << " px";
        return text.str();
    }
}

MyCanvas::MyCanvas()
    : _circleCenter(), _circleRadius(0.0), _dragging(false), _hasCircle(false)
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

    if (_hasCircle && _rasterization.hasBounds)
    {
        glLineWidth(1.0f);
        drawCircle(_circleCenter.x, _circleCenter.y,
            _rasterization.innerRadius, 220, 30, 30);
        drawCircle(_circleCenter.x, _circleCenter.y,
            _rasterization.outerRadius, 220, 30, 30);
    }

    if (_dragging || _hasCircle)
    {
        glLineWidth(_dragging ? 2.0f : 3.0f);
        drawCircle(_circleCenter.x, _circleCenter.y, _circleRadius, 20, 70, 230);
        glLineWidth(1.0f);
    }

    if (_dragging)
    {
        drawText(8.0, 16.0, radiusLabel("Circle radius: ", _circleRadius));
    }
    else if (_hasCircle)
    {
        drawText(8.0, 16.0, radiusLabel("Circle radius: ", _circleRadius));
        if (_rasterization.hasBounds)
        {
            drawText(8.0, 32.0, radiusLabel("Inner radius: ", _rasterization.innerRadius));
            drawText(8.0, 48.0, radiusLabel("Outer radius: ", _rasterization.outerRadius));
        }
        else
        {
            drawText(8.0, 32.0, "Inner/outer radii: unavailable (no grid points selected)");
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
    {
        return;
    }

    if (state == GLUT_DOWN)
    {
        _grid.clearSelection();
        _rasterization = RasterizedCircle();
        _circleCenter = GeometryUtils::Point2D(x, y);
        _circleRadius = 0.0;
        _dragging = true;
        _hasCircle = false;
    }
    else if (state == GLUT_UP && _dragging)
    {
        updateRadius(x, y);
        _dragging = false;
        _rasterization = CircleRasterizer::rasterize(_circleCenter, _circleRadius, _grid);
        for (std::size_t i = 0; i < _rasterization.pointIndices.size(); ++i)
        {
            _grid.toggleSelection(_rasterization.pointIndices[i]);
        }
        _hasCircle = true;
        if (!_rasterization.hasBounds)
        {
            std::cout << "No grid points fell within the circle rasterization tolerance."
                << std::endl;
        }
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_dragging)
    {
        updateRadius(x, y);
        refresh();
    }
}

void MyCanvas::updateRadius(int x, int y)
{
    _circleRadius = GeometryUtils::distance(
        _circleCenter, GeometryUtils::Point2D(x, y));
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
}
