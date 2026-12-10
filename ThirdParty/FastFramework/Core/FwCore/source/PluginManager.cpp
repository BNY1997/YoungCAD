#include <FwCore/PluginManager.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using LibHandle = HMODULE;
#else
#include <dlfcn.h>
using LibHandle = void*;
#endif

#include <vector>
#include <algorithm>
#include <mutex>

namespace fw {

using CreatePluginFn  = PluginInterface*(*)();
using DestroyPluginFn = void(*)(PluginInterface*);

struct LoadedPlugin {
    PathObject      path;
    LibHandle       handle   = nullptr;
    PluginInterface* plugin  = nullptr;
    DestroyPluginFn  destroy = nullptr;
    PluginInfo       info;
};

class PluginManager::Impl {
public:
    std::vector<LoadedPlugin> plugins;
    std::mutex                mutex;
};

PluginManager::PluginManager()  : impl_(std::make_unique<Impl>()) {}
PluginManager::~PluginManager() { unloadAll(); }

PluginManager& PluginManager::instance()
{
    static PluginManager inst;
    return inst;
}

static LibHandle openLib(const char* path)
{
#ifdef _WIN32
    return LoadLibraryA(path);
#else
    return dlopen(path, RTLD_NOW | RTLD_LOCAL);
#endif
}

static void* getSymbol(LibHandle h, const char* name)
{
#ifdef _WIN32
    return reinterpret_cast<void*>(GetProcAddress(h, name));
#else
    return dlsym(h, name);
#endif
}

static void closeLib(LibHandle h)
{
#ifdef _WIN32
    FreeLibrary(h);
#else
    dlclose(h);
#endif
}

bool PluginManager::loadPlugin(const PathObject& libPath)
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto handle = openLib(libPath.path().c_str());
    if (!handle)
    {
#ifdef _WIN32
        // GetLastError() gives the Win32 error code for LoadLibraryA failure
        (void)GetLastError(); // caller reads it after loadPlugin returns false
#endif
        return false;
    }

    auto create  = reinterpret_cast<CreatePluginFn>(getSymbol(handle, "createPlugin"));
    auto destroy = reinterpret_cast<DestroyPluginFn>(getSymbol(handle, "destroyPlugin"));
    if (!create || !destroy) { closeLib(handle); return false; }

    PluginInterface* plugin = create();
    if (!plugin) { closeLib(handle); return false; }

    if (!plugin->initialize()) {
        destroy(plugin);
        closeLib(handle);
        return false;
    }

    LoadedPlugin lp;
    lp.path    = libPath;
    lp.handle  = handle;
    lp.plugin  = plugin;
    lp.destroy = destroy;
    lp.info    = plugin->info();
    impl_->plugins.push_back(std::move(lp));
    return true;
}

bool PluginManager::unloadPlugin(const String& name)
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto it = std::find_if(impl_->plugins.begin(), impl_->plugins.end(),
                           [&](const auto& p){ return p.info.name == name; });
    if (it == impl_->plugins.end()) return false;
    it->plugin->shutdown();
    it->destroy(it->plugin);
    closeLib(it->handle);
    impl_->plugins.erase(it);
    return true;
}

bool PluginManager::unloadPluginByPath(const PathObject& libPath)
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    auto it = std::find_if(impl_->plugins.begin(), impl_->plugins.end(),
                           [&](const auto& p){ return p.path == libPath; });
    if (it == impl_->plugins.end()) return false;
    it->plugin->shutdown();
    it->destroy(it->plugin);
    closeLib(it->handle);
    impl_->plugins.erase(it);
    return true;
}

std::vector<PluginInfo> PluginManager::loadedPlugins() const
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    std::vector<PluginInfo> result;
    result.reserve(impl_->plugins.size());
    for (const auto& p : impl_->plugins)
        result.push_back(p.info);
    return result;
}

bool PluginManager::isLoaded(const String& name) const noexcept
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return std::any_of(impl_->plugins.begin(), impl_->plugins.end(),
                       [&](const auto& p){ return p.info.name == name; });
}

void PluginManager::unloadAll()
{
    std::lock_guard<std::mutex> lock(impl_->mutex);
    for (auto it = impl_->plugins.rbegin(); it != impl_->plugins.rend(); ++it) {
        it->plugin->shutdown();
        it->destroy(it->plugin);
        closeLib(it->handle);
    }
    impl_->plugins.clear();
}

} // namespace fw
