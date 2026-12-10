cmake_minimum_required(VERSION 3.21)

if(NOT Qt5_FOUND)
    message(STATUS "FastFramework: Qt5 not found — AppFrame modules skipped.")
    return()
endif()

add_subdirectory(FwConsole)
add_subdirectory(FwConsolePlugin)
add_subdirectory(FwNode)
add_subdirectory(FwPropertyGrid)
add_subdirectory(FwAppFrameCommands)
add_subdirectory(FwAppFrameCommandsPlugin)
add_subdirectory(FwMainApp)
