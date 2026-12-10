#pragma once
// SerializeInterface implementation details.
// Included at the end of SerializeInterface.h -- do not include this directly.

#include <FwCore/BinaryArchive.h>
#include <FwCore/String.h>

#define FW_SERIALIZE(archive, member) \
    (archive) & (member)

#define FW_SERIALIZE_STRING(archive, member) \
    ::fw::detail::serializeString((archive), (member))

namespace fw {
namespace detail {

// Inline implementation: no DLL export needed.
inline bool serializeString(BinaryArchive& ar, String& s)
{
    uint32_t len = 0;
    if (ar.isReading()) {
        if (!ar.read(len)) return false;
        std::string buf(len, '\0');
        if (len > 0 && !ar.readBytes(buf.data(), len)) return false;
        s = String(std::move(buf));
    } else {
        const std::string& raw = s.toStdString();
        len = static_cast<uint32_t>(raw.size());
        if (!ar.write(len)) return false;
        if (len > 0 && !ar.writeBytes(raw.data(), len)) return false;
    }
    return true;
}

} // namespace detail
} // namespace fw