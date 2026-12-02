#pragma once

#include "CompatibilitySignatures.hpp"

#include <mach-o/loader.h>

namespace starrail {

inline desktop::compat::Text UnityText(const section_64 *section, intptr_t slide) {
    if (!section || section->addr > UINT32_MAX || section->size > UINT32_MAX - section->addr ||
        section->addr % sizeof(uint32_t) || section->size % sizeof(uint32_t)) return {};
    return {static_cast<uint32_t>(section->addr),
            {reinterpret_cast<const uint32_t *>(slide + section->addr), section->size / sizeof(uint32_t)}};
}

inline std::optional<uint32_t> ResolveDelegate(desktop::compat::Text text, uint32_t wrapper) {
    using namespace desktop::compat;
    const auto base = PageReference(text, wrapper, wrapper + 4);
    const auto add = text.at(wrapper + 4), load = text.at(wrapper + 8);
    if (!base || !add || !load || (*add & 0xff000000) != 0x91000000 ||
        (*load & 0xffc00000) != 0xf9400000 || (*add & 31) != ((*load >> 5) & 31) ||
        text.at(wrapper + 12) != (0xd61f0000 | ((*load & 31) << 5))) return std::nullopt;
    const auto offset = ((*load >> 10) & 4095) * 8;
    if (offset > UINT32_MAX - *base) return std::nullopt;
    return *base + offset;
}

// Unity populates this table itself. Require both known delegates in the expected
// order and reject ambiguous tables before replacing any pointer.
inline std::optional<uint32_t> FindDelegatePair(const section_64 *section, intptr_t slide,
                                                uintptr_t first, uintptr_t second, size_t distance) {
    if (!section || section->addr % alignof(uintptr_t) || section->addr > UINT32_MAX ||
        section->size > UINT32_MAX - section->addr) return std::nullopt;
    const auto *slots = reinterpret_cast<const uintptr_t *>(slide + section->addr);
    const size_t count = section->size / sizeof(uintptr_t);
    if (count <= distance) return std::nullopt;
    std::optional<uint32_t> result;
    for (size_t i = 0; i < count - distance; ++i) {
        if (slots[i] != slide + first || slots[i + distance] != slide + second) continue;
        if (result) return std::nullopt;
        result = static_cast<uint32_t>(section->addr + i * sizeof(uintptr_t));
    }
    return result;
}

} // namespace starrail
