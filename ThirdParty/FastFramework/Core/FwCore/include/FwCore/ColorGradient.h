#pragma once

#include <FwCore/Export.h>
#include <FwCore/Color.h>
#include <vector>
#include <utility>

namespace fw {

// A gradient defined by color stops. Each stop is (position [0,1], Color).
class FWCORE_EXPORT ColorGradient
{
public:
    ColorGradient() = default;

    void addStop(float position, const Color& color);
    void clearStops();
    bool empty() const noexcept;
    std::size_t stopCount() const noexcept;

    const std::pair<float, Color>& stopAt(std::size_t index) const;

    // Sample the gradient at position t in [0, 1].
    Color sample(float t) const noexcept;

private:
    std::vector<std::pair<float, Color>> stops_;
};

} // namespace fw
