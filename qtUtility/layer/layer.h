#ifndef LAYER_H
#define LAYER_H
#include <QImage>
#include "qtUtility/point/point.h"
#include <map>
#include <memory>
#include <vector>

enum struct LAYERMODE{
    Normal,
    Add,
    Subtract,
    Multiply,
    Divide,
    Color,
    Difference
};

enum struct TOOLPOINTS{
    CurvedLine,
    Polynomialm,
    Blackhole
};

class layer
{
private:

public:
    QImage img;
    LAYERMODE currentMode = LAYERMODE::Normal;
    int opacity = 255;
    std::unique_ptr<std::map<TOOLPOINTS, std::vector<Point>>> toolPoints;

    layer() = default;
    layer(int width, int height);

    void changeMode(LAYERMODE newMode);
    void setPixel(QColor color, int x, int y);
    void setPixel(QColor color, Point pixel);
    void safeSetPixel(QColor color, int x, int y);
    void safeSetPixel(QColor color, Point pixel);
    void getPixel(int x, int y);
    void getPixel(Point pixel);
    void safeGetPixel(int x, int y);
    void safeGetPixel(Point pixel);
};

#endif // LAYER_H
