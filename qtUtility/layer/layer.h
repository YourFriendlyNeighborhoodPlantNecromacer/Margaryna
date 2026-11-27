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
    Color
};

enum struct TOOLPOINTS{
    CurvedLine,
    Polynomialm,
    Blackhole
};

class layer
{
public:
    QImage img;
    LAYERMODE currentMode = LAYERMODE::Normal;
    int opacity = 255;
    std::unique_ptr<std::map<TOOLPOINTS, std::vector<Point>>> toolPoints;

    layer() = default;
    layer(int width, int height);
};

#endif // LAYER_H
