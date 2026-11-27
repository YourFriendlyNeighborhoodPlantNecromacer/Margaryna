#ifndef LINETOOL_H
#define LINETOOL_H

#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"

class LineTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    layer& toolPreviewLayer;
    QColor color;
    bool active = false;
    int lineThickness;
    int startingX;
    int startingY;
    int endingX;
    int endingY;

    LineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor selected_color = QColor(0, 0, 0), int lineWidthRadius = 3);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};
#endif // LINETOOL_H
