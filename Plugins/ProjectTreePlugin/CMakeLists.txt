cmake_minimum_required(VERSION 3.21)
project(ProjectTreePlugin LANGUAGES CXX)

add_library(ProjectTreePlugin MODULE
    source/ProjectTreePlugin.cpp
)

set_target_properties(ProjectTreePlugin PROPERTIES
    AUTOMOC ON
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF
)

target_include_directories(ProjectTreePlugin PRIVATE
    ${CMAKE_SOURCE_DIR}/Platform/include
)

target_link_libraries(ProjectTreePlugin PRIVATE
    YoungCAD::Core
    Fw::Core
    Qt5::Core
    Qt5::Widgets
)

if(MSVC)
    target_compile_options(ProjectTreePlugin PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(ProjectTreePlugin PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()
