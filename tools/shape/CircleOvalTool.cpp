#include "CircleOvalTool.h"
#include "tools/ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"
#include <iostream>

CircleOvalTool::CircleOvalTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineThickness) :
    selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), primaryColor(primaryColor), secondaryColor(secondaryColor), lineThickness(lineThickness){
    active = false;
    alternativeMode = false;
    startingX=0;
    startingY=0;
    endingX=0;
    endingY=0;
}

void CircleOvalTool::press(int x, int y, InputContext inputContext){
    startingX=x;
    startingY=y;
    endingX=x;
    endingY=y;
    toolPreviewLayer.img.fill(Qt::transparent);
    if(inputContext.leftClick){
        if(inputContext.shiftMode){
            drawElipse(toolPreviewLayer, primaryColor, startingX, startingY, endingX, endingY, lineThickness);
        }else{
            drawCircle(toolPreviewLayer, primaryColor, startingX, startingY, getDistance(startingX, startingY, endingX, endingY), lineThickness);
        }
    }
    std::cout << "pressed" << std::endl;
}

void CircleOvalTool::move(int x, int y, InputContext inputContext){
    endingX=x;
    endingY=y;
    toolPreviewLayer.img.fill(Qt::transparent);
    if(inputContext.shiftMode){
        drawElipse(toolPreviewLayer, primaryColor, startingX, startingY, endingX, endingY, lineThickness);
    }
    else {
        drawCircle(toolPreviewLayer, primaryColor, startingX, startingY, getDistance(startingX, startingY, endingX, endingY), lineThickness);
    }
}

void CircleOvalTool::release(int x, int y, InputContext inputContext){
    endingX=x;
    endingY=y;
    toolPreviewLayer.img.fill(Qt::transparent);

    if(inputContext.shiftMode){
        drawElipse(pendingLayer, primaryColor, startingX, startingY, endingX, endingY, lineThickness);
    } else {
        drawCircle(pendingLayer, primaryColor, startingX, startingY, getDistance(startingX, startingY, endingX, endingY), lineThickness);
    }
    floodFill(pendingLayer, pendingLayer, secondaryColor, startingX, startingY);
    applyLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
}

void CircleOvalTool::cancel(){
    //std::cout << "SHAKIRA" << std::endl;
}
