#pragma once
#include <FwCore/PropertyGridInterface.h>

namespace fw::appframe {

// Qt-based property grid widget (stub).
class FwPropertyGridWidget : public fw::PropertyGridInterface {
public:
    FwPropertyGridWidget() = default;
    void showWindow(bool) override   { visible_ = true;  }
    void hideWindow()    override    { visible_ = false; }
    void loadPropertyUiData(void*)   override {}
    void clearContent()              override {}
};

} // namespace fw::appframe
