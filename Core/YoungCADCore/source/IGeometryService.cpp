#include <YoungCADCore/IGeometryService.h>

namespace youngcad {

IGeometryService* IGeometryService::s_instance_ = nullptr;

IGeometryService* IGeometryService::instance() noexcept
{
    return s_instance_;
}

void IGeometryService::setInstance(IGeometryService* svc) noexcept
{
    s_instance_ = svc;
}

} // namespace youngcad
