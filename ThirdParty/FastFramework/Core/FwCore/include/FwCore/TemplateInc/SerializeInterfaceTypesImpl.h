#pragma once
// BinaryArchive & operator specializations for common types.
// Included at the end of BinaryArchive.h — do not include this directly.

#include <FwCore/String.h>

namespace fw {

// Generic: route to read() or write() based on archive direction.
template<typename T>
inline BinaryArchive& operator&(BinaryArchive& ar, T& v)
{
    if (ar.isReading())
        ar.read(v);
    else
        ar.write(v);
    return ar;
}

} // namespace fw
