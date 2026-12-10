#include <FwCore/UndoRedoOperations.h>

namespace fw {

UndoRedoOperationGroup::UndoRedoOperationGroup(const String& desc)
    : description_(desc)
{}

void UndoRedoOperationGroup::addOperation(std::unique_ptr<UndoRedoOperationBase> op)
{
    if (op) ops_.push_back(std::move(op));
}

void UndoRedoOperationGroup::undo()
{
    for (auto it = ops_.rbegin(); it != ops_.rend(); ++it)
        (*it)->undo();
}

void UndoRedoOperationGroup::redo()
{
    for (auto& op : ops_)
        op->redo();
}

String UndoRedoOperationGroup::description() const { return description_; }
bool   UndoRedoOperationGroup::empty()       const noexcept { return ops_.empty(); }
std::size_t UndoRedoOperationGroup::size()   const noexcept { return ops_.size(); }

} // namespace fw
