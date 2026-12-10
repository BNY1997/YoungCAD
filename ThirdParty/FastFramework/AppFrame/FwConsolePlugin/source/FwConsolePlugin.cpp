// FwConsolePlugin.cpp — stub plugin entry point.
#include <FwCore/PluginManager.h>

using fw::PluginInterface;
using fw::PluginInfo;

class FwConsolePlugin : public PluginInterface {
public:
    PluginInfo info() const override {
        return {"FwConsole", "1.0.0", "FastFramework console panel plugin"};
    }
    bool initialize() override { return true; }
    void shutdown() override {}
};

extern "C" PluginInterface* createPlugin()  { return new FwConsolePlugin(); }
extern "C" void destroyPlugin(PluginInterface* p) { delete p; }
