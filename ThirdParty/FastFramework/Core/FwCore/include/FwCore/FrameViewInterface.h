#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>
#include <FwCore/WidgetProxy.h>

namespace fw {

// Interface implemented by any view, editor, or panel registered with the Host.
// The Host calls these methods to manage the view lifecycle.
class FWCORE_EXPORT FrameViewInterface
{
public:
    virtual ~FrameViewInterface() = default;

    // Identification
    virtual String viewClassName() const = 0;
    virtual String viewTag()       const = 0;

    // Convert this view to a platform widget proxy.
    virtual WidgetProxy convertToWidget() = 0;

    // Data binding
    // Load data identified by dataTag into the UI. Returns true on success.
    virtual bool loadDataToUi(const String& dataTag) = 0;

    // Save UI data back to the data model. Returns true on success.
    virtual bool saveDataFromUi(const String& dataTag) = 0;

    // Returns true if the UI has unsaved changes.
    virtual bool needSaveUiData() const = 0;

    // Returns true if the view can be closed.
    // detailInfo receives a human-readable reason if the view cannot close.
    virtual bool canBeClose(String& detailInfo) const = 0;
};

} // namespace fw
