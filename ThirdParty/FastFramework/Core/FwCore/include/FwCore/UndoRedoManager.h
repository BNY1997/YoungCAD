#pragma once

#include <FwCore/Export.h>
#include <FwCore/UndoRedoOperations.h>
#include <memory>
#include <cstddef>

namespace fw {

// Manages an undo/redo stack using a dual-stack model.
// Operations are owned by this manager.
class FWCORE_EXPORT UndoRedoManager
{
public:
    explicit UndoRedoManager(std::size_t maxStackSize = 100);
    ~UndoRedoManager();

    UndoRedoManager(const UndoRedoManager&) = delete;
    UndoRedoManager& operator=(const UndoRedoManager&) = delete;

    // Push a new operation onto the undo stack.
    // This clears the redo stack.
    void push(std::unique_ptr<UndoRedoOperationBase> op);

    // Execute undo. Returns false if there is nothing to undo.
    bool undo();

    // Execute redo. Returns false if there is nothing to redo.
    bool redo();

    // Clear both stacks.
    void clear();

    bool canUndo() const noexcept;
    bool canRedo() const noexcept;

    // Description of the operation that would be undone/redone next.
    String undoDescription() const;
    String redoDescription() const;

    std::size_t undoStackSize() const noexcept;
    std::size_t redoStackSize() const noexcept;

    std::size_t maxStackSize() const noexcept;
    void setMaxStackSize(std::size_t n);

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw

#include <FwCore/TemplateInc/UndoRedoManagerImpl.h>
