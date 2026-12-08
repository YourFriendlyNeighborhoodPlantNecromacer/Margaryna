#ifndef LINE_H
#define LINE_H
#include "qtUtility/point/point.h"

class Line
{
public:
    Point A;
    Point B;
    Line();
    Line(Point A, Point B);
    Line(int ax, int ay, int bx, int by);
};

#endif // LINE_H
