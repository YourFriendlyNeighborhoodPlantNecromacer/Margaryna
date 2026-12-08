#include "CurvedLineTool.h"
#include <limits>
#include "tools/ToolFunctions.h"

CurvedLineTool::CurvedLineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray)
    : selectedLayer(selectedLayer), pendingLayer(pendingLayer), toolPreviewLayer(previewLayer), primaryColor(primaryColor), secondaryColor(secondaryColor), lineThickness(lineWidthRadius), layerPointArray(layerPointArray){    
}



void CurvedLineTool::press(int x, int y, InputContext inputContext){
    inputType = determieInpytType(inputContext);
    switch(inputType){
    case InputType::PopLastPoint:
        popLastPoint();
        break;
    case InputType::PopNearestPoint:
        popNearestPoint(x, y);
        break;
    case InputType::MoveNearestPoint:
        selectNearestPoint(x, y);
        break;
    case InputType::FinishDrawing:
        finishDrawing();
        break;
    default:
        break;
    }
}
void CurvedLineTool::move(int x, int y, InputContext inputContext){
    inputType = determieInpytType(inputContext);
    toolPreviewLayer.img.fill(Qt::transparent);
    if(inputContext.leftClick && inputContext.controlMode && !inputContext.alternativeMode){
        moveNearestPoint(x, y);
        return;
    }
    if(layerPointArray.empty())return;
    if(layerPointArray.size()==1)safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[0].x, layerPointArray[0].y, x, y);
    else safeDrawLineBetween(toolPreviewLayer, primaryColor, lineThickness, layerPointArray[layerPointArray.size()-1].x, layerPointArray[layerPointArray.size()-1].y, x, y);
}

void CurvedLineTool::release(int x, int y, InputContext inputContext){
    inputType = determieInpytType(inputContext);
    if(inputContext.leftClick){
        switch(inputType){
        case InputType::AppendNewPoint:
            appendNewPoint(x, y);
            break;
        case InputType::InsertNewPoint:
            insertNewPoint(x, y);
            break;
        case InputType::MoveNewPoint:
            moveNewPoint(x, y);
            break;
        case InputType::MoveNearestPoint:
            moveNearestPoint(x, y);
            selectedPointIndex = -1;
            break;
        default:
            break;
        }
    }
    toolPreviewLayer.img.fill(Qt::transparent);
}

void CurvedLineTool::cancel(){

}

CurvedLineTool::InputType CurvedLineTool::determieInpytType(InputContext inputContext){
    if(inputContext.leftClick){
        if(inputContext.controlMode){
            if(inputContext.shiftMode){
                return InputType::MoveNewPoint;
            }
            return InputType::MoveNearestPoint;
        }
        if(inputContext.shiftMode){
            return InputType::InsertNewPoint;
        }
        return InputType::AppendNewPoint;
    }
    if(inputContext.rightClick){
        if(inputContext.controlMode){
            if(inputContext.shiftMode){
                return InputType::PopNearestPoint;
            }
            return InputType::PopLastPoint;
        }
        return InputType::FinishDrawing;
    }
    return InputType::AppendNewPoint;
}

void CurvedLineTool::fillInside(){
    int highestPointIndex=1;
}

void CurvedLineTool::appendNewPoint(int x, int y){
    layerPointArray.push_back(Point(x, y));
    redrawPendingDrawing();
}

void CurvedLineTool::insertNewPoint(int, int){
}

void CurvedLineTool::popLastPoint(){
}

void CurvedLineTool::popNearestPoint(int, int){
}

void CurvedLineTool::moveNewPoint(int, int){
}

void CurvedLineTool::selectNearestPoint(int x, int y){
    if(layerPointArray.empty()){
        selectedPointIndex = -1;
        return;
    }

    std::size_t nearestPoint = 0;
    double nearestDistance = std::numeric_limits<double>::max();
    for(std::size_t i = 0; i < layerPointArray.size(); ++i){
        const double distance = getDistanceSquared(static_cast<int>(layerPointArray[i].x), static_cast<int>(layerPointArray[i].y), x, y);
        if(distance < nearestDistance){
            nearestDistance = distance;
            nearestPoint = i;
        }
    }

    selectedPointIndex = static_cast<int>(nearestPoint);
    redrawPendingDrawing();
}

void CurvedLineTool::moveNearestPoint(int x, int y){
    if(selectedPointIndex < 0 || static_cast<std::size_t>(selectedPointIndex) >= layerPointArray.size()) return;
    layerPointArray[static_cast<std::size_t>(selectedPointIndex)] = Point(x, y);
    redrawPendingDrawing();
}

void CurvedLineTool::finishDrawing(){
    if(layerPointArray.size() <= 1) return;

    applyLayer(selectedLayer, pendingLayer);
    layerPointArray.clear();
    pendingLayer.img.fill(Qt::transparent);
}

void CurvedLineTool::drawPoints(){
    for(const Point& point : layerPointArray){
        safeStamp(pendingLayer, primaryColor, 16, point.x, point.y);
    }
}

void CurvedLineTool::redrawPendingDrawing(){
    pendingLayer.img.fill(Qt::transparent);
    if(InputType::MoveNearestPoint == inputType)drawPoints();
    for(std::size_t i = 1; i < layerPointArray.size(); ++i){
        safeDrawLineBetween(pendingLayer, primaryColor, lineThickness, layerPointArray[i - 1].x, layerPointArray[i - 1].y, layerPointArray[i].x, layerPointArray[i].y);
    }
}
