#!/usr/bin/env python3
"""取 Mesa for Horizon 的驱动，装成 NX Edition 认的 portlibs 布局。

NX Edition 的 Switch 构建硬性要求 libvulkan.a（FindNagaVulkan 是 REQUIRED；
deko3d 是默认后端，但 Dawn/NVK 编进每个 NRO，绕不过去）。

驱动本身来自 danfromtico/mesa-switch 的 CI，那个仓库没有 release，而且 GitHub 不允许
匿名下载别的仓库的 artifact（要那个仓库的凭据）。所以这里从**本仓库自己**的 release
取一份转存：release 是公开的，匿名就能下，workflow 也就不用额外配 PAT。
转存的是 mesa-switch CI 产出的 mesa-26.2.3-switch-unified-horizon-sdk，原样未改。

拿到之后还要修一处：分发出来的 libvulkan.a 归档符号索引不完整（Rust 的
core/alloc/std 成员没进索引），GNU ld 会报约 4950 个未定义引用。NX Edition 自己的
记录（docs/provenance/mesa-libvulkan.md）就是只重建索引、其余字节不动，这里照做。

用法：fetch-mesa.py <落点目录> [mesa 版本] [ranlib]
"""
import io
import os
import subprocess
import sys
import zipfile

# 转存的位置：本仓库的 release
RELEASE_REPO = "twinklelink/dusklight-zh"
RELEASE_TAG = "mesa-horizon-26.2.3"
LIB_REL = "opt/devkitpro/portlibs/switch/lib/libvulkan.a"


def default_ranlib():
    """devkitA64 的工具在 $DEVKITA64/bin，那个目录不一定在 PATH 上。"""
    dk = os.environ.get("DEVKITA64", "/opt/devkitpro/devkitA64")
    cand = os.path.join(dk, "bin", "aarch64-none-elf-ranlib")
    return cand if os.path.exists(cand) else "aarch64-none-elf-ranlib"


def fetch(url):
    """用 curl 下，带重试：CI 上偶尔也有半包。"""
    cmd = [
        "curl", "-sSL", "--retry", "5", "--retry-all-errors",
        "--connect-timeout", "30", "--max-time", "1800",
        "-H", "User-Agent: dusklight-zh-ci",
    ]
    cmd.append(url)
    return subprocess.run(cmd, check=True, capture_output=True).stdout


def main(dest, version="26.2.3", ranlib="aarch64-none-elf-ranlib"):
    name = f"mesa-{version}-switch-unified-horizon-sdk"
    url = f"https://github.com/{RELEASE_REPO}/releases/download/{RELEASE_TAG}/{name}.zip"
    print(f"  取 {url}")
    blob = fetch(url)
    if len(blob) < 1_000_000:
        print(f"FAIL 只下到 {len(blob)} 字节，release 里可能还没有这个文件")
        return 1
    print(f"  下载 {len(blob) / 1048576:.1f} MB")
    os.makedirs(dest, exist_ok=True)
    with zipfile.ZipFile(io.BytesIO(blob)) as zf:
        zf.extractall(dest)

    lib = os.path.join(dest, LIB_REL)
    if not os.path.exists(lib):
        print(f"FAIL 解压后没有 {LIB_REL}")
        return 1
    print(f"  libvulkan.a {os.path.getsize(lib) / 1048576:.0f} MB，重建归档符号索引")
    subprocess.run([ranlib, "-D", lib], check=True)
    print(f"fetch-mesa: {dest} 就绪")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "mesa-sdk",
                  sys.argv[2] if len(sys.argv) > 2 else "26.2.3",
                  sys.argv[3] if len(sys.argv) > 3 else default_ranlib()))
