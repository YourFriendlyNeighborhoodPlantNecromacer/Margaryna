#include "LineTool.h"
#include "tools/ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"
#include <QImage>
#include <iostream>
//#include <iostream>

LineTool::LineTool(QImage* img, QImage* pendingLayer, QImage* previewLayer, QColor selected_color, int lineThickness) : selectedLayer(img), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), color(selected_color), lineThickness(lineThickness) {
}

void LineTool::press(int x, int y, InputContext alternative){
    active = true;
    startingX = x;
    endingX = x;
    startingY = y;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void LineTool::move(int x, int y, InputContext alternative){
    if (!active) return;
    endingX = x;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void LineTool::release(int x, int y, InputContext alternative){
    active = false;
    endingX = x;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(pendingLayer, color, lineThickness, startingX, startingY, endingX, endingY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer->fill(Qt::transparent);
}

void LineTool::cancel(){
    std::cout << "ESHKERE" << std::endl;
    active = false;
}
