#include "LineTool.h"
#include "tools/shape/SquareRectangleTool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "tools/ToolFunctions.h"
#include <QImage>
#include <iostream>
//#include <iostream>

SquareRectangleTool::SquareRectangleTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor selected_color, int lineThickness) : selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), color(selected_color), lineThickness(lineThickness) {
}

void SquareRectangleTool::press(int x, int y, InputContext inputContext){
    active = true;
    startingX = x;
    endingX = x;
    startingY = y;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void SquareRectangleTool::move(int x, int y, InputContext inputContext){
    if (!active) return;
    endingX = x;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void SquareRectangleTool::release(int x, int y, InputContext inputContext){
    active = false;
    endingX = x;
    endingY = y;
    toolPreviewLayer.img.fill(Qt::transparent);
    safeDrawLineBetween(pendingLayer, color, lineThickness, startingX, startingY, endingX, endingY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
}

void SquareRectangleTool::cancel(){
    std::cout << "ESHKERE" << std::endl;
    active = false;
}

