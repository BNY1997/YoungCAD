cmake_minimum_required(VERSION 3.21)
project(FwAppFrameCommands LANGUAGES CXX)

add_library(FwAppFrameCommands STATIC source/SysCommandDomain.cpp)
add_library(Fw::App::Commands ALIAS FwAppFrameCommands)

target_include_directories(FwAppFrameCommands
    PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)
target_link_libraries(FwAppFrameCommands PUBLIC Fw::Core Fw::App::Node Fw::App::PropertyGrid)
GeneralCXXCompileProperties(FwAppFrameCommands)
