#pragma once

#include <vector>
#include <cstdint>
#include <FwCore/DataNotification.h>

namespace youngcad {

// 预览三角网格数据（positions: float XYZ 交织，indices: 三角形顶点索引）
struct PreviewMeshData
{
    std::vector<float>    positions; // 每3个一组 (x, y, z)
    std::vector<uint32_t> indices;   // 每3个一组 (三角形)
};

// 附在 shape.added / shape.updated 通知上的用户数据
struct ShapeAddedUserData : public fw::NotifyUserData
{
    PreviewMeshData mesh;
};

} // namespace youngcad
