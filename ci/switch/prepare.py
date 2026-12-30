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
    if new in s and old not in s:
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
    #    gpuBoostLevel Off（系统给自制程序的 stock 307.2 MHz）、dynamicResolution false、
    #    autoResolutionPolicy Legacy（底座 1080 行 / 掌机 720）。这几项对「要 60 帧」
    #    都是反向的，全改成 60 帧友好的默认：
    #      - maxFrameRate 240 -> 60：游戏是 30 帧逻辑 + 插值，240 只是白烧电和发热。
    #      - gpuBoostLevel Off -> Mhz460：系统官方掌机档位 0x92220008（CPU 1020 /
    #        GPU 460.8 / EMC 1331.2），不是超频只是多费电；作者自己的旧 on/off 开关
    #        迁移也映射到 Mhz460，所以这就是「打开 Boost」的级别。
    #      - dynamicResolution false -> true：只有 GPU 解释掉帧时才降一档分辨率，
    #        不碰 CPU / 渲染线程瓶颈，掉帧时比锁死分辨率稳。
    #      - autoResolutionPolicy Legacy -> Balanced：Legacy 底座 1080 行、掌机 720；
    #        Balanced 在 deko3d 下掌机仍 720、底座降到 720，底座也能稳在 60。
    #    选 Optimized Settings 里的档位会把这几个值按 perf_profile.hpp 的 kTable 重设，
    #    所以 Balanced / Performance 的 dynRes 也一起打开（Quality 是画质档，保持关）。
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
        sk,
        '.gpuBoostLevel {"game.gpuBoostLevel", GpuBoostLevel::Off},',
        '// 汉化版：默认开 GPU Boost（系统官方掌机档位 0x92220008，不是超频，只是多费电）。\n'
        '        .gpuBoostLevel {"game.gpuBoostLevel", GpuBoostLevel::Mhz460},',
        "gpuBoostLevel 默认 Off -> Mhz460",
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
    # 选 Balanced 时作者给的是 384 MHz（「battery-friendly」）；要 60 帧就用 460.8。
    ok &= edit(
        os.path.join(root, "src/dusk/perf_profile_apply.cpp"),
        'boost.setValue(GpuBoostLevel::Mhz384);',
        'boost.setValue(GpuBoostLevel::Mhz460);',
        "Balanced 档位 GPU 384 -> 460.8 MHz",
    )
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
