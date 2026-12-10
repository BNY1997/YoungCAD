#include <FwCore/DataNotification.h>

namespace fw {

DataNodeNotifyObserver::ReceivalType DataNodeNotifyObserver::receivalType() const noexcept
{
    return ReceivalType::Both;
}

DataNodeNotifyGuard::DataNodeNotifyGuard(bool deferPost)
    : deferPost_(deferPost)
{
    // DataCenter::instance().beginBatchNotify();
    // if (deferPost_) DataCenter::instance().beginBatchPostNotify();
}

DataNodeNotifyGuard::~DataNodeNotifyGuard() noexcept
{
    // DataCenter::instance().endBatchNotify();
    // if (deferPost_) DataCenter::instance().endBatchPostNotify();
}

} // namespace fw
