cmake_minimum_required(VERSION 3.21)
project(TestCore LANGUAGES CXX)

if(NOT TARGET GTest::gtest_main)
    message(FATAL_ERROR "GTest not found. Set FW_GTEST_DIR in CMakeUserPresets.json.")
endif()

set(TestCore_SOURCES
    StringTests.cpp
    UuidTests.cpp
    PathObjectTests.cpp
    KvObjectTests.cpp
    DynamicCreateTests.cpp
    ConsoleEngineTests.cpp
    BehaviorCollectorTests.cpp
)

add_executable(TestCore ${TestCore_SOURCES})

target_link_libraries(TestCore PRIVATE Fw::Core GTest::gtest_main)

GeneralCXXCompileProperties(TestCore)

# Copy FwCore runtime next to the test executable on Windows.
add_custom_command(TARGET TestCore POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:FwCore>
        $<TARGET_FILE_DIR:TestCore>
    COMMENT "Copying FwCore runtime to test directory"
)

gtest_discover_tests(TestCore)
