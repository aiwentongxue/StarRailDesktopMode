#include "UnityLists.hpp"

#include <cassert>
#include <cstdio>
#include <string_view>

using namespace desktop::wheel;
using desktop::WheelInput;
using Meta = const void *;

namespace {
struct Node {
    Rect bounds{};
    Node *body{};
    bool enabled{true}, vertical{true}, horizontal{}, blocks{true};
    float value{.5f}, alpha{1};
    unsigned writes{}, stops{};
};

struct Array {
    char header[24]{};
    size_t length{};
    Node *entries[4]{};
};
Node page, dialog, obsolete, topPage, dialogPanel, map, menu, nested, canvas, body, shortBody, regionFrame, track;
Node details, tabs, portraits, panel;
Array lists, parentCanvas, groups;
int width = 3200, height = 2000;
bool masked{};
Node &node(void *p) { return *static_cast<Node *>(p); }
void *text(const char *v) { return const_cast<char *>(v); }
template<typename Fn> Method method(Fn fn) { return {reinterpret_cast<uintptr_t>(fn), &canvas}; }

Method resolve(const char *, const char *, const char *type, const char *name, int) {
    const std::string_view key(name);
    if (key == "Find" && std::string_view(type) == "GameObject")
        return method(+[](void *ptr, Meta) -> void * {
            return std::string_view(static_cast<char *>(ptr)) == "dialog" ? &dialog : &page;
        });
    if (key == "Find" && std::string_view(type) == "Transform")
        return method(+[](void *root, void *path, Meta) -> void * {
            const std::string_view name(static_cast<char *>(path));
            if (root == &topPage) {
                if (name == "Root") return &panel;
                if (name == "Root/AvatarDetailPanel/AvatarDetailPanel(Clone)/AvatarDetailInfoPanel") return &details;
                if (name == "Root/AvatarTopListPanel/AvatarTopListPanel(Clone)/ScrollViewMask") return &portraits;
                if (name == "Root/AvatarSubMenuPanel_Vertical/AvatarSubMenuPanel_Vertical(Clone)/ScrollView") return &tabs;
            }
            if (root == &topPage && name == "AreaDetailMapPanel/AreaSelectPanel/MapAreaList") return &regionFrame;
            if (root == &regionFrame && name == "ScrollView") return &menu;
            if (root == &menu && name == "Scrollbar") return &track;
            return nullptr;
        });
    if (key == "GetComponentsInternal")
        return method(+[](void *go, void *ptr, bool typed, bool recursive, bool inactive, bool parents,
                           void *result, Meta) -> void * {
            assert(!typed && recursive && !inactive && !result);
            const std::string_view kind(static_cast<char *>(ptr));
            if (kind.find("ScrollRect") != kind.npos) {
                assert(!parents);
                return go == &dialogPanel ? nullptr : &lists;
            }
            assert(parents);
            if (kind.find("CanvasGroup") == kind.npos) return &parentCanvas;
            groups.entries[0] = static_cast<Node *>(go);
            return &groups;
        });
    if (key == "get_childCount") return method(+[](void *, Meta) -> int { return 2; });
    if (key == "GetChild") return method(+[](void *go, int i, Meta) -> void * {
        assert(i == 1 || i == 0);
        if (i == 1) return &obsolete;
        return go == &dialog ? &dialogPanel : &topPage;
    });
    if (key == "get_isActiveAndEnabled" || key == "get_activeInHierarchy" || key == "IsInteractable")
        return method(+[](void *p, Meta) { return node(p).enabled; });
    if (key == "get_blocksRaycasts") return method(+[](void *p, Meta) { return node(p).blocks; });
    if (key == "get_alpha") return method(+[](void *p, Meta) { return node(p).alpha; });
    if (key == "get_ignoreParentGroups") return method(+[](void *, Meta) { return false; });
    if (key == "get_width") return method(+[](Meta) { return width; });
    if (key == "get_height") return method(+[](Meta) { return height; });
    if (key == "get_rect") return method(+[](void *p, Meta) { return node(p).bounds; });
    if (key == "ScreenPointToLocalPointInRectangle")
        return method(+[](void *, Point pixel, void *cam, Point *local, Meta) {
            assert(cam == &canvas);
            *local = {pixel.x * 1600 / width, pixel.y * 1000 / height};
            return !masked;
        });
    if (key == "get_content") return method(+[](void *p, Meta) -> void * { return node(p).body; });
    if (key == "get_viewport") return method(+[](void *, Meta) -> void * { return nullptr; });
    if (key == "GetInstanceID") return method(+[](void *p, Meta) {
        return p == &menu ? 1 : p == &nested ? 2 : p == &map ? 3 : 4;
    });
    if (key == "get_scrollSensitivity") return method(+[](void *, Meta) { return 20.f; });
    if (key == "get_vertical") return method(+[](void *p, Meta) { return node(p).vertical; });
    if (key == "get_horizontal") return method(+[](void *p, Meta) { return node(p).horizontal; });
    if (key == "get_verticalNormalizedPosition" || key == "get_normalizedValue")
        return method(+[](void *p, Meta) { return node(p).value; });
    if (key == "set_verticalNormalizedPosition" || key == "set_normalizedValue")
        return method(+[](void *p, float value, Meta) { node(p).value = value; ++node(p).writes; });
    if (key == "StopMovement") return method(+[](void *p, Meta) { ++node(p).stops; });
    if (key == "GetComponentByName") return method(+[](void *p, void *kind, Meta) -> void * {
        return std::string_view(static_cast<char *>(kind)) == "Canvas" ? &canvas : p;
    });
    return method(+[](void *p, Meta) { return p; });
}
} // namespace

int main() {
    const Geometry ui{resolve, text};
    const UnityLists scroll{resolve};
    const MapSlider slider{resolve};
    assert(ui.ready() && scroll.ready());
    obsolete.enabled = false;
    dialogPanel.enabled = false;
    assert(!scroll.front(ui, "dialog") && scroll.front(ui, "page") == &topPage);
    parentCanvas.length = groups.length = 1;
    parentCanvas.entries[0] = &canvas;
    lists.length = 2;
    lists.entries[0] = &map;
    lists.entries[1] = &menu;
    map.horizontal = true;
    map.bounds = {0, 0, 1600, 1000};
    menu.bounds = {1200, 100, 380, 750};
    body.bounds = {0, 0, 380, 1510};
    shortBody.bounds = {0, 0, 380, 420};
    map.body = menu.body = &body;
    WheelInput input{.86, .44, 800, 1, false, false, false};
    panel.bounds = {0, 28, 1600, 944};
    tabs.bounds = {112, 54, 300, 846};
    portraits.bounds = {370, 875, 860, 120};
    details.bounds = {1242, 60, 326, 832};
    auto model = [&](double x, double y) {
        auto point = input;
        point.x = x; point.y = y;
        return scroll.avatarPanel(ui, &topPage, &point);
    };
    assert(model(.5, .5) && !model(.15, .5) && !model(.5, .92) && !model(.88, .5));
    assert(!model(.5, .99) && !scroll.avatarPanel(ui, &dialogPanel, nullptr));
    details.enabled = false;
    assert(!model(.5, .5) && !scroll.avatarPanel(ui, &topPage, nullptr));
    details.enabled = true;
    details.alpha = 0;
    assert(!model(.5, .5));
    details.alpha = 1;
    assert(scroll.avatarPanel(ui, &topPage, nullptr) == model(.5, .5));
    WheelMotion motion;
    auto routeInput = [&](const WheelInput &event, WheelMotion &state) {
        if (auto panel = scroll.front(ui, "dialog")) return scroll.route(ui, panel, event, state);
        return scroll.route(ui, scroll.front(ui, "page"), event, state) ||
            slider.zoom(ui, &map, event, .09f, state);
    };
    double now{};
    auto route = [&] {
        now += 1;
        const bool ok = motion.receive(input, now, routeInput);
        motion.frame(now + .14, routeInput);
        return ok;
    };
    assert(route() && menu.writes == 1 && !map.writes);
    assert(std::abs(menu.value - (.5f + 32.f / 760.f)) < 1.e-5f);
    menu.value = 1;
    assert(route() && menu.writes == 1 && !map.writes);
    menu.value = 0;
    input.delta = -1;
    assert(route() && menu.writes == 1 && !map.writes);
    menu.body = &shortBody;
    assert(route() && menu.writes == 1 && !map.writes);
    menu.body = &body;
    menu.value = .5f;
    dialogPanel.enabled = true;
    assert(!route() && !map.writes && menu.writes == 1);
    dialogPanel.enabled = false;
    width = 1920; height = 1080;
    assert(route() && menu.writes == 2 && menu.stops == 4);
    nested.bounds = {1250, 200, 220, 500};
    nested.body = &body;
    lists.entries[2] = &nested; lists.length = 3;
    assert(route() && nested.writes == 1 && menu.writes == 2);
    nested.blocks = false;
    assert(route() && nested.writes == 1 && menu.writes == 3);
    nested.blocks = true; nested.alpha = 0;
    assert(route() && nested.writes == 1 && menu.writes == 4);
    input.x = .32;
    assert(route() && map.writes == 1 && map.stops == 0 && menu.writes == 4);
    input.momentum = true;
    assert(route() && map.writes == 1);
    masked = true; input.x = .86;
    assert(!scroll.route(ui, &topPage, input, motion));
    // The right panel extends below the viewport. A partly visible last
    // item, the footer and the scrollbar must never zoom the map.
    masked = input.momentum = false;
    nested.alpha = 1;
    regionFrame.bounds = {1200, 70, 380, 780};
    input.y = .08;
    input.delta = 1;
    assert(route() && menu.writes == 5 && map.writes == 1 && nested.writes == 1);
    menu.value = 1;
    assert(route() && menu.writes == 5 && map.writes == 1);
    menu.body = &shortBody;
    input.delta = -1;
    assert(route() && menu.writes == 5 && map.writes == 1);
    menu.body = &body;
    input.y = .05;
    assert(route() && map.writes == 2);
    input.y = .08;
    menu.blocks = false;
    assert(!scroll.route(ui, &topPage, input, motion));
    menu.blocks = true;
    dialogPanel.enabled = true;
    assert(!route() && map.writes == 2 && menu.writes == 5);
    dialogPanel.enabled = false;
    // The scrollbar can extend slightly to the right of the frame.
    track.bounds = {1578, 70, 10, 780};
    input.x = .99;
    assert(route() && menu.writes == 6 && map.writes == 2);
    track.enabled = false;
    assert(!scroll.route(ui, &topPage, input, motion));
    track.enabled = true;
    input.x = .996;
    assert(route() && menu.writes == 6 && map.writes == 3);
    input = {.86, .44, 800, -1};
    nested.enabled = false;
    menu.value = .5f;
    const float zoomValue = map.value;
    motion.receive(input, 50, routeInput);
    assert(motion.active() && menu.value == .5f);
    motion.frame(50.03, routeInput);
    assert(menu.value < .5f && menu.value > .5f - 32.f / 760.f);
    motion.receive(input, 50.04, routeInput);
    motion.receive(input, 50.05, routeInput);
    motion.frame(50.18, routeInput);
    assert(!motion.active() && std::abs(menu.value - (.5f - 96.f / 760.f)) < 1.e-5f);
    const float before = menu.value;
    motion.receive(input, 51, routeInput);
    dialogPanel.enabled = true;
    motion.frame(51.04, routeInput);
    assert(menu.value == before && !motion.active());
    dialogPanel.enabled = false;
    motion.receive(input, 52, routeInput);
    menu.enabled = false;
    motion.frame(52.05, routeInput);
    assert(map.value == zoomValue && menu.value == before && !motion.active());
    // Inventory appends rows during the transition. Keep moving to the
    // same offset even if a second input arrives after the range changes.
    menu.enabled = true;
    for (bool another : {false, true}) {
        menu.value = 1.f;
        menu.bounds.height = 720.f;
        body.bounds.height = 1000.f;
        input.delta = -5;
        motion.receive(input, 53, routeInput);
        motion.frame(53.06, routeInput);
        const float offset = (1.f - menu.value) * 280.f;
        assert(std::abs(offset - 120.f) < .001f);
        body.bounds.height += 104.f;
        menu.value = 1.f - offset / 384.f;
        if (another) motion.receive(input, 53.07, routeInput);
        motion.frame(53.09, routeInput);
        assert(motion.active() && (1.f - menu.value) * 384.f > offset);
        motion.frame(53.21, routeInput);
        assert(!motion.active() && std::abs((1.f - menu.value) * 384.f - (another ? 320 : 160)) < .001f);
    }
    puts("Unity lists: dynamic rows, active layer, nested viewports, margins, endpoints and slider isolation passed");
}
