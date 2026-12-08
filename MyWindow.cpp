#include "MyWindow.h"
#include "tools/ToolFunctions.h"
#include <QVBoxLayout>
#include "tools/Tool.h"
#include "tools/fill/BucketTool.h"
#include "tools/shape/LineTool.h"
#include "tools/draw/PenTool.h"
#include "tools/draw/EraserTool.h"
#include "tools/ToolFunctions.h"
#include "tools/shape/CircleOvalTool.h"
#include "tools/shape/CurvedLineTool.h"
#include "widgets/AppSettings/AppSettings.h"
#include <QDebug>
#include <QMenu>
#include <iostream>
#include "qtUtility/layer/layer.h"
#include "qtUtility/inputContext/InputContext.h"
#include "tools/shape/PolygonTool.h"

MyWindow::MyWindow(QWidget *parent) : QWidget(parent), layerTab(this)
{
    setWindowTitle("I love art");
    resize(1980,1080);
    width = 1690;
    height = 990;
    startX = 10;
    startY = 50;

    layers.emplace_back(width, height);
    layers.back().img.fill(Qt::transparent);
    toolPreviewLayer.img = QImage(width, height, QImage::Format_ARGB32);
    toolAlphaLayer.img = QImage(width, height, QImage::Format_ARGB32);
    toolPreviewLayer.img.fill(Qt::transparent);
    toolAlphaLayer.img.fill(Qt::transparent);
    activeLayerIndex = 0;
    layers.emplace_back(width, height);

    lastSelectedTool = TOOL::NotSet;

    inputContext = InputContext();

    //Gen. stuff tab (exit, new drawing, load image in)
    appSettings = new AppSettings(this);
    appSettings->setGeometry(QRect(startX*2+width,0, 200,100));
    connect(appSettings, &AppSettings::cleanRequested, this, &MyWindow::slot_clean);

    //Tools tab
    toolTab = new ToolTab(this);
    toolTab->setGeometry(QRect(startX,0,width-startX,50));
    connect(toolTab, &ToolTab::toolSelected, this, &MyWindow::slot_getTool);

    //Tool settigns tab
    toolSettings = new ToolSettings(this);
    toolSettings->setGeometry(QRect(startX*2+width,100,200,500));

    //Layer tab
    layerTab.setGeometry(QRect(startX*2+width, 600, 200, 300));
    connect(&layerTab, &LayerTab::layerSelected, this, &MyWindow::slot_layerSelected);
    layerTab.setLayerCount(static_cast<int>(layers.size()), activeLayerIndex, layers[activeLayerIndex].opacity);

    connect(&layerTab, &LayerTab::requestToAddLayer, this, &MyWindow::slot_addLayer);
    connect(&layerTab, &LayerTab::requestToRemoveLayer, this, &MyWindow::slot_removeLayer);
    connect(&layerTab, &LayerTab::requestToMoveLayerUp, this, &MyWindow::slot_moveLayerUp);
    connect(&layerTab, &LayerTab::requestToMoveLayerDown, this, &MyWindow::slot_moveLayerDown);
    connect(&layerTab, &LayerTab::requestToChangeLayerMode, this, &MyWindow::slot_changeLayerMode);
    connect(&layerTab, &LayerTab::requestToChangeLayerOpacity, this, &MyWindow::slot_changeLayerOpacity);
}

void MyWindow::paintEvent(QPaintEvent*){
    QPainter p(this);

    int layerIt = static_cast<int>(layers.size()) - 1;

    for (; layerIt >= activeLayerIndex; --layerIt) {
        const layer& currentLayer = layers[layerIt];
        p.save();
        p.setOpacity(currentLayer.opacity / 255.0);
        p.drawImage(startX, startY, currentLayer.img);
        p.restore();
    }
    p.drawImage(startX, startY, toolAlphaLayer.img);
    p.drawImage(startX, startY, toolPreviewLayer.img);
    for (; layerIt >= 0; --layerIt) {
        const layer& currentLayer = layers[layerIt];
        p.save();
        p.setOpacity(currentLayer.opacity / 255.0);
        p.drawImage(startX, startY, currentLayer.img);
        p.restore();
    }
}

void MyWindow::keyPressEvent(QKeyEvent *event){
    if(event->key()==Qt::Key_Escape){
        if(!currentTool)return;
        currentTool->cancel();
    }
};

void MyWindow::keyReleaseEvent(QKeyEvent *event){

};


void MyWindow::clean(){
    layers[activeLayerIndex].img.fill(Qt::transparent);
}


void MyWindow::mousePressEvent(QMouseEvent *event){
    inputContext = analizeInput(event);
    if(!getTool())return;
    currentTool->press(cursorOffset(-startX, event->x()), cursorOffset(-startY, event->y()), inputContext);
    update();
}

void MyWindow::mouseMoveEvent(QMouseEvent *event){
    inputContext = analizeInput(event);
    if(!getTool())return;
    currentTool->move(cursorOffset(-startX, event->x()), cursorOffset(-startY, event->y()), inputContext);
    update();
}

void MyWindow::mouseReleaseEvent(QMouseEvent *event){
    if(!getTool())return;
    currentTool->release(cursorOffset(-startX, event->x()), cursorOffset(-startY, event->y()), inputContext);
    currentTool.reset();
    update();
}


void MyWindow::slot_clean(){
    clean();
    update();
}

void MyWindow::slot_getTool(TOOL selectedTool){
    lastSelectedTool = selectedTool;
    reenableTool();
}

void MyWindow::slot_layerSelected(int index){
    if(index < 0 || static_cast<std::size_t>(index) >= layers.size()){
        qWarning() << "Ignoring invalid layer selection:" << index;
        return;
    }
    if(index == activeLayerIndex)return;

    if(currentTool)currentTool->cancel();
    activeLayerIndex = index;
    layerTab.setOpacityValue(layers[activeLayerIndex].opacity);
    reenableTool();

    update();
}

void MyWindow::slot_addLayer(int index){
    if(index < 0 || static_cast<std::size_t>(index) >= layers.size())return;

    if(currentTool){
        currentTool->cancel();
        currentTool.reset();
    }

    const int newLayerIndex = index;
    layers.emplace(layers.begin() + newLayerIndex, width, height);
    activeLayerIndex = newLayerIndex;
    layerTab.setLayerCount(static_cast<int>(layers.size()), activeLayerIndex, layers[activeLayerIndex].opacity);
    reenableTool();
    update();
}

void MyWindow::slot_removeLayer(int index){
    if(index < 0 || static_cast<std::size_t>(index) >= layers.size() || layers.size() <= 1) return;

    if(currentTool){
        currentTool->cancel();
        currentTool.reset();
    }

    layers.erase(layers.begin() + index);
    if(index < activeLayerIndex){
        --activeLayerIndex;
    }else if(index == activeLayerIndex && activeLayerIndex >= static_cast<int>(layers.size())){
        activeLayerIndex = static_cast<int>(layers.size()) - 1;
    }

    layerTab.setLayerCount(static_cast<int>(layers.size()), activeLayerIndex, layers[activeLayerIndex].opacity);
    reenableTool();
    update();
}

void MyWindow::slot_moveLayerUp(int index){
    if(index <= 0 || static_cast<std::size_t>(index) >= layers.size())return;

    if(currentTool){
        currentTool->cancel();
        currentTool.reset();
    }

    std::swap(layers[index], layers[index - 1]);
    activeLayerIndex = index - 1;
    layerTab.setLayerCount(static_cast<int>(layers.size()), activeLayerIndex, layers[activeLayerIndex].opacity);
    reenableTool();
    update();
}

void MyWindow::slot_moveLayerDown(int index){
    if(index < 0 || layers.size() < 2 || static_cast<std::size_t>(index) >= layers.size() - 1)return;

    if(currentTool){
        currentTool->cancel();
        currentTool.reset();
    }

    std::swap(layers[index], layers[index + 1]);
    activeLayerIndex = index + 1;
    layerTab.setLayerCount(static_cast<int>(layers.size()), activeLayerIndex, layers[activeLayerIndex].opacity);
    reenableTool();
    update();
}
void MyWindow::slot_changeLayerMode(int index){

}

void MyWindow::slot_changeLayerOpacity(int newOpacity){
    layers[activeLayerIndex].opacity = newOpacity;
    update();
}

void MyWindow::reenableTool(){
    currentTool.reset();
    if(lastSelectedTool==TOOL::Pen){
        currentTool = std::make_unique<PenTool>(layers[activeLayerIndex], toolAlphaLayer, toolSettings->getRadius(), toolSettings->getPrimaryColor());
        toolSettings->showPenSettings();
    }else if(lastSelectedTool==TOOL::EraserTool){
        currentTool = std::make_unique<EraserTool>(layers[activeLayerIndex], toolAlphaLayer, toolSettings->getRadius(), toolSettings->getPrimaryColor().alpha());
        toolSettings->showEraserSettings();
    }else if(lastSelectedTool==TOOL::Line){
        currentTool = std::make_unique<LineTool>(layers[activeLayerIndex], toolAlphaLayer, toolPreviewLayer, toolSettings->getPrimaryColor(), toolSettings->getRadius());
        toolSettings->showLineSettings();
    }else if(lastSelectedTool==TOOL::Bucket){
        currentTool = std::make_unique<BucketTool>(layers[activeLayerIndex], toolAlphaLayer, toolSettings->getPrimaryColor(), toolSettings->getIsBucketGlobal());
        toolSettings->showBucketSettings();
    }else if(lastSelectedTool==TOOL::CircleOval){
        currentTool = std::make_unique<CircleOvalTool>(layers[activeLayerIndex], toolAlphaLayer, toolPreviewLayer, toolSettings->getPrimaryColor(), toolSettings->getSecondaryColor(), toolSettings->getRadius());
        toolSettings->showCircleOvalSettings();
    }else if(lastSelectedTool==TOOL::CurvedLine){
        currentTool = std::make_unique<CurvedLineTool>(layers[activeLayerIndex], toolAlphaLayer, toolPreviewLayer, toolSettings->getPrimaryColor(), toolSettings->getSecondaryColor(), toolSettings->getRadius(), (*layers[activeLayerIndex].toolPoints)[TOOLPOINTS::CurvedLine]);
        toolSettings->showCurvedLineSettings();
    }else if(lastSelectedTool==TOOL::Polygon){
        currentTool = std::make_unique<PolygonTool>(layers[activeLayerIndex], toolAlphaLayer, toolPreviewLayer, toolSettings->getPrimaryColor(), toolSettings->getSecondaryColor(), toolSettings->getRadius(), (*layers[activeLayerIndex].toolPoints)[TOOLPOINTS::CurvedLine]);
        toolSettings->showPolygonSettings();
    }
}

bool MyWindow::isToolSet(){
    return currentTool != nullptr;
}

bool MyWindow::wasAnyToolSet(){
    return lastSelectedTool!=TOOL::NotSet;
}

bool MyWindow::getTool(){
    if(!wasAnyToolSet()) return false;
    if(isToolSet()) return true;
    reenableTool();
    return true;
}

InputContext MyWindow::analizeInput(QMouseEvent* event){
    bool leftClick = (event->buttons() & Qt::LeftButton) != 0;
    bool rightClick = (event->buttons() & Qt::RightButton) != 0;
    bool alternativeMode = (event->modifiers() & Qt::AltModifier) != 0;
    bool shiftMode = (event->modifiers() & Qt::ShiftModifier) != 0;
    bool controlMode = (event->modifiers() & Qt::ControlModifier) != 0;
    //SHIFT and CTRL work too
    //std::cout << leftClick << rightClick << alternativeMode << shiftMode << controlMode << std::endl;
    return InputContext(leftClick, rightClick, alternativeMode, shiftMode, controlMode);
}
