// FwAppFrameCommandsPlugin.cpp — stub plugin entry point.
#include <FwCore/PluginManager.h>
#include <FwCore/CommandSet.h>
#include <FwAppFrameCommands/SysCommandDomain.h>

using fw::PluginInterface;
using fw::PluginInfo;

class FwAppFrameCommandsPlugin : public PluginInterface {
public:
    PluginInfo info() const override {
        return {"FwAppFrameCommands", "1.0.0", "FastFramework command domain plugin"};
    }
    bool initialize() override {
        fw::CommandSetManager::instance().registerCommandObject(&domain_);
        return true;
    }
    void shutdown() override {
        fw::CommandSetManager::instance().unregisterCommandObject(&domain_);
    }
private:
    fw::appframe::SysCommandDomain domain_;
};

extern "C" FW_PLUGIN_EXPORT PluginInterface* createPlugin()       { return new FwAppFrameCommandsPlugin(); }
extern "C" FW_PLUGIN_EXPORT void destroyPlugin(PluginInterface* p) { delete p; }
