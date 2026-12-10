#pragma once

#include <FwCore/Export.h>

namespace fw {

// Safe pointer deletion helpers.
// Use these instead of raw delete to guard against double-delete and
// to ensure the pointer is set to nullptr after deletion.

template<typename T>
inline void safe_delete(T*& ptr) noexcept
{
    delete ptr;
    ptr = nullptr;
}

template<typename T>
inline void safe_delete_array(T*& ptr) noexcept
{
    delete[] ptr;
    ptr = nullptr;
}

} // namespace fw
