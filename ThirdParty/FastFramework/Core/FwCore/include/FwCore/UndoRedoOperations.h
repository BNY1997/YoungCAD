#pragma once

#include <FwCore/Export.h>
#include <FwCore/Object.h>
#include <vector>
#include <memory>

namespace fw {

class DataNodeBase;

// Abstract base for a single undoable/redoable operation.
class FWCORE_EXPORT UndoRedoOperationBase : public Object
{
public:
    ~UndoRedoOperationBase() override = default;

    virtual void   undo() = 0;
    virtual void   redo() = 0;
    virtual String description() const = 0;
};

// Groups multiple operations so they undo/redo as one atomic unit.
class FWCORE_EXPORT UndoRedoOperationGroup : public UndoRedoOperationBase
{
public:
    FW_DECLARE_CLASS(UndoRedoOperationGroup)

    explicit UndoRedoOperationGroup(const String& description = {});
    ~UndoRedoOperationGroup() override = default;

    void addOperation(std::unique_ptr<UndoRedoOperationBase> op);

    void   undo() override;
    void   redo() override;
    String description() const override;

    bool   empty() const noexcept;
    std::size_t size() const noexcept;

private:
    String description_;
    std::vector<std::unique_ptr<UndoRedoOperationBase>> ops_;
};

} // namespace fw
