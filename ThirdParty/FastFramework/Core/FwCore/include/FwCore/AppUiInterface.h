#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/WidgetProxy.h>
#include <FwCore/PathObject.h>
#include <memory>
#include <vector>

namespace fw {

class AppEventFunctionBase;
class FrameViewInterface;

// Abstract application UI contract.
// Host implementations (AppFrame) realise this using Qt or other toolkits.
// Core modules interact with the UI only through this interface.
class FWCORE_EXPORT AppUiInterface
{
public:
    virtual ~AppUiInterface() = default;

    // Singleton access; set by the Host at startup.
    static AppUiInterface* getUiInterface() noexcept;
    static void            setUiInterface(AppUiInterface* ui) noexcept;

    // ── Event dispatch ───────────────────────────────────────────────────────
    virtual bool doFunctionByPostEvent(std::unique_ptr<AppEventFunctionBase> fn) = 0;
    virtual bool doFunctionBySendEvent(AppEventFunctionBase* fn) = 0;

    // ── Main window ──────────────────────────────────────────────────────────
    virtual void   setTitle(const String& title) = 0;
    virtual String title() const = 0;

    // ── Recent files ─────────────────────────────────────────────────────────
    virtual std::vector<PathObject> getRecentFileList() const = 0;
    virtual void addRecentFile(const PathObject& path) = 0;

    // ── View management ──────────────────────────────────────────────────────
    // Add a central workspace view.
    virtual bool addWorkspaceView(FrameViewInterface* view, const String& tabTitle) = 0;

    // Add a docking panel.
    virtual bool addDockingPanel(FrameViewInterface* view,
                                 const String& panelTitle,
                                 const String& dockArea = "right") = 0;

    // ── Widget proxies ───────────────────────────────────────────────────────
    virtual RibbonBarProxy*      getRibbonBar()      = 0;
    virtual StatusBarProxy*      getStatusBar()      = 0;
    virtual QuickAccessBarProxy* getQuickAccessBar() = 0;

private:
    static AppUiInterface* s_instance_;
};

} // namespace fw

#include <FwCore/TemplateInc/AppUiInterfaceImpl.h>
