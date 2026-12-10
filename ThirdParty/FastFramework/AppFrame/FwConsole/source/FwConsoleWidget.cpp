// FwConsoleWidget.cpp — stub implementation.
// A full implementation would use QPlainTextEdit + QLineEdit inside a QWidget.
#include <FwConsole/FwConsoleWidget.h>
#include <memory>

namespace fw::appframe {

class FwConsoleWidget::Impl {};

FwConsoleWidget::FwConsoleWidget()  : impl_(std::make_unique<Impl>()) {}
FwConsoleWidget::~FwConsoleWidget() = default;

fw::String FwConsoleWidget::getCurrentInput()  const { return {}; }
void FwConsoleWidget::clearCurrentInput()            {}
void FwConsoleWidget::setCurrentInput(const fw::String&) {}
void FwConsoleWidget::addPrompt(const fw::String&)   {}
void FwConsoleWidget::clearPrompt()                  {}
void FwConsoleWidget::outputText(const fw::String&)  {}
void FwConsoleWidget::outputWarning(const fw::String&) {}
void FwConsoleWidget::outputError(const fw::String&) {}
void FwConsoleWidget::setCompletions(const std::vector<fw::String>&) {}
void FwConsoleWidget::clearCompletions()             {}
void FwConsoleWidget::clear()                        {}
bool FwConsoleWidget::isVisible() const              { return false; }
QWidget* FwConsoleWidget::nativeWidget() const       { return nullptr; }

} // namespace fw::appframe
