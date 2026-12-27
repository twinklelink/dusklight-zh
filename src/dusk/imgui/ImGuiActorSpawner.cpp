#include "ImGuiMenuTools.hpp"

#include "d/actor/d_a_alink.h"
#include "f_op/f_op_actor_mng.h"

#include "SSystem/SComponent/c_sxyz.h"
#include "SSystem/SComponent/c_xyz.h"

#include <imgui.h>

namespace dusk {
namespace {

struct ActorSpawnerState {
    int actorId    = 0;
    int params     = -1;
    int argument   = -1;
    int angleX     = 0;
    int angleY     = 0;
    int angleZ     = 0;
    float scaleX   = 1.0f;
    float scaleY   = 1.0f;
    float scaleZ   = 1.0f;
    bool usePlayerRoom = true;
    int manualRoom = 0;
    int spawnCount = 1;
    bool hasResult = false;
    unsigned int lastResult = 0;
    int lastAttempted = 0;
};

ActorSpawnerState s_state;

}  // namespace

void ImGuiMenuTools::ShowActorSpawner() {
    if (!m_showActorSpawner) {
        return;
    }

    if (!ImGui::Begin("Actor 生成器", &m_showActorSpawner)) {
        ImGui::End();
        return;
    }

    daAlink_c* player = (daAlink_c*)dComIfGp_getPlayer(0);

    ImGui::SeparatorText("Actor");
    ImGui::InputInt("Actor ID", &s_state.actorId);
    ImGui::InputInt("参数（十六进制）", &s_state.params, 0, 0, ImGuiInputTextFlags_CharsHexadecimal);
    ImGui::InputInt("附加参数", &s_state.argument);
    s_state.argument = (s_state.argument < -128) ? -128 : (s_state.argument > 127) ? 127 : s_state.argument;

    ImGui::SeparatorText("角度");
    ImGui::InputInt("角度 X", &s_state.angleX);
    ImGui::InputInt("角度 Y", &s_state.angleY);
    ImGui::InputInt("角度 Z", &s_state.angleZ);

    ImGui::SeparatorText("缩放");
    ImGui::InputFloat("缩放 X", &s_state.scaleX, 0.1f, 1.0f);
    ImGui::InputFloat("缩放 Y", &s_state.scaleY, 0.1f, 1.0f);
    ImGui::InputFloat("缩放 Z", &s_state.scaleZ, 0.1f, 1.0f);

    ImGui::SeparatorText("生成");
    ImGui::InputInt("数量", &s_state.spawnCount);
    if (s_state.spawnCount < 1) {
        s_state.spawnCount = 1;
    }

    ImGui::SeparatorText("位置");
    ImGui::Checkbox("使用玩家房间", &s_state.usePlayerRoom);
    if (!s_state.usePlayerRoom) {
        ImGui::InputInt("房间号", &s_state.manualRoom);
    }

    if (player != nullptr) {
        ImGui::Text("生成位置：%.2f, %.2f, %.2f",
            player->current.pos.x, player->current.pos.y, player->current.pos.z);
    } else {
        ImGui::TextDisabled("玩家不可用");
    }

    ImGui::Separator();

    bool canSpawn = player != nullptr;
    if (!canSpawn) {
        ImGui::BeginDisabled();
    }

    if (ImGui::Button("生成", ImVec2(-1, 0))) {
        cXyz pos = player->current.pos;
        csXyz angle;
        angle.set((s16)s_state.angleX, (s16)s_state.angleY, (s16)s_state.angleZ);
        cXyz scale(s_state.scaleX, s_state.scaleY, s_state.scaleZ);
        int roomNo = s_state.usePlayerRoom ? player->current.roomNo : s_state.manualRoom;

        layer_class* savedLayer = fpcLy_CurrentLayer();
        base_process_class* playScene = fpcM_SearchByName(fpcNm_PLAY_SCENE_e);
        if (playScene != nullptr) {
            fpcLy_SetCurrentLayer(&((process_node_class*)playScene)->layer);
        }

        s_state.lastResult = 0;
        s_state.lastAttempted = s_state.spawnCount;
        for (int i = 0; i < s_state.spawnCount; ++i) {
            unsigned int result = fopAcM_create(
                (s16)s_state.actorId,
                (u32)s_state.params,
                &pos,
                roomNo,
                &angle,
                &scale,
                (s8)s_state.argument
            );
            if (result != 0) {
                s_state.lastResult = result;
            }
        }
        s_state.hasResult = true;

        fpcLy_SetCurrentLayer(savedLayer);
    }

    if (!canSpawn) {
        ImGui::EndDisabled();
    }

    if (s_state.hasResult) {
        if (s_state.lastResult != 0) {
            if (s_state.lastAttempted == 1) {
                ImGui::Text("已生成：进程 ID %u", s_state.lastResult);
            } else {
                ImGui::Text("已生成 %d 个（最后一个进程 ID %u）", s_state.lastAttempted, s_state.lastResult);
            }
        } else {
            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "生成失败（返回 0）");
        }
    }

    ImGui::End();
}

}  // namespace dusk
