#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <cstdint>

namespace fw {

// Basic hardware information.
class FWCORE_EXPORT HardWareInfo
{
public:
    // Physical CPU core count.
    static uint32_t cpuCoreCount();

    // Logical CPU (thread) count.
    static uint32_t cpuThreadCount();

    // CPU brand string (e.g. "Intel(R) Core(TM) i7-12700K").
    static String cpuBrand();

    // Total physical RAM in bytes.
    static uint64_t totalRamBytes();

    // Available (free) physical RAM in bytes.
    static uint64_t availableRamBytes();

    // Total disk space for the volume containing the given path, in bytes.
    static uint64_t totalDiskBytes(const String& path = {});

    // Available disk space for the given path, in bytes.
    static uint64_t availableDiskBytes(const String& path = {});
};

} // namespace fw
