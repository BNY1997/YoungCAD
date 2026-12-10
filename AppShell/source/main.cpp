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
#include <QMessageBox>
#include <QSurfaceFormat>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("YoungCAD");
    app.setApplicationVersion("1.0.0");

    QSurfaceFormat format;
    format.setVersion(2, 1);
    format.setProfile(QSurfaceFormat::CompatibilityProfile);
    QSurfaceFormat::setDefaultFormat(format);

    fw::ConsoleEngine::instance().start();

    YoungCADMainWindow mainWindow;

    youngcad::YoungCADProject project;
    fw::DataCenter::instance().registerProject(&project);

    auto& pm = fw::PluginManager::instance();
    const QString binDir = QCoreApplication::applicationDirPath();

    QStringList failedPlugins;

    auto loadPlugin = [&](const QString& name) {
        const QString dllPath = QDir(binDir).filePath(name + ".dll");
        const std::string path = dllPath.toStdString();

        if (!pm.loadPlugin(fw::PathObject(path)))
        {
#ifdef _WIN32
            const DWORD err = GetLastError();
            qCritical("插件加载失败: %s  (GetLastError=%lu  path=%s)",
                      qPrintable(name), err, path.c_str());
            failedPlugins << QString("%1 (error %2)").arg(name).arg(err);
#else
            qCritical("插件加载失败: %s", qPrintable(name));
            failedPlugins << name;
#endif
        }
        else
        {
            qDebug("插件已加载: %s", qPrintable(name));
        }
    };

    loadPlugin("FwConsolePlugin");
    loadPlugin("FwAppFrameCommandsPlugin");
    loadPlugin("GeometryCorePlugin");
    loadPlugin("OSGViewerPlugin");
    loadPlugin("ProjectTreePlugin");

    // 显示加载失败的插件（如有）
    if (!failedPlugins.isEmpty())
    {
        QMessageBox::warning(&mainWindow, "插件加载失败",
            "以下插件无法加载，部分功能不可用：\n" + failedPlugins.join("\n"));
    }

    const auto& panels = youngcad::PanelRegistry::instance().panels();

    // 失败时弹窗提示
    if (!failedPlugins.isEmpty())
    {
        QMessageBox::warning(nullptr, "插件加载失败",
            "以下插件无法加载：\n" + failedPlugins.join("\n") +
            "\n\n已加载插件: " + QString::number(pm.loadedPlugins().size()) +
            "\nPanelRegistry 面板数: " + QString::number(static_cast<int>(panels.size())));
    }

    for (const auto& entry : panels)
    {
        auto* widget = reinterpret_cast<QWidget*>(entry.widgetPtr);
        qDebug("  面板: %s  type=%d  widget=%p",
               entry.title.c_str(),
               static_cast<int>(entry.type),
               static_cast<void*>(widget));

        if (entry.type == youngcad::PanelType::Workspace)
            mainWindow.addWorkspaceWidgetDirect(widget);
        else
            mainWindow.addDockWidgetDirect(widget,
                QString::fromStdString(entry.title),
                QString::fromStdString(entry.dockArea));
    }

    mainWindow.show();

    const int result = app.exec();

    pm.unloadAll();
    fw::DataCenter::instance().closeProject();
    fw::ConsoleEngine::instance().stop();

    return result;
}
