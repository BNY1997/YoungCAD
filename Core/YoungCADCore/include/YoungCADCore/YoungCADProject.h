#pragma once

#include <YoungCADCore/Export.h>
#include <YoungCADCore/ShapeNode.h>
#include <YoungCADCore/PreviewMeshData.h>
#include <FwCore/ProjectNodeBase.h>
#include <vector>

namespace youngcad {

// 项目根节点：管理所有 ShapeNode 子节点。
class YOUNGCADCORE_EXPORT YoungCADProject : public fw::ProjectNodeBase
{
public:
    FW_DECLARE_CLASS(YoungCADProject)

    YoungCADProject() = default;
    ~YoungCADProject() override = default;

    // 创建并添加一个新的 ShapeNode，同时通过 DataCenter 发送 shape.added 通知。
    // 通知的 userData 携带 PreviewMeshData（几何体时填充，文件体时留空由渲染插件异步加载）。
    ShapeNode* addShape(const fw::String& displayName,
                        const std::string& geometryId,
                        const PreviewMeshData& previewMesh,
                        ShapeNode::SourceType type = ShapeNode::SourceType::GeometryKernel);

    ShapeNode* addMeshFileShape(const fw::String& displayName,
                                const std::string& filePath);

    // 移除形体并发送 shape.removed 通知（移除前通知，指针在通知期间仍有效）。
    void removeShape(ShapeNode* shape);

    ShapeNode* findShapeByGeometryId(const std::string& geometryId) const;
    ShapeNode* findShapeByDisplayName(const fw::String& name) const;
    std::vector<ShapeNode*> allShapes() const;
};

} // namespace youngcad
