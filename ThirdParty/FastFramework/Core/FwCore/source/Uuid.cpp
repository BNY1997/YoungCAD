#include <FwCore/Uuid.h>
#include "Detail3rd/uuid/uuid.h"
#include <cstring>
#include <cstdio>
#include <functional>

namespace fw {

Uuid::Uuid() noexcept { std::memset(data_, 0, 16); }

Uuid Uuid::generate()
{
    Uuid u;
    fw_uuid_detail::uuid_t raw;
    fw_uuid_detail::generate_v4(raw);
    std::memcpy(u.data_, raw.data, 16);
    return u;
}

Uuid Uuid::null() noexcept { return Uuid{}; }

bool Uuid::isNull() const noexcept
{
    for (auto b : data_) if (b) return false;
    return true;
}

String Uuid::toString() const
{
    char buf[37];
    std::snprintf(buf, sizeof(buf),
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        data_[0],  data_[1],  data_[2],  data_[3],
        data_[4],  data_[5],  data_[6],  data_[7],
        data_[8],  data_[9],  data_[10], data_[11],
        data_[12], data_[13], data_[14], data_[15]);
    return String(buf);
}

String Uuid::toStringNoHyphens() const
{
    char buf[33];
    for (int i = 0; i < 16; ++i)
        std::snprintf(buf + i * 2, 3, "%02x", data_[i]);
    buf[32] = '\0';
    return String(buf);
}

Uuid Uuid::fromString(const String& s)
{
    Uuid u;
    const char* p = s.c_str();
    // Accept "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx" (36 chars) or no-hyphen (32)
    char clean[33];
    int ci = 0;
    for (std::size_t i = 0; i < s.size() && ci < 32; ++i) {
        if (p[i] != '-') clean[ci++] = p[i];
    }
    if (ci != 32) return u; // invalid
    clean[32] = '\0';
    for (int i = 0; i < 16; ++i) {
        char byte[3] = { clean[i*2], clean[i*2+1], '\0' };
        char* end;
        u.data_[i] = static_cast<uint8_t>(std::strtol(byte, &end, 16));
    }
    return u;
}

bool Uuid::operator==(const Uuid& o) const noexcept
{
    return std::memcmp(data_, o.data_, 16) == 0;
}
bool Uuid::operator!=(const Uuid& o) const noexcept { return !(*this == o); }
bool Uuid::operator<(const Uuid& o)  const noexcept
{
    return std::memcmp(data_, o.data_, 16) < 0;
}

} // namespace fw

namespace std {
std::size_t hash<fw::Uuid>::operator()(const fw::Uuid& u) const noexcept
{
    // FNV-1a over 16 bytes
    std::size_t h = 14695981039346656037ULL;
    const uint8_t* p = reinterpret_cast<const uint8_t*>(&u);
    for (int i = 0; i < 16; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}
} // namespace std
