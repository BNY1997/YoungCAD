// FastFramework main application entry point (stub).
// A full implementation would create a QApplication, main window, load plugins,
// register AppUiInterface, and start the event loop.

#include <FwCore/ConsoleEngine.h>
#include <FwCore/PluginManager.h>
#include <FwCore/DataCenter.h>
#include <FwCore/ProcessTools.h>

#ifdef QT_WIDGETS_LIB
#include <QApplication>
#endif

int main(int argc, char* argv[])
{
#ifdef QT_WIDGETS_LIB
    QApplication app(argc, argv);
    app.setApplicationName("FastFramework");
    app.setApplicationVersion("1.0.0");
#endif

    fw::ConsoleEngine::instance().start();

    // TODO: load plugins from deployment directory
    // fw::PluginManager::instance().loadPlugin(pluginPath);

    // TODO: create and show main window

    int result = 0;
#ifdef QT_WIDGETS_LIB
    result = app.exec();
#endif

    fw::PluginManager::instance().unloadAll();
    fw::ConsoleEngine::instance().stop();

    return result;
}
