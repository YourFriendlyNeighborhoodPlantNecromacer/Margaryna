#include <iostream>
#include "BucketTool.h"
#include "../ToolFunctions.h"
#include "qtUtility/inputContext/InputContext.h"

BucketTool::BucketTool(layer& selectedLayer, layer& pendingLayer, QColor selected_color, bool isGlobal, int colorOffsetTolerance) : selectedLayer(selectedLayer), pendingLayer(pendingLayer), isGlobal(isGlobal), color(selected_color), tolerance(colorOffsetTolerance){}

void BucketTool::press(int x, int y, InputContext inputContext){
    if(!isInBounds(selectedLayer, x, y))return;
    if(color.alpha()==0)return;
    if(isGlobal)globalFloodFill(selectedLayer, pendingLayer, color, x, y);
    else{
        std::cout << "local" << std::endl;
        floodFill(selectedLayer, pendingLayer, color, x, y);
    }applyLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
}

void BucketTool::move(int x, int y, InputContext inputContext){}

void BucketTool::release(int x, int y, InputContext inputContext){}

void BucketTool::cancel(){}
