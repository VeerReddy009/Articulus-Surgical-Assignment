#include "EllipseCanvas.h"

#include <exception>
#include <iostream>
#include <memory>

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    std::cout << "Click grid points around an ellipse, press E to fit, C to clear, or Esc to exit."
        << std::endl;

    try
    {
        std::unique_ptr<EllipseCanvas> canvas(new EllipseCanvas());
        canvas->create(600, 600, "Extra Credit - Best-Fit Ellipse");
        canvas.release();
        glutMainLoop();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Unable to start ellipse application: " << error.what() << std::endl;
        return 1;
    }
    return 0;
}
