#pragma once

#include <FwCore/Export.h>
#include <functional>
#include <memory>

namespace fw {

// Abstract base for event functions posted through the application event loop.
// Derive and implement run() to define the action.
class FWCORE_EXPORT AppEventFunctionBase
{
public:
    virtual ~AppEventFunctionBase() = default;
    virtual void run() = 0;
};

// A concrete AppEventFunctionBase that posts data-change notifications.
// Used by DataCenter::postNotify() to dispatch notifications asynchronously.
class FWCORE_EXPORT NotifyPostDoingFunction : public AppEventFunctionBase
{
public:
    using NotifyFunc = std::function<void()>;

    explicit NotifyPostDoingFunction(NotifyFunc fn);
    void run() override;

private:
    NotifyFunc fn_;
};

} // namespace fw

#include <functional>
