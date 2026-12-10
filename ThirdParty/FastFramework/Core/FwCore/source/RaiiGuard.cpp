#include <FwCore/RaiiGuard.h>

namespace fw {

RaiiGuard::RaiiGuard(Func constructFun, Func destructFun)
    : constructFun_(std::move(constructFun))
    , destructFun_(std::move(destructFun))
    , active_(true)
{
    if (constructFun_) constructFun_();
}

RaiiGuard::RaiiGuard(Func destructFun)
    : destructFun_(std::move(destructFun))
    , active_(true)
{}

RaiiGuard::~RaiiGuard() noexcept
{
    callDestructFun();
}

RaiiGuard::RaiiGuard(RaiiGuard&& other) noexcept
    : constructFun_(std::move(other.constructFun_))
    , destructFun_(std::move(other.destructFun_))
    , active_(other.active_)
{
    other.active_ = false;
}

RaiiGuard& RaiiGuard::operator=(RaiiGuard&& other) noexcept
{
    if (this != &other) {
        callDestructFun();
        constructFun_ = std::move(other.constructFun_);
        destructFun_  = std::move(other.destructFun_);
        active_       = other.active_;
        other.active_ = false;
    }
    return *this;
}

void RaiiGuard::callConstructFun()
{
    if (constructFun_) constructFun_();
}

void RaiiGuard::callDestructFun() noexcept
{
    if (active_ && destructFun_) {
        active_ = false;
        destructFun_();
    }
}

} // namespace fw
