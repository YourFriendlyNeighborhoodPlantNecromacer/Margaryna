#ifndef PENTOOL_H
#define PENTOOL_H

#include <cstdlib>
#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"
//#include <iostream>

class PenTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    QColor color;
    int penThickness;
    bool active = false;
    int lastX;
    int lastY;

    PenTool(layer& selectedLayer, layer& pendingLayer, int penThickness = 3, QColor selected_color = QColor(0,0,0,255));

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};


#endif // PENTOOL_H
