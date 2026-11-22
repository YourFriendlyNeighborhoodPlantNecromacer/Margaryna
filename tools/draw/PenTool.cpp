#include <QImage>
#include <QColor>
#include "PenTool.h"
#include "../ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"
//#include <iostream>

PenTool::PenTool(QImage* img, QImage* pendingLayer, int penThickness, QColor selected_color) : selectedLayer(img), pendingLayer(pendingLayer), color(selected_color), penThickness(penThickness) {
    active = false;
}

void PenTool::press(int x, int y, InputContext alternative){
    active = true;
    lastX = x;
    lastY = y;
    safeStamp(pendingLayer, color, penThickness, x, y);
}

void PenTool::move(int x, int y, InputContext alternative){
    if (!active) return;
    safeDrawLineBetween(pendingLayer, color, penThickness, x, y, lastX, lastY);
    lastX = x;
    lastY = y;
}

void PenTool::release(int x, int y, InputContext alternative){
    safeDrawLineBetween(pendingLayer, color, penThickness, x, y, lastX, lastY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer->fill(Qt::transparent);
    active = false;
}

void PenTool::cancel(){
    pendingLayer->fill(Qt::transparent);
    active = false;
}
