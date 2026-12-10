#include <FwCore/AppUiInterface.h>

namespace fw {

AppUiInterface* AppUiInterface::s_instance_ = nullptr;

AppUiInterface* AppUiInterface::getUiInterface() noexcept { return s_instance_; }
void AppUiInterface::setUiInterface(AppUiInterface* ui) noexcept { s_instance_ = ui; }

} // namespace fw
