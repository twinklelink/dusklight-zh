#!/usr/bin/env python3
"""把 NX Edition 连同它的两个子模块拉到本地。

NX Edition 的 Switch 层依赖作者自己 fork 的 aurora / borealis，GitHub 的 tarball
不含子模块，所以这里按 .gitmodules 里 pin 的 commit 逐个下载再解压到位。
两个 mods 子模块不拉：这个构建默认关掉代码模组（DUSK_ENABLE_CODE_MODS=OFF），
平台层也不再需要它们。

下载走 curl 而不是 urllib：这份代码既要在 CI 里跑，也可能有人在本机跑，curl 对
断流的重试比 urllib 稳（urllib 遇到半包会直接 IncompleteRead）。

用法：fetch-nx.py <目标目录>
环境：GITHUB_TOKEN（可选，给它免得被限流）
"""
import io
import os
import subprocess
import sys
import tarfile

NX_REPO = "Alexgg1014/The-Legend-of-Zelda-Twilight-Princess-Alek-s-Ultimate-NX-Edition"
NX_REF = "f222c36da8e1"  # Alek's Ultimate NX Edition v1.3.0

# 路径 -> (仓库, commit)。commit 是 NX_REF 那次提交里 gitlink 指向的值。
SUBMODULES = {
    "extern/aurora": ("Alexgg1014/aurora-aleks-nx", "dc1d8be2b65b"),
    "extern/borealis": ("Alexgg1014/borealis-aleks-nx", "2c190d5e9e50"),
}


def fetch(url):
    """用 curl 下，带重试。"""
    cmd = [
        "curl", "-sSL", "--retry", "5", "--retry-all-errors",
        "--connect-timeout", "30", "--max-time", "1800",
        "-H", "User-Agent: dusklight-zh-ci",
    ]
    token = os.environ.get("GITHUB_TOKEN")
    if token:
        cmd += ["-H", f"Authorization: Bearer {token}"]
    cmd.append(url)
    return subprocess.run(cmd, check=True, capture_output=True).stdout


def download(repo, ref, dest):
    url = f"https://api.github.com/repos/{repo}/tarball/{ref}"
    print(f"  下载 {repo}@{ref}")
    blob = fetch(url)
    print(f"    {len(blob) / 1048576:.1f} MB")
    os.makedirs(dest, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(blob), mode="r:gz") as tf:
        for m in tf.getmembers():
            parts = m.name.split("/", 1)
            if len(parts) < 2 or not parts[1]:
                continue
            m.name = parts[1]
            tf.extract(m, dest)


def main(root):
    download(NX_REPO, NX_REF, root)
    for path, (repo, ref) in SUBMODULES.items():
        download(repo, ref, os.path.join(root, path))
    print(f"fetch-nx: {root} 就绪")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "nx"))
