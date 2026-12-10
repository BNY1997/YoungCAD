#pragma once

#include <FwCore/Export.h>

namespace fw {

// Actions that can be performed on a console session.
enum class FWCORE_EXPORT ConsoleActionType : int
{
    None     = 0,
    Enter    = 1,  // Confirm / submit current input
    Space    = 2,  // Space key (may submit or be treated as a character)
    Escape   = 3,  // Cancel current operation
    Tab      = 4,  // Auto-complete
    Up       = 5,  // History: previous entry
    Down     = 6,  // History: next entry
};

} // namespace fw
