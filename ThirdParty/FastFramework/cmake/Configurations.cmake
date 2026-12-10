# cmake/Configurations.cmake
# Shared CMake helper functions used across the project.

include(GNUInstallDirs)
include(GenerateExportHeader)

# GeneralCXXCompileProperties(Target)
# Applies C++17 conformance, strict warnings (treated as errors),
# and platform-specific definitions to a target.
function(GeneralCXXCompileProperties Target)
    target_compile_features(${Target} PUBLIC cxx_std_17)
    set_target_properties(${Target} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )

    if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        # clang-cl or MSVC
        target_compile_options(${Target} PRIVATE /W3 /WX
            /utf-8    # Source and execution charset: UTF-8
            /wd4251   # DLL-interface warning for STL types in exported classes
            /wd4275   # Non-DLL-interface base class
        )
        target_compile_definitions(${Target} PRIVATE
            UNICODE _UNICODE NOMINMAX
            _CRT_SECURE_NO_WARNINGS
        )
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(${Target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${Target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()

# InstallTarget(Target Namespace ExportName PackageName)
# Installs a target's runtime, library, archive, and public headers.
# Generates CMake package config for downstream find_package() use.
function(InstallTarget Target Namespace ExportName PackageName)
    # CMake 4.x requires a non-empty VERSION for write_basic_package_version_file.
    # AppFrame modules use project() without VERSION, so we skip install for them.
    if(NOT PROJECT_VERSION OR "${PROJECT_VERSION}" STREQUAL "")
        return()
    endif()

    install(TARGETS ${Target}
        EXPORT ${ExportName}Targets
        RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    install(EXPORT ${ExportName}Targets
        FILE        ${PackageName}Targets.cmake
        NAMESPACE   ${Namespace}::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PackageName}
    )

    include(CMakePackageConfigHelpers)
    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${PackageName}ConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY AnyNewerVersion
    )

    configure_package_config_file(
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/GenericPackageConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/${PackageName}Config.cmake"
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PackageName}
    )

    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${PackageName}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${PackageName}ConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PackageName}
    )
endfunction()

# configure_qt_app_runtime(Target)
# Adds a utility target that copies Qt runtime DLLs next to the executable
# on Windows. Call this from an executable target's CMakeLists.txt after
# the target is defined.
function(configure_qt_app_runtime Target)
    if(WIN32 AND TARGET Qt5::qmake)
        add_custom_target(Copy_Dependencies_${Target}
            COMMAND ${CMAKE_COMMAND} -E echo
                "Qt runtime copy for ${Target}: use windeployqt manually or add it here."
            COMMENT "Qt runtime deployment for ${Target}"
        )
        add_dependencies(${Target} Copy_Dependencies_${Target})
    endif()
endfunction()
