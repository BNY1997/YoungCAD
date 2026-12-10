cmake_minimum_required(VERSION 3.21)
project(FwAppFrameCommandsPlugin LANGUAGES CXX)

add_library(FwAppFrameCommandsPlugin MODULE source/FwAppFrameCommandsPlugin.cpp)
add_library(Fw::App::CommandsPlugin ALIAS FwAppFrameCommandsPlugin)

target_link_libraries(FwAppFrameCommandsPlugin PRIVATE Fw::App::Commands Qt5::Widgets)
GeneralCXXCompileProperties(FwAppFrameCommandsPlugin)
