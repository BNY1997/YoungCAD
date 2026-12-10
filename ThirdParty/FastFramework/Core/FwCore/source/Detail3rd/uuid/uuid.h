// Detail3rd/uuid - vendored UUID implementation (ChaCha20-based).
// This is a minimal stub that lets the project compile.
// Replace with the full Boost.Uuid-derived implementation.
#pragma once
#include <cstdint>
#include <cstring>

namespace fw_uuid_detail {

struct uuid_t { uint8_t data[16]; };

inline void generate_v4(uuid_t& out)
{
    // Minimal non-cryptographic fallback.
    // Production: replace with ChaCha20-based RNG.
    static uint64_t state = 0x123456789ABCDEF0ULL;
    auto lcg = [&]() -> uint32_t {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        return static_cast<uint32_t>(state >> 33);
    };
    for (int i = 0; i < 4; ++i) {
        uint32_t v = lcg();
        std::memcpy(out.data + i * 4, &v, 4);
    }
    out.data[6] = (out.data[6] & 0x0F) | 0x40; // version 4
    out.data[8] = (out.data[8] & 0x3F) | 0x80; // variant RFC 4122
}

} // namespace fw_uuid_detail
