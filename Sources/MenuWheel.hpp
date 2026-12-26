#pragma once

#include <algorithm>
#include <cmath>

namespace desktop {

// Coordinates are relative to the game's Metal view, with Unity's lower-left origin.
struct WheelInput {
    double x{}, y{}, heightPoints{};
    double delta{};
    bool precise{}, deviceInverted{}, momentum{};

    bool valid() const {
        return x >= 0 && x <= 1 && y >= 0 && y <= 1 &&
               std::isfinite(heightPoints) && heightPoints > 0 && std::isfinite(delta) && delta != 0;
    }
};

inline double ExplorationWheel(double delta, bool precise) {
    // Scale the original packet once. Let the game smooth camera travel.
    constexpr double zoomPerNotch = 4.;
    return delta * (precise ? zoomPerNotch / 16. : zoomPerNotch);
}

// Menus follow macOS scrolling preferences. Only map zoom uses physical wheel direction.
inline float ListOffset(float current, float contentHeight, float viewHeight,
                          double unitsPerPoint, const WheelInput &input, double sensitivity = 0) {
    if (input.momentum || !input.valid() || !std::isfinite(current) || !std::isfinite(contentHeight) ||
        !std::isfinite(viewHeight) || viewHeight <= 0 || !std::isfinite(unitsPerPoint) || unitsPerPoint <= 0)
        return current;
    const double range = contentHeight - viewHeight;
    if (range <= 0.5) return current;
    // A 25-unit ScrollRect line travels 40 units on a wheel. Keep finer
    // per-list settings proportional, and let short lists take at least two steps.
    constexpr double defaultLine = 25.;
    const double line = std::isfinite(sensitivity) && sensitivity > 0 ? std::min(sensitivity, defaultLine) : defaultLine;
    const double step = input.precise ? unitsPerPoint * 0.8 : std::min(line * 1.6, range * 0.5);
    const double distance = input.delta * step;
    return static_cast<float>(std::clamp(std::clamp<double>(current, 0, range) - distance, 0., range));
}

} // namespace desktop
