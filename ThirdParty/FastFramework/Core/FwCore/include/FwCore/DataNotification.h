#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <memory>

namespace fw {

class DataNodeBase;

// Opaque user data attached to a notification.
class FWCORE_EXPORT NotifyUserData
{
public:
    NotifyUserData() = default;
    virtual ~NotifyUserData() = default;
};

// A single notification item describing what changed.
struct FWCORE_EXPORT NotifyItem
{
    DataNodeBase* node   = nullptr;
    String        action;
    std::shared_ptr<NotifyUserData> userData;
};

// Observer that receives data-node notifications.
// Register with DataCenter::addObserver().
class FWCORE_EXPORT DataNodeNotifyObserver
{
public:
    enum class ReceivalType { Synchronous, Asynchronous, Both };

    virtual ~DataNodeNotifyObserver() = default;

    virtual void onNotify(const NotifyItem& item) = 0;

    // Determines whether this observer handles synchronous, asynchronous,
    // or both delivery modes.
    virtual ReceivalType receivalType() const noexcept;
};

// RAII guard that batches data-center notifications.
// While a guard is alive, outgoing notifications are queued.
// On destruction all queued notifications are flushed.
class FWCORE_EXPORT DataNodeNotifyGuard
{
public:
    explicit DataNodeNotifyGuard(bool deferPost = true);
    ~DataNodeNotifyGuard() noexcept;

    DataNodeNotifyGuard(const DataNodeNotifyGuard&) = delete;
    DataNodeNotifyGuard& operator=(const DataNodeNotifyGuard&) = delete;

private:
    bool deferPost_;
};

} // namespace fw
