#include <FwCore/DataCenter.h>
#include <FwCore/ProjectNodeBase.h>
#include <vector>
#include <algorithm>
#include <mutex>

namespace fw {

class DataCenter::Impl {
public:
    ProjectNodeBase*                     project      = nullptr;
    std::vector<DataNodeNotifyObserver*> observers;
    std::vector<PathObject>              recentFiles;
    std::mutex                           mutex;
    int                                  batchNotify  = 0;
    int                                  batchPost    = 0;
    std::vector<NotifyItem>              pendingSync;
    std::vector<NotifyItem>              pendingAsync;
};

DataCenter::DataCenter()  : impl_(std::make_unique<Impl>()) {}
DataCenter::~DataCenter() = default;

DataCenter& DataCenter::instance()
{
    static DataCenter inst;
    return inst;
}

void DataCenter::registerProject(ProjectNodeBase* p) { impl_->project = p; }
ProjectNodeBase* DataCenter::currentProject() const noexcept { return impl_->project; }

bool DataCenter::newProject()    { return false; } // Host implements
bool DataCenter::openFile(const PathObject&) { return false; }
bool DataCenter::saveFile()      { return false; }
bool DataCenter::saveAsFile(const PathObject&) { return false; }
bool DataCenter::saveAsFile(const PathObject&, ProjectNodeBase*) { return false; }
bool DataCenter::closeProject()  { impl_->project = nullptr; return true; }
bool DataCenter::isModified() const noexcept
{
    return impl_->project ? impl_->project->isDirty() : false;
}

std::vector<PathObject> DataCenter::recentFileList() const
{
    return impl_->recentFiles;
}
void DataCenter::addRecentFile(const PathObject& p)
{
    impl_->recentFiles.erase(
        std::remove(impl_->recentFiles.begin(), impl_->recentFiles.end(), p),
        impl_->recentFiles.end());
    impl_->recentFiles.insert(impl_->recentFiles.begin(), p);
    if (impl_->recentFiles.size() > 20)
        impl_->recentFiles.resize(20);
}

void DataCenter::addObserver(DataNodeNotifyObserver* o)
{
    if (o) impl_->observers.push_back(o);
}

void DataCenter::removeObserver(DataNodeNotifyObserver* o)
{
    impl_->observers.erase(
        std::remove(impl_->observers.begin(), impl_->observers.end(), o),
        impl_->observers.end());
}

void DataCenter::notifyDirectly(const NotifyItem& item)
{
    for (auto* obs : impl_->observers) {
        auto rt = obs->receivalType();
        if (rt == DataNodeNotifyObserver::ReceivalType::Synchronous ||
            rt == DataNodeNotifyObserver::ReceivalType::Both)
            obs->onNotify(item);
    }
}

void DataCenter::notify(DataNodeBase* node, const String& action,
                         std::shared_ptr<NotifyUserData> userData)
{
    if (impl_->batchNotify > 0) {
        impl_->pendingSync.push_back({node, action, std::move(userData)});
        return;
    }
    notifyDirectly({node, action, std::move(userData)});
}

void DataCenter::postNotifyDirectly(const NotifyItem& item)
{
    for (auto* obs : impl_->observers) {
        auto rt = obs->receivalType();
        if (rt == DataNodeNotifyObserver::ReceivalType::Asynchronous ||
            rt == DataNodeNotifyObserver::ReceivalType::Both)
            obs->onNotify(item);
    }
}

void DataCenter::postNotify(DataNodeBase* node, const String& action,
                             std::shared_ptr<NotifyUserData> userData)
{
    if (impl_->batchPost > 0) {
        impl_->pendingAsync.push_back({node, action, std::move(userData)});
        return;
    }
    postNotifyDirectly({node, action, std::move(userData)});
}

void DataCenter::beginBatchNotify()    { ++impl_->batchNotify; }
void DataCenter::endBatchNotify()
{
    if (--impl_->batchNotify <= 0) {
        impl_->batchNotify = 0;
        for (auto& item : impl_->pendingSync) notifyDirectly(item);
        impl_->pendingSync.clear();
    }
}
bool DataCenter::isBatchNotifyActive() const noexcept { return impl_->batchNotify > 0; }

void DataCenter::beginBatchPostNotify()    { ++impl_->batchPost; }
void DataCenter::endBatchPostNotify()
{
    if (--impl_->batchPost <= 0) {
        impl_->batchPost = 0;
        for (auto& item : impl_->pendingAsync) postNotifyDirectly(item);
        impl_->pendingAsync.clear();
    }
}
bool DataCenter::isBatchPostNotifyActive() const noexcept { return impl_->batchPost > 0; }

void DataCenter::doFunctionByPostEvent(std::unique_ptr<AppEventFunctionBase> fn)
{
    if (fn) fn->run(); // Synchronous fallback when no event loop is running
}

void DataCenter::doFunctionBySendEvent(AppEventFunctionBase* fn)
{
    if (fn) fn->run();
}

} // namespace fw
