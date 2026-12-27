#include "ImGuiMenuTools.hpp"

#include "ImGuiConfig.hpp"
#include "ImGuiConsole.hpp"
#include "ImGuiEngine.hpp"

#include "dusk/data.hpp"
#include "dusk/dusk.h"
#include "dusk/hotkeys.h"
#include "dusk/main.h"
#include "dusk/os.h"
#include "dusk/settings.h"
#include "dusk/speedrun.h"

#include "d/actor/d_a_alink.h"
#include "d/actor/d_a_horse.h"
#include "d/d_com_inf_game.h"
#include "m_Do/m_Do_main.h"

#include <aurora/gfx.h>
#include <aurora/lib/internal.hpp>
#include <fmt/format.h>
#include <imgui.h>
#include <SDL3/SDL_misc.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

namespace dusk {
    ImGuiMenuTools::ImGuiMenuTools() {}

    void ImGuiMenuTools::draw() {
        if (ImGui::BeginMenu("工具")) {
            if (!dusk::IsGameLaunched) {
                ImGui::BeginDisabled();
            }

            ImGui::BeginDisabled(dusk::speedrun::isActive());

            ImGui::MenuItem("存档编辑器", hotkeys::SHOW_SAVE_EDITOR, &m_showSaveEditor);
            ImGui::MenuItem("状态共享", hotkeys::SHOW_STATE_SHARE, &m_showStateShare);

            ImGui::EndDisabled();

            if (!dusk::IsGameLaunched) {
                ImGui::EndDisabled();
            }

#if DUSK_CAN_OPEN_DATA_FOLDER
            ImGui::Separator();
            if (ImGui::MenuItem("打开数据文件夹")) {
                data::open_data_path();
            }
#endif

            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("调试")) {
            ImGui::BeginDisabled(dusk::speedrun::isActive());

            bool developmentMode = mDoMain::developmentMode == 1;
            if (ImGui::Checkbox("开发者模式", &developmentMode)) {
                mDoMain::developmentMode = developmentMode ? 1 : -1;
            }

            ImGui::Separator();

            auto& collisionView = getTransientSettings().collisionView;
            if (ImGui::BeginMenu("图形设置")) {
                bool disableWaterRefraction = getSettings().game.disableWaterRefraction;
                if (ImGui::Checkbox("禁用水的折射", &disableWaterRefraction)) {
                    getSettings().game.disableWaterRefraction.setValue(disableWaterRefraction);
                    config::save();
                }
                ImGui::EndMenu();
            }

            if (ImGui::BeginMenu("碰撞视图")) {
                ImGui::Checkbox("启用地形视图", &collisionView.enableTerrainView);
                ImGui::Checkbox("启用线框视图", &collisionView.enableWireframe);
                ImGui::SliderFloat("不透明度##terrain", &collisionView.terrainViewOpacity, 0.0f, 100.0f);
                ImGui::SliderFloat("绘制范围", &collisionView.drawRange, 0.0f, 1000.0f);
                ImGui::Separator();
                ImGui::Checkbox("启用攻击碰撞体视图", &collisionView.enableAtView);
                ImGui::Checkbox("启用目标碰撞体视图", &collisionView.enableTgView);
                ImGui::Checkbox("启用推挤碰撞体视图", &collisionView.enableCoView);
                ImGui::SliderFloat("不透明度##colliders", &collisionView.colliderViewOpacity, 0.0f, 100.0f);
                ImGui::EndMenu();
            }

            auto& triggerView = getTransientSettings().triggerView;
            if (ImGui::BeginMenu("触发器视图")) {
                ImGui::Checkbox("加载区域", &triggerView.loadZones);
                ImGui::Checkbox("事件区域", &triggerView.eventAreas);
                ImGui::Checkbox("事件标签", &triggerView.eventTags);
                ImGui::Checkbox("开关区域", &triggerView.switchAreas);
                ImGui::Checkbox("米多娜停止点", &triggerView.midnaStops);
                ImGui::Checkbox("暮光之门", &triggerView.twilightGates);
                ImGui::Checkbox("检查点", &triggerView.checkpoints);
                ImGui::Checkbox("路径", &triggerView.paths);
                ImGui::Separator();
                ImGui::Checkbox("变身距离", &triggerView.transformDists);
                ImGui::Checkbox("注意距离", &triggerView.attentionDists);
                ImGui::Checkbox("紫雾回避", &triggerView.purpleMistAvoid);
                ImGui::Checkbox("Leever 范围", &triggerView.leevers);
                ImGui::Separator();
                ImGui::SliderFloat("不透明度##triggers", &triggerView.opacity, 0.0f, 100.0f);
                ImGui::EndMenu();
            }

            if (!dusk::IsGameLaunched) {
                ImGui::BeginDisabled();
            }

            ImGui::MenuItem("进程管理", hotkeys::SHOW_PROCESS_MANAGEMENT, &m_showProcessManagement);
            ImGui::MenuItem("调试浮层", hotkeys::SHOW_DEBUG_OVERLAY, &m_showDebugOverlay);
            ImGui::MenuItem("堆查看器", hotkeys::SHOW_HEAP_VIEWER, &m_showHeapOverlay);
            ImGui::MenuItem("玩家信息", hotkeys::SHOW_PLAYER_INFO, &m_showPlayerInfo);
            ImGui::MenuItem("调试相机", hotkeys::SHOW_DEBUG_CAMERA, &m_showCameraOverlay);
            ImGui::MenuItem("音频调试", hotkeys::SHOW_AUDIO_DEBUG, &m_showAudioDebug);
            ImGui::MenuItem("泛光", nullptr, &m_showBloomWindow);
            ImGui::MenuItem("Stub 日志", nullptr, &m_showStubLog);
            ImGui::MenuItem("Actor 生成器", nullptr, &m_showActorSpawner);

            if (!dusk::IsGameLaunched) {
                ImGui::EndDisabled();
            }

            ImGui::MenuItem("强制 OSReport", nullptr, &OSReportReallyForceEnable);

            ImGui::EndDisabled();

            ImGui::EndMenu();
        }
    }

    void ImGuiMenuTools::ShowDebugOverlay() {
        if (!getSettings().backend.enableAdvancedSettings ||
            !ImGuiConsole::CheckMenuViewToggle(ImGuiKey_F3, m_showDebugOverlay))
        {
            return;
        }

        ImGui::PushFont(ImGuiEngine::fontMono);

        ImGuiIO& io = ImGui::GetIO();
        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoFocusOnAppearing |
            ImGuiWindowFlags_NoNav;
        if (m_debugOverlayCorner != -1) {
            SetOverlayWindowLocation(m_debugOverlayCorner);
            windowFlags |= ImGuiWindowFlags_NoMove;
        }

        ImGui::SetNextWindowBgAlpha(0.65f);
        if (ImGui::Begin("调试浮层", nullptr, windowFlags)) {
            ImGuiStringViewText(fmt::format(FMT_STRING("FPS：{:.2f}\n"), io.Framerate));
            if (frameUsagePct > 0.f) {
                ImGuiStringViewText(fmt::format(FMT_STRING("帧占用：{:.1f}%\n"), frameUsagePct));
            }

            ImGui::Separator();

            ImGuiStringViewText(fmt::format(FMT_STRING("后端：{}\n"), backend_name(aurora_get_backend())));

            ImGui::Separator();

            const auto& stats = lastFrameAuroraStats;

            ImGuiStringViewText(
                fmt::format(FMT_STRING("排队流水线：  {}\n"), stats.queuedPipelines));
            ImGuiStringViewText(
                fmt::format(FMT_STRING("完成流水线：    {}\n"), stats.createdPipelines));
            ImGuiStringViewText(
                fmt::format(FMT_STRING("绘制调用数：   {}\n"), stats.drawCallCount));
            ImGuiStringViewText(fmt::format(FMT_STRING("合并绘制调用：{}\n"),
                stats.mergedDrawCallCount));
            ImGuiStringViewText(fmt::format(FMT_STRING("顶点大小：       {}\n"),
                BytesToString(stats.lastVertSize)));
            ImGuiStringViewText(fmt::format(FMT_STRING("Uniform 大小：      {}\n"),
                BytesToString(stats.lastUniformSize)));
            ImGuiStringViewText(fmt::format(FMT_STRING("索引大小：        {}\n"),
                BytesToString(stats.lastIndexSize)));
            ImGuiStringViewText(fmt::format(FMT_STRING("存储大小：      {}\n"),
                BytesToString(stats.lastStorageSize)));
            ImGuiStringViewText(fmt::format(FMT_STRING("纹理上传大小：   {}\n"),
                BytesToString(stats.lastTextureUploadSize)));
            ImGuiStringViewText(fmt::format(
                FMT_STRING("总计：             {}\n"),
                BytesToString(stats.lastVertSize + stats.lastUniformSize +
                    stats.lastIndexSize + stats.lastStorageSize +
                    stats.lastTextureUploadSize)));

            // TODO: persist to config
            ShowCornerContextMenu(m_debugOverlayCorner, m_cameraOverlayCorner);
        }
        ImGui::End();

        ImGui::PopFont();
    }

    void ImGuiMenuTools::ShowPlayerInfo() {
        if (!getSettings().backend.enableAdvancedSettings ||
            !ImGuiConsole::CheckMenuViewToggle(ImGuiKey_F5, m_showPlayerInfo))
        {
            return;
        }

        ImGui::PushFont(ImGuiEngine::fontMono);

        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoFocusOnAppearing |
            ImGuiWindowFlags_NoNav;
        if (m_playerInfoOverlayCorner != -1) {
            SetOverlayWindowLocation(m_playerInfoOverlayCorner);
            windowFlags |= ImGuiWindowFlags_NoMove;
        }

        ImGui::SetNextWindowBgAlpha(0.65f);

        if (ImGui::Begin("玩家信息", nullptr, windowFlags)) {
            daAlink_c* player = (daAlink_c*)dComIfGp_getPlayer(0);
            daHorse_c* horse = dComIfGp_getHorseActor();

            double speedXzy = 0.0;
            if (player != nullptr) {
                speedXzy = sqrtf(player->speed.x * player->speed.x
                    + player->speed.z * player->speed.z
                    + player->speed.y * player->speed.y);
            }

            ImGui::Text("全局");
            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("场景：{}\n", dComIfGp_getStartStageName()) 
                : "场景：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("层：{0}\n", dComIfG_play_c::getLayerNo(0))
                : "层：?\n"
            );

            ImGui::Separator();
            ImGui::Text("林克");
            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("位置：{: .4f}, {: .4f}, {: .4f}\n", player->current.pos.x, player->current.pos.y, player->current.pos.z)
                : "位置：?, ?, ?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("速度（XYZ）：{: .4f}, {: .4f}, {: .4f}\n", player->speed.x, player->speed.y, player->speed.z)
                : "速度（XYZ）：?, ?, ?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("速度（SpeedF）：{: .4f}\n", player->speedF)
                : "速度（SpeedF）：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("速度（3D）：{: .4f}\n", speedXzy)
                : "速度（3D）：?\n"
            );

            ImGuiStringViewText(
                 player != nullptr
                 ? fmt::format("角度：{0}\n", player->shape_angle.y)
                 : "角度：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("房间：{0}\n", fopAcM_GetRoomNo(player))
                : "房间：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("入口：{0}\n", dComIfGp_getStartStagePoint())
                : "入口：?\n"
            );

            ImGui::Separator();
            ImGui::Text("艾波娜");
            ImGuiStringViewText(
                horse != nullptr
                ? fmt::format("位置：{: .4f}, {: .4f}, {: .4f}\n", horse->current.pos.x, horse->current.pos.y, horse->current.pos.z)
                : "位置：?, ?, ?\n"
            );

            ImGuiStringViewText(
                 horse != nullptr
                 ? fmt::format("速度（XYZ）：{: .4f}, {: .4f}, {: .4f}\n", horse->speed.x, horse->speed.y, horse->speed.z)
                 : "速度（XYZ）：?, ?, ?\n"
            );

            ImGuiStringViewText(
                horse != nullptr
                ? fmt::format("速度（SpeedF）：{: .4f}\n", horse->speedF)
                : "速度（SpeedF）：?\n"
            );

            ImGuiStringViewText(
                horse != nullptr
                ? fmt::format("角度：{0}\n", horse->shape_angle.y)
                : "角度：?\n"
            );

            ImGuiStringViewText(
                horse != nullptr
                ? fmt::format("房间：{0}\n", fopAcM_GetRoomNo(horse))
                : "房间：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("保存的场景：{}\n", dComIfGs_getHorseRestartStageName())
                : "保存的场景：?\n"
            );

            ImGuiStringViewText(
                player != nullptr
                ? fmt::format("保存的房间：{0}\n", dComIfGs_getHorseRestartRoomNo())
                : "保存的房间：?\n"
            );

            ShowCornerContextMenu(m_playerInfoOverlayCorner, m_debugOverlayCorner);
        }

        ImGui::End();
        ImGui::PopFont();
    }
}
