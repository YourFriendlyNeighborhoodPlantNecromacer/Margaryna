#ifndef CIRCLEOVALTOOL_H
#define CIRCLEOVALTOOL_H
#include <QColor>
#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"

class CircleOvalTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    layer& toolPreviewLayer;
    QColor primaryColor;
    QColor secondaryColor;
    bool active = false;
    int lineThickness;
    int cricleRadius;
    int startingX;
    int startingY;
    int endingX;
    int endingY;

    bool alternativeMode;

    CircleOvalTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineThickness = 3);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};

#endif // CIRCLEOVALTOOL_H
