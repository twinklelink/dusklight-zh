#include "ImGuiBloomWindow.hpp"

#include "ImGuiMenuTools.hpp"

#include "m_Do/m_Do_graphic.h"

#include <imgui.h>

#include <algorithm>

namespace dusk {
namespace {
struct BloomOverride {
    bool enabled = false;
    bool bloomEnabled = true;
    int mode = 0;
    int point = 128;
    int blureSize = 64;
    int blureRatio = 128;
    GXColor blendColor = {255, 255, 255, 255};
    GXColor monoColor = {0, 0, 0, 0};
};

BloomOverride s_bloomOverride;

void SyncFromCurrentBloom() {
    mDoGph_gInf_c::bloom_c* bloom = mDoGph_gInf_c::getBloom();
    s_bloomOverride.bloomEnabled = bloom->getEnable() != 0;
    s_bloomOverride.mode = bloom->mMode;
    s_bloomOverride.point = bloom->getPoint();
    s_bloomOverride.blureSize = bloom->getBlureSize();
    s_bloomOverride.blureRatio = bloom->getBlureRatio();
    s_bloomOverride.blendColor = *bloom->getBlendColor();
    s_bloomOverride.monoColor = *bloom->getMonoColor();
}

u8 ClampToByte(int value) {
    return static_cast<u8>(std::clamp(value, 0, 255));
}

void DrawColorEdit(const char* label, GXColor& color) {
    float colorValue[4] = {
        color.r / 255.0f,
        color.g / 255.0f,
        color.b / 255.0f,
        color.a / 255.0f,
    };
    if (ImGui::ColorEdit4(label, colorValue, ImGuiColorEditFlags_Uint8)) {
        color.r = ClampToByte(static_cast<int>(colorValue[0] * 255.0f + 0.5f));
        color.g = ClampToByte(static_cast<int>(colorValue[1] * 255.0f + 0.5f));
        color.b = ClampToByte(static_cast<int>(colorValue[2] * 255.0f + 0.5f));
        color.a = ClampToByte(static_cast<int>(colorValue[3] * 255.0f + 0.5f));
    }
}
}  // namespace

void ApplyBloomOverride() {
    if (!s_bloomOverride.enabled) {
        return;
    }

    mDoGph_gInf_c::bloom_c* bloom = mDoGph_gInf_c::getBloom();
    bloom->setEnable(s_bloomOverride.bloomEnabled ? 1 : 0);
    bloom->setMode(static_cast<u8>(std::clamp(s_bloomOverride.mode, 0, 1)));
    bloom->setPoint(ClampToByte(s_bloomOverride.point));
    bloom->setBlureSize(ClampToByte(s_bloomOverride.blureSize));
    bloom->setBlureRatio(ClampToByte(s_bloomOverride.blureRatio));
    bloom->setBlendColor(s_bloomOverride.blendColor);
    bloom->setMonoColor(s_bloomOverride.monoColor);
}

void DrawBloomWindow(bool& open) {
    if (!open) {
        return;
    }

    if (!ImGui::Begin("泛光", &open)) {
        ImGui::End();
        return;
    }

    bool copyCurrent = false;
    if (ImGui::Checkbox("覆盖", &s_bloomOverride.enabled) && s_bloomOverride.enabled) {
        copyCurrent = true;
    }

    ImGui::SameLine();
    if (ImGui::Button("与当前同步")) {
        copyCurrent = true;
    }

    if (copyCurrent) {
        SyncFromCurrentBloom();
    }

    ImGui::SeparatorText("数值");
    ImGui::Checkbox("启用", &s_bloomOverride.bloomEnabled);
    ImGui::SliderInt("模式", &s_bloomOverride.mode, 0, 1);
    ImGui::SliderInt("阈值", &s_bloomOverride.point, 0, 255);
    ImGui::SliderInt("模糊大小", &s_bloomOverride.blureSize, 0, 255);
    ImGui::SliderInt("模糊比例", &s_bloomOverride.blureRatio, 0, 255);
    DrawColorEdit("混合颜色", s_bloomOverride.blendColor);
    DrawColorEdit("单色", s_bloomOverride.monoColor);

    ApplyBloomOverride();

    ImGui::SeparatorText("当前");
    mDoGph_gInf_c::bloom_c* bloom = mDoGph_gInf_c::getBloom();
    GXColor blendColor = *bloom->getBlendColor();
    GXColor monoColor = *bloom->getMonoColor();
    ImGui::Text("启用：%d", bloom->getEnable());
    ImGui::Text("模式：%d", bloom->mMode);
    ImGui::Text("阈值：%u", static_cast<unsigned>(bloom->getPoint()));
    ImGui::Text("模糊大小：%u", static_cast<unsigned>(bloom->getBlureSize()));
    ImGui::Text("模糊比例：%u", static_cast<unsigned>(bloom->getBlureRatio()));
    ImGui::Text("混合 RGBA：%u, %u, %u, %u", static_cast<unsigned>(blendColor.r),
                static_cast<unsigned>(blendColor.g), static_cast<unsigned>(blendColor.b),
                static_cast<unsigned>(blendColor.a));
    ImGui::Text("单色 RGBA：%u, %u, %u, %u", static_cast<unsigned>(monoColor.r),
                static_cast<unsigned>(monoColor.g), static_cast<unsigned>(monoColor.b),
                static_cast<unsigned>(monoColor.a));
    ImGui::End();
}

void ImGuiMenuTools::ShowBloomWindow() {
    DrawBloomWindow(m_showBloomWindow);
}
}  // namespace dusk
