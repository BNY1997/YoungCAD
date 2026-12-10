#pragma once

#include <FwCore/Export.h>
#include <FwCore/Object.h>
#include <FwCore/SerializeInterface.h>
#include <vector>
#include <memory>

namespace fw {

class DataCenter;

// Base class for all project data nodes.
// Forms a tree: each node has a parent and zero or more children.
// Derives from both Object (dynamic creation) and SerializeInterface (persistence).
class FWCORE_EXPORT DataNodeBase
    : public Object
    , public SerializeInterface
{
public:
    DataNodeBase();
    ~DataNodeBase() override;

    DataNodeBase(const DataNodeBase&) = delete;
    DataNodeBase& operator=(const DataNodeBase&) = delete;

    // Tree structure
    DataNodeBase* parent() const noexcept;
    std::size_t   childCount() const noexcept;
    DataNodeBase* childAt(std::size_t index) const noexcept;
    int           indexInParent() const noexcept;

    void addChild(DataNodeBase* child);
    void removeChild(DataNodeBase* child);
    void removeChildAt(std::size_t index);
    void clearChildren();

    DataNodeBase* findChildByClass(const String& className) const;

    // Notification helpers
    // Trigger a data-changed notification routed through DataCenter.
    void notifyDataChanged(const String& action = {});

    // SerializeInterface
    void serializeMembers(BinaryArchive& ar) override;

protected:
    void setParent(DataNodeBase* parent);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw

#include <FwCore/TemplateInc/DataNodeBaseImpl.h>
