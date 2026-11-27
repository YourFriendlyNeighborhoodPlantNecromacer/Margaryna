#include <QImage>
#include <QColor>
#include "PenTool.h"
#include "../ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"
//#include <iostream>

PenTool::PenTool(layer& selectedLayer, layer& pendingLayer, int penThickness, QColor selected_color) : selectedLayer(selectedLayer), pendingLayer(pendingLayer), color(selected_color), penThickness(penThickness) {
    active = false;
}

void PenTool::press(int x, int y, InputContext inputContext){
    active = true;
    lastX = x;
    lastY = y;
    safeStamp(pendingLayer, color, penThickness, x, y);
}

void PenTool::move(int x, int y, InputContext inputContext){
    if (!active) return;
    safeDrawLineBetween(pendingLayer, color, penThickness, x, y, lastX, lastY);
    lastX = x;
    lastY = y;
}

void PenTool::release(int x, int y, InputContext inputContext){
    safeDrawLineBetween(pendingLayer, color, penThickness, x, y, lastX, lastY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
    active = false;
}

void PenTool::cancel(){
    pendingLayer.img.fill(Qt::transparent);
    active = false;
}
