#pragma once

#include <YoungCADCore/Export.h>
#include <FwCore/DataNodeBase.h>
#include <string>

namespace youngcad {

// 表示项目中一个形体的数据节点，不含任何渲染/可视化依赖。
class YOUNGCADCORE_EXPORT ShapeNode : public fw::DataNodeBase
{
public:
    FW_DECLARE_CLASS(ShapeNode)

    enum class SourceType
    {
        GeometryKernel, // 通过 OCC/AgentHost 创建的参数化形体
        MeshFile,       // 从 OBJ 文件加载的网格
        PointCloud      // 从 TXT/CSV 文件加载的点云
    };

    ShapeNode() = default;
    ~ShapeNode() override = default;

    fw::String displayName() const;
    void       setDisplayName(const fw::String& name);

    std::string geometryId; // AgentHost 对象 ID（MeshFile/PointCloud 时为空）
    std::string sourceFile; // 文件路径（GeometryKernel 时为空）
    SourceType  sourceType = SourceType::GeometryKernel;

    void serializeMembers(fw::BinaryArchive& ar) override;

private:
    fw::String m_displayName;
};

} // namespace youngcad
