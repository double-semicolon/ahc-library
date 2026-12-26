"""過去問カード（problems/*.md）の先頭の欄から、型別の一覧 guide/past.md を作る。python tools/index.py が呼ぶ。"""
import os
import re

import lib

METHODS = (
    ("焼きなまし・山登り", ("焼きなまし", "山登り", "局所探索", "SA")),
    ("ビームサーチ", ("ビーム", "chokudai")),
    ("貪欲・構築", ("貪欲", "構築", "ルール")),
    ("推定（ベイズ・最尤など）", ("推定", "ベイズ", "尤", "MCMC")),
    ("モンテカルロ・プレイアウト", ("モンテカルロ", "プレイアウト", "MCTS")),
    ("DP・最短路・フローなどの厳密な道具", ("DP", "動的計画", "最短路", "フロー", "マッチング", "全探索", "数理")),
)


def cards():
    return [c for c in lib.cards() if c.kind == "problem"]


def cell(s):
    return s.replace("|", "／").strip()


def build():
    cs = sorted(cards(), key=lambda c: c.slug)
    out = [
        "---",
        "title: 過去問の一覧（型別）",
        "words: [過去問, 似た問題, 類題, 一覧, AHC, 型]",
        "---",
        "",
        "# 過去問の一覧（型別）",
        "",
        "`python tools/index.py` が過去問カードの先頭の欄から作るファイル（手では直さない）。似た問題を探すときは、ここを眺めるより [search.html](../search.html) で問題文の言葉（「長方形」「配送」「ノイズ」など）を打ち、「過去問」で絞るほうが速い。",
        "",
        "## 番号順",
        "",
        "| 問題 | 期間 | 解の形 | 上位の主な手法 |",
        "|---|---|---|---|",
    ]
    for c in cs:
        out.append("| [" + cell(c.title) + "](../" + c.path + ") | " + cell(c.meta.get("kind", "")) + " | " + cell(c.meta.get("shape", "")) + " | " + cell(c.meta.get("method", "")) + " |")
    out += ["", "## 手法別", "", "上位の主な手法に、その言葉が入っている問題。1つの問題が2か所に出ることがある。"]
    used = set()
    for name, keys in METHODS:
        g = [c for c in cs if any(k.lower() in c.meta.get("method", "").lower() for k in keys)]
        if not g:
            continue
        used |= {c.path for c in g}
        out += ["", "### " + name + "（" + str(len(g)) + "）", ""]
        out += ["- [" + c.title + "](../" + c.path + ")：" + c.meta.get("shape", "") for c in g]
    rest = [c for c in cs if c.path not in used]
    if rest:
        out += ["", "### そのほか（" + str(len(rest)) + "）", ""]
        out += ["- [" + c.title + "](../" + c.path + ")：" + c.meta.get("method", "") for c in rest]
    return "\n".join(out) + "\n"


def write():
    p = os.path.join(lib.ROOT, "guide", "past.md")
    text = build()
    old = None
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            old = f.read()
    if old != text:
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)


if __name__ == "__main__":
    lib.utf8()
    write()
    print("guide/past.md を作りました")
