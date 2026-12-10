#include <FwCore/MemoryBinaryArchive.h>
#include <cstring>
#include <stdexcept>

namespace fw {

MemoryBinaryArchive::MemoryBinaryArchive()
    : reading_(false)
{}

MemoryBinaryArchive::MemoryBinaryArchive(const uint8_t* data, std::size_t size)
    : buffer_(data, data + size), reading_(true)
{}

MemoryBinaryArchive::MemoryBinaryArchive(std::vector<uint8_t> buffer)
    : buffer_(std::move(buffer)), reading_(true)
{}

bool MemoryBinaryArchive::isReading() const noexcept { return reading_; }

bool MemoryBinaryArchive::readBytes(void* buf, std::size_t count)
{
    if (!reading_ || pos_ + count > buffer_.size()) return false;
    std::memcpy(buf, buffer_.data() + pos_, count);
    pos_ += count;
    return true;
}

bool MemoryBinaryArchive::writeBytes(const void* buf, std::size_t count)
{
    if (reading_) return false;
    const uint8_t* bytes = static_cast<const uint8_t*>(buf);
    buffer_.insert(buffer_.end(), bytes, bytes + count);
    pos_ += count;
    return true;
}

bool MemoryBinaryArchive::seek(std::size_t pos)
{
    if (pos > buffer_.size()) return false;
    pos_ = pos;
    return true;
}

std::size_t MemoryBinaryArchive::tell() const { return pos_; }
bool        MemoryBinaryArchive::good() const noexcept { return true; }

std::vector<uint8_t> MemoryBinaryArchive::takeBuffer() noexcept
{
    return std::move(buffer_);
}

void MemoryBinaryArchive::reset()
{
    buffer_.clear();
    pos_ = 0;
    reading_ = false;
}

void MemoryBinaryArchive::resetToRead(std::vector<uint8_t> data)
{
    buffer_  = std::move(data);
    pos_     = 0;
    reading_ = true;
}

} // namespace fw
