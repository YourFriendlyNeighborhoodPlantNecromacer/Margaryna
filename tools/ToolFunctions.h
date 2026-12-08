#ifndef TOOLFUNCTIONS_H
#define TOOLFUNCTIONS_H

enum struct LINETYPE{
    VERTICAL,   //0
    HORIZONTAL, //1
    STEEP,      //2
    FLAT,       //3
    POINT       //4
};

#include <QColor>
#include "qtUtility/layer/layer.h"
#include "qtUtility/point/point.h"
#include "qtUtility/line/line.h"


bool isInBounds(layer& targetLayer, int x, int y);
bool isInBounds(int width, int height, int x, int y);

bool isAreaInBounds(int width, int height, int x, int y, int radius);
bool isAreaInBounds(layer& targetLayer, int x, int y, int radius);
bool isAreaInBounds(int width, int height, int x, int y, int boxWidth, int boxHeight);
bool isAreaInBounds(layer& targetLayer, int x, int y, int boxWidth, int boxHeight);
bool isAreaInBounds(int width, int height, int x, int y, int left, int right, int up, int down);
bool isAreaInBounds(layer& targetLayer, int x, int y, int left, int right, int up, int down);

void setColor(QColor color, unsigned char* ptr, int width, int x, int y);
void setColor(QColor color, layer& targetLayer, int x, int y);
void safeSetColor(QColor color, layer& targetLayer, int x, int y);
void safeSetColor(QColor color, unsigned char* ptr, int width, int height, int x, int y);
void safeSetColor(QColor color, unsigned char* ptr, int width, int height, int colorPosition);
void setColorWAA(QColor color, unsigned char* ptr, int width, int x, int y);//WithAlphaAccomodations.

bool isColor(layer& targetLayer, QColor color, int x, int y);
bool isColor(unsigned char* ptr, QColor color, int width, int x, int y);
bool safeIsColor(layer& targetLayer, QColor color, int x, int y);
bool safeIsColor(unsigned char* ptr, QColor color, int width, int height, int x, int y);

QColor getColor(unsigned char* ptr, int width, int x, int y);
QColor getColor(layer& targetLayer, int x, int y);
QColor safeGetColor(unsigned char* ptr, int width, int height, int x, int y);
QColor safeGetColor(layer& targetLayer, int x, int y);

void stamp(unsigned char* ptr, int width, QColor color, int radius, int cx, int cy);
void stamp(layer& targetLayer, QColor color, int radius, int cx, int cy);

void drawLineBetween(layer& targetLayer, QColor color, int radius, int sx, int sy, int ex, int ey);
void drawLineBetween(unsigned char* ptr, int width, int height, QColor color, int radius, int sx, int sy, int ex, int ey);
void safeDrawLineBetween(layer& targetLayer, QColor color, int radius, int sx, int sy, int ex, int ey);
void safeDrawLineBetween(unsigned char* ptr, int width, int height, QColor color, int radius, int sx, int sy, int ex, int ey);

double valueForArgument(double a, double b, int x);
double argumentForValue(double a, double b, int y);

void stamp(layer& targetLayer, QColor color, int radius, int cx, int cy);
void stamp(unsigned char* ptr, int width, QColor color, int radius, int cx, int cy);
void safeStamp(layer& targetLayer, QColor color, int radius, int cx, int cy);
void safeStamp(unsigned char* ptr, int width, QColor color, int radius, int cx, int cy);

void globalFloodFill(layer& targetLayer, layer& pendingLayer, QColor repaintColor, int sx, int sy, int tolerance = 0);
void floodFill(layer& targetLayer, layer& pendingLayer, QColor repaintColor, int sx, int sy, int tolerance = 0);

int cursorOffset(int offset, int coordinate);

double getDistance(int Ax, int Ay, int Bx, int By);
double getDistanceSquared(int Ax, int Ay, int Bx, int By);
double squaredDistanceToSegment(double x, double y, const Point& start, const Point& end);

void drawCircle(layer& targetLayer, QColor color, int cx, int cy, double radius, int thickness);
void drawElipse(layer& currentLayer, QColor color, double cx, double cy, double ex, double ey, int thickness);

void applyLayer(layer& paintedLayer, layer& sourcesLayer);
void eraseLayer(layer& targetLayer, layer& eraserMask);

bool isOnRightSideOfLine(int Ax, int Ay, int Bx, int By, int Px, int Py);

void movePointTo(Point p, int destinationX, int destinationY);

Point nearestCanvasPixelToOutOfBoudnsLocation(Point outOfBoundsPoint, layer& sourcesLayer);

void Scanline(std::vector<Line>& lines, layer& sourceLayer, QColor color);

void BezjersLine(std::vector<Point>& Points, layer& currentLayer, QColor color);
void BezjersLineSegment(std::vector<Point>& Points, layer& currentLayer, QColor color);
void LineTypeDebug(LINETYPE t);
#endif // TOOLFUNCTIONS_H
