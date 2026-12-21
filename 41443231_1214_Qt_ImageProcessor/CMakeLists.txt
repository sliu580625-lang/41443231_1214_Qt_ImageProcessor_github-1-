cmake_minimum_required(VERSION 3.16)
project(ImageProcessor VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(ImageProcessor
    main.cpp
    mainwindow.h
    mainwindow.cpp
    imageprocessor.h
    imageprocessor.cpp
    histogramwidget.h
    histogramwidget.cpp
)

target_link_libraries(ImageProcessor PRIVATE Qt6::Widgets)
