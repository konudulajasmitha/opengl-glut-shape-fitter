#include "MyCanvas.h"
#include <cmath>
#include <iostream>

MyCanvas::MyCanvas()
    : _gridModel(400, 400)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::drawFittedEllipse(const FittedEllipse& ellipse, GLubyte red, GLubyte green, GLubyte blue)
{
    static const int numSlices = 100;
    static const double twoPi = 2.0 * std::atan2(0.0, -1.0);
    const double cosAngle = std::cos(ellipse.angleRad);
    const double sinAngle = std::sin(ellipse.angleRad);

    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < numSlices; ++i) {
        double t = (twoPi * i) / numSlices;
        double localX = ellipse.semiMajor * std::cos(t);
        double localY = ellipse.semiMinor * std::sin(t);
        double worldX = ellipse.centerX + localX * cosAngle - localY * sinAngle;
        double worldY = ellipse.centerY + localX * sinAngle + localY * cosAngle;
        double glY = static_cast<double>(_height) - worldY;
        glVertex2f(static_cast<float>(worldX) + 0.5f, static_cast<float>(glY) + 0.5f);
    }
    glEnd();
}

void MyCanvas::display()
{
    clear();

    for (const auto& pt : _points) {
        drawPoint(static_cast<GLint>(std::lround(pt.first)),
            static_cast<GLint>(std::lround(pt.second)),
            0, 0, 255);
    }

    if (_hasDragCircle) {
        int dx = _dragEndX - _dragStartX;
        int dy = _dragEndY - _dragStartY;
        GLuint radius = static_cast<GLuint>(std::lround(std::hypot(dx, dy)));
        drawCircle(_dragStartX, _dragStartY, radius, 180, 0, 0);
    }

    if (_fittedCircle.valid) {
        drawCircle(static_cast<GLint>(std::lround(_fittedCircle.centerX)),
            static_cast<GLint>(std::lround(_fittedCircle.centerY)),
            static_cast<GLuint>(std::lround(_fittedCircle.radius)),
            0, 140, 0);
    }

    if (_fittedEllipse.valid) {
        drawFittedEllipse(_fittedEllipse, 140, 0, 180);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        if (_mode == 1) {
            if (state == GLUT_DOWN) {
                _dragging = true;
                _dragStartX = x;
                _dragStartY = y;
                _dragEndX = x;
                _dragEndY = y;
                _hasDragCircle = true;
            }
            else if (state == GLUT_UP && _dragging) {
                _dragging = false;
                _dragEndX = x;
                _dragEndY = y;
                _hasDragCircle = true;
            }
        }
        else if (state == GLUT_DOWN) {
            int nearestIdx = _gridModel.findNearestPoint(x, y, 15.0);
            if (nearestIdx >= 0) {
                const GridPoint& gp = _gridModel.points()[nearestIdx];
                _points.emplace_back(gp.x, gp.y);
                std::cout << "Selected grid point (" << gp.x << ", " << gp.y << "), total: " << _points.size() << std::endl;
            }
            else {
                _points.emplace_back(static_cast<double>(x), static_cast<double>(y));
                std::cout << "Added point (" << x << ", " << y << "), total: " << _points.size() << std::endl;
            }
        }
    }
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    std::cout << "Canvas::onKeyboard: '" << key << "', " << x << ", " << y << std::endl;
    switch (key) {
    case 27:
        exit(0);
        break;
    case '1':
        _mode = 1;
        _dragging = false;
        std::cout << "Switched to Mode 1: Circle Rasterization" << std::endl;
        break;
    case '2':
        _mode = 2;
        _points.clear();
        _gridModel.clearSelection();
        std::cout << "Switched to Mode 2: Best-Fit Circle (3+ points, then press G)" << std::endl;
        break;
    case '3':
        _mode = 3;
        _points.clear();
        _gridModel.clearSelection();
        std::cout << "Switched to Mode 3: Best-Fit Ellipse (6+ points, then press G)" << std::endl;
        break;
    case 'c':
    case 'C':
        _points.clear();
        _gridModel.clearSelection();
        _hasDragCircle = false;
        _fittedCircle = FittedCircle{};
        _fittedEllipse = FittedEllipse{};
        std::cout << "Cleared canvas points and shapes" << std::endl;
        break;
    case 'g':
    case 'G':
        if (_mode == 2 && _points.size() >= 3) {
            _fittedCircle = CircleFitter::fit(_points);
            if (_fittedCircle.valid) {
                std::cout << "Fitted circle: center=(" << _fittedCircle.centerX
                    << ", " << _fittedCircle.centerY << "), r=" << _fittedCircle.radius << std::endl;
            }
            else {
                std::cout << "Circle fit failed for current points" << std::endl;
            }
        }
        else if (_mode == 3 && _points.size() >= 6) {
            _fittedEllipse = EllipseFitter::fit(_points);
            if (_fittedEllipse.valid) {
                std::cout << "Fitted ellipse: center=(" << _fittedEllipse.centerX
                    << ", " << _fittedEllipse.centerY << "), a=" << _fittedEllipse.semiMajor
                    << ", b=" << _fittedEllipse.semiMinor << ", angle=" << _fittedEllipse.angleRad << std::endl;
            }
            else {
                std::cout << "Ellipse fit failed for current points" << std::endl;
            }
        }
        else {
            std::cout << "Not enough points for fit in Mode " << _mode << " (have " << _points.size() << ")" << std::endl;
        }
        break;
    default:
        break;
    }
    refresh();
}