#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/ConsoleViewInterface.h>
#include <FwCore/ConsoleSessionBase.h>
#include <memory>

namespace fw {

// Central console engine.
// Manages the active console session, routes output, and writes log files.
class FWCORE_EXPORT ConsoleEngine
{
public:
    static ConsoleEngine& instance();

    // ── Lifecycle ────────────────────────────────────────────────────────────
    void start();
    void stop();
    bool isRunning() const noexcept;

    // ── View binding ─────────────────────────────────────────────────────────
    void setConsoleView(ConsoleViewInterface* view);
    ConsoleViewInterface* consoleView() const noexcept;

    // ── Session management ───────────────────────────────────────────────────
    void setActiveSession(ConsoleSessionBase* session);
    ConsoleSessionBase* activeSession() const noexcept;
    void clearActiveSession();

    // ── Command dispatch ─────────────────────────────────────────────────────
    // Parse and execute the given command text through CommandSetManager.
    bool execute(const String& commandText);

    // ── Output ───────────────────────────────────────────────────────────────
    void outputText(const String& text);
    void outputWarning(const String& text);
    void outputError(const String& text);

    // ── Logging ──────────────────────────────────────────────────────────────
    // Write a line to the log file (uses spdlog internally).
    void writeTextToLogFile(const String& text);
    void setLogFilePath(const String& path);
    bool isLogFileEnabled() const noexcept;
    void setLogFileEnabled(bool enabled);

private:
    ConsoleEngine();
    ~ConsoleEngine();

    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw

#include <FwCore/TemplateInc/ConsoleEngineImpl.h>
