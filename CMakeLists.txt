cmake_minimum_required(VERSION 3.5)

project(AdminTools LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(AdminTools
    main.cpp
)

target_link_libraries(AdminTools PRIVATE Qt6::Widgets)
