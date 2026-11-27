#ifndef CURVEDLINETOOL_H
#define CURVEDLINETOOL_H

#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"

class CurvedLineTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    layer& toolPreviewLayer;
    QColor primaryColor;
    QColor secondaryColor;
    int lineThickness;
    std::vector<Point>& layerPointArray;

    CurvedLineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};
#endif // CURVEDLINETOOL_H

