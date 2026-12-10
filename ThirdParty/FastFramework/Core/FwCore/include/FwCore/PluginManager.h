#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/PathObject.h>
#include <vector>
#include <memory>

// Macro for plugin entry-point functions.
// On Windows/MSVC, extern "C" alone does NOT export from a DLL;
// __declspec(dllexport) is required so that GetProcAddress can find them.
#ifdef _WIN32
#  define FW_PLUGIN_EXPORT __declspec(dllexport)
#else
#  define FW_PLUGIN_EXPORT
#endif

namespace fw {

// Plugin descriptor returned by a loaded plugin.
struct FWCORE_EXPORT PluginInfo
{
    String name;
    String version;
    String description;
};

// Abstract plugin interface. Each plugin exports a createPlugin() function
// that returns a PluginInterface*.
class FWCORE_EXPORT PluginInterface
{
public:
    virtual ~PluginInterface() = default;
    virtual PluginInfo info() const = 0;
    virtual bool initialize() = 0;
    virtual void shutdown() = 0;
};

// Manages loading, tracking, and unloading of dynamic plugins.
class FWCORE_EXPORT PluginManager
{
public:
    static PluginManager& instance();

    // Load a plugin from a shared library path.
    // The library must export:
    //   extern "C" PluginInterface* createPlugin();
    //   extern "C" void destroyPlugin(PluginInterface*);
    bool loadPlugin(const PathObject& libPath);

    // Unload a plugin by name or by path.
    bool unloadPlugin(const String& name);
    bool unloadPluginByPath(const PathObject& libPath);

    // Returns info for all currently loaded plugins.
    std::vector<PluginInfo> loadedPlugins() const;

    bool isLoaded(const String& name) const noexcept;

    void unloadAll();

private:
    PluginManager();
    ~PluginManager();

    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw
