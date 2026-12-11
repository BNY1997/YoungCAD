cmake_minimum_required(VERSION 3.30)

project(YoungCADKernel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
    source/KernelMain.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/GeometryCore/include
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        YoungCAD::GeometryCore
)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
endif()

# ── OCC 运行时部署（YoungCADKernel 通过 GeometryCore 依赖 OCC DLL）───────────
if(WIN32)
    include(YoungCADDeploy)
    ycad_deploy_occ(${PROJECT_NAME})
    ycad_deploy_freetype(${PROJECT_NAME})
endif()
