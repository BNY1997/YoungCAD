#include <FwCore/Object.h>
#include <FwCore/DynamicCreate.h>

namespace fw {

Object* Object::dynamicCreate(const String& className)
{
    return DynamicCreatorFactory::instance().create(className);
}

} // namespace fw
