#include "YoungCADMainWindow.h"

#include <FwCore/CommandSet.h>
#include <FwCore/String.h>

#include <QApplication>
#include <QDockWidget>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>

YoungCADMainWindow::YoungCADMainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("YoungCAD");
    resize(1280, 800);
    statusBar()->showMessage(tr("就绪"));
    setupMenuBar();
}

void YoungCADMainWindow::addWorkspaceWidgetDirect(QWidget* widget)
{
    if (widget) setCentralWidget(widget);
}

void YoungCADMainWindow::addDockWidgetDirect(QWidget* widget,
                                              const QString& title,
                                              const QString& dockArea)
{
    if (!widget) return;
    auto* dock = new QDockWidget(title, this);
    dock->setWidget(widget);
    dock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    Qt::DockWidgetArea area = Qt::LeftDockWidgetArea;
    if (dockArea == "right")  area = Qt::RightDockWidgetArea;
    if (dockArea == "bottom") area = Qt::BottomDockWidgetArea;
    if (dockArea == "top")    area = Qt::TopDockWidgetArea;
    addDockWidget(area, dock);
}

void YoungCADMainWindow::setupMenuBar()
{
    QMenu* fileMenu = menuBar()->addMenu(tr("文件(&F)"));
    fileMenu->addAction(tr("打开 OBJ 文件..."), this, &YoungCADMainWindow::onActionOpenObjFile);
    fileMenu->addAction(tr("打开点云 TXT..."),  this, &YoungCADMainWindow::onActionOpenTxtFile);

    QMenu* createMenu = menuBar()->addMenu(tr("创建(&C)"));
    createMenu->addAction(tr("长方体"), this, &YoungCADMainWindow::onActionCreateBox);
    createMenu->addAction(tr("布尔切割..."), this, &YoungCADMainWindow::onActionBooleanCut);
}

void YoungCADMainWindow::onActionOpenObjFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, tr("打开 OBJ 文件"), QString(), tr("OBJ 文件 (*.obj)"));
    if (path.isEmpty()) return;
    fw::CommandSetManager::instance().fire("cad", "open_obj",
        fw::String(path.toStdString()));
}

void YoungCADMainWindow::onActionOpenTxtFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, tr("打开点云 TXT"), QString(), tr("文本文件 (*.txt *.csv)"));
    if (path.isEmpty()) return;
    fw::CommandSetManager::instance().fire("cad", "open_txt",
        fw::String(path.toStdString()));
}

void YoungCADMainWindow::onActionCreateBox()
{
    fw::CommandSetManager::instance().fire("cad", "create_box", "");
}

void YoungCADMainWindow::onActionBooleanCut()
{
    QMessageBox::information(this, tr("布尔切割"),
        tr("请在控制台中使用：cad.boolean_cut.<targetId>|<toolId>"));
}
