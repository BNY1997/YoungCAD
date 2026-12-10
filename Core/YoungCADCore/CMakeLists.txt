cmake_minimum_required(VERSION 3.21)
project(YoungCADCore LANGUAGES CXX)

set(SOURCES
    source/IGeometryService.cpp
    source/ShapeNode.cpp
    source/YoungCADProject.cpp
    source/CadCommandDomain.cpp
    source/PanelRegistry.cpp
)

add_library(YoungCADCore SHARED ${SOURCES})
add_library(YoungCAD::Core ALIAS YoungCADCore)

include(GenerateExportHeader)
generate_export_header(YoungCADCore
    BASE_NAME        YOUNGCADCORE
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/YoungCADCore/Export.h"
)

target_include_directories(YoungCADCore
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/source"
)

target_link_libraries(YoungCADCore PUBLIC Fw::Core)

target_compile_features(YoungCADCore PUBLIC cxx_std_17)
set_target_properties(YoungCADCore PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(YoungCADCore PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(YoungCADCore PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()
