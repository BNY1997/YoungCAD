# cmake/PackageConfigurations.cmake
# Third-party dependency configuration.
#
# No automatic downloading occurs here. Users must install the required
# libraries themselves and provide their locations via CMake cache variables,
# typically through CMakeUserPresets.json (which is .gitignore'd).
#
# Required variables (set in CMakeUserPresets.json or on the command line):
#
#   FW_QT5_DIR   - Path to the Qt5 CMake config directory, e.g.:
#                  C:/Qt/5.15.16/msvc2019_64/lib/cmake/Qt5
#
#   FW_GTEST_DIR - (Only when BUILD_TESTING=ON) Path to GTest CMake config
#                  directory, e.g.: C:/gtest/lib/cmake/GTest
#
# Example CMakeUserPresets.json:
# {
#   "version": 3,
#   "configurePresets": [{
#     "name": "user-paths",
#     "inherits": "unknown-windows-clangcl",
#     "cacheVariables": {
#       "FW_QT5_DIR":   "C:/Qt/5.15.16/msvc2019_64/lib/cmake/Qt5",
#       "FW_GTEST_DIR": "C:/gtest/lib/cmake/GTest"
#     }
#   }]
# }

include(Configurations)

# ── Qt5 ──────────────────────────────────────────────────────────────────────
set(FW_QT5_DIR "" CACHE PATH
    "Path to the Qt5 CMake config directory (e.g. C:/Qt/5.15.16/msvc2019_64/lib/cmake/Qt5)")

if(FW_QT5_DIR)
    set(Qt5_DIR "${FW_QT5_DIR}" CACHE PATH "" FORCE)
endif()

# Qt5 is optional at the Core level; AppFrame targets guard themselves with
# a generator expression so Core compiles without Qt.
find_package(Qt5 QUIET COMPONENTS Core Widgets Xml Svg)
if(NOT Qt5_FOUND)
    message(STATUS
        "FastFramework: Qt5 not found. AppFrame modules will be skipped.\n"
        "  Set FW_QT5_DIR to the Qt5 CMake config directory to enable them.")
endif()

# ── GTest (unit tests) ────────────────────────────────────────────────────────
if(BUILD_TESTING)
    set(FW_GTEST_DIR "" CACHE PATH
        "Path to the GTest CMake config directory (e.g. C:/gtest/lib/cmake/GTest)")

    if(FW_GTEST_DIR)
        set(GTest_DIR "${FW_GTEST_DIR}" CACHE PATH "" FORCE)
    endif()

    find_package(GTest REQUIRED)
    if(NOT GTest_FOUND)
        message(FATAL_ERROR
            "FastFramework: GTest not found but BUILD_TESTING is ON.\n"
            "  Set FW_GTEST_DIR to the GTest CMake config directory.")
    endif()
    include(GoogleTest)
endif()
