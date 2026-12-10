cmake_minimum_required(VERSION 3.21)
project(FastFramework VERSION 1.0.0 LANGUAGES CXX)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(PackageConfigurations)

add_subdirectory(Core)
add_subdirectory(AppFrame)

if(BUILD_TESTING)
    include(CTest)
    add_subdirectory(UnitTests)
endif()
