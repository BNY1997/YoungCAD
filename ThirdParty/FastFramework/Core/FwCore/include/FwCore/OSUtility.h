#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>

namespace fw {

// Operating system identification and environment utilities.
class FWCORE_EXPORT OSUtility
{
public:
    static String osName();         // "Windows 11", "Ubuntu 22.04", etc.
    static String osVersion();      // version string
    static String machineName();    // hostname
    static String userName();       // current user login name
    static String homeDirectory();  // user's home directory path
    static String tempDirectory();  // temp directory path

    static bool isWindows() noexcept;
    static bool isLinux()   noexcept;
    static bool isMacOS()   noexcept;
};

} // namespace fw
