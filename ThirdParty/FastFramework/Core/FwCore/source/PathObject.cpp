#include <FwCore/PathObject.h>
#include <filesystem>

namespace fw {

namespace fs = std::filesystem;

static fs::path toFsPath(const String& s) { return fs::path(s.toStdString()); }
static String   fromFsPath(const fs::path& p) { return String(p.string()); }

PathObject::PathObject(const String& path) : path_(path) {}
PathObject::PathObject(const char* path)   : path_(path ? path : "") {}

String PathObject::path()       const { return path_; }
String PathObject::fileName()   const { return fromFsPath(toFsPath(path_).filename()); }
String PathObject::stem()       const { return fromFsPath(toFsPath(path_).stem()); }
String PathObject::extension()  const { return fromFsPath(toFsPath(path_).extension()); }
String PathObject::parentPath() const { return fromFsPath(toFsPath(path_).parent_path()); }

String PathObject::driveLetter() const
{
    auto p = toFsPath(path_);
    if (p.has_root_name()) return fromFsPath(p.root_name());
    return {};
}

PathObject PathObject::parent() const
{
    return PathObject(fromFsPath(toFsPath(path_).parent_path()));
}

PathObject PathObject::joined(const String& component) const
{
    return PathObject(fromFsPath(toFsPath(path_) / fs::path(component.toStdString())));
}

PathObject PathObject::operator/(const String& component) const
{
    return joined(component);
}

bool PathObject::isAbsolute()  const noexcept
{
    try { return toFsPath(path_).is_absolute(); } catch (...) { return false; }
}
bool PathObject::isRelative()  const noexcept { return !isAbsolute(); }
bool PathObject::isEmpty()     const noexcept { return path_.empty(); }
bool PathObject::exists()      const noexcept
{
    try { return fs::exists(toFsPath(path_)); } catch (...) { return false; }
}
bool PathObject::isFile()      const noexcept
{
    try { return fs::is_regular_file(toFsPath(path_)); } catch (...) { return false; }
}
bool PathObject::isDirectory() const noexcept
{
    try { return fs::is_directory(toFsPath(path_)); } catch (...) { return false; }
}

bool PathObject::operator==(const PathObject& o) const noexcept { return path_ == o.path_; }
bool PathObject::operator!=(const PathObject& o) const noexcept { return path_ != o.path_; }
bool PathObject::operator<(const PathObject& o)  const noexcept { return path_ < o.path_; }

String PathObject::toString() const { return path_; }

} // namespace fw
