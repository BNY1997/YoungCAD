cmake_minimum_required(VERSION 3.30)

project(YoungCADGeometryCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE GEOMETRY_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
)

file(GLOB_RECURSE GEOMETRY_CORE_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)

add_library(${PROJECT_NAME} STATIC
    ${GEOMETRY_CORE_SOURCES}
    ${GEOMETRY_CORE_HEADERS}
)

add_library(YoungCAD::GeometryCore ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/source   # OccConvert.h
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        TKernel
        TKMath
        TKG2d
        TKG3d
        TKGeomBase
        TKGeomAlgo
        TKBRep
        TKTopAlgo
        TKPrim
        TKBO
        TKFillet
        TKMesh
        TKShHealing
        TKDESTEP
        TKDEIGES
        TKXSBase
)
