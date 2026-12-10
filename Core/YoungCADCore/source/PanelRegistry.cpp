#include <YoungCADCore/PanelRegistry.h>

namespace youngcad {

PanelRegistry& PanelRegistry::instance()
{
    static PanelRegistry registry;
    return registry;
}

void PanelRegistry::registerWorkspace(uintptr_t widgetPtr, const std::string& title)
{
    entries_.push_back({widgetPtr, title, "center", PanelType::Workspace});
}

void PanelRegistry::registerDockPanel(uintptr_t widgetPtr,
                                       const std::string& title,
                                       const std::string& dockArea)
{
    entries_.push_back({widgetPtr, title, dockArea, PanelType::DockPanel});
}

const std::vector<PanelEntry>& PanelRegistry::panels() const
{
    return entries_;
}

void PanelRegistry::clear()
{
    entries_.clear();
}

} // namespace youngcad
