// OSGViewerPlugin —— 将 OSGViewerPanel 通过 PanelRegistry 注册为中央工作区视图。

#include "OSGViewerPanel.h"
#include <YoungCADCore/PanelRegistry.h>
#include <FwCore/PluginManager.h>

using fw::PluginInterface;
using fw::PluginInfo;

class OSGViewerPluginImpl : public PluginInterface
{
public:
    PluginInfo info() const override
    {
        return {"YoungCAD.OSGViewer", "1.0.0", "YoungCAD OSG 三维视口插件"};
    }

    bool initialize() override
    {
        m_panel_ = new OSGViewerPanel();

        // 通过 PanelRegistry 注册，不直接调用 fw::AppUiInterface
        youngcad::PanelRegistry::instance().registerWorkspace(
            reinterpret_cast<uintptr_t>(static_cast<QWidget*>(m_panel_)),
            "3D 视口");

        return true;
    }

    void shutdown() override
    {
        m_panel_ = nullptr;
    }

private:
    OSGViewerPanel* m_panel_{nullptr};
};

extern "C" FW_PLUGIN_EXPORT fw::PluginInterface* createPlugin()        { return new OSGViewerPluginImpl(); }
extern "C" FW_PLUGIN_EXPORT void destroyPlugin(fw::PluginInterface* p) { delete p; }
