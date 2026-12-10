#include <FwCore/BinaryArchive.h>
#include <cstring>

namespace fw {

// Default seek/tell return false (unsupported).
bool        BinaryArchive::seek(std::size_t) { return false; }
std::size_t BinaryArchive::tell() const      { return 0; }

// ── Typed helpers ─────────────────────────────────────────────────────────────

#define FW_ARCHIVE_RW(T)                                            \
bool BinaryArchive::read(T& v)  { return readBytes(&v, sizeof(T)); } \
bool BinaryArchive::write(T v)  { return writeBytes(&v, sizeof(T)); }

FW_ARCHIVE_RW(bool)
FW_ARCHIVE_RW(int8_t)
FW_ARCHIVE_RW(uint8_t)
FW_ARCHIVE_RW(int16_t)
FW_ARCHIVE_RW(uint16_t)
FW_ARCHIVE_RW(int32_t)
FW_ARCHIVE_RW(uint32_t)
FW_ARCHIVE_RW(int64_t)
FW_ARCHIVE_RW(uint64_t)
FW_ARCHIVE_RW(float)
FW_ARCHIVE_RW(double)

#undef FW_ARCHIVE_RW

} // namespace fw
