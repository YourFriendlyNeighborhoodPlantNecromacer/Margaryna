#include "LineTool.h"
#include "tools/ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"
#include <QImage>
#include <iostream>
//#include <iostream>

LineTool::LineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor selected_color, int lineThickness) : selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), color(selected_color), lineThickness(lineThickness) {
}

void LineTool::press(int x, int y, InputContext inputContext){
    active = true;
    startingX = x;
    endingX = x;
    startingY = y;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void LineTool::move(int x, int y, InputContext inputContext){
    if (!active) return;
    endingX = x;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void LineTool::release(int x, int y, InputContext inputContext){
    active = false;
    endingX = x;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(pendingLayer, color, lineThickness, startingX, startingY, endingX, endingY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
}

void LineTool::cancel(){
    std::cout << "ESHKERE" << std::endl;
    active = false;
}
