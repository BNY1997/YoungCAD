cmake_minimum_required(VERSION 3.21)
project(FwMainApp LANGUAGES CXX)

add_executable(FwMainApp source/main.cpp)

target_link_libraries(FwMainApp PRIVATE Fw::Core Qt5::Widgets Qt5::Core)
GeneralCXXCompileProperties(FwMainApp)
configure_qt_app_runtime(FwMainApp)
