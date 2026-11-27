#include "layer.h"

layer::layer(int width, int height) : img(width, height, QImage::Format_ARGB32), currentMode(LAYERMODE::Normal), opacity(255) {
    img.fill(Qt::transparent);
    toolPoints = std::make_unique<std::map<TOOLPOINTS, std::vector<Point>>>();
}
