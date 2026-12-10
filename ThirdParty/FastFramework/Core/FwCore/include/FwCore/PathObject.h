#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>

namespace fw {

// Wraps a filesystem path. All operations are UTF-8 based.
class FWCORE_EXPORT PathObject
{
public:
    PathObject() = default;
    explicit PathObject(const String& path);
    explicit PathObject(const char* path);
    PathObject(const PathObject&) = default;
    PathObject(PathObject&&) noexcept = default;
    PathObject& operator=(const PathObject&) = default;
    PathObject& operator=(PathObject&&) noexcept = default;

    // Core path components
    String path()         const;   // full path as stored
    String fileName()     const;   // "file.txt"
    String stem()         const;   // "file"
    String extension()    const;   // ".txt"
    String parentPath()   const;   // "/dir"
    String driveLetter()  const;   // "C:" on Windows, "" on Unix

    // Navigation
    PathObject parent()   const;
    PathObject joined(const String& component) const;
    PathObject operator/(const String& component) const;

    // Checks
    bool isAbsolute()  const noexcept;
    bool isRelative()  const noexcept;
    bool isEmpty()     const noexcept;
    bool exists()      const noexcept;
    bool isFile()      const noexcept;
    bool isDirectory() const noexcept;

    // Comparison
    bool operator==(const PathObject& o) const noexcept;
    bool operator!=(const PathObject& o) const noexcept;
    bool operator<(const PathObject& o)  const noexcept;

    // Utility
    String toString() const;

private:
    String path_;
};

} // namespace fw
