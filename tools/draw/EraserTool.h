#ifndef ERASERTOOL_H
#define ERASERTOOL_H
#include <cstdlib>
#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"
//#include <iostream>

class EraserTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    int thickness;
    int opacity;
    int lastX;
    int lastY;
    bool active = false;

    EraserTool(layer& selectedLayer, layer& pendingLayer, int penThickness = 3, int eraserOpacity = 255);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};

#endif // ERASERTOOL_H
