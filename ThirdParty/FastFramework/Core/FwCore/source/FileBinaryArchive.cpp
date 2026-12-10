#include <FwCore/FileBinaryArchive.h>
#include <cstdio>

namespace fw {

class FileBinaryArchive::Impl {
public:
    FILE* fp   = nullptr;
    Mode  mode = Mode::Read;
    bool  ok   = false;
};

FileBinaryArchive::FileBinaryArchive(const PathObject& path, Mode mode)
    : impl_(std::make_unique<Impl>())
{
    open(path, mode);
}

FileBinaryArchive::~FileBinaryArchive() { close(); }

bool FileBinaryArchive::open(const PathObject& path, Mode mode)
{
    close();
    impl_->mode = mode;
    const char* modeStr = (mode == Mode::Read) ? "rb"
                        : (mode == Mode::Append) ? "ab"
                        : "wb";
    impl_->fp = std::fopen(path.path().c_str(), modeStr);
    impl_->ok = impl_->fp != nullptr;
    return impl_->ok;
}

void FileBinaryArchive::close()
{
    if (impl_->fp) { std::fclose(impl_->fp); impl_->fp = nullptr; }
    impl_->ok = false;
}

bool FileBinaryArchive::isOpen() const noexcept { return impl_->fp != nullptr; }
bool FileBinaryArchive::isReading() const noexcept { return impl_->mode == Mode::Read; }

bool FileBinaryArchive::readBytes(void* buf, std::size_t count)
{
    if (!impl_->fp || !isReading()) return false;
    impl_->ok = std::fread(buf, 1, count, impl_->fp) == count;
    return impl_->ok;
}

bool FileBinaryArchive::writeBytes(const void* buf, std::size_t count)
{
    if (!impl_->fp || isReading()) return false;
    impl_->ok = std::fwrite(buf, 1, count, impl_->fp) == count;
    return impl_->ok;
}

bool FileBinaryArchive::seek(std::size_t pos)
{
    if (!impl_->fp) return false;
    impl_->ok = std::fseek(impl_->fp, static_cast<long>(pos), SEEK_SET) == 0;
    return impl_->ok;
}

std::size_t FileBinaryArchive::tell() const
{
    if (!impl_->fp) return 0;
    return static_cast<std::size_t>(std::ftell(impl_->fp));
}

bool FileBinaryArchive::good() const noexcept { return impl_->ok; }

} // namespace fw
