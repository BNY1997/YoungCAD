#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <cstdint>

namespace fw {

// Platform-neutral widget proxy.
// Wraps a native widget reference as an opaque integer handle.
// Qt/platform implementations in AppFrame attach/detach real widget objects.
class FWCORE_EXPORT WidgetProxy
{
public:
    WidgetProxy() noexcept = default;
    virtual ~WidgetProxy() = default;

    void     attachWidget(uint64_t widgetRef) noexcept;
    void     detachWidget() noexcept;
    uint64_t getWidgetRef() const noexcept;
    bool     hasWidget()    const noexcept;

    virtual String widgetType()  const;
    virtual String objectName()  const;

private:
    uint64_t widgetRef_ = 0;
};

// ── Specialised proxies ───────────────────────────────────────────────────────

class FWCORE_EXPORT RibbonBarProxy : public WidgetProxy
{
public:
    String widgetType() const override;
};

class FWCORE_EXPORT StatusBarProxy : public WidgetProxy
{
public:
    String widgetType() const override;

    void showMessage(const String& text, int timeoutMs = 0);
    void clearMessage();
};

class FWCORE_EXPORT QuickAccessBarProxy : public WidgetProxy
{
public:
    String widgetType() const override;
};

class FWCORE_EXPORT OptionWidgetProxy : public WidgetProxy
{
public:
    String widgetType() const override;
};

} // namespace fw
