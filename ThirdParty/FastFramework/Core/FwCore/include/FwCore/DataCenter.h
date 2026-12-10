#pragma once

#include <FwCore/Export.h>
#include <FwCore/DataNotification.h>
#include <FwCore/PathObject.h>
#include <FwCore/AppEventFunctionBase.h>
#include <memory>
#include <vector>

namespace fw {

class ProjectNodeBase;
class DataNodeNotifyObserver;

// Central data manager and notification hub.
// Owns the active project, routes file I/O, and dispatches change notifications
// to registered observers.
class FWCORE_EXPORT DataCenter
{
public:
    static DataCenter& instance();

    // ── Project lifecycle ────────────────────────────────────────────────────
    void registerProject(ProjectNodeBase* project);
    ProjectNodeBase* currentProject() const noexcept;

    bool newProject();
    bool openFile(const PathObject& path);
    bool saveFile();
    bool saveAsFile(const PathObject& path);
    bool saveAsFile(const PathObject& path, ProjectNodeBase* project);
    bool closeProject();

    bool isModified() const noexcept;

    // Returns recently opened file paths (most recent first).
    std::vector<PathObject> recentFileList() const;
    void addRecentFile(const PathObject& path);

    // ── Observer registration ────────────────────────────────────────────────
    void addObserver(DataNodeNotifyObserver* observer);
    void removeObserver(DataNodeNotifyObserver* observer);

    // ── Notification dispatch ────────────────────────────────────────────────
    // Synchronous: delivered immediately on the calling thread.
    void notify(DataNodeBase* node,
                const String& action,
                std::shared_ptr<NotifyUserData> userData = nullptr);
    void notifyDirectly(const NotifyItem& item);

    // Asynchronous: posted to the application event loop.
    // Requires an AppUiInterface to be set up.
    void postNotify(DataNodeBase* node,
                    const String& action,
                    std::shared_ptr<NotifyUserData> userData = nullptr);
    void postNotifyDirectly(const NotifyItem& item);

    // Batch control: defer and coalesce notifications while guard is alive.
    void beginBatchNotify();
    void endBatchNotify();
    bool isBatchNotifyActive() const noexcept;

    void beginBatchPostNotify();
    void endBatchPostNotify();
    bool isBatchPostNotifyActive() const noexcept;

    // Post an arbitrary event function to the application event loop.
    void doFunctionByPostEvent(std::unique_ptr<AppEventFunctionBase> fn);
    void doFunctionBySendEvent(AppEventFunctionBase* fn);

private:
    DataCenter();
    ~DataCenter();

    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw
