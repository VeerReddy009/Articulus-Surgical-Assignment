#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "CircleRasterizer.h"
#include "GridModel.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void updateRadius(int x, int y);

    GridModel _grid;
    GeometryUtils::Point2D _circleCenter;
    double _circleRadius;
    bool _dragging;
    bool _hasCircle;
    RasterizedCircle _rasterization;
};

#endif // MyCanvas_h
