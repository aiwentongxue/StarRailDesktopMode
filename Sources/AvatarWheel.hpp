#pragma once

#include "MenuWheel.hpp"
#include <cstdint>

namespace desktop::wheel {

// Keep a destination in the character preview's local distance units.
// The client owns interpolation and framing. Only numbers survive a frame.
class AvatarWheel {
public:
    static constexpr float nearZ = 1.f, farZ = 5.f;
    static constexpr double travel = (farZ - nearZ) / 5.;
    static bool inRange(float z) { return z >= nearZ - .01f && z <= farZ + .01f; }

    void cancel() { *this = {}; }
    bool active() const { return pending_ || tracking_; }

    bool receive(int panel, float z, const WheelInput &input, double now) {
        if (!panel || !inRange(z) || !input.valid() || input.momentum || !std::isfinite(now)) return false;
        if (panel != panel_ || now < last_ || now - last_ > .65) {
            cancel();
            panel_ = panel;
            goal_ = z;
        }
        // Match the direction and the point-to-notch conversion of exploration.
        const double steps = input.delta / (input.precise ? 16. : 1.);
        const auto next = std::clamp(goal_ - steps * travel, double(nearZ), double(farZ));
        if (std::abs(next - goal_) < 1e-7) return true;
        goal_ = next;
        pending_ = true;
        last_ = now;
        return true;
    }

    bool sample(uint32_t frame, double now, float &value, auto readView) {
        if (!active()) return false;
        if (!(now >= last_ && now - last_ < (pending_ ? .12 : .65))) {
            cancel();
            return false;
        }
        if (tracking_ && frame_ == frame) {
            value = value_;
            return sent_;
        }

        // A second input interrupts the game's ease. Measure the last frame
        // of camera travel, not the time between wheel events. Just observing
        // an in-flight zoom must never emit another scroll.
        float z{}, seconds{};
        if (!readView(pending_ ? panel_ : 0, z, seconds) || !inRange(z) ||
            !(seconds >= .001f && seconds <= .25f)) {
            cancel();
            return false;
        }
        const bool adjacent = tracking_ && frame - frame_ == 1;
        if (!adjacent) {
            started_ = now;
            startFrame_ = frame;
        }
        const double moved = previousZ_ - z;
        previousZ_ = z;
        frame_ = frame;
        tracking_ = true;
        sent_ = false;
        if (!pending_) {
            if (std::abs(moved) < .0001 && std::abs(z - applied_) < .002) cancel();
            return false;
        }
        pending_ = false;
        if (adjacent && std::abs(goal_ - applied_) < 1e-7) return false;

        // At a retarget the native preview uses the previous destination
        // plus about 141 ms of camera velocity. Average the observed frame
        // period so one slow frame cannot set the rate for the whole zoom.
        // Bound the estimate to the remaining motion, including a reversal.
        double base = z;
        if (adjacent && moved * (z - applied_) >= 0. && frame != startFrame_) {
            const double period = (now - started_) / (frame - startFrame_);
            const double limit = 2. * std::abs(z - applied_);
            if (period > .003 && period < .1)
                base = applied_ + std::clamp(.141 * moved / period, -limit, limit);
        }
        // Star Rail scales each packet by 16 * deltaTime on its input frame.
        value = value_ = static_cast<float>((base - goal_) / (16. * seconds));
        applied_ = goal_;
        sent_ = true;
        return true;
    }

private:
    double last_{}, goal_{}, applied_{}, started_{};
    int panel_{};
    uint32_t frame_{}, startFrame_{};
    float value_{}, previousZ_{};
    bool pending_{}, tracking_{}, sent_{};
};

} // namespace desktop::wheel
