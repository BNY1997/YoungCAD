#pragma once

#include <QMainWindow>

// YoungCAD 主窗口：只负责界面壳。
// 不继承 fw::AppUiInterface（其实现符号不在 FwCore.dll 中）。
// 面板注册通过 youngcad::PanelRegistry + main.cpp 显式调用完成。
class YoungCADMainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit YoungCADMainWindow(QWidget* parent = nullptr);
    ~YoungCADMainWindow() override = default;

    // 供 main.cpp 在所有插件加载完成后调用
    void addWorkspaceWidgetDirect(QWidget* widget);
    void addDockWidgetDirect(QWidget* widget,
                             const QString& title,
                             const QString& dockArea = "left");

private:
    void setupMenuBar();

    void onActionOpenObjFile();
    void onActionOpenTxtFile();
    void onActionCreateBox();
    void onActionBooleanCut();
};
