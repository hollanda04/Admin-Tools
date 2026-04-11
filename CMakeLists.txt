cmake_minimum_required(VERSION 3.5)

project(AdminTools LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(AdminTools
    main.cpp
    database.cpp
    mainwindow.cpp
    inventory_tab.cpp
    maintenance_tab.cpp
    about_tab.cpp
    host_widget.cpp
    host_dialog.cpp
)

target_link_libraries(AdminTools PRIVATE Qt6::Widgets Qt6::Sql)
