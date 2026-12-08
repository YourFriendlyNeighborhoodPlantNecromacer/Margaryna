#ifndef POLYGONTOOL_H
#define POLYGONTOOL_H

#include "tools/Tool.h"
#include "qtUtility/inputContext/InputContext.h"
#include "qtUtility/layer/layer.h"

class PolygonTool  : public Tool{
public:
    layer& selectedLayer;
    layer& pendingLayer;
    layer& toolPreviewLayer;
    QColor primaryColor;
    QColor secondaryColor;
    int lineThickness;
    std::vector<Point>& layerPointArray;

    PolygonTool(layer& selectedLayer, layer& pendingLayer, layer& previewLayer, QColor primaryColor, QColor secondaryColor, int lineWidthRadius, std::vector<Point>& layerPointArray);

    void press(int x, int y, InputContext inputContext) override;
    void move(int x, int y, InputContext inputContext) override;
    void release(int x, int y, InputContext inputContext) override;
    void cancel() override;

    void fillInside();

private:
    enum struct InputType {
        AppendNewPoint,
        InsertNewPoint,
        PopLastPoint,
        PopNearestPoint,
        FinishDrawing,
    };

    InputType determineInputType(InputContext inputContext);
    void appendNewPoint(int x, int y);
    void insertNewPoint(int x, int y);
    void popLastPoint();
    void popNearestPoint(int x, int y);
    void finishDrawing();
    void redrawPendingDrawing();
};
#endif // POLYGONTOOL_H
