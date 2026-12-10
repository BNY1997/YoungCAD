#pragma once

#include <FwCore/Export.h>
#include <FwCore/DataNodeBase.h>
#include <FwCore/PathObject.h>

namespace fw {

// Root data node for a project.
// Adds project-level metadata: name, path, and working folder.
class FWCORE_EXPORT ProjectNodeBase : public DataNodeBase
{
public:
    ProjectNodeBase() = default;
    ~ProjectNodeBase() override = default;

    // Project metadata
    String     projectName()   const;
    PathObject projectPath()   const;
    PathObject workingFolder() const;

    void setProjectName(const String& name);
    void setProjectPath(const PathObject& path);
    void setWorkingFolder(const PathObject& folder);

    bool isDirty() const noexcept;
    void markDirty(bool dirty = true) noexcept;

    void serializeMembers(BinaryArchive& ar) override;

private:
    String     name_;
    PathObject projectPath_;
    PathObject workingFolder_;
    bool       dirty_ = false;
};

} // namespace fw
