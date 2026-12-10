#pragma once

#include <FwCore/Export.h>
#include <FwCore/BinaryArchive.h>

namespace fw {

// Mixin interface for classes that can serialize their members.
// Derive from this alongside your data class and implement serializeMembers().
class FWCORE_EXPORT SerializeInterface
{
public:
    virtual ~SerializeInterface() = default;

    // Called for both reading and writing. Use ar.isReading() to branch if needed.
    virtual void serializeMembers(BinaryArchive& ar) = 0;
};

} // namespace fw

#include <FwCore/TemplateInc/SerializeInterfaceImpl.h>
