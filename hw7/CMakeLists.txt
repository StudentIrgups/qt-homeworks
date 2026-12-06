cmake_minimum_required(VERSION 3.19)
project(hw7 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

add_subdirectory(PreGraphic)
add_subdirectory(07_GraphicsCharts)
add_subdirectory(07_GraphicsCustomPlot)
