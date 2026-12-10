#pragma once

#include <FwCore/Export.h>
#include <FwCore/BinaryArchive.h>
#include <FwCore/PathObject.h>
#include <memory>

namespace fw {

// BinaryArchive adapter that wraps a zip entry for read or write.
// Stub implementation: full zip support requires a zip backend library.
class FWCORE_EXPORT ZipBinaryArchiveAdapter : public BinaryArchive
{
public:
    ZipBinaryArchiveAdapter();
    ~ZipBinaryArchiveAdapter() override;

    bool isReading() const noexcept override;
    bool readBytes(void* buf, std::size_t count) override;
    bool writeBytes(const void* buf, std::size_t count) override;
    bool good() const noexcept override;

    // Open a zip file and select an entry for reading or writing.
    bool openEntry(const PathObject& zipPath, const String& entryName, bool forRead);
    void close();

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw
