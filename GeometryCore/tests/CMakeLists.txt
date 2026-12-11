cmake_minimum_required(VERSION 3.21)
project(GeometryCoreTests LANGUAGES CXX)

# ── Math-only tests (no OCC dependency) ──────────────────────────────────────
add_executable(GeoMathTests test_math.cpp)
set_target_properties(GeoMathTests PROPERTIES
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF)
target_link_libraries(GeoMathTests PRIVATE YoungCAD::GeometryCore)
target_include_directories(GeoMathTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
    target_compile_options(GeoMathTests PRIVATE /W3 /utf-8)
    target_compile_definitions(GeoMathTests PRIVATE NOMINMAX)
endif()

# ── Curve tests (OCC dependency via YoungCAD::GeometryCore) ──────────────────
add_executable(GeoCurveTests test_curves.cpp)
set_target_properties(GeoCurveTests PROPERTIES
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF)
target_link_libraries(GeoCurveTests PRIVATE YoungCAD::GeometryCore)
target_include_directories(GeoCurveTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
if(MSVC)
    target_compile_options(GeoCurveTests PRIVATE /W3 /utf-8)
    target_compile_definitions(GeoCurveTests PRIVATE NOMINMAX)
endif()

# Copy OCC/OSG/Qt runtime DLLs next to test executables so they can run directly.
# YoungCAD::GeometryCore links PUBLIC OCC targets, so their DLLs must be present.
if(WIN32)
    include(YoungCADDeploy)
    ycad_deploy_occ(GeoMathTests)
    ycad_deploy_freetype(GeoMathTests)
    ycad_deploy_occ(GeoCurveTests)
    ycad_deploy_freetype(GeoCurveTests)
endif()

# Register with CTest
enable_testing()
add_test(NAME MathTests  COMMAND GeoMathTests)
add_test(NAME CurveTests COMMAND GeoCurveTests)
