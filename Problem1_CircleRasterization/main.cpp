#include "MyCanvas.h"

#include <exception>
#include <iostream>
#include <memory>

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    try
    {
        std::unique_ptr<MyCanvas> canvas(new MyCanvas());
        canvas->create(600, 600, "Problem 1 - Circle Rasterization");
        canvas.release();
        glutMainLoop();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Unable to start Problem 1: " << error.what() << std::endl;
        return 1;
    }
    return 0;
}
