#pragma once

#include <FwCore/Export.h>
#include <string>
#include <vector>
#include <cstddef>

namespace fw {

class Char;

// UTF-8 string wrapper. Thin layer over std::string with convenience APIs.
// All positions and counts are in bytes unless otherwise noted.
class FWCORE_EXPORT String
{
public:
    String();
    String(const char* utf8);
    String(const std::string& s);
    String(std::string&& s) noexcept;
    String(const String& other);
    String(String&& other) noexcept;
    ~String();

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;
    String& operator=(const char* utf8);
    String& operator=(const std::string& s);

    // Conversion
    const std::string& toStdString() const noexcept;
    const char*        c_str()       const noexcept;
    std::wstring       toStdWString() const;
    static String fromStdWString(const std::wstring& ws);
    static String fromInt(int v);
    static String fromDouble(double v, int precision = 6);

    // Size / emptiness
    std::size_t size()   const noexcept;
    std::size_t length() const noexcept { return size(); }
    bool        empty()  const noexcept;
    void        clear()  noexcept;

    // Element access
    char  at(std::size_t pos) const;
    char  operator[](std::size_t pos) const;

    // Comparison (case-sensitive)
    bool operator==(const String& o) const noexcept;
    bool operator!=(const String& o) const noexcept;
    bool operator<(const String& o)  const noexcept;

    // Concatenation
    String  operator+(const String& o) const;
    String& operator+=(const String& o);
    String  operator+(const char* s) const;
    String& operator+=(const char* s);

    // Search
    std::size_t find(const String& sub, std::size_t pos = 0) const noexcept;
    std::size_t find(char c, std::size_t pos = 0)            const noexcept;
    bool contains(const String& sub) const noexcept;

    static const std::size_t npos;

    // Substring
    String substr(std::size_t pos, std::size_t len = npos) const;

    // Trim / case
    String trimmed()   const;
    String toLower()   const;
    String toUpper()   const;

    // Predicates
    bool startsWith(const String& prefix) const noexcept;
    bool endsWith(const String& suffix)   const noexcept;

    // Split / join
    std::vector<String> split(const String& sep, bool skipEmpty = false) const;
    static String join(const std::vector<String>& parts, const String& sep);

    // Replace
    String replaced(const String& from, const String& to) const;

    // Integer / double parsing (returns false on failure)
    bool toInt(int& out)       const noexcept;
    bool toDouble(double& out) const noexcept;
    int    toIntOr(int    def = 0)    const noexcept;
    double toDoubleOr(double def = 0) const noexcept;

private:
    std::string data_;
};

// Convenience free functions
FWCORE_EXPORT String operator+(const char* lhs, const String& rhs);
FWCORE_EXPORT bool   operator==(const char* lhs, const String& rhs) noexcept;
FWCORE_EXPORT bool   operator!=(const char* lhs, const String& rhs) noexcept;

} // namespace fw

// Allow fw::String in standard hash maps
#include <functional>
namespace std {
template<>
struct hash<fw::String> {
    std::size_t operator()(const fw::String& s) const noexcept {
        return std::hash<std::string>{}(s.toStdString());
    }
};
} // namespace std
