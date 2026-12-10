#pragma once

#include <FwCore/Export.h>
#include <functional>

namespace fw {

// RAII guard that calls a constructor function on creation
// and a destructor function on destruction.
// Used by BehaviorScope and other lifetime-scoped helpers.
class FWCORE_EXPORT RaiiGuard
{
public:
    using Func = std::function<void()>;

    // Calls constructFun immediately on construction.
    RaiiGuard(Func constructFun, Func destructFun);

    // Does not call anything on construction (lazy entry).
    explicit RaiiGuard(Func destructFun);

    ~RaiiGuard() noexcept;

    RaiiGuard(const RaiiGuard&) = delete;
    RaiiGuard& operator=(const RaiiGuard&) = delete;

    // Allow move; moved-from object becomes inactive.
    RaiiGuard(RaiiGuard&& other) noexcept;
    RaiiGuard& operator=(RaiiGuard&& other) noexcept;

    // Explicitly invoke the construct callback.
    void callConstructFun();

    // Explicitly invoke the destruct callback (also called by destructor).
    void callDestructFun() noexcept;

    bool isActive() const noexcept { return active_; }

private:
    Func constructFun_;
    Func destructFun_;
    bool active_ = false;
};

} // namespace fw
