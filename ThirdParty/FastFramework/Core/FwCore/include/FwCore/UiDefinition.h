#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>

namespace fw {

// UI drive mode: how a command was triggered.
enum class FWCORE_EXPORT CommandDriveMode : int
{
    Unknown    = 0,
    Gui        = 1,  // Triggered from GUI (menu, toolbar, ribbon)
    CommandLine = 2, // Triggered from console / command line
    Script     = 3,  // Triggered by scripting / automation
    Internal   = 4,  // Triggered internally by the framework
};

// Docking areas for panel placement.
enum class FWCORE_EXPORT DockArea : int
{
    Left   = 0,
    Right  = 1,
    Top    = 2,
    Bottom = 3,
    Center = 4,
    Float  = 5,
};

// System command domain name constant.
inline const char* kSysDomain = "sys";

// Application command domain name constant.
inline const char* kAppDomain = "app";

// System command names.
namespace syscmd {
    inline const char* kQuit                    = "quit";
    inline const char* kCustomCommandWhenStart  = "custom_command_when_start";
}

} // namespace fw
