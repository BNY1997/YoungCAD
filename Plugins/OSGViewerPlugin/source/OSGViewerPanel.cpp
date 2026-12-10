#include "OSGViewerPanel.h"
#include "OSGWidget.h"
#include "ShapePool.h"
#include "DataExchange.h"
#include "DataIO.h"
#include <YoungCADCore/Notifications.h>
#include <YoungCADCore/PreviewMeshData.h>
#include <FwCore/DataCenter.h>
#include <FwCore/CommandSet.h>

#include <QGridLayout>
#include <QPushButton>
#include <QFrame>
#include <QResizeEvent>
#include <QVBoxLayout>
#include <QLabel>

// ShapePool 是此插件内部的，存为静态成员以避免头文件引入 OSG 依赖
static ShapePool s_shapePool;

OSGViewerPanel::OSGViewerPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_osgWidget = new OSGWidget(this);
    layout->addWidget(m_osgWidget);

    // 把 ShapePool 的 OSG 根节点绑定到视图
    m_osgWidget->setSceneData(s_shapePool.getRoot());

    connect(m_osgWidget, &OSGWidget::modelPicked,
            this, &OSGViewerPanel::onModelPicked);

    createViewControlPanel();

    fw::DataCenter::instance().addObserver(this);
}

OSGViewerPanel::~OSGViewerPanel()
{
    fw::DataCenter::instance().removeObserver(this);
}

void OSGViewerPanel::onNotify(const fw::NotifyItem& item)
{
    auto* shapeNode = item.node ? item.node->as<youngcad::ShapeNode>() : nullptr;
    if (!shapeNode) return;

    if (item.action == youngcad::kActionShapeAdded)
    {
        osg::ref_ptr<osg::Node> osgNode;

        if (shapeNode->sourceType == youngcad::ShapeNode::SourceType::GeometryKernel)
        {
            auto* meshData = dynamic_cast<youngcad::ShapeAddedUserData*>(item.userData.get());
            if (meshData && !meshData->mesh.positions.empty())
            {
                // 把 PreviewMeshData 转换成 OSG 几何体
                PreviewMeshData legacyMesh;
                legacyMesh.positions = meshData->mesh.positions;
                legacyMesh.indices   = meshData->mesh.indices;
                osgNode = convertPreviewMeshToOSG(legacyMesh);
            }
        }
        else if (shapeNode->sourceType == youngcad::ShapeNode::SourceType::MeshFile)
        {
            ObjDataIO io;
            osgNode = io.readData(shapeNode->sourceFile);
        }
        else if (shapeNode->sourceType == youngcad::ShapeNode::SourceType::PointCloud)
        {
            TriangleMeshDataIO io;
            osgNode = io.readData(shapeNode->sourceFile);
        }

        if (osgNode)
        {
            const int poolId = s_shapePool.addNode(
                shapeNode->displayName().toStdString(), osgNode);
            osgNode->setUserValue("modelId", poolId);
            m_nodeToPoolId.insert(item.node, poolId);
            m_poolIdToNode.insert(poolId, item.node);
            m_osgWidget->centerView();
            m_osgWidget->update();
        }
    }
    else if (item.action == youngcad::kActionShapeRemoved)
    {
        const int poolId = m_nodeToPoolId.value(item.node, -1);
        if (poolId >= 0)
        {
            s_shapePool.remove(poolId);
            m_nodeToPoolId.remove(item.node);
            m_poolIdToNode.remove(poolId);
            if (m_osgWidget->selectedModelId() == poolId)
                m_osgWidget->selectModelById(-1);
            m_osgWidget->update();
        }
    }
    else if (item.action == youngcad::kActionShapeUpdated)
    {
        auto* meshData = dynamic_cast<youngcad::ShapeAddedUserData*>(item.userData.get());
        if (!meshData) return;

        const int poolId = m_nodeToPoolId.value(item.node, -1);
        if (poolId < 0) return;

        PreviewMeshData legacyMesh;
        legacyMesh.positions = meshData->mesh.positions;
        legacyMesh.indices   = meshData->mesh.indices;
        osg::ref_ptr<osg::Node> newNode = convertPreviewMeshToOSG(legacyMesh);
        if (newNode)
        {
            newNode->setUserValue("modelId", poolId);
            s_shapePool.updateNode(poolId, newNode);
            m_osgWidget->update();
        }
    }
    else if (item.action == youngcad::kActionShapeSelected)
    {
        const int poolId = m_nodeToPoolId.value(item.node, -1);
        if (poolId >= 0)
            m_osgWidget->selectModelById(poolId);
    }
}

void OSGViewerPanel::centerView()
{
    if (m_osgWidget) m_osgWidget->centerView();
}

void OSGViewerPanel::onModelPicked(int modelId)
{
    fw::DataNodeBase* node = m_poolIdToNode.value(modelId, nullptr);
    if (node)
        fw::DataCenter::instance().notify(node, youngcad::kActionShapeSelected);
}

void OSGViewerPanel::createViewControlPanel()
{
    if (!m_osgWidget) return;

    auto* panel = new QFrame(m_osgWidget);
    panel->setObjectName("viewControlPanel");
    panel->setStyleSheet(
        "#viewControlPanel {"
        " background-color: rgba(255,255,255,220);"
        " border: 1px solid #c8c8c8;"
        " border-radius: 8px;"
        "}"
        "#viewControlPanel QPushButton {"
        " min-width: 68px;"
        " padding: 4px 8px;"
        "}"
    );

    auto* grid = new QGridLayout(panel);
    grid->setContentsMargins(8, 8, 8, 8);
    grid->setSpacing(6);

    auto addBtn = [&](const QString& text, int row, int col,
                      OSGWidget::StandardView view) {
        auto* btn = new QPushButton(text, panel);
        grid->addWidget(btn, row, col);
        connect(btn, &QPushButton::clicked, this, [this, view]() {
            if (m_osgWidget) m_osgWidget->setStandardView(view);
        });
    };

    addBtn("Top",    0, 0, OSGWidget::StandardView::Top);
    addBtn("Bottom", 0, 1, OSGWidget::StandardView::Bottom);
    addBtn("Front",  1, 0, OSGWidget::StandardView::Front);
    addBtn("Back",   1, 1, OSGWidget::StandardView::Back);
    addBtn("Right",  2, 0, OSGWidget::StandardView::Right);
    addBtn("Left",   2, 1, OSGWidget::StandardView::Left);

    auto* centerBtn = new QPushButton("Center", panel);
    grid->addWidget(centerBtn, 3, 0, 1, 2);
    connect(centerBtn, &QPushButton::clicked, this, [this]() {
        if (m_osgWidget) m_osgWidget->centerView();
    });

    panel->adjustSize();
    panel->show();
    m_viewControlPanel = panel;
    positionViewControlPanel();
}

void OSGViewerPanel::positionViewControlPanel()
{
    if (!m_osgWidget || !m_viewControlPanel) return;
    const int margin = 12;
    const int x = m_osgWidget->width() - m_viewControlPanel->width() - margin;
    const int y = margin;
    m_viewControlPanel->move(std::max(0, x), std::max(0, y));
    m_viewControlPanel->raise();
}

void OSGViewerPanel::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    positionViewControlPanel();
}
