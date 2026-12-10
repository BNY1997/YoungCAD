#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/RaiiGuard.h>
#include <chrono>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <utility>
#include <memory>

namespace fw {

// ── Category ─────────────────────────────────────────────────────────────────

enum class FWCORE_EXPORT BehaviorCategory : uint8_t
{
    Command  = 0, // Command execution via CommandSetManager
    Function = 1, // Upper-layer feature operation
    Profile  = 2, // Duration-significant process
    Custom   = 3, // Other / user-defined
};

// ── BehaviorEvent ─────────────────────────────────────────────────────────────

// Immutable record of a completed behavior scope.
class FWCORE_EXPORT BehaviorEvent
{
public:
    BehaviorEvent();
    BehaviorEvent(const BehaviorEvent& other);
    BehaviorEvent& operator=(const BehaviorEvent& other);
    ~BehaviorEvent();

    uint64_t id()         const noexcept;
    uint64_t parentId()   const noexcept;
    uint32_t depth()      const noexcept;
    const String& name()  const noexcept;
    BehaviorCategory category() const noexcept;

    using Attributes = std::vector<std::pair<String, String>>;
    const Attributes& attributes() const noexcept;

    std::chrono::system_clock::time_point startedAt()  const noexcept;
    std::chrono::system_clock::time_point finishedAt() const noexcept;
    std::chrono::nanoseconds              duration()   const noexcept;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;

    friend class BehaviorScope;
};

// ── IBehaviorSink ─────────────────────────────────────────────────────────────

class FWCORE_EXPORT IBehaviorSink
{
public:
    virtual ~IBehaviorSink() = default;
    virtual void onBehavior(const BehaviorEvent& event) noexcept = 0;
};

// ── BehaviorScope ─────────────────────────────────────────────────────────────

class BehaviorCollector;

// RAII scope that records a behavior event when it goes out of scope.
class FWCORE_EXPORT BehaviorScope
{
public:
    using Attributes = BehaviorEvent::Attributes;

    BehaviorScope(BehaviorCollector& collector,
                  const String& name,
                  BehaviorCategory category,
                  Attributes attributes = {});

    BehaviorScope(BehaviorScope&& other) noexcept;
    BehaviorScope& operator=(BehaviorScope&& other) noexcept;
    ~BehaviorScope() noexcept;

    BehaviorScope(const BehaviorScope&) = delete;
    BehaviorScope& operator=(const BehaviorScope&) = delete;

    uint64_t id()     const noexcept;
    bool     active() const noexcept;

    // Add or overwrite an attribute. Key must not be empty.
    void setAttribute(const String& key, const String& value);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

// ── BehaviorCollector ─────────────────────────────────────────────────────────

class FWCORE_EXPORT BehaviorCollector
{
public:
    static BehaviorCollector& instance();

    // Create an active scope. Returns a no-op scope if disabled or filtered.
    BehaviorScope scope(const String& name,
                        BehaviorCategory category,
                        BehaviorScope::Attributes attributes = {});

    // Sink management (thread-safe).
    void registerSink(std::unique_ptr<IBehaviorSink> sink);
    void unregisterSink(IBehaviorSink* sink);

    // Global on/off switch.
    void setEnabled(bool enabled);
    bool isEnabled() const noexcept;

    // Per-name and per-category filters.
    void disableName(const String& name);
    void enableName(const String& name);
    void disableCategory(BehaviorCategory category);
    void enableCategory(BehaviorCategory category);

    bool isNameEnabled(const String& name)    const noexcept;
    bool isCategoryEnabled(BehaviorCategory)  const noexcept;

private:
    BehaviorCollector();
    ~BehaviorCollector();

    class Impl;
    std::unique_ptr<Impl> impl_;

    friend class BehaviorScope;
    // Internal: dispatch a completed event to all registered sinks.
    void dispatchEvent(const BehaviorEvent& event) noexcept;
};

} // namespace fw

// ── Convenience macros ────────────────────────────────────────────────────────

// Two-level macro expansion to ensure __COUNTER__ expands correctly.
#define FW_BEHAVIOR_SCOPE_IMPL(name, category, counter) \
    auto FW_behavior_scope_##counter =                  \
        ::fw::BehaviorCollector::instance().scope(      \
            (name), (category))

#define FW_BEHAVIOR_SCOPE(name, category) \
    FW_BEHAVIOR_SCOPE_IMPL(name, category, __COUNTER__)

#define FW_BEHAVIOR_SCOPE_WITH_ATTRS_IMPL(name, category, attrs, counter) \
    auto FW_behavior_scope_##counter =                                     \
        ::fw::BehaviorCollector::instance().scope(                         \
            (name), (category), (attrs))

#define FW_BEHAVIOR_SCOPE_WITH_ATTRS(name, category, attrs) \
    FW_BEHAVIOR_SCOPE_WITH_ATTRS_IMPL(name, category, attrs, __COUNTER__)
