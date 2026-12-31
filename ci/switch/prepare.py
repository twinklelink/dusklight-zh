#!/usr/bin/env python3
"""把汉化版套到 NX Edition 的源码上：先翻译，再改功能项。

  1. apply-translation.py —— 按 translation-map.json 替换字符串（见该脚本的说明）
  2. 功能改动 —— 禁用上游更新检查、把对外名称改成「暮光」、默认关闭代码模组

功能改动全部是幂等的字符串替换，找不到目标就报错退出（上游改了写法时必须提醒，
不能静默跳过，否则会造出一个「看起来成功、其实没汉化」的包）。

用法：prepare.py <nx 源码根目录>
"""
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def edit(path, old, new, what):
    """把文件里的 old 换成 new（必须恰好出现一次）。"""
    try:
        s = open(path, encoding="utf-8", errors="surrogateescape").read()
    except OSError:
        print(f"FAIL {what}: 读不到 {path}")
        return False
    if new in s:
        print(f"ok   {what}（已经改过）")
        return True
    n = s.count(old)
    if n != 1:
        print(f"FAIL {what}: 目标出现 {n} 次，期望 1 次")
        return False
    open(path, "w", encoding="utf-8", errors="surrogateescape").write(s.replace(old, new))
    print(f"ok   {what}")
    return True


def main(root):
    rc = subprocess.call([sys.executable, os.path.join(HERE, "apply-translation.py"), root])
    if rc != 0:
        return rc

    ok = True
    # 1. 不检查上游更新：上游版本号与汉化版不同步，更新会覆盖汉化改动。
    ok &= edit(
        os.path.join(root, "src/dusk/settings.cpp"),
        '.checkForUpdates {"backend.checkForUpdates", true},',
        '        // 汉化版：不检查上游更新（上游版本号与汉化版不同步，更新会覆盖汉化改动）。\n'
        '        .checkForUpdates {"backend.checkForUpdates", false},',
        "禁用上游更新检查",
    )
    # 2. 对外名称改成「暮光-twinklelink 汉化」
    NAME = "暮光-twinklelink 汉化"
    cm = os.path.join(root, "CMakeLists.txt")
    for var in ("DUSK_BUNDLE_NAME", "DUSK_FILE_DESCRIPTION", "DUSK_PRODUCT_NAME"):
        # 两种写法都可能（有的带引号），已经改过的也算成功
        cands = [(f'set({var} "Dusklight")\n', f'set({var} "{NAME}")\n'),
                 (f"set({var} Dusklight)\n", f"set({var} {NAME})\n"),
                 (f'set({var} "暮光")\n', f'set({var} "{NAME}")\n'),
                 (f"set({var} 暮光)\n", f"set({var} {NAME})\n")]
        cur = open(cm, encoding="utf-8", errors="surrogateescape").read()
        done = False
        for old, new in cands:
            if new in cur:
                print(f"ok   {var} 改为「{NAME}」（已经改过）")
                done = True
                break
            if old in cur:
                ok &= edit(cm, old, new, f"{var} 改为「{NAME}」")
                done = True
                break
        if not done:
            print(f"FAIL {var} 改为「{NAME}」: 找不到目标")
            ok = False
    # 2b. NACP 的 title name 单独写在 platforms/switch/CMakeLists.txt，是 Switch 主菜单
    #     显示的名字（nx_generate_nacp 的 NAME），也要改。
    ok &= edit(
        os.path.join(root, "platforms/switch/CMakeLists.txt"),
        'NAME "Dusklight"',
        f'NAME "{NAME}"',
        f"NACP 的 title name 改为「{NAME}」",
    )
    # 2c. NRO 的图标：NX Edition 用的是它自己的 logo（Zelda 标题 + Alek's Ultimate），
    #     和安卓 / iOS 的图标（暮光面具）不是同一张。换成安卓版那张。
    #     NRO 的 icon 是 512x512 的 JPEG（elf2nro --icon），所以 ci/switch/icon.jpg
    #     是从 platforms/android/app/src/main/res/mipmap/icon.png（1024x1024）缩出来的。
    shutil.copy2(os.path.join(HERE, "icon.jpg"),
                 os.path.join(root, "platforms/switch/icon.jpg"))
    print("ok   图标换成安卓版（512x512 JPG）")
    # 3. 默认关闭代码模组（funchook、符号表、为 hook 优化的 codegen 都会白耗帧）
    ok &= edit(
        cm,
        'option(DUSK_ENABLE_CODE_MODS "Enable code mods" ON)',
        '# 汉化版：默认关闭代码模组。NX Edition 自己的注释说 DUSK_ENABLE_CODE_MODS\n'
        '# 会打开 funchook、符号表和为 hook 优化的 codegen，在 Tegra 上白耗帧。\n'
        'option(DUSK_ENABLE_CODE_MODS "Enable code mods" OFF)',
        "默认关闭代码模组",
    )
    # 4. same_path.hpp 的 include 被 #if defined(__SWITCH__) && DUSK_HAS_FUNCHOOK 包着，
    #    但 same_path 在 loader.cpp 里是无条件调用的（1418、1536、1591 行）。NX Edition
    #    默认 ALEKS2_STATIC_MODS 非空，那个条件下 DUSK_HAS_FUNCHOOK 一定是 1，所以作者
    #    没碰到；关掉代码模组后 include 被跳过，编译直接报
    #    "error: 'same_path' is not a member of 'dusk::mods'"。这个头文件和 funchook
    #    无关（就是拿路径比名字，因为 Switch 的 devoptab 对所有文件报 st_ino 0），
    #    把它移出条件块即可。
    ok &= edit(
        os.path.join(root, "src/dusk/mods/loader/loader.cpp"),
        '#if defined(__SWITCH__) && DUSK_HAS_FUNCHOOK\n'
        '#include "dusk/switch_code_arena.h"\n'
        '#include "same_path.hpp"  // V1: equivalent() is wrong on the Switch (st_ino 0)\n'
        '#endif\n',
        '#if defined(__SWITCH__) && DUSK_HAS_FUNCHOOK\n'
        '#include "dusk/switch_code_arena.h"\n'
        '#endif\n'
        '#include "same_path.hpp"  // V1: equivalent() is wrong on the Switch (st_ino 0)\n',
        "same_path.hpp 的 include 移出 DUSK_HAS_FUNCHOOK 条件块",
    )
    # 5. Switch 性能默认值。NX Edition 默认按「画质优先」给：maxFrameRate 240、
    #    dynamicResolution false、autoResolutionPolicy Legacy（底座 1080 行 / 掌机 720）。
    #    这几项对「要 60 帧」是反向的，改成 60 帧友好的默认：
    #      - maxFrameRate 240 -> 60：游戏是 30 帧逻辑 + 插值，240 只是白烧电和发热。
    #      - dynamicResolution false -> true：只有 GPU 解释掉帧时才降一档分辨率，
    #        不碰 CPU / 渲染线程瓶颈，掉帧时比锁死分辨率稳。
    #      - autoResolutionPolicy Legacy -> Balanced：Legacy 底座 1080 行、掌机 720；
    #        Balanced 在 deko3d 下掌机仍 720、底座降到 720，底座也能稳在 60。
    #    选 Optimized Settings 里的档位会把这几个值按 perf_profile.hpp 的 kTable 重设，
    #    所以 Balanced / Performance 的 dynRes 也一起打开（Quality 是画质档，保持关）。
    #
    #    GPU 频率不在这里设：用户可以自己用 sys-clk 之类的工具超频，默认值不该替用户
    #    决定。改成运行时检测（见下面第 6 条）：读到 GPU < 921 MHz 或 CPU < 1785 MHz
    #    就当作没超频，套 Performance 档；超频了就不动用户的设置。
    sk = os.path.join(root, "src/dusk/settings.cpp")
    ok &= edit(
        sk,
        '.maxFrameRate {"video.maxFrameRate", 240},',
        '// 汉化版：默认锁 60 帧。游戏是 30 帧逻辑 + 插值，240 只是白烧电和发热。\n'
        '        .maxFrameRate {"video.maxFrameRate", 60},',
        "maxFrameRate 默认 240 -> 60",
    )
    ok &= edit(
        sk,
        '.dynamicResolution {"game.dynamicResolution", false},',
        '// 汉化版：默认开动态分辨率（GPU 受限时自动降一档，掉帧时比锁死分辨率稳）。\n'
        '        .dynamicResolution {"game.dynamicResolution", true},',
        "dynamicResolution 默认 false -> true",
    )
    ok &= edit(
        sk,
        '.autoResolutionPolicy {"game.autoResolutionPolicy", respol::kPolicyLegacy},',
        '// 汉化版：默认 Balanced（底座 720 行而不是 1080，掌机仍 720）。\n'
        '        .autoResolutionPolicy {"game.autoResolutionPolicy", respol::kPolicyBalanced},',
        "autoResolutionPolicy 默认 Legacy -> Balanced",
    )
    ok &= edit(
        os.path.join(root, "src/dusk/perf_profile.hpp"),
        'kInterpCapped, kQualityFancy, 2, kPostDusk, kPostClassic, false, false, 30, 60, 1,',
        'kInterpCapped, kQualityFancy, 2, kPostDusk, kPostClassic, false, true, 30, 60, 1,',
        "Balanced 档位开动态分辨率",
    )
    ok &= edit(
        os.path.join(root, "src/dusk/perf_profile.hpp"),
        'kInterpCapped, kQualityFast, 1, kPostClassic, kPostOff, true, false, 60, 60, 1,',
        'kInterpCapped, kQualityFast, 1, kPostClassic, kPostOff, true, true, 60, 60, 1,',
        "Performance 档位开动态分辨率",
    )
    # 6. 按实际时钟挑档位（汉化版）。GPU Boost 留给孩子自己：默认值不动，启动时读一次
    #    clkrst 的实际频率，没超频就用 Performance 档，超频了就不动。
    pa = os.path.join(root, "src/dusk/perf_profile_apply.cpp")
    ok &= edit(
        pa,
        '#include "dusk/dynres.hpp"  // defined on the Switch only; calls below are guarded\n',
        '#include "dusk/dynres.hpp"  // defined on the Switch only; calls below are guarded\n'
        '#include "dusk/gpu_boost.hpp"  // 汉化版：读实际时钟挑档位\n',
        "perf_profile_apply.cpp include gpu_boost.hpp",
    )
    ok &= edit(
        pa,
        'bool overridesActive() {\n'
        '    return !s_clear.empty();\n'
        '}\n'
        '\n'
        '}  // namespace dusk::profile\n',
        'bool overridesActive() {\n'
        '    return !s_clear.empty();\n'
        '}\n'
        '\n'
        '#ifdef __SWITCH__\n'
        'namespace {\n'
        '\n'
        '// 汉化版：用户可以自己用 sys-clk 之类的工具超频，所以 GPU Boost 不该由我们替用户打开。\n'
        '// 这里改成运行时读一次实际时钟：GPU 没到 921 MHz 或 CPU 没到 1785 MHz（也就是没有\n'
        '// 超频）就套上 Performance 档（540 行 / 动态分辨率 / Fast 插值 / 阴影 x1 / 无 DoF 和\n'
        '// 水面折射 / 锁 60）；超频了就不动用户的设置。\n'
        'constexpr unsigned kOverclockGpuMhz = 921;\n'
        'constexpr unsigned kOverclockCpuMhz = 1785;\n'
        '\n'
        '}  // namespace\n'
        '\n'
        'bool applyClockBasedProfile() {\n'
        '    unsigned cpu = 0, gpu = 0, emc = 0;\n'
        '    gpu_boost::clocks_mhz(cpu, gpu, emc);\n'
        '    if (cpu == 0 || gpu == 0) {\n'
        '        return false;  // 读不到（clkrst 失败）：不动\n'
        '    }\n'
        '    if (gpu >= kOverclockGpuMhz && cpu >= kOverclockCpuMhz) {\n'
        '        return false;  // 超频了：用户自己管\n'
        '    }\n'
        '    std::string why;\n'
        '    return applyOverride(kPerformance, why);\n'
        '}\n'
        '#endif\n'
        '\n'
        '}  // namespace dusk::profile\n',
        "按实际时钟挑档位（applyClockBasedProfile）",
    )
    ok &= edit(
        os.path.join(root, "src/dusk/perf_profile_apply.hpp"),
        'void clearOverrides();\n'
        'bool overridesActive();\n'
        '\n'
        '}  // namespace dusk::profile\n',
        'void clearOverrides();\n'
        'bool overridesActive();\n'
        '\n'
        '// 汉化版：启动时按实际时钟挑档位（见 .cpp）。非 Switch 返回 false。\n'
        'bool applyClockBasedProfile();\n'
        '\n'
        '}  // namespace dusk::profile\n',
        "perf_profile_apply.hpp 声明 applyClockBasedProfile",
    )
    # 6b. hook.cpp：作者只编译过 DUSK_CODE_MODS=1 的版本，有些「不论有没有代码模组都要用」的
    #     头文件和全局变量写在 #if DUSK_CODE_MODS 里面。我们关掉代码模组后，hook.cpp 里
    #     companion_hidden_blocks / hook_room_check 等无条件代码会缺符号（g_duskModsLiveNs、
    #     DuskLog、fmt、log::write），frame_telemetry.cpp 引用的 g_duskArgShield 等也会缺定义。
    #     给这个 #if 补一个 #else 分支，只补头文件和全局变量。
    ok &= edit(
        os.path.join(root, "src/dusk/mods/svc/hook.cpp"),
        'bool g_duskHookVerify = false;\n'
        '#include <vector>\n'
        '#endif\n'
        '\n'
        'namespace dusk::mods::svc {\n',
        'bool g_duskHookVerify = false;\n'
        '#include <vector>\n'
        '#else  // !DUSK_CODE_MODS（汉化版：无代码模组构建也要能编译）\n'
        '#include "dusk/logging.h"\n'
        '#include "dusk/mods/log_buffer.hpp"\n'
        '\n'
        '#include <algorithm>\n'
        '#include <cstdint>\n'
        '#include <fmt/format.h>\n'
        '#include <string>\n'
        '#include <vector>\n'
        '\n'
        '// 无代码模组时这些全局量的定义也要在（frame_telemetry.cpp 无条件引用它们）。\n'
        'bool g_duskArgShield = true;\n'
        'bool g_duskHookFast = true;\n'
        'uint64_t g_duskModsLiveNs = 0;\n'
        'bool g_duskHookVerify = false;\n'
        '#endif\n'
        '\n'
        'namespace dusk::mods::svc {\n',
        "hook.cpp 补 !DUSK_CODE_MODS 分支",
    )
    # 6c. settings.cpp：main.h / self_update.hpp / aleks2_relaunch_on_exit 的声明写在
    #     #if ALEKS2_NATIVE_MOD_LOADER 里，但我们把 native loader 关了（作者平时用
    #     h37 预设、开着它），于是 settings.cpp 的「Restart now」和更新界面编不过。
    #     把这三个放在这个 #if 外面（Switch 平台本身就有这些），native loader 的头还留在里面。
    ok &= edit(
        os.path.join(root, "src/dusk/ui/settings.cpp"),
        '#if ALEKS2_NATIVE_MOD_LOADER\n'
        '#include "dusk/main.h"\n'
        '#include "dusk/switch_native_loader.hpp"\n'
        '#ifdef __SWITCH__\n'
        '#include "dusk/self_update.hpp"\n'
        '#endif\n'
        '// platforms/switch/source/switch_startup.cpp (V1-rc4): start this NRO again when the program exits.\n'
        'extern "C" bool aleks2_relaunch_on_exit(void);\n'
        '#endif\n',
        '#include "dusk/main.h"\n'
        '#if ALEKS2_NATIVE_MOD_LOADER\n'
        '#include "dusk/switch_native_loader.hpp"\n'
        '#endif\n'
        '#ifdef __SWITCH__\n'
        '#include "dusk/self_update.hpp"\n'
        '// platforms/switch/source/switch_startup.cpp (V1-rc4): start this NRO again when the program exits.\n'
        'extern "C" bool aleks2_relaunch_on_exit(void);\n'
        '#endif\n',
        "settings.cpp 的 main.h/self_update/relaunch 声明移出 ALEKS2_NATIVE_MOD_LOADER",
    )
    md = os.path.join(root, "src/m_Do/m_Do_main.cpp")
    ok &= edit(
        md,
        '#include "dusk/gpu_boost.hpp"\n',
        '#include "dusk/gpu_boost.hpp"\n'
        '#include "dusk/perf_profile_apply.hpp"  // 汉化版：按实际时钟挑档位\n',
        "m_Do_main.cpp include perf_profile_apply.hpp",
    )
    ok &= edit(
        md,
        '#ifdef __SWITCH__\n'
        '    dusk::session_log::stampBoot("audio, presence, settings");\n'
        '#endif\n',
        '#ifdef __SWITCH__\n'
        '    dusk::session_log::stampBoot("audio, presence, settings");\n'
        '    // 汉化版：按实际时钟挑档位（详见 perf_profile_apply.cpp）。\n'
        '    dusk::profile::applyClockBasedProfile();\n'
        '#endif\n',
        "启动时调用 applyClockBasedProfile",
    )
    # 8b. 关掉原生模组加载器后，switch_startup.cpp / main.cpp 仍无条件引用加载器里
    #     的几个符号（aleks2_live_mod_threads / aleks2_close_mod_sockets /
    #     aleks2_release_mod_images / aleks2_release_hook_arenas），也不是内置模组
    #     构建，内置模组表也要空表：补一个空实现，并在 CMake 里挂上。
    shutil.copy2(os.path.join(HERE, "switch_mod_stubs.cpp"),
                 os.path.join(root, "src/dusk/switch_mod_stubs.cpp"))
    ok &= edit(
        cm,
        '        set_source_files_properties(${_aleks2_loader_files} src/dusk/switch_elf_memory.cpp\n'
        '                PROPERTIES SKIP_PRECOMPILE_HEADERS ON)\n'
        '    endif ()\n'
        'endif ()\n',
        '        set_source_files_properties(${_aleks2_loader_files} src/dusk/switch_elf_memory.cpp\n'
        '                PROPERTIES SKIP_PRECOMPILE_HEADERS ON)\n'
        '    else ()\n'
        '        # 汉化版：没有原生模组加载器时的空实现与空内置模组表。\n'
        '        list(APPEND DUSK_INTERNAL_FILES src/dusk/switch_mod_stubs.cpp)\n'
        '        if (NOT ALEKS2_STATIC_MODS)\n'
        '            list(APPEND DUSK_INTERNAL_FILES src/dusk/switch_builtin_none.cpp)\n'
        '        endif ()\n'
        '    endif ()\n'
        'endif ()\n',
        "CMake 给无模组构建补空实现和空内置模组表",
    )
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
