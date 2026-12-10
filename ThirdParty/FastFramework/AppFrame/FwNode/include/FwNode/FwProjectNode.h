#pragma once
#include <FwCore/ProjectNodeBase.h>

namespace fw::appframe {

// Application-level project node extending ProjectNodeBase.
// Add project-specific data members here.
class FwProjectNode : public fw::ProjectNodeBase {
public:
    FW_DECLARE_CLASS(FwProjectNode)
    FwProjectNode()           = default;
    ~FwProjectNode() override = default;
};

} // namespace fw::appframe
