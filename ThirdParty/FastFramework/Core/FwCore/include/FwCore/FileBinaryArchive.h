#pragma once

#include <FwCore/Export.h>
#include <FwCore/BinaryArchive.h>
#include <FwCore/PathObject.h>
#include <memory>

namespace fw {

// BinaryArchive backed by a file on disk.
class FWCORE_EXPORT FileBinaryArchive : public BinaryArchive
{
public:
    enum class Mode { Read, Write, Append };

    explicit FileBinaryArchive(const PathObject& path, Mode mode = Mode::Read);
    ~FileBinaryArchive() override;

    bool isReading() const noexcept override;
    bool readBytes(void* buf, std::size_t count) override;
    bool writeBytes(const void* buf, std::size_t count) override;
    bool seek(std::size_t pos) override;
    std::size_t tell() const override;
    bool good() const noexcept override;

    bool open(const PathObject& path, Mode mode);
    void close();
    bool isOpen() const noexcept;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw
