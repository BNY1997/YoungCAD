#include <FwCore/WidgetProxy.h>

namespace fw {

void     WidgetProxy::attachWidget(uint64_t ref) noexcept { widgetRef_ = ref; }
void     WidgetProxy::detachWidget()             noexcept { widgetRef_ = 0; }
uint64_t WidgetProxy::getWidgetRef()   const noexcept { return widgetRef_; }
bool     WidgetProxy::hasWidget()      const noexcept { return widgetRef_ != 0; }
String   WidgetProxy::widgetType()     const { return "WidgetProxy"; }
String   WidgetProxy::objectName()     const { return {}; }

String RibbonBarProxy::widgetType()      const { return "RibbonBar"; }
String StatusBarProxy::widgetType()      const { return "StatusBar"; }
String QuickAccessBarProxy::widgetType() const { return "QuickAccessBar"; }
String OptionWidgetProxy::widgetType()   const { return "OptionWidget"; }

void StatusBarProxy::showMessage(const String& /*text*/, int /*timeoutMs*/) {}
void StatusBarProxy::clearMessage() {}

} // namespace fw
