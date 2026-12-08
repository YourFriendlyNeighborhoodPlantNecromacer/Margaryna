#include "PolygonTool.h"
#include <iostream>
#include <limits>
#include "tools/ToolFunctions.h"

PolygonTool::PolygonTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray)
    : selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), primaryColor(primaryColor), secondaryColor(secondaryColor), lineThickness(lineWidthRadius), layerPointArray(layerPointArray){
}



void PolygonTool::press(int x, int y, InputContext inputContext){
    const InputType inputType = determineInputType(inputContext);
    if(inputType == InputType::PopLastPoint){
        popLastPoint();
    }else if(inputType == InputType::PopNearestPoint){
        popNearestPoint(x, y);
    }else if(inputType == InputType::FinishDrawing){
        finishDrawing();
    }
}
void PolygonTool::move(int x, int y, InputContext inputContext){
    toolPreviewLayer.img.fill(Qt::transparent);
    if(layerPointArray.empty())return;
    if(layerPointArray.size()==1)safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[0].x, layerPointArray[0].y, x, y);
    else safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[layerPointArray.size()-1].x, layerPointArray[layerPointArray.size()-1].y, x, y);
}

void PolygonTool::release(int x, int y, InputContext inputContext){
    if(inputContext.leftClick){
        const InputType inputType = determineInputType(inputContext);
        if(inputType == InputType::AppendNewPoint){
            appendNewPoint(x, y);
        }else if(inputType == InputType::InsertNewPoint){
            insertNewPoint(x, y);
        }
    }
    toolPreviewLayer.img.fill(Qt::transparent);
}

void PolygonTool::cancel(){

}

void PolygonTool::fillInside(){
    int highestPointIndex=1;
}

PolygonTool::InputType PolygonTool::determineInputType(InputContext inputContext){
    if(inputContext.leftClick){
        if(inputContext.shiftMode) return InputType::InsertNewPoint;
        return InputType::AppendNewPoint;
    }
    if(inputContext.rightClick){
        if(inputContext.controlMode){
            if(inputContext.shiftMode) return InputType::PopNearestPoint;
            return InputType::PopLastPoint;
        }
        return InputType::FinishDrawing;
    }
    return InputType::AppendNewPoint;
}

void PolygonTool::appendNewPoint(int x, int y){
    layerPointArray.push_back(Point(x, y));
    redrawPendingDrawing();
}

void PolygonTool::insertNewPoint(int x, int y){
    if(layerPointArray.size() < 2){
        appendNewPoint(x, y);
        return;
    }
    std::size_t nearestSegment = 0;
    double nearestDistance = std::numeric_limits<double>::max();
    for(std::size_t i = 0; i + 1 < layerPointArray.size(); ++i){
        const double distance = squaredDistanceToSegment(x, y, layerPointArray[i], layerPointArray[i + 1]);
        if(distance < nearestDistance){
            nearestDistance = distance;
            nearestSegment = i;
        }
    }
    layerPointArray.insert(layerPointArray.begin() + nearestSegment + 1, Point(x, y));
    redrawPendingDrawing();
}

void PolygonTool::popLastPoint(){
    if(layerPointArray.empty()) return;
    layerPointArray.pop_back();
    redrawPendingDrawing();
}

void PolygonTool::popNearestPoint(int x, int y){
    if(layerPointArray.empty()) return;

    std::size_t nearestPoint = 0;
    double nearestDistance = std::numeric_limits<double>::max();
    for(std::size_t i = 0; i < layerPointArray.size(); ++i){
        const double deltaX = layerPointArray[i].x - x;
        const double deltaY = layerPointArray[i].y - y;
        const double distance = deltaX * deltaX + deltaY * deltaY;
        if(distance < nearestDistance){
            nearestDistance = distance;
            nearestPoint = i;
        }
    }
    layerPointArray.erase(layerPointArray.begin() + nearestPoint);
    redrawPendingDrawing();
}

void PolygonTool::finishDrawing(){
    if(layerPointArray.size() <= 1) return;

    safeDrawLineBetween(pendingLayer, primaryColor, lineThickness, layerPointArray.back().x, layerPointArray.back().y, layerPointArray.front().x, layerPointArray.front().y);
    applyLayer(selectedLayer, pendingLayer);
    fillInside();
    layerPointArray.clear();
    pendingLayer.img.fill(Qt::transparent);
    std::cout << "I am... alive!" << std::endl;
}

void PolygonTool::redrawPendingDrawing(){
    pendingLayer.img.fill(Qt::transparent);
    if(layerPointArray.empty()) return;

    for(const Point& point : layerPointArray){
        safeStamp(pendingLayer, primaryColor, lineThickness, point.x, point.y);
    }
    for(std::size_t i = 1; i < layerPointArray.size(); ++i){
        safeDrawLineBetween(pendingLayer, primaryColor, lineThickness, layerPointArray[i - 1].x, layerPointArray[i - 1].y, layerPointArray[i].x, layerPointArray[i].y);
    }
}
