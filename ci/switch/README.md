# Switch 构建（dusklight.nro）

把这份汉化版构建成任天堂 Switch 的 homebrew。入口是
[.github/workflows/switch.yml](../../.github/workflows/switch.yml)，
在 GitHub Actions 里跑，产物是 `dusklight.nro`。

## 为什么是「拉 NX Edition + 套汉化」

Switch 不是上游 Dusklight 支持的平台，`platforms/` 下没有它。Alek's Ultimate
NX Edition（[Alexgg1014/The-Legend-of-Zelda-Twilight-Princess-Alek-s-Ultimate-NX-Edition](https://github.com/Alexgg1014/The-Legend-of-Zelda-Twilight-Princess-Alek-s-Ultimate-NX-Edition)，
CC0-1.0）把这件事做完了：453 个文件的 Switch 平台层（`platforms/switch/`）、
13 个 `src/dusk/switch_*.cpp`、devkitA64 工具链、SDL3 的视频和手柄驱动、
disc reader，还有十几个 CMake 模块。

那份代码基于比本仓库更新的上游，`src/` 下有 262 个文件和本仓库的基线不同，
直接 merge 会把两边的改动搅在一起。所以这里反过来：**以 NX Edition 为底，
把汉化套上去**。

套法是 [prepare.py](prepare.py)：

1. [apply-translation.py](apply-translation.py) 按 `translation-map.json` 换字符串。
   表的 key 是「骨架 + 原文行」，骨架是一行代码把字符串字面量换成 `""` / `''`
   之后的样子。骨架和原文都对得上才替换，因此**只改字符串内容**，行结构、标识符、
   逻辑一律不动。这一点是刻意的：汉化史上出过一次把 `"Link"`、`"Shad"`、`"Wolf"`
   这类内部标识符翻成中文的事故（提交 `ac7dff0`，44 个文件 138 处回退），
   标识符参与 `strncmp`、`case`、`==` 这些比较，翻错的表现是模型贴图全丢、
   玩家出生点识别失败，而且编译期完全不报错。
2. 功能改动：关掉上游更新检查（上游版本号和汉化版不同步，更新会覆盖汉化）、
   对外名称改成「暮光-twinklelink 汉化」、默认关闭代码模组。
   性能默认改成 60 帧友好（锁 60 / 开动态分辨率 / Balanced 分辨率策略），但 **GPU
   频率不替用户设**（`gpuBoostLevel` 保持作者默认的 Off）：启动时用 clkrst 读一次
   实际时钟，GPU 没到 921 MHz 或 CPU 没到 1785 MHz（即没超频）就套 Performance 档
   （540 行 / 动态分辨率 / Fast 插值 / 阴影 x1 / 锁 60），超频了就不动用户的设置。

第三步值得单说：NX Edition 自己的注释写着 `DUSK_ENABLE_CODE_MODS` 会打开
funchook、符号表和为 hook 优化的 codegen，**在 Tegra 上白耗帧**。这个 workflow
把它关掉了，同时也关掉了 `ALEKS2_STATIC_MODS` 和 `ALEKS2_NATIVE_MOD_LOADER`，
所以产物里没有模组支持。

## 三个外部依赖

| 依赖 | 从哪来 | 为什么不能自己解决 |
|---|---|---|
| devkitA64、libnx、portlibs | `devkitpro/devkita64` 镜像 | 官方镜像里已经装好整包 `switch-portlibs` |
| Mesa for Horizon 的 `libvulkan.a` | 本仓库的 release `mesa-horizon-26.2.3` | 见下 |
| Dawn、SDL3、Tracy、RmlUi | CMake 的 FetchContent，配置阶段联网拉 | 上游就是这么组织的 |

Mesa 那条要解释一下。NX Edition 的 `FindNagaVulkan.cmake` 是 `REQUIRED`：
deko3d 是默认后端，但 Dawn/NVK 作为后备编进每个 NRO，所以 `libvulkan.a` 绕不过去。
它由 `danfromtico/mesa-switch` 的 CI 产出，那个仓库没有 release，而且 GitHub 不允许
匿名下载**别的**仓库的 artifact（要那个仓库的凭据，`GITHUB_TOKEN` 只管自己仓库）。
所以这里把 `mesa-26.2.3-switch-unified-horizon-sdk` 原样转存到本仓库的 release，
`fetch-mesa.py` 从那儿取，workflow 就不需要额外配 PAT。

拿到 `libvulkan.a` 之后还要修一处：它分发出来的归档符号索引不完整（Rust 的
`core`/`alloc`/`std` 成员没进索引），GNU ld 会报约 4950 个未定义引用。
NX Edition 自己的记录（`docs/provenance/mesa-libvulkan.md`）就是只重建索引、
其余字节不动，`fetch-mesa.py` 用 `aarch64-none-elf-ranlib -D` 照做。

## 怎么跑

在 GitHub 上打开 Actions → Build Switch → Run workflow。
推 `main` 且改到 `ci/switch/**` 或这个 workflow 文件时也会自动跑，另外每周日凌晨
（UTC）重建一次，因为 NX Edition 和它的依赖都会动。

`fetch-nx.py` 里 pin 了 NX Edition 的 commit（`f222c36da8e1`，v1.3.0）和它两个
子模块的 commit。要跟着上游更新，改 `fetch-nx.py` 顶部的 `NX_REF` 和 `SUBMODULES`
就行；`prepare.py` 对不上会**报错退出**而不是静默跳过，因为上游改了写法时，
一个「看起来成功、其实没汉化」的包比构建失败难发现得多。

## 产物

`dusklight.nro`，外加一份 `.sha256`。homebrew 的 NRO 不需要签名，所以这个
workflow 不涉及签名。
