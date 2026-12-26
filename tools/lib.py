import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.realpath(os.path.join(HERE, ".."))

KINDS = (("guide", "手順書", "guide/*.md"), ("pattern", "技法", "pattern/*.md"), ("part", "部品", "src/*/*.md"), ("example", "通し例", "example/*.md"), ("problem", "過去問", "problems/*.md"))

AREAS = (
    ("flow", "進め方"),
    ("sa", "焼きなまし・山登り"),
    ("beam", "ビームサーチ・探索"),
    ("greedy", "貪欲・構築"),
    ("eval", "評価関数・状態の持ち方"),
    ("est", "推定・インタラクティブ"),
    ("route", "経路・巡回"),
    ("grid", "マス目"),
    ("pack", "配置・詰め込み・図形"),
    ("assign", "割り当て・スケジュール"),
    ("speed", "高速化"),
    ("ds", "データ構造"),
    ("math", "乱数・確率・数値"),
    ("tool", "テスト・調整の道具"),
    ("example", "通しの解答例"),
    ("past", "過去問"),
    ("misc", "そのほか"),
)
AREA_NAME = dict(AREAS)
PART_AREA = {"core": "speed", "sa": "sa", "beam": "beam", "ds": "ds", "grid": "grid", "route": "route", "prob": "est"}

MACROS = ["timer", "rng", "INF", "PI", "lf", "mp", "fi", "se", "pub", "pob", "rep", "vin", "v2in", "vvin", "all", "rall", "sum", "maxel", "minel", "nexper", "popcnt"]


def utf8():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(encoding="utf-8", errors="replace")


def rel(path):
    return os.path.relpath(path, ROOT).replace("\\", "/")


def strip_code(line):
    return re.sub(r"`[^`]*`", lambda m: " " * len(m.group(0)), line)


class Card:
    def __init__(self, path, kind):
        self.path = rel(path)
        self.kind = kind
        with open(path, encoding="utf-8-sig") as f:
            self.text = f.read()
        self.lines = self.text.split("\n")
        self.meta = {}
        self.body = 0
        if self.lines and self.lines[0] == "---":
            for i in range(1, len(self.lines)):
                if self.lines[i] == "---":
                    self.body = i + 1
                    break
                k, _, v = self.lines[i].partition(":")
                self.meta[k.strip()] = v.strip()
        self.h1 = ""
        self.heads = []
        self.blocks = []
        self.links = []
        self.code = set()
        cur = None
        for i in range(self.body, len(self.lines)):
            s = self.lines[i]
            if s.startswith("```"):
                if cur is None:
                    cur = [s[3:].strip(), i + 2, []]
                else:
                    self.blocks.append((cur[0], cur[1], "\n".join(cur[2]) + "\n"))
                    cur = None
                self.code.add(i)
                continue
            if cur is not None:
                cur[2].append(s)
                self.code.add(i)
                continue
            m = re.match(r"(#+) (.+)$", s)
            if m:
                self.heads.append((len(m.group(1)), m.group(2).strip(), i + 1))
                if len(m.group(1)) == 1 and not self.h1:
                    self.h1 = m.group(2).strip()
            for m in re.finditer(r"\[([^\]]*)\]\(([^)\s]+)\)", strip_code(s)):
                self.links.append((s[m.start(1):m.end(1)], m.group(2), i + 1))
        self.title = self.meta.get("title") or self.h1 or os.path.basename(path)
        self.level = self.meta.get("level", "")
        w = self.meta.get("words", "").strip()
        self.words = [x.strip() for x in w.strip("[]").split(",") if x.strip()] if w else []
        self.area = self.meta.get("area", "")
        if kind == "example" and not self.area:
            self.area = "example"
        if kind == "problem" and not self.area:
            self.area = "past"
        if kind == "part" and not self.area:
            self.area = PART_AREA.get(self.path.split("/")[1], "misc")
        self.slug = os.path.splitext(os.path.basename(path))[0]

    def cpp(self):
        return [(i, b) for i, b in enumerate([x for x in self.blocks if x[0] == "cpp"])]

    def targets(self):
        out = []
        for text, url, line in self.links:
            if re.match(r"[a-z]+:", url) or url.startswith("#"):
                continue
            p = url.split("#")[0]
            t = os.path.normpath(os.path.join(os.path.dirname(os.path.join(ROOT, self.path)), p))
            out.append((rel(t), line, url))
        return out


def cards(with_start=False):
    out = []
    for kind, _, pat in KINDS:
        for f in sorted(glob.glob(os.path.join(ROOT, pat))):
            out.append(Card(f, kind))
    if with_start:
        out.insert(0, Card(os.path.join(ROOT, "START.md"), "start"))
    return out


def snippets():
    out = {}
    for c in cards():
        base = os.path.splitext(c.path)[0]
        for i, b in c.cpp():
            out[base + "_" + str(i) + ".inc"] = (c, b)
    return out
