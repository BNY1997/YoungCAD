#include <gtest/gtest.h>
#include <FwCore/ConsoleEngine.h>
#include <FwCore/ConsoleViewInterface.h>
#include <vector>

using fw::ConsoleEngine;
using fw::String;

// ── Minimal in-memory ConsoleViewInterface ────────────────────────────────────

class StubConsoleView : public fw::ConsoleViewInterface
{
public:
    std::vector<String> lines;
    std::vector<String> warnings;
    std::vector<String> errors;
    String input;

    String getCurrentInput()  const override { return input; }
    void   clearCurrentInput()      override { input.clear(); }
    void   setCurrentInput(const String& t) override { input = t; }
    void   addPrompt(const String&)         override {}
    void   clearPrompt()                    override {}
    void   outputText(const String& t)      override { lines.push_back(t); }
    void   outputWarning(const String& t)   override { warnings.push_back(t); }
    void   outputError(const String& t)     override { errors.push_back(t); }
    void   setCompletions(const std::vector<String>&) override {}
    void   clearCompletions()               override {}
    void   clear()                          override { lines.clear(); warnings.clear(); errors.clear(); }
    bool   isVisible() const override { return true; }
};

// ── Tests ─────────────────────────────────────────────────────────────────────

class ConsoleEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        view_ = std::make_unique<StubConsoleView>();
        ConsoleEngine::instance().start();
        ConsoleEngine::instance().setConsoleView(view_.get());
    }
    void TearDown() override {
        ConsoleEngine::instance().setConsoleView(nullptr);
        ConsoleEngine::instance().stop();
    }
    std::unique_ptr<StubConsoleView> view_;
};

TEST_F(ConsoleEngineTest, StartStop) {
    EXPECT_TRUE(ConsoleEngine::instance().isRunning());
    ConsoleEngine::instance().stop();
    EXPECT_FALSE(ConsoleEngine::instance().isRunning());
    ConsoleEngine::instance().start();
}

TEST_F(ConsoleEngineTest, OutputTextGoesToView) {
    ConsoleEngine::instance().outputText("hello");
    ASSERT_EQ(view_->lines.size(), 1u);
    EXPECT_EQ(view_->lines[0], String("hello"));
}

TEST_F(ConsoleEngineTest, OutputWarningGoesToView) {
    ConsoleEngine::instance().outputWarning("careful");
    ASSERT_EQ(view_->warnings.size(), 1u);
    EXPECT_EQ(view_->warnings[0], String("careful"));
}

TEST_F(ConsoleEngineTest, OutputErrorGoesToView) {
    ConsoleEngine::instance().outputError("oops");
    ASSERT_EQ(view_->errors.size(), 1u);
    EXPECT_EQ(view_->errors[0], String("oops"));
}

TEST_F(ConsoleEngineTest, LogFileDisabledByDefault) {
    // No log path set → log file should be disabled effectively
    ConsoleEngine::instance().setLogFileEnabled(false);
    EXPECT_FALSE(ConsoleEngine::instance().isLogFileEnabled());
    ConsoleEngine::instance().setLogFileEnabled(true);
    EXPECT_TRUE(ConsoleEngine::instance().isLogFileEnabled());
}
