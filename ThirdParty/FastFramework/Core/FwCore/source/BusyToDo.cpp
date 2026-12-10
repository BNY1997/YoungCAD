#include <FwCore/BusyToDo.h>

namespace fw {

BusyToDo::BusyToDo(CompletionFunc onFinish)
    : onFinish_(std::move(onFinish))
{}

bool BusyToDo::start()
{
    bool expected = false;
    return busy_.compare_exchange_strong(expected, true);
}

void BusyToDo::finish()
{
    bool expected = true;
    if (busy_.compare_exchange_strong(expected, false)) {
        if (onFinish_) onFinish_();
    }
}

bool BusyToDo::isBusy() const noexcept { return busy_.load(); }

void BusyToDo::setOnFinish(CompletionFunc fn)
{
    if (!isBusy()) onFinish_ = std::move(fn);
}

} // namespace fw
