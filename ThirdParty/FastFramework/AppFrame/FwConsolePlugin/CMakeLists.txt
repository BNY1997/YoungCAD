cmake_minimum_required(VERSION 3.21)
project(FwConsolePlugin LANGUAGES CXX)

add_library(FwConsolePlugin MODULE source/FwConsolePlugin.cpp)
add_library(Fw::App::ConsolePlugin ALIAS FwConsolePlugin)

target_link_libraries(FwConsolePlugin PRIVATE Fw::App::Console Fw::Core Qt5::Widgets)
GeneralCXXCompileProperties(FwConsolePlugin)
