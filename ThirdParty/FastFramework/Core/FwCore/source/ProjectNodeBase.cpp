#include <FwCore/ProjectNodeBase.h>
#include <FwCore/TemplateInc/SerializeInterfaceImpl.h>

namespace fw {

String     ProjectNodeBase::projectName()   const { return name_; }
PathObject ProjectNodeBase::projectPath()   const { return projectPath_; }
PathObject ProjectNodeBase::workingFolder() const { return workingFolder_; }

void ProjectNodeBase::setProjectName(const String& name)       { name_ = name; }
void ProjectNodeBase::setProjectPath(const PathObject& path)   { projectPath_ = path; }
void ProjectNodeBase::setWorkingFolder(const PathObject& f)    { workingFolder_ = f; }

bool ProjectNodeBase::isDirty() const noexcept { return dirty_; }
void ProjectNodeBase::markDirty(bool dirty) noexcept { dirty_ = dirty; }

void ProjectNodeBase::serializeMembers(BinaryArchive& ar)
{
    DataNodeBase::serializeMembers(ar);
    FW_SERIALIZE_STRING(ar, name_);
    String pp = projectPath_.path(), wf = workingFolder_.path();
    FW_SERIALIZE_STRING(ar, pp);
    FW_SERIALIZE_STRING(ar, wf);
    if (ar.isReading()) {
        projectPath_   = PathObject(pp);
        workingFolder_ = PathObject(wf);
    }
}

} // namespace fw
