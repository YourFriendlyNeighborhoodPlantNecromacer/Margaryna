#ifndef BUCKETTOOL_H
#define BUCKETTOOL_H

#include "../Tool.h"
#include <QColor>
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"


class BucketTool : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    QColor color;
    int tolerance;
    bool isGlobal;
    bool active = false;

    BucketTool(layer& selectedLayer, layer& pendingLayer, QColor selected_color = QColor(0, 0, 0), bool isGlobal = false, int colorOffsetTolerance=0);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;
};
#endif // BUCKETTOOL_H
