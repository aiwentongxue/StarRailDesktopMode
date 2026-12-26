#include "WheelControls.hpp"
#include "AvatarWheel.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>

using desktop::ListOffset;
using desktop::WheelInput;
using namespace desktop::wheel;

static bool Close(float value, float expected) { return std::abs(value - expected) < 1e-5f; }

static void TestAvatarWheel() {
    WheelInput one{.5, .5, 800, 1, false, true, false};
    AvatarWheel wheel;
    float z = 5, dt = 1.f / 60, value{};
    unsigned reads{};
    auto view = [&](int panel, float &position, float &seconds) {
        ++reads;
        position = z;
        seconds = dt;
        return !panel || panel == 7;
    };
    assert(!wheel.sample(0, 0, value, view) && !reads);
    assert(!wheel.receive(0, z, one, 0));
    assert(!wheel.receive(7, 12, one, 0));
    assert(!wheel.receive(7, NAN, one, 0));
    auto invalid = one;
    invalid.momentum = true;
    assert(!wheel.receive(7, z, invalid, 0));
    invalid.momentum = false;
    invalid.delta = INFINITY;
    assert(!wheel.receive(7, z, invalid, 0));
    for (float fps : {30.f, 60.f, 120.f}) {
        wheel.cancel();
        dt = 1.f / fps;
        z = 5;
        float lastZ = z, lastTarget = z;
        for (uint32_t i = 0; i < 5; ++i) {
            const double time = 1. + i / fps;
            assert(wheel.receive(7, z, one, time));
            unsigned old = reads;
            assert(wheel.sample(i, time + .001, value, view));
            float replay{};
            assert(wheel.sample(i, time + .002, replay, view) && replay == value && reads == old + 1);
            const auto base = lastTarget + (lastZ - z) * (.141f / dt);
            const float goal = base - 16 * dt * value;
            assert(Close(goal, 5.f - (i + 1) * .8f));
            // Advance only part of the ease before receiving the next notch.
            lastTarget = goal;
            lastZ = z;
            z += (goal - z) * .02f;
        }
        assert(wheel.receive(7, z, one, 1. + 5 / fps));
        assert(!wheel.sample(5, 1. + 5 / fps + .002, value, view));
        auto back = one;
        back.delta = -1;
        assert(wheel.receive(7, z, back, 1. + 6 / fps));
        assert(wheel.sample(6, 1. + 6 / fps + .002, value, view));
        assert(Close(lastTarget - 16 * dt * value, 1.8f));
        assert(!wheel.sample(7, 1. + 7 / fps + .002, value, view));
    }

    // A coalesced three-notch packet, fractional points, and split events
    // during one game frame must produce the same native destination.
    z = 5;
    for (int parts : {1, 3, 8, 24}) {
        wheel.cancel();
        one.delta = 3. / parts;
        one.precise = parts > 3;
        if (one.precise) one.delta *= 16;
        for (int j = 0; j < parts; ++j) assert(wheel.receive(7, z, one, 3));
        assert(wheel.sample(30, 3.01, value, view));
        assert(Close(z - 16 * dt * value, 2.6f));
    }
    assert(wheel.receive(8, z, one, 3.02));
    assert(!wheel.sample(31, 3.03, value, view) && !wheel.active());
    assert(wheel.receive(7, z, one, 4));
    assert(!wheel.sample(32, 4.2, value, view));
    assert(wheel.receive(7, z, one, 5));
    wheel.cancel();
    assert(!wheel.sample(34, 5.01, value, view));
    for (float bad : {0.f, NAN, .5f}) {
        dt = bad;
        assert(wheel.receive(7, z, one, 6));
        assert(!wheel.sample(40, 6.01, value, view) && !wheel.active());
    }
}

int main() {
    TestAvatarWheel();
    WheelInput input{.85, .51, 900, 1, false, false, false};
    assert(input.valid());
    const auto up = ListOffset(450, 1600, 700, 2, input);
    assert(up == 410);
    // Star Rail 4.8 has a 726-unit viewport. A notch must travel the
    // same distance across window sizes and different loaded row counts.
    assert(ListOffset(200, 1296, 726, 1.2, input) == 160);
    assert(ListOffset(200, 1470, 900, .9, input) == 160);
    input.delta = 3;
    assert(ListOffset(200, 1296, 726, 1.2, input) == 80);
    input.delta = 1;
    assert(Close(ListOffset(200, 1296, 726, 1.2, input, 12), 180.8f));
    assert(Close(ListOffset(0, 745, 700, 1., input), 0.f));
    assert(Close(ListOffset(45, 745, 700, 1., input), 22.5f));
    for (double value : {0., -1., 100., std::numeric_limits<double>::quiet_NaN()})
        assert(ListOffset(200, 1296, 726, 1.2, input, value) == 160);
    input.deviceInverted = true;
    assert(ListOffset(450, 1600, 700, 2, input) == up);
    input.delta = -1;
    assert(ListOffset(up, 1600, 700, 2, input) == 450);
    input.precise = true;
    input.delta = -0.5;
    assert(ListOffset(450, 1600, 700, 2, input) == 450.8f);
    input.delta = -120;
    assert(ListOffset(0, 1296, 726, 1.2, input) == 115.2f);
    input.momentum = true;
    assert(ListOffset(0, 1296, 726, 1.2, input) == 0);
    input.momentum = false;
    input.delta = -2000;
    assert(ListOffset(0, 3000, 1000, 1, input) == 1600);
    assert(ListOffset(0, 514.5, 453, 1.2, input) == 61.5f);
    assert(ListOffset(570, 1296, 726, 1.2, input) == 570);
    assert(ListOffset(115, 1296, 726, 1.2, input) == 570);
    input.delta = 2000;
    assert(ListOffset(0, 1296, 726, 1.2, input) == 0);
    assert(ListOffset(115, 1296, 726, 1.2, input) == 0);
    assert(ListOffset(570, 1296, 726, 1.2, input) == 0);
    for (bool precise : {false, true}) {
        input.precise = precise;
        input.delta = precise ? -30. : -1.;
        float split = 0;
        for (int i = 0; i < 12; ++i) split = ListOffset(split, 1296, 726, 1.2, input);
        input.delta *= 12;
        const auto single = ListOffset(0, 1296, 726, 1.2, input);
        // Twelve fractional additions can round one float apart.
        assert(single == split || (precise && std::nextafter(single, split) == split));
    }
    // Exploration zoom scales the displacement in the original packet.
    assert(desktop::ExplorationWheel(1., false) == 4.);
    assert(desktop::ExplorationWheel(16., true) == 4.);
    assert(desktop::ExplorationWheel(-8., true) == -2.);
    assert(desktop::ExplorationWheel(3., false) == desktop::ExplorationWheel(1., false) * 3);
    assert(desktop::ExplorationWheel(0., true) == 0.);
    for (double lines : {-4., -1., -.25, .125, 1., 3.}) {
        const double full = desktop::ExplorationWheel(lines, false);
        assert(full == lines * 4.);
        assert(full == desktop::ExplorationWheel(lines * 16., true));
        assert(full + desktop::ExplorationWheel(-lines, false) == 0.);
        assert(full == 8. * desktop::ExplorationWheel(lines * 2., true));
    }
    // The map itself keeps its previous line/point conversion.
    assert(Close(desktop::MapZoomValue(.5f, 1, false, false, .09f), .59f));
    assert(Close(desktop::MapZoomValue(.5f, 32, true, false, .09f), .59f));
    assert(ListOffset(.25, 240, 300, 1, input) == .25);
    assert(ListOffset(.25, 300, 300, 1, input) == .25);
    assert(ListOffset(.25, 300.1f, 300, 1, input) == .25);
    assert(ListOffset(.25, 800, 300, 0, input) == .25);
    for (double invalid : {0.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
        auto bad = input;
        bad.heightPoints = invalid;
        assert(!bad.valid());
        bad = input;
        bad.delta = invalid;
        assert(!bad.valid());
        assert(ListOffset(.25, 800, 300, 1, bad) == .25);
    }
    input.x = 1.01; assert(!input.valid());
    input.x = .2; input.y = -.01; assert(!input.valid());
    input.y = std::numeric_limits<double>::quiet_NaN(); assert(!input.valid());
    struct Array { char header[24]{}; size_t count{1}; void *item{}; } array{};
    array.item = &input;
    assert(Components(&array).at(0) == &input && !Components(&array).at(1));
    assert(Components(nullptr).count == 0);
    array.count = 513;
    assert(Components(&array).count == 0 && !Components(&array).at(0));
    puts("Wheel: 40-unit lines, precise travel, packet independence, exploration zoom, unchanged map zoom and input guards passed");
}
