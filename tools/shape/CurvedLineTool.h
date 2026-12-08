#ifndef CURVEDLINETOOL_H
#define CURVEDLINETOOL_H

#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"


class CurvedLineTool : public Tool{
private:
    enum struct InputType {
        AppendNewPoint,
        InsertNewPoint,
        PopLastPoint,
        PopNearestPoint,
        MoveNewPoint,
        MoveNearestPoint,
        FinishDrawing,
    };
public:
    layer& selectedLayer;
    layer& pendingLayer;
    layer& toolPreviewLayer;
    QColor primaryColor;
    QColor secondaryColor;
    int lineThickness;
    std::vector<Point>& layerPointArray;
    InputType inputType;

    CurvedLineTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;

private:

    int selectedPointIndex = -1;

    InputType determieInpytType(InputContext inputContext);
    void drawPoints();
    void appendNewPoint(int x, int y);
    void insertNewPoint(int x, int y);
    void popLastPoint();
    void popNearestPoint(int x, int y);
    void moveNewPoint(int x, int y);
    void selectNearestPoint(int x, int y);
    void moveNearestPoint(int x, int y);
    void finishDrawing();
    void redrawPendingDrawing();
    void fillInside();
};
#endif // CURVEDLINETOOL_H

