cmake_minimum_required(VERSION 3.21)
project(GeometryCorePlugin LANGUAGES CXX)

add_library(GeometryCorePlugin MODULE
    source/GeometryCorePlugin.cpp
    ${CMAKE_SOURCE_DIR}/Platform/source/KernelClient.cpp
    ${CMAKE_SOURCE_DIR}/Platform/include/KernelClient.h  # 供 AUTOMOC 扫描 Q_OBJECT
)

set_target_properties(GeometryCorePlugin PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF
)

target_include_directories(GeometryCorePlugin PRIVATE
    ${CMAKE_SOURCE_DIR}/Platform/include
)

target_link_libraries(GeometryCorePlugin PRIVATE
    YoungCAD::Core
    Fw::Core
    Qt5::Core
    Qt5::Network
)

if(MSVC)
    target_compile_options(GeometryCorePlugin PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(GeometryCorePlugin PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()
