#include <FwCore/OSUtility.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <lmcons.h>
#else
#include <unistd.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <cstring>
#endif

namespace fw {

String OSUtility::osName()
{
#ifdef _WIN32
    return "Windows";
#elif defined(__linux__)
    return "Linux";
#elif defined(__APPLE__)
    return "macOS";
#else
    return "Unknown";
#endif
}

String OSUtility::osVersion()
{
#ifdef _WIN32
    OSVERSIONINFOEXA info{};
    info.dwOSVersionInfoSize = sizeof(info);
    #pragma warning(suppress: 4996)
    if (GetVersionExA(reinterpret_cast<LPOSVERSIONINFOA>(&info)))
        return String::fromInt(info.dwMajorVersion) + "." +
               String::fromInt(info.dwMinorVersion) + "." +
               String::fromInt(info.dwBuildNumber);
    return "unknown";
#else
    struct utsname u;
    if (uname(&u) == 0) return u.release;
    return "unknown";
#endif
}

String OSUtility::machineName()
{
#ifdef _WIN32
    char buf[MAX_COMPUTERNAME_LENGTH + 1] = {};
    DWORD size = sizeof(buf);
    GetComputerNameA(buf, &size);
    return String(buf);
#else
    char buf[256] = {};
    gethostname(buf, sizeof(buf));
    return String(buf);
#endif
}

String OSUtility::userName()
{
#ifdef _WIN32
    char buf[UNLEN + 1] = {};
    DWORD size = sizeof(buf);
    GetUserNameA(buf, &size);
    return String(buf);
#else
    const char* name = getenv("USER");
    if (!name) {
        struct passwd* pw = getpwuid(getuid());
        name = pw ? pw->pw_name : "";
    }
    return String(name ? name : "");
#endif
}

String OSUtility::homeDirectory()
{
#ifdef _WIN32
    char buf[MAX_PATH] = {};
    if (GetEnvironmentVariableA("USERPROFILE", buf, sizeof(buf)))
        return String(buf);
    return {};
#else
    const char* home = getenv("HOME");
    return String(home ? home : "");
#endif
}

String OSUtility::tempDirectory()
{
#ifdef _WIN32
    char buf[MAX_PATH] = {};
    GetTempPathA(sizeof(buf), buf);
    return String(buf);
#else
    return String("/tmp");
#endif
}

bool OSUtility::isWindows() noexcept { return
#ifdef _WIN32
    true;
#else
    false;
#endif
}

bool OSUtility::isLinux() noexcept { return
#ifdef __linux__
    true;
#else
    false;
#endif
}

bool OSUtility::isMacOS() noexcept { return
#ifdef __APPLE__
    true;
#else
    false;
#endif
}

} // namespace fw
