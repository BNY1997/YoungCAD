#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <memory>
#include <functional>

namespace fw {

// Base class for all framework objects.
// Provides runtime class name and dynamic creation support.
class FWCORE_EXPORT Object
{
public:
    Object() = default;
    virtual ~Object() = default;

    Object(const Object&) = delete;
    Object& operator=(const Object&) = delete;

    // Returns the runtime class name (e.g. "MyDataNode").
    virtual String className() const = 0;

    // Factory: create an instance by registered class name.
    // Returns nullptr if the class is not registered.
    static Object* dynamicCreate(const String& className);

    // Type-safe downcast helper (returns nullptr if types don't match).
    template<typename T>
    T* as() noexcept { return dynamic_cast<T*>(this); }

    template<typename T>
    const T* as() const noexcept { return dynamic_cast<const T*>(this); }
};

// Macro to declare className() in a derived class.
#define FW_DECLARE_CLASS(ClassName)                 \
    fw::String className() const override {          \
        return fw::String(#ClassName);               \
    }                                                \
    static fw::String staticClassName() {            \
        return fw::String(#ClassName);               \
    }

} // namespace fw
