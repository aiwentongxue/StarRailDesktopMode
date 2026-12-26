#pragma once

#include "WheelControls.hpp"

namespace desktop::wheel {

struct UnityLists {
    Resolver resolve;
    Method transform = resolve(Core, Engine, "GameObject", "get_transform", 0);
    Method findChild = resolve(Core, Engine, "Transform", "Find", 1);
    Method children = resolve(Core, Engine, "Transform", "get_childCount", 0);
    Method child = resolve(Core, Engine, "Transform", "GetChild", 1);
    Method active = resolve(Core, Engine, "GameObject", "get_activeInHierarchy", 0);
    Method type = resolve("mscorlib.dll", "System", "Type", "GetType", 1);
    Method collect = resolve(Core, Engine, "GameObject", "GetComponentsInternal", 6);
    Method root = resolve(Module, Engine, "Canvas", "get_rootCanvas", 0);
    Method blocks = resolve(Module, Engine, "CanvasGroup", "get_blocksRaycasts", 0);
    Method alpha = resolve(Module, Engine, "CanvasGroup", "get_alpha", 0);
    Method ignores = resolve(Module, Engine, "CanvasGroup", "get_ignoreParentGroups", 0);
    Method content = resolve(UI, Controls, "ScrollRect", "get_content", 0);
    Method view = resolve(UI, Controls, "ScrollRect", "get_viewport", 0);
    Method vertical = resolve(UI, Controls, "ScrollRect", "get_vertical", 0);
    Method horizontal = resolve(UI, Controls, "ScrollRect", "get_horizontal", 0);
    Method read = resolve(UI, Controls, "ScrollRect", "get_verticalNormalizedPosition", 0);
    Method write = resolve(UI, Controls, "ScrollRect", "set_verticalNormalizedPosition", 1);
    Method stop = resolve(UI, Controls, "ScrollRect", "StopMovement", 0);
    Method sensitivity = resolve(UI, Controls, "ScrollRect", "get_scrollSensitivity", 0);

    bool ready() const {
        return type && collect && root && blocks && alpha && ignores && content && view && vertical &&
               horizontal && read && write && stop;
    }

    Components matching(void *go, void *kind, bool parents) const {
        return Components(go && kind ? collect.call(go, kind, false, true, false, parents, (void *)nullptr) : nullptr);
    }

    bool accepts(void *go, void *groups) const {
        const auto chain = matching(go, groups, true);
        for (size_t i = 0; i < chain.count; ++i) {
            void *group = chain.at(i);
            if (!group) continue;
            if (!blocks.call<bool>(group) || !(alpha.call<float>(group) > 0.001f)) return false;
            if (ignores.call<bool>(group)) break;
        }
        return true;
    }

    // Dialogs can leave active ScrollRects in the page behind them. Only
    // enumerate the current dialog, or the front page when no dialog is open.
    void *front(const Geometry &ui, const char *path) const {
        if (!transform || !children || !child || !active) return nullptr;
        const auto go = ui.object(path);
        const auto layer = go ? transform.call(go) : nullptr;
        if (!layer) return nullptr;
        const int count = children.call<int>(layer);
        if (count > 512) return nullptr;
        for (int i = count - 1; i >= 0; --i) {
            const auto node = child.call(layer, i);
            const auto panel = node ? ui.owner.call(node) : nullptr;
            if (panel && active.call<bool>(panel)) return panel;
        }
        return nullptr;
    }

    // AvatarMainPage also hosts light cones and relics. Only the visible
    // details panel has a model. Keep the portraits and both sidebars out
    // of the hit area using the current canvas, even at non-default scales.
    int avatarPanel(const Geometry &ui, void *page, const WheelInput *input) const {
        if (!page || !transform || !findChild || !active || !ready()) return 0;
        auto pageNode = transform.call(page);
        if (!pageNode) return 0;
        auto find = [&](const char *path) { return findChild.call(pageNode, ui.string(path)); };
        auto info = find("Root/AvatarDetailPanel/AvatarDetailPanel(Clone)/AvatarDetailInfoPanel");
        auto details = info ? ui.owner.call(info) : nullptr;
        if (!details || !active.call<bool>(details)) return 0;
        auto groups = type.call(ui.string("UnityEngine.CanvasGroup, UnityEngine.UIModule"));
        if (!groups || !accepts(details, groups)) return 0;
        if (input) {
            auto canvas = ui.on(page, "Canvas");
            if (!canvas) return 0;
            auto cam = ui.camera.call(canvas);
            const auto pixel = ui.pixels(*input);
            Rect frame{};
            double units{};
            if (!ui.hit(find("Root"), cam, pixel, *input, frame, units)) return 0;
            auto tabs = find("Root/AvatarSubMenuPanel_Vertical/AvatarSubMenuPanel_Vertical(Clone)/ScrollView");
            auto portraits = find("Root/AvatarTopListPanel/AvatarTopListPanel(Clone)/ScrollViewMask");
            if (!tabs || !portraits) return 0;
            Point left{}, right{}, top{};
            if (!ui.local.call<bool>(tabs, pixel, cam, &left) ||
                !ui.local.call<bool>(info, pixel, cam, &right) ||
                !ui.local.call<bool>(portraits, pixel, cam, &top)) return 0;
            const Rect sidebar = ui.rect.call<Rect>(tabs);
            const Rect stats = ui.rect.call<Rect>(info);
            const Rect strip = ui.rect.call<Rect>(portraits);
            if (!(sidebar.width > 0 && stats.width > 0 && strip.height > 0 &&
                  left.x > sidebar.x + sidebar.width && right.x < stats.x && top.y < strip.y)) return 0;
        }
        return ui.id(details);
    }

    // MapAreaList draws the last row and its background below the ScrollRect
    // viewport. Extend hit testing only for that panel's own visible list.
    bool regionHit(const Geometry &ui, void *page, void *list, void *cam, Point point,
                   const WheelInput &input, double &units) const {
        if (!transform || !findChild) return false;
        auto root = transform.call(page);
        if (!root) return false;
        auto panel = findChild.call(root, ui.string("AreaDetailMapPanel/AreaSelectPanel/MapAreaList"));
        auto viewNode = panel ? findChild.call(panel, ui.string("ScrollView")) : nullptr;
        if (!viewNode || viewNode != ui.transform.call(list)) return false;
        Rect frame{};
        if (ui.hit(panel, cam, point, input, frame, units)) return true;
        auto track = findChild.call(viewNode, ui.string("Scrollbar"));
        auto owner = track ? ui.owner.call(track) : nullptr;
        return owner && active && active.call<bool>(owner) && ui.hit(track, cam, point, input, frame, units);
    }

    bool route(const Geometry &ui, void *page, const WheelInput &input, WheelMotion &motion) const {
        if (!page || !ready()) return false;
        void *listType = type.call(ui.string("UnityEngine.UI.ScrollRect, UnityEngine.UI"));
        const auto lists = matching(page, listType, false);
        if (!lists.count) return false;
        void *canvases = type.call(ui.string("UnityEngine.Canvas, UnityEngine.UIModule"));
        void *groups = type.call(ui.string("UnityEngine.CanvasGroup, UnityEngine.UIModule"));
        if (!canvases || !groups) return false;
        const auto point = ui.pixels(input);
        bool covered = false;
        for (size_t i = lists.count; i > 0; --i) {
            auto list = lists.at(i - 1);
            // The map itself pans in two dimensions. It is never a vertical menu.
            if (!list || !ui.enabled.call<bool>(list) || !vertical.call<bool>(list) || horizontal.call<bool>(list))
                continue;
            void *go = ui.owner.call(list);
            auto canvas = matching(go, canvases, true).at(0);
            if (!canvas || !accepts(go, groups)) continue;
            auto outer = root.call(canvas);
            auto cam = ui.camera.call(outer ? outer : canvas);
            auto viewport = view.call(list);
            if (!viewport) viewport = ui.transform.call(list);
            Rect bounds{};
            double units{};
            if (!ui.hit(viewport, cam, point, input, bounds, units)) {
                if (!viewport || !regionHit(ui, page, list, cam, point, input, units)) continue;
                bounds = ui.rect.call<Rect>(viewport);
            }
            covered = true;
            void *body = content.call(list);
            if (!body) continue;
            const auto length = ui.rect.call<Rect>(body).height;
            if (!(length > bounds.height + 0.5f)) continue;
            const auto current = read.call<float>(list);
            if (!std::isfinite(current) || input.momentum) return true;
            if (!motion.rendering()) stop.call<void>(list);
            // The backpack loads additional rows as it scrolls. Its normalized
            // position changes with the content height even at a fixed offset.
            const float range = length - bounds.height;
            const float offset = (1.f - current) * range;
            const auto destination = motion.position(WheelMotion::Kind::list, ui.id(list), offset, [&](float base) {
                const auto line = sensitivity ? sensitivity.call<float>(list) : 0.f;
                return ListOffset(base, length, bounds.height, units, input, line);
            });
            const float next = destination == offset ? current : std::clamp(1.f - destination / range, 0.f, 1.f);
            if (next != current) write.call<void>(list, next);
            // At either end the list still owns the gesture.
            return true;
        }
        return covered;
    }
};

} // namespace desktop::wheel
