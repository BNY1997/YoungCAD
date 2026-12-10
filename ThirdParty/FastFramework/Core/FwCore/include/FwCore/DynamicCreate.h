#pragma once

#include <FwCore/Export.h>
#include <FwCore/Object.h>
#include <FwCore/String.h>
#include <functional>
#include <unordered_map>
#include <memory>

namespace fw {

// Factory for dynamically creating Object-derived classes by name.
// Use FW_REGISTER_DYNAMIC_CLASS(ClassName) in .cpp files to register.
class FWCORE_EXPORT DynamicCreatorFactory
{
public:
    using CreatorFunc = std::function<Object*()>;

    static DynamicCreatorFactory& instance();

    // Register a creator function for a class name.
    bool registerClass(const String& className, CreatorFunc creator);

    // Unregister a class (called by DynamicCreatorRegistrationGuard destructor).
    bool unregisterClass(const String& className);

    // Create an instance by class name. Returns nullptr if not registered.
    Object* create(const String& className) const;

    bool isRegistered(const String& className) const noexcept;

private:
    DynamicCreatorFactory() = default;
    std::unordered_map<std::string, CreatorFunc> registry_;
};

// RAII guard for class registration lifetime.
class FWCORE_EXPORT DynamicCreatorRegistrationGuard
{
public:
    using CreatorFunc = DynamicCreatorFactory::CreatorFunc;

    DynamicCreatorRegistrationGuard(const char* className, CreatorFunc creator);
    ~DynamicCreatorRegistrationGuard();

    DynamicCreatorRegistrationGuard(const DynamicCreatorRegistrationGuard&) = delete;
    DynamicCreatorRegistrationGuard& operator=(const DynamicCreatorRegistrationGuard&) = delete;

private:
    String className_;
};

} // namespace fw

// Macro to register a class with DynamicCreatorFactory.
// Place in the .cpp file of the derived class.
//
// Example:
//   FW_REGISTER_DYNAMIC_CLASS(MyDataNode);
#define FW_REGISTER_DYNAMIC_CLASS(ClassName)                              \
    static const ::fw::DynamicCreatorRegistrationGuard                    \
        FW_REG_##ClassName##_(#ClassName, []() -> ::fw::Object* {         \
            return new ClassName();                                        \
        })

#include <FwCore/TemplateInc/DynamicCreateImpl.h>
