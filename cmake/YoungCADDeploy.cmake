# YoungCADDeploy.cmake
# ─────────────────────────────────────────────────────────────────────────────
# Windows runtime-deployment helpers. Include this module from any CMakeLists
# that builds an EXE/MODULE and call the appropriate function.
#
# Usage:
#   include(YoungCADDeploy)
#   ycad_deploy_runtime(YoungCADApp)       # Qt + OSG + OCC + freetype
#   ycad_deploy_occ(YoungCADKernel)        # OCC only
#   ycad_deploy_freetype(YoungCADKernel)   # freetype only
#
# DLL placement conventions (all under packages/, which is in .gitignore):
#   opengl32sw.dll / d3dcompiler_47.dll  →  packages/Qt5-*/bin/
#   freetype.dll                         →  packages/OCC/3rdparty/freetype/bin/
# ─────────────────────────────────────────────────────────────────────────────

if(NOT WIN32)
  return()
endif()

# ── Internal: resolve Qt bin dir ─────────────────────────────────────────────
function(_ycad_qt_bin _out)
  get_target_property(_qmake Qt5::qmake IMPORTED_LOCATION)
  get_filename_component(_dir "${_qmake}" DIRECTORY)
  set(${_out} "${_dir}" PARENT_SCOPE)
endfunction()

# ── 1. Qt ────────────────────────────────────────────────────────────────────
# Runs windeployqt and explicitly copies modules/DLLs that windeployqt misses
# when scanning only the EXE's import table (plugins bring in Qt5Network,
# Qt5OpenGL, etc.). Also copies opengl32sw.dll and d3dcompiler_47.dll when
# present alongside the Qt binaries.
function(ycad_deploy_qt TARGET)
  _ycad_qt_bin(_qt_bin)
  if(NOT EXISTS "${_qt_bin}/windeployqt.exe")
    message(WARNING "YoungCADDeploy: windeployqt.exe not found in ${_qt_bin}")
    return()
  endif()

  set(_out "$<TARGET_FILE_DIR:${TARGET}>")

  add_custom_command(TARGET ${TARGET} POST_BUILD
    COMMAND "${_qt_bin}/windeployqt.exe"
            --no-translations --no-system-d3d-compiler --no-angle --no-opengl-sw
            "$<TARGET_FILE:${TARGET}>"
    COMMENT "Qt runtime for ${TARGET}")

  # Modules not visible to windeployqt via EXE import table
  foreach(_mod Network OpenGL)
    add_custom_command(TARGET ${TARGET} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              "$<IF:$<CONFIG:Debug>,${_qt_bin}/Qt5${_mod}d.dll,${_qt_bin}/Qt5${_mod}.dll>"
              "${_out}"
      COMMENT "Qt ${_mod} for ${TARGET}")
  endforeach()

  # Software OpenGL renderer and D3D compiler: live in the Qt bin dir.
  # Canonical location: packages/Qt5-5.15.16/bin/  (see file header).
  foreach(_dll opengl32sw d3dcompiler_47)
    if(EXISTS "${_qt_bin}/${_dll}.dll")
      add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${_qt_bin}/${_dll}.dll" "${_out}"
        COMMENT "${_dll}.dll for ${TARGET}")
    else()
      message(WARNING
        "YoungCADDeploy: ${_dll}.dll not found in ${_qt_bin}\n"
        "  Place it at packages/Qt5-5.15.16/bin/${_dll}.dll")
    endif()
  endforeach()
endfunction()

# ── 2. OSG ───────────────────────────────────────────────────────────────────
# Copies all OSG DLLs plus the osgPlugins-X.Y.Z subdirectory.
# copy_directory is recursive, so plugins are handled automatically.
function(ycad_deploy_osg TARGET)
  if(NOT DEFINED OSG_LIB_PATH)
    return()
  endif()

  add_custom_command(TARGET ${TARGET} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "$<IF:$<CONFIG:Debug>,${OSG_LIB_PATH}/debug,${OSG_LIB_PATH}/release>"
            "$<TARGET_FILE_DIR:${TARGET}>"
    COMMENT "OSG runtime for ${TARGET}")
endfunction()

# ── 3. OpenCASCADE ───────────────────────────────────────────────────────────
# Debug binaries live in <prefix>/win64/vc14/bind (trailing 'd').
function(ycad_deploy_occ TARGET)
  if(NOT DEFINED OpenCASCADE_BINARY_DIR)
    return()
  endif()

  add_custom_command(TARGET ${TARGET} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "$<IF:$<CONFIG:Debug>,${OpenCASCADE_BINARY_DIR}d,${OpenCASCADE_BINARY_DIR}>"
            "$<TARGET_FILE_DIR:${TARGET}>"
    COMMENT "OCC runtime for ${TARGET}")
endfunction()

# ── 4. freetype.dll ──────────────────────────────────────────────────────────
# OCC's TKService.dll requires freetype at runtime.
# Canonical location: packages/OCC/3rdparty/freetype/bin/freetype.dll
function(ycad_deploy_freetype TARGET)
  # Resolve path once: honour an explicit -DYCAD_FREETYPE_DLL=, skip if already found.
  if(NOT YCAD_FREETYPE_DLL)
    set(_found "")
    foreach(_c
        "${CMAKE_SOURCE_DIR}/packages/OCC/3rdparty/freetype/bin/freetype.dll"
        "${CMAKE_SOURCE_DIR}/packages/freetype/bin/freetype.dll")
      if(EXISTS "${_c}")
        set(_found "${_c}")
        break()
      endif()
    endforeach()

    if(NOT _found)
      file(GLOB _glob
        "D:/OCC/OCCT/3rdParty/freetype-*/freetype-*/bin/freetype.dll"
        "C:/OCC/OCCT/3rdParty/freetype-*/freetype-*/bin/freetype.dll")
      if(_glob)
        list(GET _glob 0 _found)
      endif()
    endif()

    if(_found)
      set(YCAD_FREETYPE_DLL "${_found}" CACHE FILEPATH
          "freetype.dll path (auto-detected; override if needed)" FORCE)
    endif()
  endif()

  if(YCAD_FREETYPE_DLL AND EXISTS "${YCAD_FREETYPE_DLL}")
    add_custom_command(TARGET ${TARGET} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              "${YCAD_FREETYPE_DLL}" "$<TARGET_FILE_DIR:${TARGET}>/freetype.dll"
      COMMENT "freetype.dll for ${TARGET}")
  else()
    message(WARNING
      "YoungCADDeploy: freetype.dll not found.\n"
      "  Place it at:  packages/OCC/3rdparty/freetype/bin/freetype.dll\n"
      "  or set:       cmake -DYCAD_FREETYPE_DLL=<full_path>")
  endif()
endfunction()

# ── 5. Full runtime bundle ───────────────────────────────────────────────────
# Qt + OSG + OCC + freetype. Use for the main GUI executable.
function(ycad_deploy_runtime TARGET)
  ycad_deploy_qt(${TARGET})
  ycad_deploy_osg(${TARGET})
  ycad_deploy_occ(${TARGET})
  ycad_deploy_freetype(${TARGET})
endfunction()
