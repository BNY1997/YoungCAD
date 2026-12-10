#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/CmdArguments.h>
#include <FwCore/PathObject.h>
#include <cstdint>

namespace fw {

// Process-level utilities.
class FWCORE_EXPORT ProcessTools
{
public:
    // Executable and working directory
    static PathObject executablePath();
    static PathObject executableDirectory();
    static PathObject currentDirectory();
    static bool setCurrentDirectory(const PathObject& path);

    // Current process ID
    static uint32_t currentPid();

    // Launch a child process (non-blocking).
    // Returns the PID of the launched process, or 0 on failure.
    static uint32_t launch(const PathObject& exe,
                           const CmdArguments& args = {},
                           const PathObject& workingDir = {});

    // Check whether a process with the given PID is running.
    static bool isRunning(uint32_t pid);

    // Parse the command line received by this process.
    static CmdArguments commandLineArgs();
};

} // namespace fw
