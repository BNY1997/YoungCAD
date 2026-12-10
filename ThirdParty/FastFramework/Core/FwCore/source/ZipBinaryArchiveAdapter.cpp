#include <FwCore/ZipBinaryArchiveAdapter.h>

namespace fw {

class ZipBinaryArchiveAdapter::Impl {
public:
    bool reading = false;
};

ZipBinaryArchiveAdapter::ZipBinaryArchiveAdapter()
    : impl_(std::make_unique<Impl>())
{}
ZipBinaryArchiveAdapter::~ZipBinaryArchiveAdapter() = default;

bool ZipBinaryArchiveAdapter::isReading() const noexcept { return impl_->reading; }
bool ZipBinaryArchiveAdapter::readBytes(void*, std::size_t) { return false; }  // stub
bool ZipBinaryArchiveAdapter::writeBytes(const void*, std::size_t) { return false; }  // stub
bool ZipBinaryArchiveAdapter::good() const noexcept { return false; }

bool ZipBinaryArchiveAdapter::openEntry(const PathObject&, const String&, bool forRead)
{
    impl_->reading = forRead;
    return false; // stub: not implemented
}

void ZipBinaryArchiveAdapter::close() {}

} // namespace fw
