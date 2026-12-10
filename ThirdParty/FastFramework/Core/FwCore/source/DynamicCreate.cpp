#include <FwCore/DynamicCreate.h>
#include <mutex>

namespace fw {

DynamicCreatorFactory& DynamicCreatorFactory::instance()
{
    static DynamicCreatorFactory inst;
    return inst;
}

bool DynamicCreatorFactory::registerClass(const String& className, CreatorFunc creator)
{
    auto key = className.toStdString();
    registry_[key] = std::move(creator);
    return true;
}

bool DynamicCreatorFactory::unregisterClass(const String& className)
{
    return registry_.erase(className.toStdString()) > 0;
}

Object* DynamicCreatorFactory::create(const String& className) const
{
    auto it = registry_.find(className.toStdString());
    if (it == registry_.end()) return nullptr;
    return it->second ? it->second() : nullptr;
}

bool DynamicCreatorFactory::isRegistered(const String& className) const noexcept
{
    return registry_.count(className.toStdString()) > 0;
}

DynamicCreatorRegistrationGuard::DynamicCreatorRegistrationGuard(
    const char* className, CreatorFunc creator)
    : className_(className)
{
    DynamicCreatorFactory::instance().registerClass(className_, std::move(creator));
}

DynamicCreatorRegistrationGuard::~DynamicCreatorRegistrationGuard()
{
    DynamicCreatorFactory::instance().unregisterClass(className_);
}

} // namespace fw
