#include "YoungCADMainWindow.h"
#include <YoungCADCore/YoungCADProject.h>
#include <YoungCADCore/PanelRegistry.h>
#include <FwCore/ConsoleEngine.h>
#include <FwCore/PluginManager.h>
#include <FwCore/DataCenter.h>
#include <FwCore/PathObject.h>

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QSurfaceFormat>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("YoungCAD");
    app.setApplicationVersion("1.0.0");

    QSurfaceFormat format;
    format.setVersion(2, 1);
    format.setProfile(QSurfaceFormat::CompatibilityProfile);
    QSurfaceFormat::setDefaultFormat(format);

    // 1. 启动控制台引擎
    fw::ConsoleEngine::instance().start();

    // 2. 创建主窗口
    YoungCADMainWindow mainWindow;

    // 3. 创建项目并注册到 DataCenter
    youngcad::YoungCADProject project;
    fw::DataCenter::instance().registerProject(&project);

    // 4. 加载插件
    auto& pm = fw::PluginManager::instance();
    const QString binDir = QCoreApplication::applicationDirPath();

    auto loadPlugin = [&](const QString& name) -> bool {
        const std::string path =
            QDir(binDir).filePath(name + ".dll").toStdString();
        if (!pm.loadPlugin(fw::PathObject(path)))
        {
            fw::ConsoleEngine::instance().outputWarning(
                fw::String("插件加载失败: ") + fw::String(name.toStdString()));
            return false;
        }
        return true;
    };

    // FastFramework 标准插件（直接复用）
    loadPlugin("FwConsolePlugin");
    loadPlugin("FwAppFrameCommandsPlugin");

    // YoungCAD 自有插件
    loadPlugin("GeometryCorePlugin");
    loadPlugin("OSGViewerPlugin");
    loadPlugin("ProjectTreePlugin");

    // 5. 所有插件加载完成后，从 PanelRegistry 注册面板到主窗口
    for (const auto& entry : youngcad::PanelRegistry::instance().panels())
    {
        auto* widget = reinterpret_cast<QWidget*>(entry.widgetPtr);
        if (entry.type == youngcad::PanelType::Workspace)
            mainWindow.addWorkspaceWidgetDirect(widget);
        else
            mainWindow.addDockWidgetDirect(widget,
                QString::fromStdString(entry.title),
                QString::fromStdString(entry.dockArea));
    }

    // 6. 显示主窗口
    mainWindow.show();

    const int result = app.exec();

    pm.unloadAll();
    fw::DataCenter::instance().closeProject();
    fw::ConsoleEngine::instance().stop();

    return result;
}
