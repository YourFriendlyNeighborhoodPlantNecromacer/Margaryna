#include "CurvedLineTool.h"
#include <iostream>
#include "tools/ToolFunctions.h"

namespace {
enum struct InputType {
    AppendNewPoint,
    InsertNewPoint,
    PopLastPoint,
    PopNearestPoint,
    FinishDrawing,
};
}

CurvedLineTool::CurvedLineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray)
    : selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), primaryColor(primaryColor), secondaryColor(secondaryColor), lineThickness(lineWidthRadius), layerPointArray(layerPointArray){
    std::cout << "Line be curved" << std::endl;
}



void CurvedLineTool::press(int x, int y, InputContext inputContext){
    if (inputContext.leftClick){
        //Add a point
        layerPointArray.push_back(Point(x, y));
        safeStamp(pendingLayer, primaryColor, lineThickness, x, y);

        if(layerPointArray.size()<=1) return;
    } else if(inputContext.rightClick){
        //End the polygon
        if(layerPointArray.size()<=1) return;
        safeDrawLineBetween(pendingLayer, primaryColor, lineThickness, layerPointArray[layerPointArray.size()-1].x, layerPointArray[layerPointArray.size()-1].y, layerPointArray[0].x, layerPointArray[0].y);
        applyLayer(selectedLayer, pendingLayer);
    }
}
void CurvedLineTool::move(int x, int y, InputContext inputContext){
    toolPreviewLayer.img.fill(Qt::transparent);
    if(layerPointArray.empty())return;
    if(layerPointArray.size()==1)safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[0].x, layerPointArray[0].y, x, y);
    else safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[layerPointArray.size()-1].x, layerPointArray[layerPointArray.size()-1].y, x, y);
}

void CurvedLineTool::release(int x, int y, InputContext inputContext){
    for(int i=0; i<layerPointArray.size()-1; i++){
        safeDrawLineBetween(pendingLayer, primaryColor, lineThickness, layerPointArray[i].x, layerPointArray[i].y, layerPointArray[i+1].x, layerPointArray[i+1].y);
        //TODO: UPDATE CLEAR
    }
    toolPreviewLayer.img.fill(Qt::transparent);
}

void CurvedLineTool::cancel(){

}
