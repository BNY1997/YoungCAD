#include <YoungCADCore/ShapeNode.h>
#include <FwCore/DynamicCreate.h>
#include <FwCore/BinaryArchive.h>

namespace youngcad {

FW_REGISTER_DYNAMIC_CLASS(ShapeNode);

fw::String ShapeNode::displayName() const
{
    return m_displayName;
}

void ShapeNode::setDisplayName(const fw::String& name)
{
    m_displayName = name;
}

void ShapeNode::serializeMembers(fw::BinaryArchive& ar)
{
    fw::DataNodeBase::serializeMembers(ar);
    // TODO: serialize geometryId, sourceFile, sourceType, m_displayName
}

} // namespace youngcad
