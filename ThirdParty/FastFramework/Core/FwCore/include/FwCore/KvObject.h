#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/SerializeInterface.h>
#include <vector>
#include <memory>

namespace fw {

// Key-value store with string keys and string values.
// Supports serialization through SerializeInterface.
class FWCORE_EXPORT KvObject : public SerializeInterface
{
public:
    KvObject();
    KvObject(const KvObject& other);
    KvObject(KvObject&& other) noexcept;
    KvObject& operator=(const KvObject& other);
    KvObject& operator=(KvObject&& other) noexcept;
    ~KvObject() override;

    void   setValue(const String& key, const String& value);
    String getValue(const String& key, const String& def = {}) const;
    bool   hasKey(const String& key) const noexcept;
    void   removeKey(const String& key);
    void   clear();

    std::vector<String> keys() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void serializeMembers(BinaryArchive& ar) override;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace fw

#include <FwCore/TemplateInc/KvObjectImpl.h>
