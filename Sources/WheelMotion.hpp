#pragma once

#include "MenuWheel.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>

namespace desktop::wheel {

inline double Now() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// Only numeric state survives a frame. Reacquire the visible control before
// every write so a dialog or a newly created map cannot inherit old motion.
class WheelMotion {
public:
    enum class Kind { list, zoom };
    static constexpr double duration = .120;
    bool active() const { return active_; }
    bool rendering() const { return rendering_; }
    void cancel() { active_ = false; }

    template<typename Route>
    bool receive(const WheelInput &event, double now, Route route) {
        if (event.momentum) return true;
        if (!event.valid() || !std::isfinite(now)) return false;
        input_ = event;
        now_ = now;
        matched_ = false;
        const bool handled = route(input_, *this);
        if (!matched_) cancel();
        return handled;
    }

    template<typename Route>
    void frame(double now, Route route) {
        if (!active_) return;
        if (!std::isfinite(now) || now < lastTime_ || now > end_ + .25) {
            cancel();
            return;
        }
        if (now == lastTime_) return;
        now_ = now;
        matched_ = false;
        rendering_ = true;
        route(input_, *this);
        rendering_ = false;
        if (!matched_) cancel();
    }

    // Add new input to the destination, never to the intermediate position.
    // Repeated input can extend the finish time, but does not reset the clock
    // of the previous rendered frame, even at high mouse report rates.
    template<typename Target>
    float position(Kind kind, int instance, float current, Target target) {
        if (!std::isfinite(current)) return current;
        // Lists track UI units from the top. Sliders track a fraction of their range.
        const float tolerance = kind == Kind::list ? .05f : .002f;
        const bool same = active_ && kind == kind_ && instance == id_ &&
                          std::abs(current - shown_) < tolerance;
        if (rendering_) {
            if (!same) return current;
            matched_ = true;
            if (now_ >= end_) {
                cancel();
                return goal_;
            }
            const double left = (end_ - now_) / (end_ - lastTime_);
            lastTime_ = now_;
            shown_ = static_cast<float>(goal_ + (shown_ - goal_) * left * left);
            return shown_;
        }
        const float next = target(same ? goal_ : current);
        if (!std::isfinite(next)) return current;
        if (!instance) return next;
        if (!same) {
            shown_ = current;
            lastTime_ = now_;
        }
        kind_ = kind;
        id_ = instance;
        goal_ = next;
        end_ = now_ + duration;
        matched_ = true;
        active_ = goal_ != shown_;
        return current;
    }

private:
    WheelInput input_{};
    Kind kind_{};
    int id_{};
    float goal_{}, shown_{};
    double now_{}, lastTime_{}, end_{};
    bool active_{}, rendering_{}, matched_{};
};

} // namespace desktop::wheel
