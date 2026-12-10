#pragma once

#include <FwCore/Export.h>
#include <functional>
#include <atomic>

namespace fw {

// BusyToDo manages a busy/idle state flag and an optional completion callback.
// Typical use: mark a background operation busy, then call finish() when done.
class FWCORE_EXPORT BusyToDo
{
public:
    using CompletionFunc = std::function<void()>;

    BusyToDo() = default;
    explicit BusyToDo(CompletionFunc onFinish);
    ~BusyToDo() = default;

    BusyToDo(const BusyToDo&) = delete;
    BusyToDo& operator=(const BusyToDo&) = delete;

    // Mark as busy. Returns false if already busy.
    bool start();

    // Mark as idle and invoke the completion callback if one was set.
    void finish();

    bool isBusy() const noexcept;

    // Replace the completion callback. Has no effect if currently busy.
    void setOnFinish(CompletionFunc fn);

private:
    std::atomic<bool> busy_{false};
    CompletionFunc    onFinish_;
};

} // namespace fw
