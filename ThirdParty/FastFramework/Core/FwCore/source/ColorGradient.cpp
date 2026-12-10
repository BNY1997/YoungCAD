#include <FwCore/ColorGradient.h>
#include <stdexcept>
#include <algorithm>

namespace fw {

void ColorGradient::addStop(float position, const Color& color)
{
    stops_.emplace_back(position, color);
    std::sort(stops_.begin(), stops_.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });
}

void ColorGradient::clearStops() { stops_.clear(); }
bool ColorGradient::empty() const noexcept { return stops_.empty(); }
std::size_t ColorGradient::stopCount() const noexcept { return stops_.size(); }

const std::pair<float, Color>& ColorGradient::stopAt(std::size_t index) const
{
    return stops_.at(index);
}

Color ColorGradient::sample(float t) const noexcept
{
    if (stops_.empty()) return {};
    if (t <= stops_.front().first) return stops_.front().second;
    if (t >= stops_.back().first)  return stops_.back().second;

    for (std::size_t i = 1; i < stops_.size(); ++i) {
        if (t <= stops_[i].first) {
            float range = stops_[i].first - stops_[i-1].first;
            float local = (range > 0.0f) ? (t - stops_[i-1].first) / range : 0.0f;
            return Color::lerp(stops_[i-1].second, stops_[i].second, local);
        }
    }
    return stops_.back().second;
}

} // namespace fw
