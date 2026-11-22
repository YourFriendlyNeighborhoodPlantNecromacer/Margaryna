#ifndef SQUARERECTANGLETOOL_H
#define SQUARERECTANGLETOOL_H

#include "tools/Tool.h"
#include <QImage>
#include "qtUtility/inputContext/InputContext.h"

class SquareRectangleTool : public Tool{
public:
    QImage* selectedLayer;
    QImage* pendingLayer;
    QImage* toolPreviewLayer;
    QColor color;
    bool active = false;
    int lineThickness;
    int startingX;
    int startingY;
    int endingX;
    int endingY;

    SquareRectangleTool(QImage* img, QImage* pendingLayer, QImage* previewLayer, QColor selected_color = QColor(0, 0, 0), int lineWidthRadius = 3);

    void press(int x, int y, InputContext alternative) override;
    void move(int x, int y, InputContext alternative) override;
    void release(int x, int y, InputContext alternative) override;
    void cancel() override;
};
#endif // SQUARERECTANGLETOOL_H
