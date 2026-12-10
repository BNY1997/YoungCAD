cmake_minimum_required(VERSION 3.21)
project(FwNode LANGUAGES CXX)

add_library(FwNode SHARED source/FwProjectNode.cpp)
add_library(Fw::App::Node ALIAS FwNode)

target_include_directories(FwNode
    PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)
target_link_libraries(FwNode PUBLIC Fw::Core)
GeneralCXXCompileProperties(FwNode)
set_target_properties(FwNode PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS TRUE)
InstallTarget(FwNode "Fw::App" Node FwNode)
