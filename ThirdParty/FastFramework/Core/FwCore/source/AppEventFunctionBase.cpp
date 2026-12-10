#include <FwCore/AppEventFunctionBase.h>

namespace fw {

NotifyPostDoingFunction::NotifyPostDoingFunction(NotifyFunc fn)
    : fn_(std::move(fn))
{}

void NotifyPostDoingFunction::run()
{
    if (fn_) fn_();
}

} // namespace fw
