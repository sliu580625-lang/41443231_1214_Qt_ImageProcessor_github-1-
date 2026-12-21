QT += widgets

CONFIG += c++17
TARGET = ImageProcessor
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    imageprocessor.cpp \
    histogramwidget.cpp

HEADERS += \
    mainwindow.h \
    imageprocessor.h \
    histogramwidget.h
