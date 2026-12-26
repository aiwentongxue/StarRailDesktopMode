#pragma once

#include "CompatibilitySignatures.hpp"

namespace starrail {

struct InstructionChange {
    uint32_t address;
    uint32_t original;
    uint32_t following;
    uint32_t replacement;
};

template<size_t N>
inline std::optional<std::array<InstructionChange, N>> ResolvePredicates(
    desktop::compat::Text text, const std::array<desktop::compat::Signature, N> &signatures,
    const std::array<InstructionChange, N> &original, size_t predicates) {
    std::array<InstructionChange, N> resolved{};
    std::optional<uint32_t> target;
    for (size_t i = 0; i < N; ++i) {
        const auto location = FindUnique(text, signatures[i]);
        if (!location) return std::nullopt;
        const auto before = text.at(*location);
        const auto following = text.at(*location + 4);
        if (!before || !following) return std::nullopt;
        if (i < predicates) {
            const auto branch = BranchTarget(text, *location);
            if (!branch || (*before & 0xfc000000) != 0x94000000 ||
                (target && target != branch)) return std::nullopt;
            target = branch;
        } else if (*before != original[i].original) {
            return std::nullopt;
        }
        resolved[i] = {*location, *before, *following, original[i].replacement};
    }
    return resolved;
}

using InputChanges = std::array<InstructionChange, 5>;

inline bool SameCall(desktop::compat::Text text, uint32_t first, uint32_t second) {
    const auto target = BranchTarget(text, first);
    return target && (text.at(first).value_or(0) & 0xfc000000) == 0x94000000 &&
           (text.at(second).value_or(0) & 0xfc000000) == 0x94000000 && target == BranchTarget(text, second);
}

inline std::optional<InputChanges> ResolveLayout(desktop::compat::Text text, const InputChanges &original) {
    using namespace compatibility;
    const bool newer = FindUnique(text, LayoutA48).has_value();
    auto navigation = newer ? SuppressNavigation48 : SuppressNavigation;
    auto second = navigation;
    second.output += 3;
    auto changes = ResolvePredicates(text, std::array{newer ? LayoutA48 : LayoutA, newer ? LayoutB48 : LayoutB,
                                      newer ? LayoutC48 : LayoutC, navigation, second}, original, 3);
    if (!changes || !newer) return changes;
    const auto &[a, b, c, nav, last] = *changes;
    // Both input paths check the same platform class and predicates. Both
    // navigation stores must operate on the same EventSystem accessor.
    if (b.address <= a.address || b.address - a.address > 0x300 ||
        last.address != nav.address + 12 || nav.address < 8 ||
        !SameCall(text, a.address + 20, b.address + 20) ||
        !SameCall(text, a.address + 40, b.address + 40) ||
        !SameCall(text, nav.address - 8, nav.address + 4)) return std::nullopt;
    const auto field = text.at(a.address + 8);
    const auto other = text.at(c.address + 24);
    if (!field || !other || field != text.at(a.address + 28) || field != text.at(b.address + 8) ||
        field != text.at(b.address + 28) || ((*field ^ *other) & 0x3ffc00) != 0) return std::nullopt;
    return changes;
}

inline bool CursorFieldsMatch(desktop::compat::Text text, const InputChanges &changes) {
    const auto &[show, hide, control, refresh, reset] = changes;
    // Only called after all five complete signatures matched.
    const auto flag = [&](const InstructionChange &site, unsigned index) {
        return (*text.at(site.address + 4 * index) >> 10) & 4095;
    };
    const auto first = flag(show, 6), second = flag(control, 6);
    return first != second && flag(show, 9) == first && flag(show, 12) == second &&
           flag(hide, 11) == first && flag(hide, 14) == first && flag(hide, 17) == second &&
           flag(control, 11) == second && flag(refresh, 2) == first && flag(reset, 4) == second &&
           SameCall(text, show.address + 44, hide.address + 64) &&
           SameCall(text, show.address + 44, control.address + 36);
}

inline std::optional<InputChanges> ResolveCursor(desktop::compat::Text text, const InputChanges &original) {
    using namespace compatibility;
    if (FindUnique(text, CursorShow48)) {
        const auto changes = ResolvePredicates(text, std::array{
            CursorShow48, CursorHide48, CursorControl48, CursorRefresh48, CursorReset48,
        }, original, original.size());
        if (!changes || !CursorFieldsMatch(text, *changes)) return std::nullopt;
        return changes;
    }
    return ResolvePredicates(text, std::array{
        CursorShow, CursorHide, CursorControl, CursorRefresh, CursorReset,
    }, original, original.size());
}

} // namespace starrail
