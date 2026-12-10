cmake_minimum_required(VERSION 3.21)
project(FwPropertyGrid LANGUAGES CXX)

add_library(FwPropertyGrid SHARED source/FwPropertyGridWidget.cpp)
add_library(Fw::App::PropertyGrid ALIAS FwPropertyGrid)

target_include_directories(FwPropertyGrid
    PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)
target_link_libraries(FwPropertyGrid PUBLIC Fw::Core Qt5::Widgets)
GeneralCXXCompileProperties(FwPropertyGrid)
set_target_properties(FwPropertyGrid PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS TRUE)
InstallTarget(FwPropertyGrid "Fw::App" PropertyGrid FwPropertyGrid)
