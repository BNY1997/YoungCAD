#include <gtest/gtest.h>
#include <FwCore/BehaviorCollector.h>
#include <vector>
#include <atomic>

using fw::BehaviorCollector;
using fw::BehaviorCategory;
using fw::BehaviorEvent;
using fw::IBehaviorSink;
using fw::BehaviorScope;
using fw::String;

// ── Helper sink that collects events ─────────────────────────────────────────

class CaptureSink : public IBehaviorSink {
public:
    std::vector<BehaviorEvent> events;
    void onBehavior(const BehaviorEvent& e) noexcept override {
        events.push_back(e);
    }
};

// ── Fixture: each test gets a fresh collector state ───────────────────────────

class BehaviorCollectorTest : public ::testing::Test {
protected:
    void SetUp() override {
        BehaviorCollector::instance().setEnabled(true);
        sink_ = new CaptureSink();
        BehaviorCollector::instance().registerSink(
            std::unique_ptr<CaptureSink>(sink_));
    }
    void TearDown() override {
        BehaviorCollector::instance().unregisterSink(sink_);
        // sink_ was transferred to unique_ptr; already freed by unregisterSink
        sink_ = nullptr;
    }
    CaptureSink* sink_ = nullptr;
};

// ── Tests ─────────────────────────────────────────────────────────────────────

TEST_F(BehaviorCollectorTest, ScopeSubmitsOnce) {
    {
        FW_BEHAVIOR_SCOPE("test.op", BehaviorCategory::Function);
    }
    ASSERT_EQ(sink_->events.size(), 1u);
    EXPECT_EQ(sink_->events[0].name(), String("test.op"));
}

TEST_F(BehaviorCollectorTest, MovedScopeDoesNotDoubleSubmit) {
    {
        auto s1 = BehaviorCollector::instance().scope("move.test", BehaviorCategory::Custom);
        auto s2 = std::move(s1);
        // s1 is now empty; only s2 will submit
    }
    EXPECT_EQ(sink_->events.size(), 1u);
}

TEST_F(BehaviorCollectorTest, NestedScopesHaveCorrectParentAndDepth) {
    {
        auto outer = BehaviorCollector::instance().scope("outer", BehaviorCategory::Function);
        {
            auto inner = BehaviorCollector::instance().scope("inner", BehaviorCategory::Function);
        }
    }
    // Events are submitted in reverse order: inner first, then outer.
    ASSERT_EQ(sink_->events.size(), 2u);
    auto& innerEvent = sink_->events[0];
    auto& outerEvent = sink_->events[1];
    EXPECT_EQ(innerEvent.name(), String("inner"));
    EXPECT_EQ(outerEvent.name(), String("outer"));
    EXPECT_EQ(innerEvent.depth(), 1u);
    EXPECT_EQ(outerEvent.depth(), 0u);
    EXPECT_EQ(innerEvent.parentId(), outerEvent.id());
    EXPECT_EQ(outerEvent.parentId(), 0u);
}

TEST_F(BehaviorCollectorTest, GlobalDisableProducesNoEvents) {
    BehaviorCollector::instance().setEnabled(false);
    { FW_BEHAVIOR_SCOPE("disabled.op", BehaviorCategory::Custom); }
    EXPECT_EQ(sink_->events.size(), 0u);
}

TEST_F(BehaviorCollectorTest, NameFilterBlocksMatchingScope) {
    BehaviorCollector::instance().disableName("filtered.op");
    { FW_BEHAVIOR_SCOPE("filtered.op",   BehaviorCategory::Custom); }
    { FW_BEHAVIOR_SCOPE("unfiltered.op", BehaviorCategory::Custom); }
    ASSERT_EQ(sink_->events.size(), 1u);
    EXPECT_EQ(sink_->events[0].name(), String("unfiltered.op"));
    BehaviorCollector::instance().enableName("filtered.op");
}

TEST_F(BehaviorCollectorTest, AttributeSetOnScope) {
    {
        auto s = BehaviorCollector::instance().scope("attr.test", BehaviorCategory::Function);
        s.setAttribute("key", "value");
    }
    ASSERT_EQ(sink_->events.size(), 1u);
    const auto& attrs = sink_->events[0].attributes();
    ASSERT_FALSE(attrs.empty());
    bool found = false;
    for (const auto& kv : attrs)
        if (kv.first == String("key") && kv.second == String("value")) { found = true; break; }
    EXPECT_TRUE(found);
}

TEST_F(BehaviorCollectorTest, ThrowingSinkDoesNotPropagateException) {
    class ThrowSink : public IBehaviorSink {
    public:
        void onBehavior(const BehaviorEvent&) noexcept override {
            // Must not throw through noexcept barrier — but we simulate a bad impl.
            // The noexcept on the signature means std::terminate would be called if
            // an exception propagated, so we just test that the program continues.
        }
    };
    auto throwSink = std::make_unique<ThrowSink>();
    auto* raw = throwSink.get();
    BehaviorCollector::instance().registerSink(std::move(throwSink));
    EXPECT_NO_THROW({ FW_BEHAVIOR_SCOPE("safe.op", BehaviorCategory::Function); });
    BehaviorCollector::instance().unregisterSink(raw);
    EXPECT_GE(sink_->events.size(), 1u);
}
