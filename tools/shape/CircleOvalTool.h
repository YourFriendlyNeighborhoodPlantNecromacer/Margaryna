#ifndef CIRCLEOVALTOOL_H
#define CIRCLEOVALTOOL_H
#include <QImage>
#include <QColor>
#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"

class CircleOvalTool : public Tool{
public:
    QImage* selectedLayer;
    QImage* pendingLayer;
    QImage* toolPreviewLayer;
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

    CircleOvalTool(QImage* img, QImage* pendingLayer, QImage* previewLayer, QColor primaryColor, QColor secondaryColor, int lineThickness = 3);

    void press(int x, int y, InputContext alternative) override;
    void move(int x, int y, InputContext alternative) override;
    void release(int x, int y, InputContext alternative) override;
    void cancel() override;
};

#endif // CIRCLEOVALTOOL_H
