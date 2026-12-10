#include <YoungCADCore/YoungCADProject.h>
#include <YoungCADCore/Notifications.h>
#include <YoungCADCore/PreviewMeshData.h>
#include <FwCore/DataCenter.h>
#include <FwCore/DynamicCreate.h>

namespace youngcad {

FW_REGISTER_DYNAMIC_CLASS(YoungCADProject);

ShapeNode* YoungCADProject::addShape(const fw::String& displayName,
                                     const std::string& geometryId,
                                     const PreviewMeshData& previewMesh,
                                     ShapeNode::SourceType type)
{
    auto* shape = new ShapeNode();
    shape->setDisplayName(displayName);
    shape->geometryId = geometryId;
    shape->sourceType = type;
    addChild(shape);

    auto userData = std::make_shared<ShapeAddedUserData>();
    userData->mesh = previewMesh;
    fw::DataCenter::instance().notify(shape, kActionShapeAdded, std::move(userData));

    return shape;
}

ShapeNode* YoungCADProject::addMeshFileShape(const fw::String& displayName,
                                              const std::string& filePath)
{
    auto* shape = new ShapeNode();
    shape->setDisplayName(displayName);
    shape->sourceFile = filePath;
    shape->sourceType = ShapeNode::SourceType::MeshFile;
    addChild(shape);

    // userData 中不含预览网格；渲染插件收到通知后自行从文件加载 OSG 节点
    fw::DataCenter::instance().notify(shape, kActionShapeAdded);

    return shape;
}

void YoungCADProject::removeShape(ShapeNode* shape)
{
    if (!shape) return;
    // 先通知（此时 shape 指针仍有效），再从树中移除
    fw::DataCenter::instance().notify(shape, kActionShapeRemoved);
    removeChild(shape);
}

ShapeNode* YoungCADProject::findShapeByGeometryId(const std::string& geometryId) const
{
    for (std::size_t i = 0; i < childCount(); ++i)
    {
        auto* shape = childAt(i)->as<ShapeNode>();
        if (shape && shape->geometryId == geometryId)
            return shape;
    }
    return nullptr;
}

ShapeNode* YoungCADProject::findShapeByDisplayName(const fw::String& name) const
{
    for (std::size_t i = 0; i < childCount(); ++i)
    {
        auto* shape = childAt(i)->as<ShapeNode>();
        if (shape && shape->displayName() == name)
            return shape;
    }
    return nullptr;
}

std::vector<ShapeNode*> YoungCADProject::allShapes() const
{
    std::vector<ShapeNode*> result;
    result.reserve(childCount());
    for (std::size_t i = 0; i < childCount(); ++i)
    {
        if (auto* shape = childAt(i)->as<ShapeNode>())
            result.push_back(shape);
    }
    return result;
}

} // namespace youngcad
