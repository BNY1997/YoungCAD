#include <FwCore/KvObject.h>
#include <FwCore/BinaryArchive.h>
#include <FwCore/TemplateInc/SerializeInterfaceImpl.h>
#include <map>

namespace fw {

class KvObject::Impl {
public:
    std::map<std::string, std::string> map;
};

KvObject::KvObject() : impl_(std::make_unique<Impl>()) {}
KvObject::~KvObject() = default;
KvObject::KvObject(const KvObject& o) : impl_(std::make_unique<Impl>(*o.impl_)) {}
KvObject::KvObject(KvObject&&) noexcept = default;
KvObject& KvObject::operator=(const KvObject& o) { *impl_ = *o.impl_; return *this; }
KvObject& KvObject::operator=(KvObject&&) noexcept = default;

void KvObject::setValue(const String& key, const String& value)
{
    impl_->map[key.toStdString()] = value.toStdString();
}

String KvObject::getValue(const String& key, const String& def) const
{
    auto it = impl_->map.find(key.toStdString());
    return it != impl_->map.end() ? String(it->second) : def;
}

bool KvObject::hasKey(const String& key) const noexcept
{
    return impl_->map.count(key.toStdString()) > 0;
}

void KvObject::removeKey(const String& key)
{
    impl_->map.erase(key.toStdString());
}

void KvObject::clear() { impl_->map.clear(); }

std::vector<String> KvObject::keys() const
{
    std::vector<String> result;
    result.reserve(impl_->map.size());
    for (const auto& kv : impl_->map)
        result.emplace_back(kv.first);
    return result;
}

std::size_t KvObject::size()  const noexcept { return impl_->map.size(); }
bool        KvObject::empty() const noexcept { return impl_->map.empty(); }

void KvObject::serializeMembers(BinaryArchive& ar)
{
    uint32_t count = static_cast<uint32_t>(impl_->map.size());
    ar & count;
    if (ar.isReading()) {
        impl_->map.clear();
        for (uint32_t i = 0; i < count; ++i) {
            String k, v;
            detail::serializeString(ar, k);
            detail::serializeString(ar, v);
            impl_->map[k.toStdString()] = v.toStdString();
        }
    } else {
        for (auto& kv : impl_->map) {
            String k(kv.first), v(kv.second);
            detail::serializeString(ar, k);
            detail::serializeString(ar, v);
        }
    }
}

} // namespace fw
