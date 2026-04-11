cmake_minimum_required(VERSION 3.5)

project(AdminTools LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(AdminTools
    src/main.cpp
    src/core/database.cpp
    src/gui/mainwindow.cpp
    src/gui/inventory_tab.cpp
    src/gui/maintenance_tab.cpp
    src/gui/about_tab.cpp
    src/gui/host_widget.cpp
    src/gui/host_dialog.cpp
)

target_include_directories(AdminTools PRIVATE src src/core src/gui)

target_link_libraries(AdminTools PRIVATE Qt6::Widgets Qt6::Sql)
