#include <FwCore/String.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include <algorithm>
#include <sstream>
#include <cwchar>
#include <cstdlib>

namespace fw {

const std::size_t String::npos = std::string::npos;

String::String() = default;
String::String(const char* utf8) : data_(utf8 ? utf8 : "") {}
String::String(const std::string& s) : data_(s) {}
String::String(std::string&& s) noexcept : data_(std::move(s)) {}
String::String(const String&) = default;
String::String(String&&) noexcept = default;
String::~String() = default;

String& String::operator=(const String& o) = default;
String& String::operator=(String&& o) noexcept = default;
String& String::operator=(const char* utf8) { data_ = utf8 ? utf8 : ""; return *this; }
String& String::operator=(const std::string& s) { data_ = s; return *this; }

const std::string& String::toStdString() const noexcept { return data_; }
const char*        String::c_str()       const noexcept { return data_.c_str(); }

std::wstring String::toStdWString() const
{
#ifdef _WIN32
    if (data_.empty()) return {};
    int needed = ::MultiByteToWideChar(CP_UTF8, 0, data_.c_str(),
                                       static_cast<int>(data_.size()), nullptr, 0);
    std::wstring ws(needed, L'\0');
    ::MultiByteToWideChar(CP_UTF8, 0, data_.c_str(),
                          static_cast<int>(data_.size()), ws.data(), needed);
    return ws;
#else
    std::wstring ws;
    std::mbstate_t state{};
    const char* src = data_.c_str();
    std::size_t len = std::mbsrtowcs(nullptr, &src, 0, &state);
    if (len == static_cast<std::size_t>(-1)) return {};
    ws.resize(len);
    src = data_.c_str();
    std::mbsrtowcs(ws.data(), &src, len + 1, &state);
    return ws;
#endif
}

String String::fromStdWString(const std::wstring& ws)
{
#ifdef _WIN32
    if (ws.empty()) return {};
    int needed = ::WideCharToMultiByte(CP_UTF8, 0, ws.c_str(),
                                       static_cast<int>(ws.size()),
                                       nullptr, 0, nullptr, nullptr);
    std::string s(needed, '\0');
    ::WideCharToMultiByte(CP_UTF8, 0, ws.c_str(),
                          static_cast<int>(ws.size()),
                          s.data(), needed, nullptr, nullptr);
    return String(std::move(s));
#else
    std::string s;
    std::mbstate_t state{};
    const wchar_t* src = ws.c_str();
    std::size_t len = std::wcsrtombs(nullptr, &src, 0, &state);
    if (len == static_cast<std::size_t>(-1)) return {};
    s.resize(len);
    src = ws.c_str();
    std::wcsrtombs(s.data(), &src, len + 1, &state);
    return String(std::move(s));
#endif
}

String String::fromInt(int v)
{
    return String(std::to_string(v));
}

String String::fromDouble(double v, int precision)
{
    std::ostringstream ss;
    ss.precision(precision);
    ss << std::fixed << v;
    return String(ss.str());
}

std::size_t String::size()  const noexcept { return data_.size(); }
bool        String::empty() const noexcept { return data_.empty(); }
void        String::clear() noexcept       { data_.clear(); }

char  String::at(std::size_t pos)         const { return data_.at(pos); }
char  String::operator[](std::size_t pos) const { return data_[pos]; }

bool String::operator==(const String& o) const noexcept { return data_ == o.data_; }
bool String::operator!=(const String& o) const noexcept { return data_ != o.data_; }
bool String::operator<(const String& o)  const noexcept { return data_ < o.data_; }

String  String::operator+(const String& o) const { return String(data_ + o.data_); }
String& String::operator+=(const String& o) { data_ += o.data_; return *this; }
String  String::operator+(const char* s) const { return String(data_ + (s ? s : "")); }
String& String::operator+=(const char* s) { if (s) data_ += s; return *this; }

std::size_t String::find(const String& sub, std::size_t pos) const noexcept
{
    return data_.find(sub.data_, pos);
}
std::size_t String::find(char c, std::size_t pos) const noexcept
{
    return data_.find(c, pos);
}
bool String::contains(const String& sub) const noexcept
{
    return data_.find(sub.data_) != std::string::npos;
}

String String::substr(std::size_t pos, std::size_t len) const
{
    return String(data_.substr(pos, len));
}

String String::trimmed() const
{
    auto b = data_.find_first_not_of(" \t\r\n\f\v");
    if (b == std::string::npos) return {};
    auto e = data_.find_last_not_of(" \t\r\n\f\v");
    return String(data_.substr(b, e - b + 1));
}

String String::toLower() const
{
    std::string s = data_;
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return String(std::move(s));
}

String String::toUpper() const
{
    std::string s = data_;
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return static_cast<char>(std::toupper(c)); });
    return String(std::move(s));
}

bool String::startsWith(const String& prefix) const noexcept
{
    return data_.size() >= prefix.data_.size() &&
           data_.compare(0, prefix.data_.size(), prefix.data_) == 0;
}

bool String::endsWith(const String& suffix) const noexcept
{
    if (suffix.data_.size() > data_.size()) return false;
    return data_.compare(data_.size() - suffix.data_.size(),
                         suffix.data_.size(), suffix.data_) == 0;
}

std::vector<String> String::split(const String& sep, bool skipEmpty) const
{
    std::vector<String> result;
    if (sep.empty()) { result.push_back(*this); return result; }
    std::size_t start = 0;
    std::size_t pos;
    while ((pos = data_.find(sep.data_, start)) != std::string::npos) {
        String part(data_.substr(start, pos - start));
        if (!skipEmpty || !part.empty())
            result.push_back(std::move(part));
        start = pos + sep.data_.size();
    }
    String tail(data_.substr(start));
    if (!skipEmpty || !tail.empty())
        result.push_back(std::move(tail));
    return result;
}

String String::join(const std::vector<String>& parts, const String& sep)
{
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) result += sep.data_;
        result += parts[i].data_;
    }
    return String(std::move(result));
}

String String::replaced(const String& from, const String& to) const
{
    if (from.empty()) return *this;
    std::string s = data_;
    std::size_t pos = 0;
    while ((pos = s.find(from.data_, pos)) != std::string::npos) {
        s.replace(pos, from.data_.size(), to.data_);
        pos += to.data_.size();
    }
    return String(std::move(s));
}

bool String::toInt(int& out) const noexcept
{
    try { out = std::stoi(data_); return true; }
    catch (...) { return false; }
}

bool String::toDouble(double& out) const noexcept
{
    try { out = std::stod(data_); return true; }
    catch (...) { return false; }
}

int    String::toIntOr(int def)       const noexcept { int v; return toInt(v) ? v : def; }
double String::toDoubleOr(double def) const noexcept { double v; return toDouble(v) ? v : def; }

// Free functions
String operator+(const char* lhs, const String& rhs)
{
    return String(std::string(lhs ? lhs : "") + rhs.toStdString());
}
bool operator==(const char* lhs, const String& rhs) noexcept
{
    return rhs == String(lhs);
}
bool operator!=(const char* lhs, const String& rhs) noexcept
{
    return !(lhs == rhs);
}

} // namespace fw
