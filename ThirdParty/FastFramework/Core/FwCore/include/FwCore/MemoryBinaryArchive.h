#pragma once

#include <FwCore/Export.h>
#include <FwCore/BinaryArchive.h>
#include <vector>
#include <cstdint>

namespace fw {

// BinaryArchive backed by an in-memory byte buffer.
class FWCORE_EXPORT MemoryBinaryArchive : public BinaryArchive
{
public:
    // Construct for writing (starts with empty buffer).
    MemoryBinaryArchive();

    // Construct for reading from an existing buffer (copy).
    MemoryBinaryArchive(const uint8_t* data, std::size_t size);
    explicit MemoryBinaryArchive(std::vector<uint8_t> buffer);

    ~MemoryBinaryArchive() override = default;

    bool isReading() const noexcept override;
    bool readBytes(void* buf, std::size_t count) override;
    bool writeBytes(const void* buf, std::size_t count) override;
    bool seek(std::size_t pos) override;
    std::size_t tell() const override;
    bool good() const noexcept override;

    // Access the written buffer (only valid when isWriting()).
    const std::vector<uint8_t>& buffer() const noexcept { return buffer_; }
    std::vector<uint8_t> takeBuffer() noexcept;

    void reset();
    void resetToRead(std::vector<uint8_t> data);

private:
    std::vector<uint8_t> buffer_;
    std::size_t          pos_     = 0;
    bool                 reading_ = false;
};

} // namespace fw
