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
    // 强制使用桌面 OpenGL（WGL），避免 Qt 尝试 ANGLE/EGL 导致 QGLWidget 渲染失效。
    // 本机无硬件 GPU，Qt 会回退到 opengl32sw（Mesa 软件渲染）。
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);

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
    };

    loadPlugin("FwConsolePlugin");
    loadPlugin("FwAppFrameCommandsPlugin");
    loadPlugin("GeometryCorePlugin");
    loadPlugin("OSGViewerPlugin");
    loadPlugin("ProjectTreePlugin");

    if (!failedPlugins.isEmpty())
    {
        QMessageBox::warning(&mainWindow, "插件加载失败",
            "以下插件无法加载，部分功能不可用：\n" + failedPlugins.join("\n"));
    }

    const auto& panels = youngcad::PanelRegistry::instance().panels();

    for (const auto& entry : panels)
    {
        auto* widget = reinterpret_cast<QWidget*>(entry.widgetPtr);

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
