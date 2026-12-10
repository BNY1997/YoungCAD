cmake_minimum_required(VERSION 3.21)
project(FwConsole LANGUAGES CXX)

add_library(FwConsole SHARED
    source/FwConsoleWidget.cpp
)
add_library(Fw::App::Console ALIAS FwConsole)

target_include_directories(FwConsole
    PUBLIC  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/source"
)
target_link_libraries(FwConsole PUBLIC Fw::Core Qt5::Widgets)
GeneralCXXCompileProperties(FwConsole)

# FwConsoleWidget.h 使用了 QT_FORWARD_DECLARE_CLASS 和 std::unique_ptr，
# 但未包含 QtGlobal 或 <memory>，通过强制包含修复 MSVC 编译错误。
if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    get_target_property(_qt_inc Qt5::Core INTERFACE_INCLUDE_DIRECTORIES)
    list(GET _qt_inc 0 _qt_first_inc)
    target_compile_options(FwConsole PRIVATE
        "/FI${_qt_first_inc}/QtCore/QtGlobal"
        "/FImemory"
    )
endif()
# FwConsoleWidget 没有 __declspec(dllexport)，自动导出所有符号以生成 .lib 文件。
set_target_properties(FwConsole PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS TRUE)

InstallTarget(FwConsole "Fw::App" Console FwConsole)
