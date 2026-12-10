#pragma once

#include <FwCore/ConsoleViewInterface.h>
#include <vector>

// Forward-declare QWidget to avoid pulling in Qt headers when possible.
// The implementation file includes QtWidgets.
QT_FORWARD_DECLARE_CLASS(QWidget)
QT_FORWARD_DECLARE_CLASS(QPlainTextEdit)
QT_FORWARD_DECLARE_CLASS(QLineEdit)

namespace fw::appframe {

// Qt-based console widget implementing ConsoleViewInterface.
class FwConsoleWidget : public fw::ConsoleViewInterface
{
public:
    FwConsoleWidget();
    ~FwConsoleWidget() override;

    // ConsoleViewInterface
    fw::String getCurrentInput()  const override;
    void   clearCurrentInput()          override;
    void   setCurrentInput(const fw::String& t) override;
    void   addPrompt(const fw::String& prompt)  override;
    void   clearPrompt()                        override;
    void   outputText(const fw::String& text)   override;
    void   outputWarning(const fw::String& text) override;
    void   outputError(const fw::String& text)  override;
    void   setCompletions(const std::vector<fw::String>&) override;
    void   clearCompletions()                   override;
    void   clear()                              override;
    bool   isVisible() const                    override;

    // Returns the underlying QWidget for integration into the host window.
    // Returns nullptr until a Qt application is running.
    QWidget* nativeWidget() const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw::appframe
