#include <YoungCADCore/CadCommandDomain.h>
#include <YoungCADCore/YoungCADProject.h>
#include <YoungCADCore/IGeometryService.h>
#include <YoungCADCore/Notifications.h>
#include <FwCore/DataCenter.h>
#include <FwCore/ConsoleEngine.h>

namespace youngcad {

namespace {

YoungCADProject* currentProject()
{
    auto* base = fw::DataCenter::instance().currentProject();
    return base ? base->as<YoungCADProject>() : nullptr;
}

// 解析 "部分0|部分1|部分2" 格式的参数字符串
std::vector<fw::String> splitParam(const fw::String& param)
{
    return param.split("|", true);
}

} // namespace

fw::String CadCommandDomain::getDomain() const
{
    return "cad";
}

bool CadCommandDomain::fire(const fw::String& command,
                             const fw::String& param,
                             fw::CommandDriveMode /*driveMode*/)
{
    if (command == "create_box")  { cmdCreateBox(param);            return true; }
    if (command == "boolean_cut") { cmdBooleanCut(param);           return true; }
    if (command == "delete_shape"){ cmdDeleteShape(param);          return true; }
    if (command == "open_obj")    { cmdOpenFile(param, false);      return true; }
    if (command == "open_txt")    { cmdOpenFile(param, true);       return true; }
    return false;
}

void CadCommandDomain::getSupportedCommands(std::vector<fw::CommandItem>& cmds) const
{
    cmds.push_back({"cad", "create_box",   "创建长方体"});
    cmds.push_back({"cad", "boolean_cut",  "布尔切割"});
    cmds.push_back({"cad", "delete_shape", "删除形体"});
    cmds.push_back({"cad", "open_obj",     "打开 OBJ 文件"});
    cmds.push_back({"cad", "open_txt",     "打开点云 TXT 文件"});
}

void CadCommandDomain::cmdCreateBox(const fw::String& /*param*/)
{
    auto* svc = IGeometryService::instance();
    if (!svc)
    {
        fw::ConsoleEngine::instance().outputError("几何服务未就绪");
        return;
    }

    std::string   outId;
    PreviewMeshData outMesh;
    fw::String    outError;

    // 默认参数：name=Box, 位置(0,0,0), 尺寸10×10×10
    if (!svc->createBox("Box", 0.0, 0.0, 0.0, 10.0, 10.0, 10.0,
                         outId, outMesh, outError))
    {
        fw::ConsoleEngine::instance().outputError(
            fw::String("创建长方体失败: ") + outError);
        return;
    }

    auto* project = currentProject();
    if (!project)
    {
        fw::ConsoleEngine::instance().outputError("没有活动项目");
        return;
    }

    project->addShape("Box", outId, outMesh,
                      ShapeNode::SourceType::GeometryKernel);
}

void CadCommandDomain::cmdBooleanCut(const fw::String& param)
{
    auto parts = splitParam(param);
    if (parts.size() < 2)
    {
        fw::ConsoleEngine::instance().outputError(
            "boolean_cut 参数格式: targetId|toolId");
        return;
    }

    auto* svc = IGeometryService::instance();
    if (!svc)
    {
        fw::ConsoleEngine::instance().outputError("几何服务未就绪");
        return;
    }

    std::string   outId;
    PreviewMeshData outMesh;
    fw::String    outError;

    if (!svc->booleanCut(parts[0].toStdString(), parts[1].toStdString(),
                          outId, outMesh, outError))
    {
        fw::ConsoleEngine::instance().outputError(
            fw::String("布尔切割失败: ") + outError);
        return;
    }

    auto* project = currentProject();
    if (!project) return;

    // 移除被工具体替换掉的原形体
    if (auto* target = project->findShapeByGeometryId(parts[0].toStdString()))
        project->removeShape(target);
    if (auto* tool = project->findShapeByGeometryId(parts[1].toStdString()))
        project->removeShape(tool);

    project->addShape("Cut", outId, outMesh,
                      ShapeNode::SourceType::GeometryKernel);
}

void CadCommandDomain::cmdDeleteShape(const fw::String& param)
{
    auto* project = currentProject();
    if (!project) return;

    auto* shape = project->findShapeByGeometryId(param.toStdString());
    if (!shape)
        shape = project->findShapeByDisplayName(param);

    if (shape)
        project->removeShape(shape);
}

void CadCommandDomain::cmdOpenFile(const fw::String& filePath, bool isPointCloud)
{
    if (filePath.empty())
    {
        fw::ConsoleEngine::instance().outputError("需要提供文件路径");
        return;
    }

    auto* project = currentProject();
    if (!project)
    {
        fw::ConsoleEngine::instance().outputError("没有活动项目");
        return;
    }

    // 从路径中提取文件名作为显示名称（找最后一个 '/' 或 '\\'）
    const std::string rawPath = filePath.toStdString();
    std::size_t lastSep = std::string::npos;
    for (std::size_t i = 0; i < rawPath.size(); ++i)
    {
        if (rawPath[i] == '/' || rawPath[i] == '\\')
            lastSep = i;
    }

    fw::String baseName = (lastSep != std::string::npos)
        ? fw::String(rawPath.substr(lastSep + 1))
        : filePath;

    // 移除扩展名
    const std::string baseStr = baseName.toStdString();
    const std::size_t dotPos = baseStr.rfind('.');
    if (dotPos != std::string::npos)
        baseName = fw::String(baseStr.substr(0, dotPos));

    if (isPointCloud)
    {
        auto* shape = project->addMeshFileShape(baseName, filePath.toStdString());
        shape->sourceType = ShapeNode::SourceType::PointCloud;
    }
    else
    {
        project->addMeshFileShape(baseName, filePath.toStdString());
    }
}

} // namespace youngcad
