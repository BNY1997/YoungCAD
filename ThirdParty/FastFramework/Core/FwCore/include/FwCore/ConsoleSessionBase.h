#pragma once

#include <FwCore/Export.h>
#include <FwCore/ConsoleDefinition.h>
#include <FwCore/ConsoleViewInterface.h>

namespace fw {

// Base class for entities that participate in a console session.
// A session represents an interactive console context where one "owner" at
// a time reads input from the console view.
class FWCORE_EXPORT ConsoleSessionBase
{
public:
    virtual ~ConsoleSessionBase() = default;

    // Called when this session ends (another session takes over or console closes).
    virtual void onSessionFinished() {}

    // Called when a user action occurs in the console view.
    // Implementations handle Enter, Escape, Space, etc.
    virtual void onConsoleAction(ConsoleActionType actionType) = 0;

    // Request the console session for this object.
    // After this call, console actions are routed to this session.
    void requestConsoleSession();

    // Release the console session held by this object.
    void endConsoleSession();

    // Returns true if this session is currently the active one.
    bool hasConsoleSession() const noexcept;

    // The view interface associated with this session (may be null).
    ConsoleViewInterface* consoleView() const noexcept;
    void setConsoleView(ConsoleViewInterface* view) noexcept;

private:
    ConsoleViewInterface* view_      = nullptr;
    bool                  hasSession_ = false;
};

} // namespace fw
