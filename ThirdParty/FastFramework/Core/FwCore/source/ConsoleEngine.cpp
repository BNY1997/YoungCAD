#include <FwCore/ConsoleEngine.h>
#include <FwCore/CommandSet.h>
#include <iostream>
#include <fstream>
#include <mutex>
#include <ctime>

// spdlog is a private detail; include from Detail3rd path.
// For the stub build we fall back to std::ofstream if spdlog is unavailable.

namespace fw {

class ConsoleEngine::Impl {
public:
    ConsoleViewInterface* view       = nullptr;
    ConsoleSessionBase*   session    = nullptr;
    bool                  running    = false;
    bool                  logEnabled = true;
    std::string           logPath;
    std::ofstream         logFile;
    std::mutex            logMutex;
};

ConsoleEngine::ConsoleEngine()  : impl_(std::make_unique<Impl>()) {}
ConsoleEngine::~ConsoleEngine() { stop(); }

ConsoleEngine& ConsoleEngine::instance()
{
    static ConsoleEngine inst;
    return inst;
}

void ConsoleEngine::start()  { impl_->running = true; }
void ConsoleEngine::stop()   { impl_->running = false; }
bool ConsoleEngine::isRunning() const noexcept { return impl_->running; }

void ConsoleEngine::setConsoleView(ConsoleViewInterface* v) { impl_->view = v; }
ConsoleViewInterface* ConsoleEngine::consoleView() const noexcept { return impl_->view; }

void ConsoleEngine::setActiveSession(ConsoleSessionBase* s) { impl_->session = s; }
ConsoleSessionBase* ConsoleEngine::activeSession() const noexcept { return impl_->session; }
void ConsoleEngine::clearActiveSession() { impl_->session = nullptr; }

bool ConsoleEngine::execute(const String& commandText)
{
    String domain, command;
    bool transparent = false;
    std::vector<String> params;
    if (!CommandBuilder::parseCommand(commandText, domain, command, transparent, params))
        return false;
    String param = params.empty() ? String{} : String::join(params, "|");
    return CommandSetManager::instance().fire(
        domain, command, param, CommandDriveMode::CommandLine);
}

void ConsoleEngine::outputText(const String& text)
{
    if (impl_->view) impl_->view->outputText(text);
    writeTextToLogFile(text);
}

void ConsoleEngine::outputWarning(const String& text)
{
    if (impl_->view) impl_->view->outputWarning(text);
    writeTextToLogFile("[WARNING] " + text);
}

void ConsoleEngine::outputError(const String& text)
{
    if (impl_->view) impl_->view->outputError(text);
    writeTextToLogFile("[ERROR] " + text);
}

void ConsoleEngine::writeTextToLogFile(const String& text)
{
    if (!impl_->logEnabled || impl_->logPath.empty()) return;
    std::lock_guard<std::mutex> lock(impl_->logMutex);
    if (!impl_->logFile.is_open())
        impl_->logFile.open(impl_->logPath, std::ios::app);
    if (impl_->logFile.is_open())
        impl_->logFile << text.toStdString() << "\n";
}

void ConsoleEngine::setLogFilePath(const String& path)
{
    std::lock_guard<std::mutex> lock(impl_->logMutex);
    impl_->logPath = path.toStdString();
    if (impl_->logFile.is_open()) impl_->logFile.close();
}

bool ConsoleEngine::isLogFileEnabled() const noexcept { return impl_->logEnabled; }
void ConsoleEngine::setLogFileEnabled(bool v)          { impl_->logEnabled = v; }

} // namespace fw
