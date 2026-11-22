#include "layer.h"

layer::layer(int width, int height) : currentMode(LAYERMODE::Normal), opacity(255) {
    img=new QImage(width, height, QImage::Format_ARGB32);
    toolPoints=std::unique_ptr<std::map<TOOLPOINTS, std::vector<Point>>>();//now this is a std::unique_ptr<std::map<TOOLPOINTS, std::vector<Point>>>, what should its decleration be?
}

layer::~layer(){
    delete img;
}
