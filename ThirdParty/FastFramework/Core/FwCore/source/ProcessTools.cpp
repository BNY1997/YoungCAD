#include <FwCore/ProcessTools.h>
#include <filesystem>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#endif

namespace fw {

namespace fs = std::filesystem;

PathObject ProcessTools::executablePath()
{
#ifdef _WIN32
    char buf[MAX_PATH] = {};
    GetModuleFileNameA(nullptr, buf, sizeof(buf));
    return PathObject(String(buf));
#else
    char buf[4096] = {};
    ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    return PathObject(String(len > 0 ? buf : ""));
#endif
}

PathObject ProcessTools::executableDirectory()
{
    return executablePath().parent();
}

PathObject ProcessTools::currentDirectory()
{
    return PathObject(String(fs::current_path().string()));
}

bool ProcessTools::setCurrentDirectory(const PathObject& path)
{
    std::error_code ec;
    fs::current_path(fs::path(path.path().toStdString()), ec);
    return !ec;
}

uint32_t ProcessTools::currentPid()
{
#ifdef _WIN32
    return static_cast<uint32_t>(GetCurrentProcessId());
#else
    return static_cast<uint32_t>(getpid());
#endif
}

uint32_t ProcessTools::launch(const PathObject& exe,
                               const CmdArguments& /*args*/,
                               const PathObject& /*workingDir*/)
{
    // Minimal implementation; full version would pass args and working dir.
#ifdef _WIN32
    STARTUPINFOA si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof(si);
    std::string cmd = exe.path().toStdString();
    if (CreateProcessA(cmd.c_str(), nullptr, nullptr, nullptr, FALSE,
                       0, nullptr, nullptr, &si, &pi)) {
        uint32_t pid = static_cast<uint32_t>(pi.dwProcessId);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return pid;
    }
    return 0;
#else
    pid_t pid = fork();
    if (pid == 0) {
        const char* path = exe.path().c_str();
        execlp(path, path, nullptr);
        _exit(1);
    }
    return pid > 0 ? static_cast<uint32_t>(pid) : 0;
#endif
}

bool ProcessTools::isRunning(uint32_t pid)
{
#ifdef _WIN32
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return false;
    DWORD code;
    bool alive = GetExitCodeProcess(h, &code) && code == STILL_ACTIVE;
    CloseHandle(h);
    return alive;
#else
    return kill(static_cast<pid_t>(pid), 0) == 0;
#endif
}

CmdArguments ProcessTools::commandLineArgs()
{
    // On Windows, parse GetCommandLineA; on others return empty.
#ifdef _WIN32
    int argc;
    LPWSTR* wargv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::vector<String> args;
    args.reserve(argc);
    for (int i = 0; i < argc; ++i) {
        char buf[4096] = {};
        WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, buf, sizeof(buf), nullptr, nullptr);
        args.emplace_back(buf);
    }
    LocalFree(wargv);
    return CmdArguments(args);
#else
    return CmdArguments{};
#endif
}

} // namespace fw
