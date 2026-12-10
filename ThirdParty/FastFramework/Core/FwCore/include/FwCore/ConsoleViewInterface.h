#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <vector>

namespace fw {

// Interface for a console input/output widget.
// Implemented by the UI layer (AppFrame). Core interacts with it via this interface.
class FWCORE_EXPORT ConsoleViewInterface
{
public:
    virtual ~ConsoleViewInterface() = default;

    // Input line management
    virtual String getCurrentInput()  const = 0;
    virtual void   clearCurrentInput()      = 0;
    virtual void   setCurrentInput(const String& text) = 0;

    // Prompt display
    virtual void addPrompt(const String& prompt) = 0;
    virtual void clearPrompt() = 0;

    // Output text to the console view.
    virtual void outputText(const String& text)        = 0;
    virtual void outputWarning(const String& text)     = 0;
    virtual void outputError(const String& text)       = 0;

    // Auto-completion hints shown in the input area.
    virtual void setCompletions(const std::vector<String>& completions) = 0;
    virtual void clearCompletions() = 0;

    virtual void clear() = 0;
    virtual bool isVisible() const = 0;
};

} // namespace fw
