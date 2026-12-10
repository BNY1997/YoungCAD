#include <FwCore/BehaviorCollector.h>
#include <FwCore/ConsoleEngine.h>
#include <chrono>
#include <atomic>
#include <shared_mutex>
#include <thread>
#include <vector>
#include <unordered_set>
#include <string>
#include <memory>
#include <algorithm>

namespace fw {

// ── BehaviorEvent::Impl ───────────────────────────────────────────────────────

class BehaviorEvent::Impl {
public:
    uint64_t  id       = 0;
    uint64_t  parentId = 0;
    uint32_t  depth    = 0;
    String    name;
    BehaviorCategory category = BehaviorCategory::Custom;
    Attributes attributes;
    std::chrono::system_clock::time_point startedAt;
    std::chrono::system_clock::time_point finishedAt;
    std::chrono::nanoseconds              duration{0};
};

BehaviorEvent::BehaviorEvent()  : impl_(std::make_unique<Impl>()) {}
BehaviorEvent::BehaviorEvent(const BehaviorEvent& o) : impl_(std::make_unique<Impl>(*o.impl_)) {}
BehaviorEvent& BehaviorEvent::operator=(const BehaviorEvent& o)
{
    if (this != &o) *impl_ = *o.impl_;
    return *this;
}
BehaviorEvent::~BehaviorEvent() = default;

uint64_t         BehaviorEvent::id()         const noexcept { return impl_->id; }
uint64_t         BehaviorEvent::parentId()   const noexcept { return impl_->parentId; }
uint32_t         BehaviorEvent::depth()      const noexcept { return impl_->depth; }
const String&    BehaviorEvent::name()       const noexcept { return impl_->name; }
BehaviorCategory BehaviorEvent::category()   const noexcept { return impl_->category; }
const BehaviorEvent::Attributes& BehaviorEvent::attributes() const noexcept
{ return impl_->attributes; }
std::chrono::system_clock::time_point BehaviorEvent::startedAt()  const noexcept
{ return impl_->startedAt; }
std::chrono::system_clock::time_point BehaviorEvent::finishedAt() const noexcept
{ return impl_->finishedAt; }
std::chrono::nanoseconds BehaviorEvent::duration() const noexcept { return impl_->duration; }

// ── ScopeStack (per-thread) ───────────────────────────────────────────────────

struct ScopeEntry { uint64_t id; uint32_t depth; };

struct ScopeStack {
    std::vector<ScopeEntry> stack;
};

static thread_local ScopeStack tl_scopeStack;

// ── BehaviorScope::Impl ───────────────────────────────────────────────────────

class BehaviorScope::Impl {
public:
    BehaviorCollector* collector = nullptr;
    BehaviorEvent      event;
    bool               active   = false;
    std::chrono::steady_clock::time_point startMono;
};

static std::atomic<uint64_t> s_nextId{1};

BehaviorScope::BehaviorScope(BehaviorCollector& collector,
                              const String& name,
                              BehaviorCategory category,
                              Attributes attributes)
    : impl_(std::make_unique<Impl>())
{
    if (!collector.isEnabled() ||
        !collector.isNameEnabled(name) ||
        !collector.isCategoryEnabled(category)) {
        return; // no-op scope
    }

    impl_->collector          = &collector;
    impl_->event.impl_->id    = s_nextId.fetch_add(1);
    impl_->event.impl_->name  = name;
    impl_->event.impl_->category   = category;
    impl_->event.impl_->attributes = std::move(attributes);

    auto& stack = tl_scopeStack.stack;
    if (!stack.empty()) {
        impl_->event.impl_->parentId = stack.back().id;
        impl_->event.impl_->depth    = stack.back().depth + 1;
    }
    stack.push_back({impl_->event.impl_->id, impl_->event.impl_->depth});

    impl_->event.impl_->startedAt = std::chrono::system_clock::now();
    impl_->startMono               = std::chrono::steady_clock::now();
    impl_->active                  = true;
}

BehaviorScope::BehaviorScope(BehaviorScope&& o) noexcept = default;
BehaviorScope& BehaviorScope::operator=(BehaviorScope&& o) noexcept = default;

BehaviorScope::~BehaviorScope() noexcept
{
    if (!impl_ || !impl_->active || !impl_->collector) return;
    impl_->active = false;

    auto endMono = std::chrono::steady_clock::now();
    impl_->event.impl_->finishedAt = std::chrono::system_clock::now();
    impl_->event.impl_->duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(endMono - impl_->startMono);

    // Pop from thread stack
    auto& stack = tl_scopeStack.stack;
    for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
        if (it->id == impl_->event.impl_->id) {
            stack.erase((it + 1).base());
            break;
        }
    }

    impl_->collector->dispatchEvent(impl_->event);
}

uint64_t BehaviorScope::id()     const noexcept
{ return impl_ ? impl_->event.impl_->id : 0; }
bool     BehaviorScope::active() const noexcept
{ return impl_ && impl_->active; }

void BehaviorScope::setAttribute(const String& key, const String& value)
{
    if (!impl_ || !impl_->active || key.empty()) return;
    auto& attrs = impl_->event.impl_->attributes;
    for (auto& kv : attrs) {
        if (kv.first == key) { kv.second = value; return; }
    }
    attrs.emplace_back(key, value);
}

// ── BehaviorCollector::Impl ───────────────────────────────────────────────────

class BehaviorCollector::Impl {
public:
    std::atomic<bool>          enabled{true};
    mutable std::shared_mutex  mutex;
    std::vector<std::unique_ptr<IBehaviorSink>> sinks;
    std::unordered_set<std::string> disabledNames;
    uint8_t disabledCategories = 0; // bitmask
};

BehaviorCollector::BehaviorCollector()  : impl_(std::make_unique<Impl>()) {}
BehaviorCollector::~BehaviorCollector() = default;

BehaviorCollector& BehaviorCollector::instance()
{
    static BehaviorCollector inst;
    return inst;
}

BehaviorScope BehaviorCollector::scope(const String& name,
                                        BehaviorCategory category,
                                        BehaviorScope::Attributes attributes)
{
    return BehaviorScope(*this, name, category, std::move(attributes));
}

void BehaviorCollector::registerSink(std::unique_ptr<IBehaviorSink> sink)
{
    if (!sink) return;
    std::unique_lock lock(impl_->mutex);
    impl_->sinks.push_back(std::move(sink));
}

void BehaviorCollector::unregisterSink(IBehaviorSink* sink)
{
    std::unique_lock lock(impl_->mutex);
    impl_->sinks.erase(
        std::remove_if(impl_->sinks.begin(), impl_->sinks.end(),
                       [sink](const auto& s){ return s.get() == sink; }),
        impl_->sinks.end());
}

void BehaviorCollector::setEnabled(bool v)      { impl_->enabled.store(v); }
bool BehaviorCollector::isEnabled() const noexcept { return impl_->enabled.load(); }

void BehaviorCollector::disableName(const String& n)
{
    std::unique_lock lock(impl_->mutex);
    impl_->disabledNames.insert(n.toStdString());
}
void BehaviorCollector::enableName(const String& n)
{
    std::unique_lock lock(impl_->mutex);
    impl_->disabledNames.erase(n.toStdString());
}
bool BehaviorCollector::isNameEnabled(const String& n) const noexcept
{
    std::shared_lock lock(impl_->mutex);
    return impl_->disabledNames.find(n.toStdString()) == impl_->disabledNames.end();
}

void BehaviorCollector::disableCategory(BehaviorCategory c)
{
    impl_->disabledCategories |= (1u << static_cast<uint8_t>(c));
}
void BehaviorCollector::enableCategory(BehaviorCategory c)
{
    impl_->disabledCategories &= ~(1u << static_cast<uint8_t>(c));
}
bool BehaviorCollector::isCategoryEnabled(BehaviorCategory c) const noexcept
{
    return !(impl_->disabledCategories & (1u << static_cast<uint8_t>(c)));
}

void BehaviorCollector::dispatchEvent(const BehaviorEvent& event) noexcept
{
    std::shared_lock lock(impl_->mutex);
    for (const auto& s : impl_->sinks) {
        try { s->onBehavior(event); } catch (...) {}
    }
}

} // namespace fw
