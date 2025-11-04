cmake_minimum_required(VERSION 3.16)
project(trens LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Tenta Qt6 primeiro; se não achar, usa Qt5
find_package(Qt6 COMPONENTS Widgets QUIET)

if (Qt6Widgets_FOUND)
    message(STATUS "Configuração com Qt6")
    qt_standard_project_setup()

    qt_add_executable(trens
        main.cpp
        mainwindow.cpp
        train.cpp
        mainwindow.ui
        # cabeçalhos para IDEs
        mainwindow.h
        train.h
        shared_regions.h
        region_utils.h
    )

    target_link_libraries(trens PRIVATE Qt6::Widgets)
else()
    message(STATUS "Qt6 não encontrado, tentando Qt5")
    find_package(Qt5 COMPONENTS Widgets REQUIRED)

    # Para Qt5: habilita MOC/UIC/RCC automáticos
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)

    add_executable(trens
        main.cpp
        mainwindow.cpp
        train.cpp
        mainwindow.ui
        mainwindow.h
        train.h
        shared_regions.h
        region_utils.h
    )

    target_link_libraries(trens PRIVATE Qt5::Widgets)
endif()
