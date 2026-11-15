cmake_minimum_required(VERSION 3.21)

project(Ejercicio1Qt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(Ejercicio1Qt WIN32
    main.cpp
    mainwindow.cpp
    mainwindow.h
    scpetmodel.cpp
    scpetmodel.h
)

target_link_libraries(Ejercicio1Qt PRIVATE Qt6::Widgets)
