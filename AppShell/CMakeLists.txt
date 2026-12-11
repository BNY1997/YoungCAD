cmake_minimum_required(VERSION 3.21)
project(YoungCADApp LANGUAGES CXX)

file(GLOB_RECURSE APP_SOURCES source/*.cpp)

add_executable(YoungCADApp
    ${APP_SOURCES}
    include/YoungCADMainWindow.h   # 供 AUTOMOC 扫描 Q_OBJECT
)

set_target_properties(YoungCADApp PROPERTIES
    AUTOUIC ON
    AUTOMOC ON
    AUTORCC ON
    CXX_STANDARD 17
    CXX_EXTENSIONS OFF
    OUTPUT_NAME "YoungCADApp"
)

target_include_directories(YoungCADApp PRIVATE
    include
)

target_link_libraries(YoungCADApp PRIVATE
    YoungCAD::Core
    Fw::Core
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    # 插件在运行时依赖 Network 模块；显式链接可让 windeployqt 一并部署 Qt5Network(d).dll
    Qt5::Network
)

if(MSVC)
    target_compile_options(YoungCADApp PRIVATE /W3 /utf-8 /wd4251 /wd4275)
    target_compile_definitions(YoungCADApp PRIVATE
        UNICODE _UNICODE NOMINMAX _CRT_SECURE_NO_WARNINGS)
endif()

# ── 运行时依赖部署（Qt + OSG + OCC + freetype + opengl32sw）─────────────────
if(WIN32)
    include(YoungCADDeploy)
    ycad_deploy_runtime(YoungCADApp)
endif()
