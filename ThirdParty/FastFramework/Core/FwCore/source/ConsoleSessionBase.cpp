#include <FwCore/ConsoleSessionBase.h>
#include <FwCore/ConsoleEngine.h>

namespace fw {

void ConsoleSessionBase::requestConsoleSession()
{
    ConsoleEngine::instance().setActiveSession(this);
    hasSession_ = true;
}

void ConsoleSessionBase::endConsoleSession()
{
    if (hasSession_) {
        ConsoleEngine::instance().clearActiveSession();
        hasSession_ = false;
    }
}

bool ConsoleSessionBase::hasConsoleSession() const noexcept { return hasSession_; }

ConsoleViewInterface* ConsoleSessionBase::consoleView() const noexcept { return view_; }
void ConsoleSessionBase::setConsoleView(ConsoleViewInterface* view) noexcept { view_ = view; }

} // namespace fw
