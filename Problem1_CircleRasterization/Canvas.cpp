#include "Canvas.h"

#include <cmath>
#include <stdexcept>

namespace
{
    const int CircleSegments = 96;

    void GLUTCALLBACK displayCallback()
    {
        Canvas::GetInstance().display();
    }

    void GLUTCALLBACK reshapeCallback(int width, int height)
    {
        Canvas::GetInstance().reshape(
            static_cast<GLuint>(width > 0 ? width : 1),
            static_cast<GLuint>(height > 0 ? height : 1));
    }

    void GLUTCALLBACK keyboardCallback(unsigned char key, int x, int y)
    {
        Canvas::GetInstance().onKeyboard(key, x, y);
    }

    void GLUTCALLBACK mouseButtonCallback(int button, int state, int x, int y)
    {
        Canvas::GetInstance().onMouseButton(button, state, x, y);
    }

    void GLUTCALLBACK mouseMotionCallback(int x, int y)
    {
        Canvas::GetInstance().onMouseMotion(x, y);
    }
}

std::unique_ptr<Canvas> Canvas::_instance;

Canvas::Canvas()
    : _width(0), _height(0)
{
}

Canvas::~Canvas()
{
}

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    const GLuint initialWidth = width > 0 ? width : 1;
    const GLuint initialHeight = height > 0 ? height : 1;
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(static_cast<int>(initialWidth), static_cast<int>(initialHeight));
    if (glutCreateWindow(title.c_str()) <= 0)
    {
        throw std::runtime_error("GLUT could not create the application window.");
    }

    SetInstance(this);
    _width = initialWidth;
    _height = initialHeight;

    glDisable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutMouseFunc(mouseButtonCallback);
    glutMotionFunc(mouseMotionCallback);
    reshape(initialWidth, initialHeight);
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = width > 0 ? width : 1;
    _height = height > 0 ? height : 1;

    glViewport(0, 0, static_cast<GLsizei>(_width), static_cast<GLsizei>(_height));
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, static_cast<GLdouble>(_width),
        static_cast<GLdouble>(_height), 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    refresh();
}

Canvas& Canvas::GetInstance()
{
    if (!_instance)
    {
        throw std::logic_error("The canvas has not been created.");
    }
    return *_instance;
}

void Canvas::SetInstance(Canvas* instance)
{
    if (_instance.get() != instance)
    {
        _instance.reset(instance);
    }
}

void Canvas::refresh()
{
    glutPostRedisplay();
}

void Canvas::clear()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers()
{
    glutSwapBuffers();
}

void Canvas::drawPoint(GLdouble cx, GLdouble cy, GLubyte red, GLubyte green, GLubyte blue)
{
    glColor3ub(red, green, blue);
    glPointSize(7.0f);
    glBegin(GL_POINTS);
    glVertex2d(cx, cy);
    glEnd();
    glPointSize(1.0f);
}

void Canvas::drawCircle(
    GLdouble cx,
    GLdouble cy,
    GLdouble radius,
    GLubyte red,
    GLubyte green,
    GLubyte blue)
{
    if (radius < 0.0)
    {
        return;
    }

    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int segment = 0; segment < CircleSegments; ++segment)
    {
        const double angle = 2.0 * 3.14159265358979323846 *
            static_cast<double>(segment) / CircleSegments;
        glVertex2d(cx + radius * std::cos(angle), cy + radius * std::sin(angle));
    }
    glEnd();
}

void Canvas::drawEllipse(
    GLdouble cx,
    GLdouble cy,
    GLdouble majorRadius,
    GLdouble minorRadius,
    GLdouble rotationRadians,
    GLubyte red,
    GLubyte green,
    GLubyte blue)
{
    if (majorRadius <= 0.0 || minorRadius <= 0.0)
    {
        return;
    }

    const double cosineRotation = std::cos(rotationRadians);
    const double sineRotation = std::sin(rotationRadians);
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int segment = 0; segment < CircleSegments; ++segment)
    {
        const double angle = 2.0 * 3.14159265358979323846 *
            static_cast<double>(segment) / CircleSegments;
        const double localX = majorRadius * std::cos(angle);
        const double localY = minorRadius * std::sin(angle);
        glVertex2d(
            cx + localX * cosineRotation - localY * sineRotation,
            cy + localX * sineRotation + localY * cosineRotation);
    }
    glEnd();
}