cmake_minimum_required(VERSION 3.21)
project(OSGViewerPlugin LANGUAGES CXX)

add_library(OSGViewerPlugin MODULE
    source/OSGViewerPlugin.cpp
    source/OSGViewerPanel.cpp
    source/OSGWidget.cpp
    source/PickHandler.cpp
    source/ShapePool.cpp
    source/DataExchange.cpp
    source/DataIO.cpp
    include/OSGViewerPanel.h   # Q_OBJECT in header
    include/OSGWidget.h        # Q_OBJECT + signals
)

set_target_properties(OSGViewerPlugin PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF
)

target_include_directories(OSGViewerPlugin PRIVATE
    include
    ${OpenCASCADE_INCLUDE_DIR}
)

target_link_libraries(OSGViewerPlugin PRIVATE
    YoungCAD::Core
    Fw::Core
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    OSG::OSG
    OSG::VIEWER
    OSG::DB
    OSG::UTIL
    OSG::GA
    OSG::THREADS
    opengl32
    TKernel
    TKMath
    TKG3d
    TKBRep
    TKMesh
    TKTopAlgo
)

if(MSVC)
    target_compile_options(OSGViewerPlugin PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(OSGViewerPlugin PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()
