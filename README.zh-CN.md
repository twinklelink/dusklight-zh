<div align="center">
  <img src="res/logo.png" alt="Logo" width="640">

  <p align="center">
    <a href="https://twilitrealm.dev">官方网站</a>
    •
    <a href="https://discord.gg/6NpMhefCK9">Discord</a>
  </p>
</div>

> [!提示]
> 本仓库是 [Dusklight](https://github.com/TwilitRealm/dusklight) 的**简体中文翻译版**：源码中的日志、报错、断言、窗口标题、菜单与设置项等用户可见字符串已就地译为中文，不引入任何国际化框架，拉取后可直接按原构建流程编译。
> 翻译由 AI 辅助完成，个别措辞可能不够准确，欢迎提 Issue 或 PR 修正。上游仓库的许可为 CC0-1.0。

# 概览

Dusklight 是《黄昏公主》的逆向重实现。

它力求尽可能贴近原版，同时提供新的选项、增强功能和工具，让你自定义自己的体验。

> [!重要]
> Dusklight 的官方网站是 https://twilitrealm.dev/ ，其他任何网站都与本项目无关，可能是在推广 AI 生成的错误信息。

# 安装准备

> [!重要]
> Dusklight **不**提供任何受版权保护的素材。你必须自备原版游戏的拷贝。

> [!重要]
> Dusklight 至少需要支持 D3D12、Vulkan 1.1+ 或 Metal 的 GPU。较老的设备会尽力提供 D3D11 和 OpenGL ES（Android）支持，但无法达到完整精度和性能。具体硬件、操作系统和驱动的体验可能有所不同。

### 1. 提取你的游戏

你必须提取自己拥有的游戏拷贝。请参考[这篇文章](https://wiki.dolphin-emu.org/index.php?title=Ripping_Games)了解操作方法。提取后，可以用 [Dolphin](https://dolphin-emu.org/) 或 [nodtool](https://github.com/encounter/nod/releases) 之类的程序把 `.iso` 转成 `.rvz` 以节省空间。

Dusklight 目前支持除 Wii 韩版之外的所有商业光盘。

> [!注意]
> Dusklight 基于 [Twilight Princess 反编译项目](https://github.com/zeldaret/tp)，该项目目前只对 GameCube 版本做了匹配。因此，即使用 Wii 光盘玩 Dusklight，你看到的也是 GameCube 版的 HUD 以及某些特定细节。

### 2. 安装 Dusklight

请访问[官方安装指南](https://twilitrealm.dev/install/)获取完整说明。

# 从源码构建

如果你想从源码构建 Dusklight，请阅读[构建说明](docs/building.md)。

欢迎提交 Pull Request！请注意，我们不接受主要由 AI 生成的贡献，如果怀疑是 AI 生成的，我们会关闭你的 PR。另请参见[代码规范](docs/code-conventions.md)。

# 致谢

特别感谢 [TP 反编译](https://github.com/zeldaret/tp) 团队、GC/Wii 反编译社区、[Aurora](https://github.com/encounter/aurora) 开发者、[TP 速通社区](https://zsrtp.link) 以及所有[贡献者](https://github.com/TwilitRealm/dusklight/graphs/contributors)。

<br/>
<div align="center">
    <a href="https://github.com/encounter/aurora">
        <img src="assets/aurora-powered.png" alt="Powered by Aurora" width="800">
    </a>
</div>
