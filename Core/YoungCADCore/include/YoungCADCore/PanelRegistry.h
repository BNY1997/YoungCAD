#pragma once

#include <YoungCADCore/Export.h>
#include <string>
#include <vector>
#include <cstdint>

namespace youngcad {

enum class PanelType { Workspace, DockPanel };

struct PanelEntry
{
    uintptr_t   widgetPtr;  // reinterpret_cast<QWidget*> 时使用
    std::string title;
    std::string dockArea;   // "left" / "right" / "bottom" / "top"
    PanelType   type = PanelType::DockPanel;
};

// 插件在 initialize() 时调用 registerPanel()；
// AppShell/main.cpp 在所有插件加载完成后遍历并注册到主窗口。
class YOUNGCADCORE_EXPORT PanelRegistry
{
public:
    static PanelRegistry& instance();

    void registerWorkspace(uintptr_t widgetPtr, const std::string& title);
    void registerDockPanel(uintptr_t widgetPtr, const std::string& title,
                           const std::string& dockArea = "left");

    const std::vector<PanelEntry>& panels() const;
    void clear();

private:
    PanelRegistry() = default;
    std::vector<PanelEntry> entries_;
};

} // namespace youngcad
