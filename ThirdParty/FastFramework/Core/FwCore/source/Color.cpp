#include <FwCore/Color.h>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <algorithm>

namespace fw {

Color Color::fromRgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) noexcept
{
    return Color(r, g, b, a);
}

Color Color::fromRgbaF(float r, float g, float b, float a) noexcept
{
    auto clamp = [](float v) -> uint8_t {
        return static_cast<uint8_t>(std::max(0.0f, std::min(1.0f, v)) * 255.0f);
    };
    return Color(clamp(r), clamp(g), clamp(b), clamp(a));
}

Color Color::fromRgbaInt(uint32_t rgba) noexcept
{
    return Color(
        static_cast<uint8_t>((rgba >> 24) & 0xFF),
        static_cast<uint8_t>((rgba >> 16) & 0xFF),
        static_cast<uint8_t>((rgba >>  8) & 0xFF),
        static_cast<uint8_t>( rgba        & 0xFF));
}

Color Color::fromHex(const char* hex)
{
    if (!hex) return {};
    if (*hex == '#') ++hex;
    std::size_t len = std::strlen(hex);
    uint8_t r = 0, g = 0, b = 0, a = 255;
    if (len >= 6) {
        char buf[3] = {};
        buf[0] = hex[0]; buf[1] = hex[1]; r = static_cast<uint8_t>(std::strtol(buf, nullptr, 16));
        buf[0] = hex[2]; buf[1] = hex[3]; g = static_cast<uint8_t>(std::strtol(buf, nullptr, 16));
        buf[0] = hex[4]; buf[1] = hex[5]; b = static_cast<uint8_t>(std::strtol(buf, nullptr, 16));
    }
    if (len >= 8) {
        char buf[3] = { hex[6], hex[7], '\0' };
        a = static_cast<uint8_t>(std::strtol(buf, nullptr, 16));
    }
    return Color(r, g, b, a);
}

uint32_t Color::toRgbaInt() const noexcept
{
    return (static_cast<uint32_t>(r_) << 24) |
           (static_cast<uint32_t>(g_) << 16) |
           (static_cast<uint32_t>(b_) <<  8) |
            static_cast<uint32_t>(a_);
}

uint32_t Color::toArgbInt() const noexcept
{
    return (static_cast<uint32_t>(a_) << 24) |
           (static_cast<uint32_t>(r_) << 16) |
           (static_cast<uint32_t>(g_) <<  8) |
            static_cast<uint32_t>(b_);
}

const char* Color::toHex() const
{
    if (a_ == 255)
        std::snprintf(hexBuf_, sizeof(hexBuf_), "#%02X%02X%02X", r_, g_, b_);
    else
        std::snprintf(hexBuf_, sizeof(hexBuf_), "#%02X%02X%02X%02X", r_, g_, b_, a_);
    return hexBuf_;
}

Color Color::lerp(const Color& a, const Color& b, float t) noexcept
{
    t = std::max(0.0f, std::min(1.0f, t));
    auto mix = [t](uint8_t x, uint8_t y) -> uint8_t {
        return static_cast<uint8_t>(x + (y - x) * t);
    };
    return Color(mix(a.r_, b.r_), mix(a.g_, b.g_), mix(a.b_, b.b_), mix(a.a_, b.a_));
}

Color Color::withAlpha(uint8_t a) const noexcept
{
    return Color(r_, g_, b_, a);
}

bool Color::operator==(const Color& o) const noexcept
{
    return r_ == o.r_ && g_ == o.g_ && b_ == o.b_ && a_ == o.a_;
}
bool Color::operator!=(const Color& o) const noexcept { return !(*this == o); }

} // namespace fw
