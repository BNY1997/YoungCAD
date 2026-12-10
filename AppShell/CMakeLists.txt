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

# ── 部署运行时依赖到 EXE 目录 ─────────────────────────────────────────────────
# 包含 Qt（windeployqt）、OSG、OpenCASCADE 和软件 OpenGL 渲染器。
if(WIN32)
    set(_ycad_out_dir "$<TARGET_FILE_DIR:YoungCADApp>")

    # 1) Qt 运行时（DLL + platforms 插件 + 编译期运行库）
    get_target_property(_ycad_qmake Qt5::qmake IMPORTED_LOCATION)
    get_filename_component(_ycad_qt_bin "${_ycad_qmake}" DIRECTORY)
    if(EXISTS "${_ycad_qt_bin}/windeployqt.exe")
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND "${_ycad_qt_bin}/windeployqt.exe"
                    --no-translations --no-system-d3d-compiler
                    --no-angle --no-opengl-sw
                    "$<TARGET_FILE:YoungCADApp>"
            COMMENT "部署 Qt 运行时")

        # windeployqt 只扫描 EXE 自身导入表，看不到插件对 Network/OpenGL 模块的依赖，
        # 因此显式复制，避免插件因缺少 Qt5Network(d)/Qt5OpenGL(d).dll 加载失败（错误 126）。
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<IF:$<CONFIG:Debug>,${_ycad_qt_bin}/Qt5Networkd.dll,${_ycad_qt_bin}/Qt5Network.dll>"
                "${_ycad_out_dir}"
            COMMENT "部署 Qt Network 模块")

        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<IF:$<CONFIG:Debug>,${_ycad_qt_bin}/Qt5OpenGLd.dll,${_ycad_qt_bin}/Qt5OpenGL.dll>"
                "${_ycad_out_dir}"
            COMMENT "部署 Qt OpenGL 模块")
    endif()

    # 2) OSG 运行时（debug/release 子目录分别对应）
    if(DEFINED OSG_LIB_PATH)
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "$<IF:$<CONFIG:Debug>,${OSG_LIB_PATH}/debug,${OSG_LIB_PATH}/release>"
                "${_ycad_out_dir}"
            COMMENT "部署 OSG 运行时")
    endif()

    # 3) OpenCASCADE 运行时（Debug 用 bind，Release 用 bin）
    if(DEFINED OpenCASCADE_BINARY_DIR)
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "$<IF:$<CONFIG:Debug>,${OpenCASCADE_BINARY_DIR}d,${OpenCASCADE_BINARY_DIR}>"
                "${_ycad_out_dir}"
            COMMENT "部署 OpenCASCADE 运行时")
    endif()

    # 4) freetype.dll —— OCC 的 TKService.dll 依赖它，但 OCC 包未附带。
    #    优先使用真正的 freetype 二进制；找不到时回退到 OSG 的 osgdb_freetype(d)
    #    插件（它静态链接了 freetype 并导出全部 FT_* 符号），重命名为 freetype.dll。
    set(YCAD_FREETYPE_DLL "" CACHE FILEPATH
        "freetype.dll 的完整路径（留空则自动探测）")

    if(NOT YCAD_FREETYPE_DLL)
        file(GLOB _ycad_ft_candidates
            "D:/OCC/OCCT/3rdParty/freetype-*/freetype-*/bin/freetype.dll"
            "C:/OCC/OCCT/3rdParty/freetype-*/freetype-*/bin/freetype.dll"
            "${CMAKE_SOURCE_DIR}/packages/OCC/3rdparty/freetype*/bin/freetype.dll"
            "${CMAKE_SOURCE_DIR}/packages/freetype*/bin/freetype.dll")
        if(_ycad_ft_candidates)
            list(GET _ycad_ft_candidates 0 YCAD_FREETYPE_DLL)
        endif()
    endif()

    if(YCAD_FREETYPE_DLL AND EXISTS "${YCAD_FREETYPE_DLL}")
        message(STATUS "YoungCAD: 部署 freetype => ${YCAD_FREETYPE_DLL}")
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${YCAD_FREETYPE_DLL}" "${_ycad_out_dir}/freetype.dll"
            COMMENT "部署 freetype.dll（供 OCC TKService 使用）")
    elseif(DEFINED OSG_LIB_PATH)
        # 回退方案：Debug 对应 osgdb_freetyped.dll，Release 对应 osgdb_freetype.dll
        set(_ycad_ft_plugin
            "$<IF:$<CONFIG:Debug>,${OSG_LIB_PATH}/debug,${OSG_LIB_PATH}/release>/osgPlugins-${OSG_PLUGIN_VERSION}/$<IF:$<CONFIG:Debug>,osgdb_freetyped.dll,osgdb_freetype.dll>")
        if(EXISTS "${_ycad_ft_plugin}")
            message(STATUS "YoungCAD: 回退部署 freetype（借用 OSG 插件）=> ${_ycad_ft_plugin}")
            add_custom_command(TARGET YoungCADApp POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${_ycad_ft_plugin}" "${_ycad_out_dir}/freetype.dll"
                COMMENT "部署 freetype.dll（回退：OSG 插件）")
        else()
            message(WARNING "YoungCAD: 未找到 freetype.dll，OCC 几何内核将无法启动。")
        endif()
    endif()
endif()

# ── 部署软件 OpenGL 渲染器（无硬件 GPU 时必需）────────────────────────────────
# Qt 在显卡驱动不可用时会回退到 opengl32sw.dll（Mesa llvmpipe）。
# 该文件不随 Qt 安装包镜像复制，需显式部署，否则 3D 视口无法创建 GL 上下文。
if(WIN32)
    set(YCAD_OPENGL32SW "" CACHE FILEPATH
        "opengl32sw.dll 的完整路径（留空则自动探测）")

    if(NOT YCAD_OPENGL32SW)
        file(GLOB _ycad_swgl_candidates
            "D:/Qt/*/*/msvc*_64/bin/opengl32sw.dll"
            "C:/Qt/*/*/msvc*_64/bin/opengl32sw.dll"
            "$ENV{ProgramFiles}/Qt/*/*/msvc*_64/bin/opengl32sw.dll"
            "${CMAKE_SOURCE_DIR}/packages/*/bin/opengl32sw.dll")
        if(_ycad_swgl_candidates)
            list(GET _ycad_swgl_candidates 0 YCAD_OPENGL32SW)
        endif()
    endif()

    if(YCAD_OPENGL32SW AND EXISTS "${YCAD_OPENGL32SW}")
        message(STATUS "YoungCAD: 部署软件 OpenGL => ${YCAD_OPENGL32SW}")
        add_custom_command(TARGET YoungCADApp POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${YCAD_OPENGL32SW}" "$<TARGET_FILE_DIR:YoungCADApp>")

        get_filename_component(_ycad_swgl_dir "${YCAD_OPENGL32SW}" DIRECTORY)
        if(EXISTS "${_ycad_swgl_dir}/d3dcompiler_47.dll")
            add_custom_command(TARGET YoungCADApp POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${_ycad_swgl_dir}/d3dcompiler_47.dll" "$<TARGET_FILE_DIR:YoungCADApp>")
        endif()
    else()
        message(WARNING
            "YoungCAD: 未找到 opengl32sw.dll。无 GPU 环境下 3D 视口将无法渲染。\n"
            "  请设置 -DYCAD_OPENGL32SW=<path>/opengl32sw.dll")
    endif()
endif()
