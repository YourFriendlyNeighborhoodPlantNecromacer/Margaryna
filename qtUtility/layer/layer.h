#ifndef LAYER_H
#define LAYER_H
#include <QImage>
#include "qtUtility/point/point.h"
#include <memory>

enum LAYERMODE{
    Normal,
    Add,
    Subtract,
    Multiply,
    Divide,
    Color
};

enum TOOLPOINTS{
    CurvedLine,
    Blackhole
};

class layer
{
public:
    QImage* img;
    LAYERMODE currentMode;
    int opacity;
    std::unique_ptr<std::map<TOOLPOINTS, std::vector<Point>>> toolPoints;

    layer(int width, int height);
    ~layer();
};

#endif // LAYER_H
