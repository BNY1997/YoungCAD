#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <cstdint>

namespace fw {

// RFC 4122 UUID (version 4, random).
class FWCORE_EXPORT Uuid
{
public:
    Uuid() noexcept;                       // constructs a null UUID
    Uuid(const Uuid&) noexcept = default;
    Uuid& operator=(const Uuid&) noexcept = default;

    // Factory
    static Uuid generate();               // create a new random UUID
    static Uuid fromString(const String& s); // parse "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx"
    static Uuid null() noexcept;

    // Inspection
    bool isNull() const noexcept;
    String toString() const;              // "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx"
    String toStringNoHyphens() const;     // "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"

    // Comparison
    bool operator==(const Uuid& o) const noexcept;
    bool operator!=(const Uuid& o) const noexcept;
    bool operator<(const Uuid& o)  const noexcept;

private:
    uint8_t data_[16];
};

} // namespace fw

#include <functional>
namespace std {
template<>
struct hash<fw::Uuid> {
    std::size_t operator()(const fw::Uuid& u) const noexcept;
};
} // namespace std
