#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QGroupBox>
#include <QPainter>
#include <QImage>
#include <QMouseEvent>
#include <QSlider>
#include <memory>
#include <vector>
#include <tools/Tool.h>
#include "widgets/AppSettings/AppSettings.h"
#include "widgets/ToolTab/ToolTab.h"
#include "widgets/ToolSettings/ToolSettings.h"
#include "widgets/LayerTab/LayerTab.h"
#include "qtUtility/layer/layer.h"
#include "qtUtility/inputContext/InputContext.h"

class MyWindow : public QWidget
{
    Q_OBJECT
public:
    MyWindow(QWidget *parent = 0);

private:
    std::vector<layer> layers;
    layer toolAlphaLayer;
    layer toolPreviewLayer;
    int activeLayerIndex;

    AppSettings* appSettings;
    ToolSettings* toolSettings;
    ToolTab* toolTab;
    LayerTab layerTab;

    std::unique_ptr<Tool> currentTool;
    TOOL lastSelectedTool;

    InputContext inputContext;

    int width;
    int height;
    int startX;
    int startY;
    void clean();
    void shape(int x, int y);
    void draw(int x, int y);
    void fill(int x, int y);
    void select(int x, int y);
    void special(int x, int y);

    bool isToolSet();
    bool wasAnyToolSet();

    void toolStateMenager(int x, int y);
    bool getTool();
    InputContext analizeInput(QMouseEvent* event);
private slots:
    void paintEvent(QPaintEvent*) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void slot_clean();
    void slot_getTool(TOOL selectedTool);
    void slot_layerSelected(int index);
    void slot_addLayer(int index);
    void slot_removeLayer(int index);
    void slot_moveLayerUp(int index);
    void slot_moveLayerDown(int index);
    void slot_changeLayerMode(int index);
    void slot_changeLayerOpacity(int newOpacity);
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void reenableTool();
};

