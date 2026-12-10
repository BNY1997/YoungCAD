#pragma once

#include <FwCore/Export.h>
#include <FwCore/String.h>

namespace fw {

class KvObject;

// Interface for a property grid widget.
// Implementations (AppFrame) provide the actual property editor UI.
class FWCORE_EXPORT PropertyGridInterface
{
public:
    virtual ~PropertyGridInterface() = default;

    // Show the property grid window and optionally set focus.
    virtual void showWindow(bool setFocus = false) = 0;
    virtual void hideWindow() = 0;

    // Load property data from an object implementing PropertyNotificationInterface.
    virtual void loadPropertyUiData(void* obj) = 0;

    // Clear all displayed properties.
    virtual void clearContent() = 0;

    bool isVisible() const noexcept { return visible_; }

protected:
    bool visible_ = false;
};

// Interface for objects whose properties can be edited in a PropertyGrid.
class FWCORE_EXPORT PropertyNotificationInterface
{
public:
    virtual ~PropertyNotificationInterface() = default;

    // Called by the property grid after the user changes a property value.
    // propertyData contains the full set of current property key-value pairs.
    virtual bool onPropertyItemsChanged(const KvObject& propertyData) = 0;

    // Return the current property key-value data for display in the grid.
    virtual KvObject getPropertyData() const = 0;

    // Raise the property grid window and load this object's properties.
    virtual void showPropertyWindow(bool setFocus = false) = 0;
};

} // namespace fw
