cmake_minimum_required(VERSION 3.21)
project(FwCore VERSION ${FastFramework_VERSION} LANGUAGES CXX)

# ── Sources ───────────────────────────────────────────────────────────────────
set(FwCore_HEADERS
    include/FwCore/Export.h
    include/FwCore/String.h
    include/FwCore/Char.h
    include/FwCore/Uuid.h
    include/FwCore/Color.h
    include/FwCore/ColorGradient.h
    include/FwCore/PathObject.h
    include/FwCore/CmdArguments.h
    include/FwCore/RaiiGuard.h
    include/FwCore/SafeDelete.h
    include/FwCore/BusyToDo.h
    include/FwCore/KvObject.h
    include/FwCore/DynamicCreate.h
    include/FwCore/OSUtility.h
    include/FwCore/ProcessTools.h
    include/FwCore/HardWareInfo.h
    include/FwCore/Object.h
    include/FwCore/SerializeInterface.h
    include/FwCore/BinaryArchive.h
    include/FwCore/FileBinaryArchive.h
    include/FwCore/MemoryBinaryArchive.h
    include/FwCore/ZipBinaryArchiveAdapter.h
    include/FwCore/DataNodeBase.h
    include/FwCore/ProjectNodeBase.h
    include/FwCore/AppEventFunctionBase.h
    include/FwCore/DataNotification.h
    include/FwCore/DataCenter.h
    include/FwCore/AppThemeStyle.h
    include/FwCore/WidgetProxy.h
    include/FwCore/AppUiInterface.h
    include/FwCore/FrameViewInterface.h
    include/FwCore/UiDefinition.h
    include/FwCore/ConsoleDefinition.h
    include/FwCore/ConsoleViewInterface.h
    include/FwCore/ConsoleSessionBase.h
    include/FwCore/ConsoleEngine.h
    include/FwCore/CommandSet.h
    include/FwCore/UndoRedoOperations.h
    include/FwCore/UndoRedoManager.h
    include/FwCore/PropertyGridInterface.h
    include/FwCore/BehaviorCollector.h
    include/FwCore/PluginManager.h
    # Template implementation headers (header-only, included by callers)
    include/FwCore/TemplateInc/StringImpl.h
    include/FwCore/TemplateInc/KvObjectImpl.h
    include/FwCore/TemplateInc/DynamicCreateImpl.h
    include/FwCore/TemplateInc/AppUiInterfaceImpl.h
    include/FwCore/TemplateInc/ConsoleEngineImpl.h
    include/FwCore/TemplateInc/DataNodeBaseImpl.h
    include/FwCore/TemplateInc/SerializeInterfaceImpl.h
    include/FwCore/TemplateInc/SerializeInterfaceTypesImpl.h
    include/FwCore/TemplateInc/UndoRedoManagerImpl.h
)

set(FwCore_SOURCES
    source/String.cpp
    source/Uuid.cpp
    source/Color.cpp
    source/ColorGradient.cpp
    source/PathObject.cpp
    source/CmdArguments.cpp
    source/RaiiGuard.cpp
    source/BusyToDo.cpp
    source/KvObject.cpp
    source/DynamicCreate.cpp
    source/OSUtility.cpp
    source/ProcessTools.cpp
    source/HardWareInfo.cpp
    source/Object.cpp
    source/BinaryArchive.cpp
    source/FileBinaryArchive.cpp
    source/MemoryBinaryArchive.cpp
    source/ZipBinaryArchiveAdapter.cpp
    source/DataNodeBase.cpp
    source/ProjectNodeBase.cpp
    source/AppEventFunctionBase.cpp
    source/DataNotification.cpp
    source/DataCenter.cpp
    source/AppThemeStyle.cpp
    source/WidgetProxy.cpp
    source/ConsoleEngine.cpp
    source/ConsoleSessionBase.cpp
    source/CommandSet.cpp
    source/UndoRedoOperations.cpp
    source/UndoRedoManager.cpp
    source/BehaviorCollector.cpp
    source/BehaviorLogSink.cpp
    source/PluginManager.cpp
)

# ── Target ────────────────────────────────────────────────────────────────────
add_library(FwCore SHARED ${FwCore_SOURCES})
add_library(Fw::Core ALIAS FwCore)

generate_export_header(FwCore
    BASE_NAME        FWCORE
    EXPORT_FILE_NAME "${PROJECT_BINARY_DIR}/FwCore/Export.h"
)
# The generated Export.h in the binary dir takes precedence over the source stub
# when building. We do NOT add it to FwCore_HEADERS to avoid FILE_SET
# "file must exist" validation errors.

target_sources(FwCore PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${PROJECT_BINARY_DIR}"
    FILES ${FwCore_HEADERS}
)

target_include_directories(FwCore
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/source/Detail3rd"
)

GeneralCXXCompileProperties(FwCore)

# ── Install ───────────────────────────────────────────────────────────────────
InstallTarget(FwCore "Fw" Core FwCore)
