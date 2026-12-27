#include "ImGuiConfig.hpp"
#include "ImGuiConsole.hpp"
#include "ImGuiMenuTools.hpp"

#include "dusk/settings.h"

#include "d/d_com_inf_game.h"
#include "f_op/f_op_camera_mng.h"

#include "SSystem/SComponent/c_xyz.h"

#include <imgui.h>

namespace dusk {
    void ImGuiMenuTools::ShowCameraOverlay() {
        if (!getSettings().backend.enableAdvancedSettings ||
            !ImGuiConsole::CheckMenuViewToggle(ImGuiKey_F9, m_showCameraOverlay))
        {
            return;
        }

        auto* cam = (camera_process_class*)dCam_getCamera();

        if (!m_showCameraOverlay || cam == nullptr)
            return;

        auto* dCam = &cam->mCamera;

        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
        if (m_cameraOverlayCorner != -1) {
            SetOverlayWindowLocation(m_cameraOverlayCorner);
            windowFlags |= ImGuiWindowFlags_NoMove;
        }

        // ImGui::SetNextWindowBgAlpha(0.65f);

        if (!ImGui::Begin("相机调试", nullptr, windowFlags)) {
            ImGui::End();
            return;
        }

        ImGui::SeparatorText("相机变换数据");

        cXyz center = dCam->mCenter;
        cXyz eye = dCam->mEye;

        if (ImGui::InputFloat3("相机中心", &center.x)) {
            dCam->Reset(center, eye);
        }
        if (ImGui::InputFloat3("相机视点", &eye.x)) {
            dCam->Reset(center, eye);
        }

        if (ImGui::InputFloat("相机 FOV", &dCam->mFovy)) {
            dCam->mFovy = std::clamp(dCam->mFovy, 0.1f, 179.9f);
        }

        ImGui::SeparatorText("选项");

        bool eventRunning = (dComIfGp_event_runCheck() || dComIfGp_isPauseFlag()) && !getSettings().game.debugFlyCam;
        if (eventRunning) {
            ImGui::BeginDisabled();
        }
        config::ImGuiCheckbox("飞行模式", getSettings().game.debugFlyCam);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
            if (eventRunning) {
                ImGui::SetTooltip("暂停或事件进行中时无法启用。");
            } else {
                ImGui::SetTooltip("脱离相机并自由飞行。\n\n"
                                  "操作：\n"
                                  "WASD/方向键/左摇杆 - 移动\n"
                                  "右键+鼠标/C 摇杆 - 视角\n"
                                  "Ctrl/L - 下降\n"
                                  "Space/R - 上升\n"
                                  "Shift/Z - 加速\n"
                                  "Q 键/Y - 左滚转\n"
                                  "R 键/X - 右滚转");
            }
        }
        if (eventRunning) {
            ImGui::EndDisabled();
        }

        if (!getSettings().game.debugFlyCam) {
            ImGui::BeginDisabled();
        }
        config::ImGuiCheckbox("冻结时间", getSettings().game.debugFlyCamLockEvents);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
            if (!getSettings().game.debugFlyCam) {
                ImGui::SetTooltip("请先启用飞行模式。");
            } else {
                ImGui::SetTooltip("飞行时冻结游戏。");
            }
        }
        if (!getSettings().game.debugFlyCam) {
            ImGui::EndDisabled();
        }

        ShowCornerContextMenu(m_cameraOverlayCorner, 0);

        ImGui::End();
    }
}
