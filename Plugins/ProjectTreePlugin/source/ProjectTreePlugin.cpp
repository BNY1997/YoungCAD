// ProjectTreePlugin —— 通知驱动的项目树面板。

#include <QDockWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QVBoxLayout>
#include <QMenu>
#include <QAction>
#include <QSignalBlocker>

#include <FwCore/PluginManager.h>
#include <FwCore/DataCenter.h>
#include <FwCore/DataNotification.h>
#include <FwCore/CommandSet.h>
#include <YoungCADCore/ShapeNode.h>
#include <YoungCADCore/Notifications.h>
#include <YoungCADCore/PanelRegistry.h>

namespace {
constexpr int kNodePtrRole = Qt::UserRole + 1;
}

// ── ProjectTreePanel（不继承 FrameViewInterface，其构造函数不在 FwCore.dll 中）──

class ProjectTreePanel
    : public QWidget
    , public fw::DataNodeNotifyObserver
{
    Q_OBJECT
public:
    explicit ProjectTreePanel(QWidget* parent = nullptr)
        : QWidget(parent)
    {
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);

        m_tree = new QTreeWidget(this);
        m_tree->setColumnCount(2);
        m_tree->setHeaderLabels({tr("名称"), tr("类型")});
        m_tree->setSelectionMode(QAbstractItemView::SingleSelection);
        m_tree->setContextMenuPolicy(Qt::CustomContextMenu);

        m_rootItem = new QTreeWidgetItem(m_tree, {tr("项目"), tr("根节点")});
        m_rootItem->setExpanded(true);
        layout->addWidget(m_tree);

        connect(m_tree, &QTreeWidget::itemSelectionChanged,
                this, &ProjectTreePanel::onItemSelectionChanged);
        connect(m_tree, &QTreeWidget::customContextMenuRequested,
                this, &ProjectTreePanel::onContextMenu);

        fw::DataCenter::instance().addObserver(this);
    }

    ~ProjectTreePanel() override
    {
        fw::DataCenter::instance().removeObserver(this);
    }

    void onNotify(const fw::NotifyItem& item) override
    {
        auto* shape = item.node ? item.node->as<youngcad::ShapeNode>() : nullptr;

        if (item.action == youngcad::kActionShapeAdded && shape)
        {
            if (m_itemByNode.contains(item.node)) return;

            QString category;
            switch (shape->sourceType)
            {
            case youngcad::ShapeNode::SourceType::GeometryKernel: category = "OCC"; break;
            case youngcad::ShapeNode::SourceType::MeshFile:        category = "Mesh"; break;
            case youngcad::ShapeNode::SourceType::PointCloud:      category = "PointCloud"; break;
            }

            auto* treeItem = new QTreeWidgetItem(m_rootItem, {
                QString::fromStdString(shape->displayName().toStdString()),
                category
            });
            treeItem->setData(0, kNodePtrRole,
                QVariant::fromValue(reinterpret_cast<quintptr>(item.node)));
            m_itemByNode.insert(item.node, treeItem);
            m_rootItem->setExpanded(true);
        }
        else if (item.action == youngcad::kActionShapeRemoved)
        {
            if (auto* treeItem = m_itemByNode.value(item.node, nullptr))
            {
                m_itemByNode.remove(item.node);
                delete treeItem;
            }
        }
        else if (item.action == youngcad::kActionShapeSelected)
        {
            QSignalBlocker blocker(m_tree);
            if (auto* treeItem = m_itemByNode.value(item.node, nullptr))
                m_tree->setCurrentItem(treeItem);
        }
    }

private slots:
    void onItemSelectionChanged()
    {
        const auto items = m_tree->selectedItems();
        if (items.isEmpty()) return;

        auto* node = reinterpret_cast<fw::DataNodeBase*>(
            static_cast<quintptr>(
                items.front()->data(0, kNodePtrRole).value<quintptr>()));
        if (node)
            fw::DataCenter::instance().notify(node, youngcad::kActionShapeSelected);
    }

    void onContextMenu(const QPoint& pos)
    {
        auto* treeItem = m_tree->itemAt(pos);
        if (!treeItem || treeItem == m_rootItem) return;

        auto* node = reinterpret_cast<fw::DataNodeBase*>(
            static_cast<quintptr>(
                treeItem->data(0, kNodePtrRole).value<quintptr>()));
        if (!node) return;

        auto* shape = node->as<youngcad::ShapeNode>();
        if (!shape) return;

        QMenu menu(m_tree);
        QAction* del = menu.addAction(tr("删除"));
        if (menu.exec(m_tree->viewport()->mapToGlobal(pos)) == del)
        {
            const fw::String gid(shape->geometryId.empty()
                ? shape->displayName().toStdString()
                : shape->geometryId);
            fw::CommandSetManager::instance().fire("cad", "delete_shape", gid);
        }
    }

private:
    QTreeWidget*     m_tree{nullptr};
    QTreeWidgetItem* m_rootItem{nullptr};
    QHash<fw::DataNodeBase*, QTreeWidgetItem*> m_itemByNode;
};

#include "ProjectTreePlugin.moc"

// ── ProjectTreePluginImpl ─────────────────────────────────────────────────────

class ProjectTreePluginImpl : public fw::PluginInterface
{
public:
    fw::PluginInfo info() const override
    {
        return {"YoungCAD.ProjectTree", "1.0.0", "YoungCAD 项目树面板插件"};
    }

    bool initialize() override
    {
        m_panel_ = new ProjectTreePanel();

        youngcad::PanelRegistry::instance().registerDockPanel(
            reinterpret_cast<uintptr_t>(static_cast<QWidget*>(m_panel_)),
            "项目树", "left");

        return true;
    }

    void shutdown() override
    {
        m_panel_ = nullptr;
    }

private:
    ProjectTreePanel* m_panel_{nullptr};
};

extern "C" FW_PLUGIN_EXPORT fw::PluginInterface* createPlugin()        { return new ProjectTreePluginImpl(); }
extern "C" FW_PLUGIN_EXPORT void destroyPlugin(fw::PluginInterface* p) { delete p; }
