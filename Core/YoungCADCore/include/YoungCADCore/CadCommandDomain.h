#pragma once

#include <YoungCADCore/Export.h>
#include <FwCore/CommandSet.h>

namespace youngcad {

// 处理 "cad" 命令域的所有 CAD 操作。
// 通过 CommandSetManager::fire("cad", ...) 调用。
// 参数格式：
//   create_box   → ""（使用默认尺寸，后续可扩展对话框）
//   boolean_cut  → "targetId|toolId"
//   delete_shape → "<geometryId>"
//   open_obj     → "<file_path>"
//   open_txt     → "<file_path>"
class YOUNGCADCORE_EXPORT CadCommandDomain : public fw::CommandSetInterface
{
public:
    fw::String getDomain() const override;
    bool fire(const fw::String& command,
              const fw::String& param,
              fw::CommandDriveMode driveMode) override;
    void getSupportedCommands(std::vector<fw::CommandItem>& cmds) const override;

private:
    void cmdCreateBox(const fw::String& param);
    void cmdBooleanCut(const fw::String& param);
    void cmdDeleteShape(const fw::String& param);
    void cmdOpenFile(const fw::String& filePath, bool isPointCloud);
};

} // namespace youngcad
