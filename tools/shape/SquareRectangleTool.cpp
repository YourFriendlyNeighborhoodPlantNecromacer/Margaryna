#include "LineTool.h"
#include "tools/shape/SquareRectangleTool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "tools/ToolFunctions.h"
#include <QImage>
#include <iostream>
//#include <iostream>

SquareRectangleTool::SquareRectangleTool(QImage* img, QImage* pendingLayer, QImage* previewLayer, QColor selected_color, int lineThickness) : selectedLayer(img), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), color(selected_color), lineThickness(lineThickness) {
}

void SquareRectangleTool::press(int x, int y, InputContext alternative){
    active = true;
    startingX = x;
    endingX = x;
    startingY = y;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void SquareRectangleTool::move(int x, int y, InputContext alternative){
    if (!active) return;
    endingX = x;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(toolPreviewLayer, color, lineThickness, startingX, startingY, endingX, endingY);
}

void SquareRectangleTool::release(int x, int y, InputContext alternative){
    active = false;
    endingX = x;
    endingY = y;
    toolPreviewLayer->fill(Qt::transparent);
    safeDrawLineBetween(pendingLayer, color, lineThickness, startingX, startingY, endingX, endingY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer->fill(Qt::transparent);
}

void SquareRectangleTool::cancel(){
    std::cout << "ESHKERE" << std::endl;
    active = false;
}

