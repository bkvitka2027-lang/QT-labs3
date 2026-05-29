cmake_minimum_required(VERSION 3.16)

project(Helpdesk)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_add_executable(Helpdesk
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(Helpdesk PRIVATE Qt6::Core Qt6::Widgets)
