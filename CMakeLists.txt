cmake_minimum_required(VERSION 3.30)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# remove last end of "/"
string(REGEX REPLACE "/$" "" CURRENT_FOLDER_ABSOLUTE ${CMAKE_CURRENT_SOURCE_DIR})

# get current relative dir name and set target name
string(REGEX REPLACE ".*/(.*)" "\\1" CURRENT_FOLDER ${CURRENT_FOLDER_ABSOLUTE})

project(SDK
  VERSION 1.0.0
  LANGUAGES CXX
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/bin)
if(CMAKE_CONFIGURATION_TYPES)
  foreach(config ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER "${config}" config_upper)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_upper} ${CMAKE_SOURCE_DIR}/build/bin/${CMAKE_BUILD_TYPE})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${config_upper} ${CMAKE_SOURCE_DIR}/build/bin/${CMAKE_BUILD_TYPE})
  endforeach()
endif()

list(APPEND CMAKE_MODULE_PATH
  ${CMAKE_SOURCE_DIR}/cmake
)

#for VS to use filter organize sources
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(BUILD_TESTING "Enable testing" ON)

# 1. 工程选项
include(cmake/ProjectSettings.cmake)

set(OSG_VERSION 3.6.8)

find_package(Qt5
  COMPONENTS
    Core OpenGL PrintSupport Widgets Xml Concurrent Sql Qml Network
  REQUIRED
)
if (MSVC AND (MSVC_VERSION VERSION_LESS 1920) AND (Qt5_VERSION VERSION_GREATER_EQUAL 5.12))
  target_compile_definitions(Qt5::Core INTERFACE "QT_NO_FLOAT16_OPERATORS")
endif()

find_package(OSG REQUIRED)

list(APPEND CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/packages/OCC/cmake")
find_package(OpenCASCADE REQUIRED)

# ── 2. 引入 FastFramework（本地副本，ThirdParty/FastFramework）────────────────
set(FastFramework_VERSION "1.0.0")
set(_ycad_BUILD_TESTING ${BUILD_TESTING})
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory(ThirdParty/FastFramework)
set(BUILD_TESTING ${_ycad_BUILD_TESTING} CACHE BOOL "" FORCE)

# ── 3. YoungCAD 子模块 ───────────────────────────────────────────────────────
add_subdirectory(Core)
add_subdirectory(GeometryCore)
add_subdirectory(AgentHost)
add_subdirectory(Plugins)
add_subdirectory(AppShell)

# ── 旧模块（源文件供插件引用，不再单独构建）────────────────────────────────────
# add_subdirectory(Platform)
# add_subdirectory(Common)
