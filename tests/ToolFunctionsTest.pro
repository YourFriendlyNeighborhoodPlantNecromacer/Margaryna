QT += core gui testlib
CONFIG += c++17 testcase
TEMPLATE = app
TARGET = ToolFunctionsTest

INCLUDEPATH += ..

SOURCES += \
    ToolFunctionsTest.cpp \
    ../qtUtility/inputContext/InputContext.cpp \
    ../qtUtility/layer/layer.cpp \
    ../qtUtility/point/point.cpp \
    ../tools/ToolFunctions.cpp \
    ../tools/draw/EraserTool.cpp

HEADERS += \
    ../qtUtility/inputContext/InputContext.h \
    ../qtUtility/layer/layer.h \
    ../qtUtility/point/point.h \
    ../tools/ToolFunctions.h \
    ../tools/draw/EraserTool.h
