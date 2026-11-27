#include "EraserTool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"
#include "tools/ToolFunctions.h"

EraserTool::EraserTool(layer& selectedLayer, layer& pendingLayer, int thickness, int eraserOpacity)
    : selectedLayer(selectedLayer),
      pendingLayer(pendingLayer),
      thickness(thickness),
      opacity(eraserOpacity)
{
}

void EraserTool::press(int x, int y, InputContext inputContext){
    active = true;
    lastX = x;
    lastY = y;
    safeStamp(pendingLayer, QColor(0, 0, 0, opacity), thickness, x, y);
}
void EraserTool::move(int x, int y, InputContext inputContext){
    if(!active)return;
    safeDrawLineBetween(pendingLayer, QColor(0, 0, 0, opacity), thickness, lastX, lastY, x, y);
    lastX = x;
    lastY = y;
}
void EraserTool::release(int x, int y, InputContext inputContext){
    if(!active)return;
    safeDrawLineBetween(pendingLayer, QColor(0, 0, 0, opacity), thickness, lastX, lastY, x, y);
    eraseLayer(selectedLayer, pendingLayer);
    pendingLayer.img.fill(Qt::transparent);
    active = false;
}

void EraserTool::cancel(){
    pendingLayer.img.fill(Qt::transparent);
    active = false;
}
