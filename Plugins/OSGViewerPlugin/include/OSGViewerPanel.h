#pragma once

#include <QWidget>
#include <QHash>
#include <FwCore/DataNotification.h>
#include <YoungCADCore/ShapeNode.h>

class OSGWidget;
class ShapePool;
namespace osg { class Node; template<class T> class ref_ptr; }

// OSGViewerPanel 不继承 FrameViewInterface（其构造/析构不在 FwCore.dll 中）。
// 面板通过 youngcad::PanelRegistry 向主窗口注册，不依赖 fw::AppUiInterface。
class OSGViewerPanel
    : public QWidget
    , public fw::DataNodeNotifyObserver
{
    Q_OBJECT

public:
    explicit OSGViewerPanel(QWidget* parent = nullptr);
    ~OSGViewerPanel() override;

    // DataNodeNotifyObserver
    void onNotify(const fw::NotifyItem& item) override;

    void centerView();

private slots:
    void onModelPicked(int modelId);

private:
    void createViewControlPanel();
    void positionViewControlPanel();
    void resizeEvent(QResizeEvent* event) override;

    OSGWidget*  m_osgWidget{nullptr};
    QWidget*    m_viewControlPanel{nullptr};

    QHash<fw::DataNodeBase*, int> m_nodeToPoolId;
    QHash<int, fw::DataNodeBase*> m_poolIdToNode;
};
