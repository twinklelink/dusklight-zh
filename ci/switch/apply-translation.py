#!/usr/bin/env python3
"""把汉化版的翻译套到 NX Edition 的源码上。

translation-map.json 的 key 是「骨架 + \\0 + 原文行」：骨架是一行代码把字符串字面量
换成 "" / '' 之后的样子。只有骨架和原文都对得上才替换，因此只会改字符串内容，
行结构、标识符、逻辑一律不动。这样不会出现把 "Link"、"Shad" 这类内部标识符翻成
中文的问题（那一类问题在汉化史上出过一次，见提交 ac7dff0）。

用法：apply-translation.py <nx 源码根目录>
"""
import json, os, re, sys

MAP = os.path.join(os.path.dirname(os.path.abspath(__file__)), "translation-map.json")
EXTS = ('.cpp', '.hpp', '.h', '.c', '.inc', '.mm', '.cc', '.txt', '.cmake')
SKIP = ("/.git", "/build", "/extern", "/third_party")
STR = re.compile(r'"(?:[^"\\\n]|\\.)*"')
CHR = re.compile(r"'(?:[^'\\\n]|\\.)*'")


def skel(s):
    return CHR.sub("''", STR.sub('""', s))


def main(root):
    table = json.load(open(MAP, encoding="utf-8"))
    total = files = 0
    for base, dirs, fns in os.walk(root):
        if any(x in base for x in SKIP):
            continue
        for fn in fns:
            if not fn.endswith(EXTS):
                continue
            path = os.path.join(base, fn)
            try:
                lines = open(path, encoding="utf-8", errors="surrogateescape").read().splitlines()
            except Exception:
                continue
            out, n = [], 0
            for ln in lines:
                tr = table.get(skel(ln) + "\x00" + ln)
                if tr is not None and tr != ln:
                    out.append(tr)
                    n += 1
                else:
                    out.append(ln)
            if n:
                open(path, "w", encoding="utf-8", errors="surrogateescape").write("\n".join(out) + "\n")
                total += n
                files += 1
    print(f"apply-translation: {total} 行 / {files} 个文件")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1] if len(sys.argv) > 1 else "."))
