#include "layer.h"
#include "tools/ToolFunctions.h"

layer::layer(int width, int height) : img(width, height, QImage::Format_ARGB32), currentMode(LAYERMODE::Normal), opacity(255) {
    img.fill(Qt::transparent);
    toolPoints = std::make_unique<std::map<TOOLPOINTS, std::vector<Point>>>();
}

void layer::changeMode(LAYERMODE newMode){
    currentMode = newMode;
}

void layer::setPixel(QColor color, int x, int y){
    setColor(color, *this, x, y);
}
void layer::setPixel(QColor color, Point pixel){
    setColor(color, *this, pixel.x, pixel.y);
}
void layer::safeSetPixel(QColor color, int x, int y){
    safeSetColor(color, *this, x, y);
}
void layer::safeSetPixel(QColor color, Point pixel){
    safeSetColor(color, *this, pixel.x, pixel.y);
}
void layer::getPixel(int x, int y){
    getColor(*this, x, y);
}
void layer::getPixel(Point pixel){
    getColor(*this, pixel.x, pixel.y);
}
void layer::safeGetPixel(int x, int y){
    safeGetColor(*this, x, y);
}
void layer::safeGetPixel(Point pixel){
    safeGetColor(*this, pixel.x, pixel.y);
}
