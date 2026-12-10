#pragma once

#include <FwCore/Export.h>
#include <cstdint>

namespace fw {

// RGBA color value. Each channel is in [0, 255].
class FWCORE_EXPORT Color
{
public:
    Color() noexcept : r_(0), g_(0), b_(0), a_(255) {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) noexcept
        : r_(r), g_(g), b_(b), a_(a) {}

    // Factory
    static Color fromRgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) noexcept;
    static Color fromRgbaF(float r, float g, float b, float a = 1.0f) noexcept;
    static Color fromRgbaInt(uint32_t rgba) noexcept;  // 0xRRGGBBAA
    static Color fromHex(const char* hex);             // "#RRGGBB" or "#RRGGBBAA"

    // Channels
    uint8_t r() const noexcept { return r_; }
    uint8_t g() const noexcept { return g_; }
    uint8_t b() const noexcept { return b_; }
    uint8_t a() const noexcept { return a_; }

    void setR(uint8_t v) noexcept { r_ = v; }
    void setG(uint8_t v) noexcept { g_ = v; }
    void setB(uint8_t v) noexcept { b_ = v; }
    void setA(uint8_t v) noexcept { a_ = v; }

    // Floating-point channels in [0, 1]
    float rF() const noexcept { return r_ / 255.0f; }
    float gF() const noexcept { return g_ / 255.0f; }
    float bF() const noexcept { return b_ / 255.0f; }
    float aF() const noexcept { return a_ / 255.0f; }

    // Conversion
    uint32_t toRgbaInt() const noexcept;
    uint32_t toArgbInt() const noexcept;
    // Returns "#RRGGBB" or "#RRGGBBAA" if alpha != 255
    const char* toHex()  const;

    // Blending
    static Color lerp(const Color& a, const Color& b, float t) noexcept;
    Color withAlpha(uint8_t a) const noexcept;

    // Comparison
    bool operator==(const Color& o) const noexcept;
    bool operator!=(const Color& o) const noexcept;

    // Predefined colors
    static Color black()   noexcept { return {  0,   0,   0}; }
    static Color white()   noexcept { return {255, 255, 255}; }
    static Color red()     noexcept { return {255,   0,   0}; }
    static Color green()   noexcept { return {  0, 255,   0}; }
    static Color blue()    noexcept { return {  0,   0, 255}; }
    static Color transparent() noexcept { return {  0,   0,   0, 0}; }

private:
    uint8_t r_, g_, b_, a_;
    mutable char hexBuf_[10]{};
};

} // namespace fw
