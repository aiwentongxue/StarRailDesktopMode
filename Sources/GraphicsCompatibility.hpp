#pragma once

#include "GraphicsSignatures.hpp"

namespace starrail {

struct GraphicsAddresses {
    uintptr_t refresh, show, setValue, disable, select;
    uintptr_t applyCamera, activePipeline, roundSceneDimension, configureCamera, buildPostProcessing;
    uintptr_t classMethods, methodName, methodParameterCount, domain, openAssembly, assemblyImage, classFromName;
    uintptr_t componentTransform, transformParent, siblingIndex, screenWidth, screenHeight;
    uintptr_t textSet, optionTextSet, rect, transformPoint, position, setPosition, gameObjectTransform;
    uintptr_t allocateArray, writeBarrier;
    uint16_t pipelineQuality = 0x38;
    uint16_t spatialEnabled = 0x1f;
};

inline std::optional<uint32_t> FindDropdownEntry(desktop::compat::Text text, uint32_t body) {
    using namespace desktop::compat;
    constexpr std::array prologue{
        Instruction{0xd105c3ff, UINT32_MAX}, Instruction{0x6d0f2beb, UINT32_MAX},
        Instruction{0x6d1023e9, UINT32_MAX}, Instruction{0xa9116ffc, UINT32_MAX},
        Instruction{0xa91267fa, UINT32_MAX}, Instruction{0xa9135ff8, UINT32_MAX},
        Instruction{0xa91457f6, UINT32_MAX}, Instruction{0xa9154ff4, UINT32_MAX},
        Instruction{0xa9167bfd, UINT32_MAX}, Instruction{0x910583fd, UINT32_MAX},
        Instruction{0xaa0003f3, UINT32_MAX}, Instruction{0x90000008, 0x9f00001f},
        Instruction{0x91000108, 0xffc003ff}, Instruction{0x52800009, 0xff80001f},
    };
    if (body < 0x44 || text.at(body - 8) != 0x38696908u ||
        (text.at(body - 4).value_or(0) & 0xfff8001f) != 0x36000008) return std::nullopt;
    if (MatchesAt(text, {0, 0, prologue}, body - 0x40)) return body - 0x40;
    // The metadata index can need a second immediate when its table grows.
    if ((text.at(body - 12).value_or(0) & 0xffe0001f) == 0x72a00009 &&
        MatchesAt(text, {0, 0, prologue}, body - 0x44)) return body - 0x44;
    return std::nullopt;
}

inline bool ResolveSpatialFields(desktop::compat::Text text, uint32_t build, uint32_t pipeline,
                                 GraphicsAddresses &result) {
    using namespace desktop::compat;
    uint16_t quality = 0, enabled = 0;
    unsigned matches = 0;
    for (uint32_t offset = 0x750; offset < 0xb00; offset += 4) {
        const uint32_t site = build + offset;
        const auto field = text.at(site + 8).value_or(0);
        const auto flag = text.at(site + 16).value_or(0);
        if ((field & 0xffc003ff) != 0xf9400008 || (flag & 0xffc003ff) != 0x39400108 ||
            text.at(site + 20) != 0x7100051fu ||
            (text.at(site + 4).value_or(0) & 0xff00001f) != 0xb4000000 ||
            (text.at(site + 12).value_or(0) & 0xff00001f) != 0xb4000008 ||
            (text.at(site + 24).value_or(0) & 0xff00001f) != 0x54000001 ||
            (text.at(site).value_or(0) & 0xfc000000) != 0x94000000 ||
            BranchTarget(text, site) != pipeline) continue;
        const uint16_t qualityOffset = ((field >> 10) & 4095) * 8;
        const uint16_t enabledOffset = (flag >> 10) & 4095;
        if (!qualityOffset || !enabledOffset || (matches && (quality != qualityOffset || enabled != enabledOffset)))
            return false;
        quality = qualityOffset;
        enabled = enabledOffset;
        ++matches;
    }
    if (matches != 2) return false;
    result.pipelineQuality = quality;
    result.spatialEnabled = enabled;
    return true;
}

inline std::optional<GraphicsAddresses> ResolveGraphics(desktop::compat::Text text, GraphicsAddresses result) {
    using namespace compatibility;
    using namespace desktop::compat;
    const auto refresh = FindUnique(text, RefreshDropdown);
    const auto body = FindUnique(text, OpenDropdownBody);
    const auto value = FindUnique(text, SetDropdownValue);
    const auto disable = FindUnique(text, DisableDropdown);
    const auto select = FindUnique(text, SelectDropdown);
    const auto camera = FindUnique(text, ApplyDesktopCamera);
    const auto configure = FindUnique(text, ConfigureDesktopCamera);
    const auto build = FindUnique(text, BuildDesktopPostProcessing);
    const auto round = FindUnique(text, RoundDesktopScene);
    const auto optionText = FindUnique(text, SetOptionText);
    const auto array = FindUnique(text, SpotArrayNew);
    const auto barrier = FindUnique(text, SpotWriteBarrier);
    if (!refresh || !body || !value || !disable || !select || !camera || !configure ||
        !build || !round || !optionText || !array || !barrier) return std::nullopt;

    const auto show = FindDropdownEntry(text, *body);
    const auto pipeline = BranchTarget(text, *camera + 0x80);
    if (!show || !pipeline || pipeline != BranchTarget(text, *configure + 0x44) ||
        BranchTarget(text, *select + 0xb0) != value ||
        text.at(*refresh + 0x34) != 0xf9409e68u || text.at(*refresh + 0x3c) != 0xf9400915u ||
        text.at(*refresh + 0x50) != 0xb9413260u ||
        (text.at(*refresh + 0xa4) != 0xf9408a68u && text.at(*refresh + 0xa8) != 0xf9408a68u) ||
        text.at(*body + 0x618) != 0xf9409e68u ||
        text.at(*body + 0x658) != 0xb941327cu || text.at(*body + 0x65c) != 0xf940b67au ||
        text.at(*body + 0xb98) != 0xf9401516u ||
        text.at(*camera + 0x88) != 0xbd402000u || text.at(*camera + 0x90) != 0x29418a81u ||
        text.at(*configure + 0x1c) != 0xf9402000u || text.at(*configure + 0x60) != 0xbd402280u ||
        text.at(*pipeline) != 0xa9be4ff4u || !ResolveSpatialFields(text, *build, *pipeline, result))
        return std::nullopt;

    result.refresh = *refresh;
    result.show = *show;
    result.setValue = *value;
    result.disable = *disable;
    result.select = *select;
    result.applyCamera = *camera;
    result.activePipeline = *pipeline;
    result.roundSceneDimension = *round;
    result.configureCamera = *configure;
    result.buildPostProcessing = *build;
    result.optionTextSet = *optionText;
    result.allocateArray = *array;
    result.writeBarrier = *barrier;
    return result;
}

} // namespace starrail
