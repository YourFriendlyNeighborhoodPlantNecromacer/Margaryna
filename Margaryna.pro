QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    MyWindow.cpp \
    main.cpp \
    qtUtility/inputContext/InputContext.cpp \
    qtUtility/layer/layer.cpp \
    qtUtility/line/line.cpp \
    qtUtility/point/point.cpp \
    tools/ToolFunctions.cpp \
    tools/draw/BrushTool.cpp \
    tools/draw/EraserTool.cpp \
    tools/fill/BucketTool.cpp \
    tools/shape/CircleOvalTool.cpp \
    tools/shape/CurvedLineTool.cpp \
    tools/shape/EqualsidedPolygonTool.cpp \
    tools/shape/LineTool.cpp \
    tools/draw/PenTool.cpp \
    tools/shape/PolygonTool.cpp \
    tools/shape/SquareRectangleTool.cpp \
    widgets/AppSettings/AppSettings.cpp \
    widgets/LabeledSlider/LabeledSlider.cpp \
    widgets/LayerTab/LayerTab.cpp \
    widgets/ToolSettings/ToolSettings.cpp \
    widgets/ToolTab/ToolTab.cpp \
    widgets/ToolsetButton/ToolsetButton.cpp

HEADERS += \
    qtUtility/inputContext/InputContext.h \
    qtUtility/layer/layer.h \
    qtUtility/line/line.h \
    qtUtility/point/point.h \
    tools/ToolFunctions.h \
    MyWindow.h \
    tools/Tool.h \
    tools/draw/BrushTool.h \
    tools/draw/EraserTool.h \
    tools/fill/BucketTool.h \
    tools/shape/CircleOvalTool.h \
    tools/shape/CurvedLineTool.h \
    tools/shape/EqualsidedPolygonTool.h \
    tools/shape/LineTool.h \
    tools/draw/PenTool.h \
    tools/shape/PolygonTool.h \
    tools/shape/SquareRectangleTool.h \
    widgets/AppSettings/AppSettings.h \
    widgets/LabeledSlider/LabeledSlider.h \
    widgets/LayerTab/LayerTab.h \
    widgets/ToolSettings/ToolSettings.h \
    widgets/ToolTab/ToolTab.h \
    widgets/ToolsetButton/ToolsetButton.h

FORMS +=

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    roadmap
