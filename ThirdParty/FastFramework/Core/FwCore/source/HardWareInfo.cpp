#include <FwCore/HardWareInfo.h>
#include <thread>
#include <filesystem>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#include <fstream>
#endif

namespace fw {

uint32_t HardWareInfo::cpuThreadCount()
{
    return static_cast<uint32_t>(std::thread::hardware_concurrency());
}

uint32_t HardWareInfo::cpuCoreCount()
{
    // hardware_concurrency() returns logical threads; approximate physical cores.
    return cpuThreadCount();
}

String HardWareInfo::cpuBrand()
{
#ifdef _WIN32
    HKEY key;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                      "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
                      0, KEY_READ, &key) == ERROR_SUCCESS) {
        char buf[256] = {};
        DWORD size = sizeof(buf);
        RegQueryValueExA(key, "ProcessorNameString", nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(buf), &size);
        RegCloseKey(key);
        return String(buf);
    }
    return "Unknown";
#else
    std::ifstream f("/proc/cpuinfo");
    std::string line;
    while (std::getline(f, line)) {
        if (line.find("model name") != std::string::npos) {
            auto pos = line.find(':');
            if (pos != std::string::npos)
                return String(line.substr(pos + 2));
        }
    }
    return "Unknown";
#endif
}

uint64_t HardWareInfo::totalRamBytes()
{
#ifdef _WIN32
    MEMORYSTATUSEX ms{};
    ms.dwLength = sizeof(ms);
    GlobalMemoryStatusEx(&ms);
    return ms.ullTotalPhys;
#else
    long pages = sysconf(_SC_PHYS_PAGES);
    long psize = sysconf(_SC_PAGE_SIZE);
    return pages > 0 && psize > 0
        ? static_cast<uint64_t>(pages) * static_cast<uint64_t>(psize) : 0;
#endif
}

uint64_t HardWareInfo::availableRamBytes()
{
#ifdef _WIN32
    MEMORYSTATUSEX ms{};
    ms.dwLength = sizeof(ms);
    GlobalMemoryStatusEx(&ms);
    return ms.ullAvailPhys;
#else
    long avail = sysconf(_SC_AVPHYS_PAGES);
    long psize = sysconf(_SC_PAGE_SIZE);
    return avail > 0 && psize > 0
        ? static_cast<uint64_t>(avail) * static_cast<uint64_t>(psize) : 0;
#endif
}

uint64_t HardWareInfo::totalDiskBytes(const String& path)
{
    std::error_code ec;
    auto si = std::filesystem::space(
        std::filesystem::path(path.empty() ? "." : path.toStdString()), ec);
    return ec ? 0 : static_cast<uint64_t>(si.capacity);
}

uint64_t HardWareInfo::availableDiskBytes(const String& path)
{
    std::error_code ec;
    auto si = std::filesystem::space(
        std::filesystem::path(path.empty() ? "." : path.toStdString()), ec);
    return ec ? 0 : static_cast<uint64_t>(si.available);
}

} // namespace fw
