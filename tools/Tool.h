#ifndef TOOL_H
#define TOOL_H

#include <QPoint>
#include <QPainter>
#include <QMouseEvent>
#include <qtUtility/inputContext/InputContext.h>

enum struct TOOL{
    NotSet,
    //Shape
    Line,
    CurvedLine,
    CircleOval,
    SquareRectangle,
    EqualsidedPolygon,
    Polygon,
    //Drawing
    Pen,
    EraserTool,
    Brush,
    //Fill
    Bucket,
    //Select
    Rectangle,
    Lasso,
    MagicWand,
    //Special
    Blackhole,
    Gravity
};

class Tool{
public:

    Tool() = default;
    virtual ~Tool() = default;
    virtual void press(int x, int y, InputContext inputContext = InputContext()) = 0;
    virtual void move(int x, int y, InputContext inputContext = InputContext()) = 0;
    virtual void release(int x, int y, InputContext inputContext = InputContext()) = 0;
    virtual void cancel(){}
    //virtual void confirm(){}
};

#endif // TOOL_H
