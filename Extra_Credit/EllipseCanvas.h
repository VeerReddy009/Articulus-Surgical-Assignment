#ifndef ELLIPSE_CANVAS_H
#define ELLIPSE_CANVAS_H

#include "Canvas.h"
#include "GridModel.h"

class EllipseCanvas : public Canvas
{
public:
    EllipseCanvas();
    virtual ~EllipseCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    GridModel _grid;
    GeometryUtils::Ellipse _fittedEllipse;
    bool _hasFittedEllipse;
};

#endif
