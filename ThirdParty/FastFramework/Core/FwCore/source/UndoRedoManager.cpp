#include <FwCore/UndoRedoManager.h>
#include <deque>

namespace fw {

class UndoRedoManager::Impl {
public:
    std::deque<std::unique_ptr<UndoRedoOperationBase>> undoStack;
    std::deque<std::unique_ptr<UndoRedoOperationBase>> redoStack;
    std::size_t maxSize = 100;
};

UndoRedoManager::UndoRedoManager(std::size_t maxStackSize)
    : impl_(std::make_unique<Impl>())
{
    impl_->maxSize = maxStackSize;
}

UndoRedoManager::~UndoRedoManager() = default;

void UndoRedoManager::push(std::unique_ptr<UndoRedoOperationBase> op)
{
    if (!op) return;
    impl_->redoStack.clear();
    impl_->undoStack.push_back(std::move(op));
    while (impl_->undoStack.size() > impl_->maxSize)
        impl_->undoStack.pop_front();
}

bool UndoRedoManager::undo()
{
    if (impl_->undoStack.empty()) return false;
    auto op = std::move(impl_->undoStack.back());
    impl_->undoStack.pop_back();
    op->undo();
    impl_->redoStack.push_back(std::move(op));
    return true;
}

bool UndoRedoManager::redo()
{
    if (impl_->redoStack.empty()) return false;
    auto op = std::move(impl_->redoStack.back());
    impl_->redoStack.pop_back();
    op->redo();
    impl_->undoStack.push_back(std::move(op));
    return true;
}

void UndoRedoManager::clear()
{
    impl_->undoStack.clear();
    impl_->redoStack.clear();
}

bool UndoRedoManager::canUndo() const noexcept { return !impl_->undoStack.empty(); }
bool UndoRedoManager::canRedo() const noexcept { return !impl_->redoStack.empty(); }

String UndoRedoManager::undoDescription() const
{
    return impl_->undoStack.empty() ? String{} : impl_->undoStack.back()->description();
}

String UndoRedoManager::redoDescription() const
{
    return impl_->redoStack.empty() ? String{} : impl_->redoStack.back()->description();
}

std::size_t UndoRedoManager::undoStackSize() const noexcept { return impl_->undoStack.size(); }
std::size_t UndoRedoManager::redoStackSize() const noexcept { return impl_->redoStack.size(); }
std::size_t UndoRedoManager::maxStackSize()  const noexcept { return impl_->maxSize; }

void UndoRedoManager::setMaxStackSize(std::size_t n)
{
    impl_->maxSize = n;
    while (impl_->undoStack.size() > n) impl_->undoStack.pop_front();
}

} // namespace fw
