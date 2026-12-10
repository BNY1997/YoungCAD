#pragma once

#include <FwCore/Export.h>
#include <cstdint>

namespace fw {

// A single Unicode code point, stored as UTF-32.
class FWCORE_EXPORT Char
{
public:
    Char() noexcept : value_(0) {}
    explicit Char(char32_t c) noexcept : value_(c) {}
    explicit Char(char c) noexcept : value_(static_cast<unsigned char>(c)) {}

    char32_t unicode() const noexcept { return value_; }
    bool isNull() const noexcept { return value_ == 0; }
    bool isSpace() const noexcept;
    bool isDigit() const noexcept;
    bool isAlpha() const noexcept;
    bool isAlphaNum() const noexcept;

    Char toLower() const noexcept;
    Char toUpper() const noexcept;

    bool operator==(const Char& o) const noexcept { return value_ == o.value_; }
    bool operator!=(const Char& o) const noexcept { return value_ != o.value_; }
    bool operator<(const Char& o) const noexcept { return value_ < o.value_; }

private:
    char32_t value_;
};

} // namespace fw
