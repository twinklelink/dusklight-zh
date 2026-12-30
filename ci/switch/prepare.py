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
    # 2. 对外名称改成「暮光」
    cm = os.path.join(root, "CMakeLists.txt")
    for var in ("DUSK_BUNDLE_NAME", "DUSK_FILE_DESCRIPTION", "DUSK_PRODUCT_NAME"):
        # 两种写法都可能（有的带引号），已经改过的也算成功
        cands = [(f'set({var} "Dusklight")\n', f'set({var} "暮光")\n'),
                 (f"set({var} Dusklight)\n", f"set({var} 暮光)\n")]
        cur = open(cm, encoding="utf-8", errors="surrogateescape").read()
        done = False
        for old, new in cands:
            if new in cur:
                print(f"ok   {var} 改为「暮光」（已经改过）")
                done = True
                break
            if old in cur:
                ok &= edit(cm, old, new, f"{var} 改为「暮光」")
                done = True
                break
        if not done:
            print(f"FAIL {var} 改为「暮光」: 找不到目标")
            ok = False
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
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
