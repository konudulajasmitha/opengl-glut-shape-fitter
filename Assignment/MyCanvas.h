#ifndef MyCanvas_h
#define MyCanvas_h

#include <vector>
#include <utility>
#include "Canvas.h"
#include "GridModel.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void drawFittedEllipse(const FittedEllipse& ellipse, GLubyte red, GLubyte green, GLubyte blue);

    int _mode = 1;
    bool _dragging = false;
    int _dragStartX = 0;
    int _dragStartY = 0;
    int _dragEndX = 0;
    int _dragEndY = 0;
    bool _hasDragCircle = false;

    std::vector<std::pair<double, double>> _points;
    GridModel _gridModel;
    FittedCircle _fittedCircle;
    FittedEllipse _fittedEllipse;
};

#endif // MyCanvas_h