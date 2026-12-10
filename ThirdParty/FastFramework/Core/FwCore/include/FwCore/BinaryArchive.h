#pragma once

#include <FwCore/Export.h>
#include <cstddef>
#include <cstdint>

namespace fw {

// Abstract binary archive. Implementations provide File, Memory, and Zip variants.
// Archives support bidirectional serialization: the same serializeMembers()
// function is called for both reading and writing, determined by isReading().
class FWCORE_EXPORT BinaryArchive
{
public:
    virtual ~BinaryArchive() = default;

    virtual bool isReading() const noexcept = 0;
    bool isWriting() const noexcept { return !isReading(); }

    // Low-level byte I/O
    virtual bool readBytes(void* buf, std::size_t count) = 0;
    virtual bool writeBytes(const void* buf, std::size_t count) = 0;

    // Seek / tell (optional; return false if unsupported)
    virtual bool seek(std::size_t pos);
    virtual std::size_t tell() const;
    virtual bool good() const noexcept = 0;

    // Typed helpers built on readBytes/writeBytes
    bool read(bool& v);
    bool read(int8_t& v);
    bool read(uint8_t& v);
    bool read(int16_t& v);
    bool read(uint16_t& v);
    bool read(int32_t& v);
    bool read(uint32_t& v);
    bool read(int64_t& v);
    bool read(uint64_t& v);
    bool read(float& v);
    bool read(double& v);

    bool write(bool v);
    bool write(int8_t v);
    bool write(uint8_t v);
    bool write(int16_t v);
    bool write(uint16_t v);
    bool write(int32_t v);
    bool write(uint32_t v);
    bool write(int64_t v);
    bool write(uint64_t v);
    bool write(float v);
    bool write(double v);
};

// Serialize operator: routes to read() or write() depending on archive direction.
template<typename T>
BinaryArchive& operator&(BinaryArchive& ar, T& v);

} // namespace fw

#include <FwCore/TemplateInc/SerializeInterfaceTypesImpl.h>
