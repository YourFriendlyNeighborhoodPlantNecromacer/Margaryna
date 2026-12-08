#include "line.h"

Line::Line() : A(), B() {}
Line::Line(Point A, Point B) : A(A), B(B) {}
Line::Line(int ax, int ay, int bx, int by) : A(ax, ay), B(bx, by) {}
