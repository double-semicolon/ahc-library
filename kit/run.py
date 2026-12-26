"""解答をコンパイルし、入力の先頭 N ケースを並列で実行して採点し、結果を保存・比較する。

使い方（C:\\competitive-programming で打つ）:
  python heuristic/kit/run.py ahc/ahc077                     a.cpp をコンパイルして 100 ケース
  python heuristic/kit/run.py ahc/ahc077 -n 30 -j 2 --tl 2   30 ケース、2 並列、制限 2 秒
  python heuristic/kit/run.py ahc/ahc077 --name sa1          結果を runs/sa1.json に保存
  python heuristic/kit/run.py ahc/ahc077 --cmp sa1           実行して sa1 と比べる
  python heuristic/kit/run.py ahc/ahc077 --cmp last          実行して直前の実行と比べる
  python heuristic/kit/run.py ahc/ahc077 --diff sa1 sa2      実行せず、保存した結果どうしを比べる（最後の sa2 が「今回」、その前が基準）
  python heuristic/kit/run.py ahc/ahc077 --by N              入力の先頭行の N ごとに成績を分ける
  python heuristic/kit/run.py ahc/ahc077 --stat iter         解答が標準エラーに出す iter = 数 も表にして平均を出す
  python heuristic/kit/run.py ahc/ahc077 --csv r.csv         ケースごとの結果を CSV に書く（kit/vis.html に貼ると点の図）
  python heuristic/kit/run.py ahc/ahc077 --list              保存した結果の一覧

スコアの取り方（--score）:
  vis     公式の vis に「入力 出力」を渡し、出てくる Score = 数 を読む
  tester  公式の tester 経由で解答を動かす（インタラクティブ）。tester の標準エラーの Score = 数 を読む
  stderr  解答が標準エラーに出す Score = 数 を読む
  judge   --judge "judge.exe {in} {out}" の出力から読む
  auto    tester があれば tester、vis があれば vis、どちらも無ければ stderr（既定）

設定は作業フォルダの run.json にも書ける（キーはオプション名。例: {"tl": 2, "min": true, "params": "N M K"}）。
コマンドの引数が run.json より優先される。

ほかの道具から呼ぶ:
  import run
  r = run.evaluate("ahc/ahc077", n=50, jobs=4, build=False, args="0.5 100", env={"T0": "30"})
  r["mean"], r["sum"], r["logmean"], r["cases"][0]["score"]
"""
import argparse
import datetime
import json
import math
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(os.path.dirname(HERE), "src")
WIN = os.name == "nt"
EXE = ".exe" if WIN else ""

DEF = {
    "src": "a.cpp",
    "exe": "",
    "cmd": "",
    "args": "",
    "env": {},
    "flags": "-std=c++23 -O2 -DLOCAL" + (" -Wl,--stack,268435456" if WIN else ""),
    "build": True,
    "inp": "",
    "out": "out",
    "n": 100,
    "start": 0,
    "cases": "",
    "jobs": 4,
    "tl": 0.0,
    "kill": 0.0,
    "score": "auto",
    "vis": "",
    "tester": "",
    "judge": "",
    "regex": r"Score\s*=\s*(-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)",
    "min": False,
    "params": "",
    "stat": [],
}


def utf8():
    for s in (sys.stdout, sys.stderr):
        try:
            s.reconfigure(encoding="utf-8", errors="replace")
        except Exception:
            pass


def ap(d, p):
    return os.path.normpath(p if os.path.isabs(p) else os.path.join(d, p))


def rp(d, p, what):
    if os.path.isabs(p):
        c = [os.path.normpath(p)]
    else:
        c = [os.path.normpath(os.path.join(d, p)), os.path.abspath(p)]
    for x in c:
        if os.path.exists(x):
            return x
    raise SystemExit(what + "が無い: " + p + "（探した場所: " + " 、 ".join(dict.fromkeys(c)) + "）")


def config(d, over):
    c = dict(DEF)
    f = os.path.join(d, "run.json")
    if os.path.exists(f):
        with open(f, encoding="utf-8-sig") as h:
            j = json.load(h)
        for k, v in j.items():
            if k not in DEF:
                raise SystemExit("run.json に知らないキー: " + k)
            c[k] = v
    for k, v in over.items():
        if v is not None:
            if k not in DEF:
                raise SystemExit("知らない設定: " + k)
            c[k] = v
    return c


def tool(d, name, given=""):
    if given:
        return rp(d, given, name + " ")
    for sub in ("", "tools", "tools/target/release", "target/release"):
        p = os.path.join(d, sub, name + EXE)
        if os.path.isfile(p):
            return os.path.normpath(p)
    return ""


def indir(d, c):
    if c["inp"]:
        return rp(d, c["inp"], "入力フォルダ")
    for sub in ("tools/in", "in"):
        p = os.path.join(d, sub)
        if os.path.isdir(p):
            return os.path.normpath(p)
    raise SystemExit("入力フォルダが無い（tools/in か in）。--inp で指定する")


def caselist(d, c):
    p = indir(d, c)
    fs = sorted(f for f in os.listdir(p) if f.endswith(".txt"))
    if c["cases"]:
        want = set()
        for part in str(c["cases"]).split(","):
            a, _, b = part.partition("-")
            for i in range(int(a), int(b or a) + 1):
                want.add(i)
        fs = [f for f in fs if f[:-4].isdigit() and int(f[:-4]) in want]
    else:
        fs = fs[int(c["start"]):int(c["start"]) + int(c["n"])]
    if not fs:
        raise SystemExit("入力が 1 つも無い: " + p)
    return [(f[:-4], os.path.join(p, f)) for f in fs]


def split(s):
    if isinstance(s, (list, tuple)):
        return [str(x) for x in s]
    return [x.strip('"') for x in shlex.split(str(s), posix=False)]


def inside(d, p):
    a, b = os.path.normcase(os.path.abspath(d)), os.path.normcase(os.path.abspath(p))
    try:
        return os.path.commonpath([a, b]) == a
    except ValueError:
        return False


def build(d, c, quiet):
    if c["cmd"]:
        return split(c["cmd"])
    if c["exe"]:
        return [rp(d, c["exe"], "実行ファイル")]
    src = rp(d, c["src"], "解答")
    ext = os.path.splitext(src)[1].lower()
    if ext == ".py":
        return [sys.executable, src]
    if ext not in (".cpp", ".cc", ".rs"):
        return [src]
    exe = os.path.splitext(src)[0] + EXE
    if not inside(d, src):
        os.makedirs(os.path.join(d, "bin"), exist_ok=True)
        exe = os.path.join(d, "bin", os.path.splitext(os.path.basename(src))[0] + EXE)
    if c["build"]:
        if not os.path.exists(src):
            raise SystemExit("解答が無い: " + src)
        if ext == ".rs":
            cmd = ["rustc", "-C", "opt-level=3", "-o", exe, src]
        else:
            cmd = ["g++"] + split(c["flags"]) + ["-I", INC, "-o", exe, src]
        if not quiet:
            print("コンパイル: " + " ".join(cmd), file=sys.stderr)
        r = subprocess.run(cmd, cwd=d)
        if r.returncode:
            raise SystemExit("コンパイルに失敗")
    elif not os.path.exists(exe):
        raise SystemExit("実行ファイルが無い: " + exe)
    return [exe]


def mode(d, c):
    m = c["score"]
    t = tool(d, "tester", c["tester"]) if m in ("auto", "tester") else ""
    v = tool(d, "vis", c["vis"]) if m in ("auto", "vis") else ""
    if m == "auto":
        m = "judge" if c["judge"] else "tester" if t else "vis" if v else "stderr"
    if m == "tester" and not t:
        raise SystemExit("tester が無い。--tester で場所を指定する")
    if m == "vis" and not v:
        raise SystemExit("vis が無い。--vis で場所を指定する")
    if m == "judge" and not c["judge"]:
        raise SystemExit("--judge が要る")
    if m not in ("tester", "vis", "stderr", "judge"):
        raise SystemExit("--score は auto / vis / tester / stderr / judge")
    return m, t, v


def num(s):
    for f in (int, float):
        try:
            return f(s)
        except ValueError:
            pass
    return s


def head(path):
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            return [num(x) for x in f.readline().split()]
    except OSError:
        return []


def text(path):
    try:
        with open(path, encoding="utf-8", errors="replace") as f:
            return f.read()
    except OSError:
        return ""


def lastline(s, rx):
    ls = [x.strip() for x in s.splitlines() if x.strip() and not re.search(rx, x)]
    return ls[-1][:160] if ls else ""


def stop(p):
    if WIN:
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    else:
        p.kill()
    try:
        p.wait(timeout=5)
    except subprocess.TimeoutExpired:
        p.kill()


def one(d, c, cid, path, cmd, md, tester, vis, odir, tmp, env):
    out = os.path.join(odir, cid + ".txt")
    err = os.path.join(odir, cid + ".err")
    full = ([tester] if md == "tester" else []) + cmd + split(c["args"])
    tl = float(c["tl"])
    lim = float(c["kill"]) or (tl * 3 + 2 if tl else 120.0)
    st = "ok"
    t0 = time.perf_counter()
    try:
        with open(path, "rb") as fi, open(out, "wb") as fo, open(err, "wb") as fe:
            p = subprocess.Popen(full, stdin=fi, stdout=fo, stderr=fe, cwd=d, env=env)
            try:
                rc = p.wait(timeout=lim)
            except subprocess.TimeoutExpired:
                stop(p)
                rc = -1
                st = "KILL"
    except OSError as e:
        return {"id": cid, "score": None, "time": 0.0, "st": "RE", "msg": str(e)[:160], "head": head(path)}
    sec = time.perf_counter() - t0
    if st == "ok" and rc != 0:
        st = "RE"
    etxt = text(err)
    jt = etxt
    if md in ("vis", "judge") and st != "KILL":
        if md == "vis":
            jc = [vis, path, out]
            cwd = os.path.join(tmp, str(threading.get_ident()))
            os.makedirs(cwd, exist_ok=True)
        else:
            jc = split(c["judge"])
            jc[0] = ap(d, jc[0]) if os.path.exists(ap(d, jc[0])) else jc[0]
            if not any("{in}" in x or "{out}" in x for x in jc):
                jc += ["{in}", "{out}"]
            jc = [x.replace("{in}", path).replace("{out}", out) for x in jc]
            cwd = d
        try:
            r = subprocess.run(jc, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=120)
            jt = r.stdout.decode("utf-8", errors="replace")
        except (OSError, subprocess.TimeoutExpired) as e:
            jt = "採点に失敗: " + str(e)
    m = re.findall(c["regex"], jt)
    if not m and md in ("vis", "judge"):
        ls = [x.strip() for x in jt.splitlines() if x.strip()]
        if ls and re.fullmatch(r"-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?", ls[-1]):
            m = [ls[-1]]
    sc = None
    if m and st != "KILL":
        x = m[-1] if isinstance(m[-1], str) else m[-1][0]
        sc = num(x)
        if isinstance(sc, str):
            sc = None
    if st == "ok" and sc is None:
        st = "NOSCORE"
    if st == "ok" and tl and sec > tl:
        st = "TLE"
    msg = ""
    if st in ("RE", "NOSCORE") or sc == 0:
        msg = lastline(jt, c["regex"]) or lastline(etxt, c["regex"])
    stat = {}
    for k in c["stat"]:
        sm = re.findall(r"(?<![A-Za-z0-9_])" + re.escape(k) + r"\s*[=:]\s*(-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?)", etxt)
        if sm:
            stat[k] = num(sm[-1])
    return {"id": cid, "score": sc, "time": round(sec, 3), "st": st, "msg": msg, "head": head(path), "stat": stat}


def val(x):
    return x["score"] if x["score"] is not None else 0


def summary(cs):
    v = [val(x) for x in cs]
    pos = [math.log(s) for s in v if s > 0]
    t = [x["time"] for x in cs]
    keys = []
    for x in cs:
        for k in x.get("stat", {}):
            if k not in keys:
                keys.append(k)
    sm = {}
    for k in keys:
        w = [x["stat"][k] for x in cs if k in x.get("stat", {})]
        sm[k] = sum(w) / len(w)
    return {
        "stat": sm,
        "n": len(cs),
        "sum": sum(v),
        "mean": sum(v) / len(v),
        "min": min(v),
        "max": max(v),
        "logmean": sum(pos) / len(pos) if pos else 0.0,
        "tmax": max(t),
        "tmean": sum(t) / len(t),
        "tle": sum(1 for x in cs if x["st"] == "TLE"),
        "re": sum(1 for x in cs if x["st"] in ("RE", "KILL")),
        "noscore": sum(1 for x in cs if x["st"] == "NOSCORE"),
        "zero": sum(1 for x in cs if x["score"] == 0),
    }


def evaluate(d=".", quiet=True, **over):
    d = os.path.abspath(d)
    c = config(d, over)
    cl = caselist(d, c)
    md, tester, vis = mode(d, c)
    cmd = build(d, c, quiet)
    odir = ap(d, c["out"])
    os.makedirs(odir, exist_ok=True)
    env = dict(os.environ)
    env.update({str(k): str(v) for k, v in dict(c["env"]).items()})
    tmp = tempfile.mkdtemp(prefix="kitrun_")
    done = [0]
    lock = threading.Lock()
    show = not quiet and sys.stderr.isatty()

    def job(a):
        r = one(d, c, a[0], a[1], cmd, md, tester, vis, odir, tmp, env)
        with lock:
            done[0] += 1
            if show:
                print("\r実行中 " + str(done[0]) + "/" + str(len(cl)) + " ", end="", file=sys.stderr, flush=True)
        return r

    t0 = time.perf_counter()
    try:
        with ThreadPoolExecutor(max(1, int(c["jobs"]))) as ex:
            cs = list(ex.map(job, cl))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    if show:
        print("\r" + " " * 30 + "\r", end="", file=sys.stderr, flush=True)
    res = {"dir": d, "inp": indir(d, c), "cmd": cmd + split(c["args"]), "score": md, "minimize": bool(c["min"]), "jobs": int(c["jobs"]), "tl": float(c["tl"]), "params": c["params"], "wall": round(time.perf_counter() - t0, 2), "date": datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S"), "cases": cs}
    res.update(summary(cs))
    return res


def rundir(d):
    return os.path.join(os.path.abspath(d), "runs")


def save(d, name, res):
    os.makedirs(rundir(d), exist_ok=True)
    f = os.path.join(rundir(d), name + ".json")
    with open(f, "w", encoding="utf-8") as h:
        json.dump(res, h, ensure_ascii=False)
    return f


def load(d, name):
    f = name if name.endswith(".json") and os.path.exists(name) else os.path.join(rundir(d), name + ".json")
    if not os.path.exists(f):
        raise SystemExit("保存した結果が無い: " + f)
    with open(f, encoding="utf-8") as h:
        r = json.load(h)
    r["name"] = os.path.splitext(os.path.basename(f))[0]
    return r


def fs(v):
    if v is None:
        return "-"
    if isinstance(v, int):
        return format(v, ",")
    if abs(v) >= 1000:
        return format(v, ",.1f")
    return format(v, ".4g")


def wid(s):
    return sum(2 if ord(ch) > 0x2E7F else 1 for ch in s)


def table(rows, left=1):
    w = [max(wid(str(r[i])) for r in rows) for i in range(len(rows[0]))]
    out = []
    for r in rows:
        cells = []
        for i, x in enumerate(r):
            pad = " " * (w[i] - wid(str(x)))
            cells.append(str(x) + pad if i < left else pad + str(x))
        out.append("  ".join(cells).rstrip())
    return "\n".join(out)


def better(a, b, mn):
    if a == b:
        return 0
    return 1 if (a < b) == mn else -1


def relone(a, best, mn):
    if a is None:
        return 0.0
    if mn:
        return 1.0 if a <= 0 and best <= 0 else best / a if a > 0 else 1.0
    return 1.0 if best <= 0 and a >= best else a / best if best > 0 else 0.0


def compare(new, bases, mn, ids=None):
    maps = [{x["id"]: x for x in r["cases"]} for r in [new] + bases]
    common = [x["id"] for x in new["cases"] if all(x["id"] in m for m in maps) and (ids is None or x["id"] in ids)]
    out = {"n": len(common), "rel": [0.0] * len(maps), "vs": []}
    if not common:
        return out
    for cid in common:
        xs = [m[cid] for m in maps]
        ok = [x["score"] for x in xs if x["score"] is not None]
        if not ok:
            continue
        best = min(ok) if mn else max(ok)
        for i, x in enumerate(xs):
            out["rel"][i] += relone(x["score"], best, mn)
    out["rel"] = [x / len(common) for x in out["rel"]]
    for bi in range(1, len(maps)):
        w = l = e = 0
        ld = []
        sa = sb = 0
        for cid in common:
            a, b = val(maps[0][cid]), val(maps[bi][cid])
            fa, fb = maps[0][cid]["score"] is None, maps[bi][cid]["score"] is None
            k = 0 if fa and fb else -1 if fa else 1 if fb else better(a, b, mn)
            w += k > 0
            l += k < 0
            e += k == 0
            sa += a
            sb += b
            if a > 0 and b > 0:
                ld.append(math.log(a) - math.log(b))
        out["vs"].append({"win": w, "lose": l, "draw": e, "logdiff": sum(ld) / len(ld) if ld else 0.0, "sumratio": sa / sb if sb else 0.0})
    return out


def pct(x):
    return format((math.exp(x) - 1) * 100, "+.2f") + "%"


def names(res):
    return str(res.get("params") or "").replace(",", " ").split()


def pidx(res, key):
    ns = names(res)
    if key in ns:
        return ns.index(key)
    if key.lstrip("-").isdigit():
        return int(key)
    raise SystemExit("--by " + key + ": 名前が分からない。--params \"N M K\" で先頭行の並びを教えるか、0 始まりの番号で指定する")


def groups(res, spec):
    keys = [k for k in spec.replace(",", " ").split()]
    idx = [pidx(res, k) for k in keys]
    cols = []
    for i in idx:
        vs = [x["head"][i] if i < len(x["head"]) else None for x in res["cases"]]
        ds = sorted(set(v for v in vs if isinstance(v, (int, float))))
        if len(ds) > 6:
            sv = sorted(v for v in vs if isinstance(v, (int, float)))
            cut = sorted(set(sv[len(sv) * q // 4] for q in range(1, 4)))
            lab = []
            for v in vs:
                if not isinstance(v, (int, float)):
                    lab.append((99, str(v)))
                    continue
                b = sum(1 for t in cut if v >= t)
                lo = sv[0] if b == 0 else cut[b - 1]
                hi = "" if b == len(cut) else "<" + fs(cut[b])
                lab.append((b, fs(lo) + "〜" + hi))
            cols.append(lab)
        else:
            cols.append([(ds.index(v) if v in ds else 99, str(v)) for v in vs])
    g = {}
    for j, x in enumerate(res["cases"]):
        k = tuple(col[j] for col in cols)
        g.setdefault(k, []).append(x["id"])
    return keys, [(" ".join(a[1] for a in k), set(v)) for k, v in sorted(g.items())]


def report(res, bases, by, quiet):
    mn = bool(res.get("minimize"))
    cs = res["cases"]
    bm = [{x["id"]: x for x in b["cases"]} for b in bases]
    if not quiet:
        sk = list(res.get("stat", {}))
        rows = [["case", "score", "sec"] + sk + [""] + [b["name"] for b in bases] + (["比"] if bases else [])]
        for x in cs:
            r = [x["id"], fs(x["score"]), format(x["time"], ".2f")] + [fs(x.get("stat", {}).get(k)) for k in sk] + ["" if x["st"] == "ok" else x["st"]]
            for m in bm:
                r.append(fs(m[x["id"]]["score"]) if x["id"] in m else "")
            if bases:
                b = bm[0].get(x["id"])
                r.append(format(val(x) / val(b), ".3f") if b and val(b) > 0 and x["score"] is not None else "")
            rows.append(r)
        print(table(rows))
        print()
    bad = [x for x in cs if x["st"] != "ok" or x["score"] == 0]
    for x in bad[:20]:
        print("! " + x["id"] + " " + (x["st"] if x["st"] != "ok" else "score 0") + "  " + format(x["time"], ".2f") + "s  " + x.get("msg", ""))
    if len(bad) > 20:
        print("! ... ほか " + str(len(bad) - 20) + " 件")
    s = res
    print("ケース " + str(s["n"]) + "  合計 " + fs(s["sum"]) + "  平均 " + fs(s["mean"]) + "  最小 " + fs(s["min"]) + "  最大 " + fs(s["max"]) + "  対数平均 " + format(s["logmean"], ".4f"))
    print("時間 最大 " + format(s["tmax"], ".2f") + "s  平均 " + format(s["tmean"], ".2f") + "s  |  時間超過 " + str(s["tle"]) + "  異常終了 " + str(s["re"]) + "  採点不能 " + str(s["noscore"]) + "  スコア0 " + str(s["zero"]) + "  |  " + res.get("score", "") + "、" + str(res.get("jobs", "")) + " 並列、" + ("小さいほど良い" if mn else "大きいほど良い"))
    if res.get("stat"):
        print("標準エラーの値の平均  " + "  ".join(k + " " + fs(v) + "".join("（" + b["name"] + " " + fs(b["stat"][k]) + "）" for b in bases if k in b.get("stat", {})) for k, v in res["stat"].items()))
    if bases:
        print()
        cmptable(res, bases, mn, None, "全体")
    for spec in by or []:
        keys, gs = groups(res, spec)
        print()
        sk = list(res.get("stat", {}))
        rows = [[" ".join(keys), "件", "平均", "sec", "超過", "失敗"] + sk + (["勝", "負", "分", "相対", "基準の相対", "対数平均の差"] if bases else [])]
        for lab, ids in gs:
            sub = [x for x in cs if x["id"] in ids]
            r = [lab, str(len(sub)), fs(sum(val(x) for x in sub) / len(sub)), format(sum(x["time"] for x in sub) / len(sub), ".2f"), str(sum(1 for x in sub if x["st"] in ("TLE", "KILL"))), str(sum(1 for x in sub if x["st"] in ("RE", "NOSCORE")))]
            for k in sk:
                w = [x["stat"][k] for x in sub if k in x.get("stat", {})]
                r.append(fs(sum(w) / len(w)) if w else "-")
            if bases:
                k = compare(res, bases[:1], mn, ids)
                if k["n"]:
                    v = k["vs"][0]
                    r += [str(v["win"]), str(v["lose"]), str(v["draw"]), format(k["rel"][0] * 100, ".2f"), format(k["rel"][1] * 100, ".2f"), pct(v["logdiff"])]
                else:
                    r += [""] * 6
            rows.append(r)
        print(table(rows))


def cmptable(res, bases, mn, ids, title):
    k = compare(res, bases, mn, ids)
    if not k["n"]:
        print("比べられる共通のケースが無い")
        return
    rows = [[title + "（共通 " + str(k["n"]) + " 件）", "相対スコア", "勝", "負", "分", "対数平均の差", "合計の比"]]
    rows.append([res.get("name", "今回"), format(k["rel"][0] * 100, ".2f"), "", "", "", "", ""])
    for i, b in enumerate(bases):
        v = k["vs"][i]
        rows.append(["  対 " + b["name"], format(k["rel"][i + 1] * 100, ".2f"), str(v["win"]), str(v["lose"]), str(v["draw"]), pct(v["logdiff"]), format(v["sumratio"], ".4f")])
    print(table(rows))
    bm = {x["id"]: x for x in bases[0]["cases"]}
    rt = sorted((val(x) / val(bm[x["id"]]), x["id"]) for x in res["cases"] if x["id"] in bm and val(bm[x["id"]]) > 0 and (ids is None or x["id"] in ids))
    if mn:
        rt.reverse()
    lose = [r for r in rt if (r[0] > 1) == mn and r[0] != 1][:5]
    win = [r for r in reversed(rt) if (r[0] < 1) == mn and r[0] != 1][:5]
    if lose:
        print("負けの大きいケース（今回 / " + bases[0]["name"] + "）: " + "  ".join(i + " " + format(r, ".3f") for r, i in lose))
    if win:
        print("勝ちの大きいケース（今回 / " + bases[0]["name"] + "）: " + "  ".join(i + " " + format(r, ".3f") for r, i in win))
    print("（勝・負・分は今回から見た数。対数平均の差は「今回が基準の何 % 増しか」の幾何平均。相対スコアは各ケースで一番良いものを 100 とした平均）")


def csvout(path, res, bases):
    cs = res["cases"]
    k = min(len(x.get("head", [])) for x in cs)
    ns = names(res)
    hn = [ns[i] if i < len(ns) else "p" + str(i) for i in range(k)]
    sk = list(res.get("stat", {}))
    bm = [{x["id"]: x for x in b["cases"]} for b in bases]
    rows = [["case"] + hn + ["score", "sec"] + sk + ["fail"] + [y for b in bases for y in (b["name"], "ratio_" + b["name"])]]
    for x in cs:
        r = [x["id"]] + [str(v) for v in x["head"][:k]] + [str(val(x)), str(x["time"])] + [str(x.get("stat", {}).get(q, 0)) for q in sk] + ["0" if x["st"] in ("ok", "TLE") else "1"]
        for m in bm:
            b = val(m[x["id"]]) if x["id"] in m else 0
            r += [str(b), format(val(x) / b, ".6g") if b > 0 else "0"]
        rows.append(r)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(",".join(r) for r in rows) + "\n")


def listing(d):
    p = rundir(d)
    if not os.path.isdir(p):
        print("保存した結果はまだ無い")
        return
    rows = [["名前", "件", "平均", "合計", "対数平均", "最大sec", "異常", "日時"]]
    fl = sorted((f for f in os.listdir(p) if f.endswith(".json")), key=lambda f: os.path.getmtime(os.path.join(p, f)))
    for f in fl:
        r = load(d, f[:-5])
        rows.append([r["name"], str(r["n"]), fs(r["mean"]), fs(r["sum"]), format(r["logmean"], ".4f"), format(r["tmax"], ".2f"), str(r["tle"] + r["re"] + r["noscore"]), r.get("date", "")])
    print(table(rows))


def main():
    utf8()
    a = argparse.ArgumentParser(description="解答をまとめて実行して採点し、結果を保存・比較する", epilog="時間で打ち切る解（焼きなましなど）は、並列数を増やすと 1 ケースあたりの計算量が減ってスコアがぶれる。8 スレッドの PC なら -j 4 まで、提出前の確認は -j 2 か 1 で。設定は作業フォルダの run.json にも書ける。")
    a.add_argument("dir", nargs="?", default=".", help="作業フォルダ（a.cpp と tools/ がある所）。省くと今いるフォルダ")
    a.add_argument("--src", help="解答のファイル（.cpp はコンパイル、.py は python で実行）。既定 a.cpp")
    a.add_argument("--exe", help="コンパイルせず、この実行ファイルを使う。相対パスは作業フォルダから探し、無ければコマンドを打った場所から探す（--src --inp --vis --tester も同じ）")
    a.add_argument("--cmd", help="解答を動かすコマンドをそのまま指定（例: \"python a.py\"）")
    a.add_argument("--args", help="解答に渡す引数（パラメータ調整用）")
    a.add_argument("--env", action="append", metavar="K=V", help="解答に渡す環境変数。何度でも書ける")
    a.add_argument("--flags", help="g++ のオプション。既定 \"" + DEF["flags"] + "\"（-I heuristic/src は常に付く）")
    a.add_argument("--no-build", dest="build", action="store_const", const=False, help="コンパイルを省く")
    a.add_argument("--inp", help="入力フォルダ。既定は tools/in、無ければ in")
    a.add_argument("--out", help="出力の保存先。既定 out（0000.txt が出力、0000.err が標準エラー）")
    a.add_argument("-n", type=int, help="先頭から何ケース実行するか。既定 100")
    a.add_argument("--start", type=int, help="何番目のケースから始めるか。既定 0")
    a.add_argument("--cases", help="ケース番号を直接指定（例: 3,7,20-29）")
    a.add_argument("-j", "--jobs", type=int, help="並列数。既定 4。時間で打ち切る解は増やすとぶれる")
    a.add_argument("--tl", type=float, help="時間制限（秒）。超えたケースを時間超過として数える。3 倍 + 2 秒で打ち切る")
    a.add_argument("--kill", type=float, help="この秒数で強制終了する（--tl より優先。--tl も無いときは 120 秒）")
    a.add_argument("--score", choices=["auto", "vis", "tester", "stderr", "judge"], help="スコアの取り方。既定 auto")
    a.add_argument("--vis", help="vis の実行ファイルの場所（既定は作業フォルダ・tools・tools/target/release から探す）")
    a.add_argument("--tester", help="tester の実行ファイルの場所（探し方は vis と同じ）")
    a.add_argument("--judge", help="自作の採点プログラムのコマンド。{in} {out} が入力・出力のパスに置き換わる")
    a.add_argument("--regex", help="スコアを読む正規表現（かっこの中が数）。最後に一致したものを使う。既定は Score = 数")
    a.add_argument("--min", dest="min", action="store_const", const=True, help="スコアが小さいほど良い問題")
    a.add_argument("--max", dest="min", action="store_const", const=False, help="スコアが大きいほど良い問題（既定）")
    a.add_argument("--params", help="入力の先頭行の名前（例: \"N M K\"）。--by で名前を使えるようにする")
    a.add_argument("--stat", action="append", metavar="名前", help="解答が標準エラーに出す「名前 = 数」（最後のもの）を表に足し、平均を出す。例: --stat iter。何度でも書ける")
    a.add_argument("--by", action="append", metavar="N", help="入力の先頭行の値ごとに成績を分ける（名前か 0 始まりの番号。\"N,M\" で組み合わせ）。値が 7 種類以上なら 4 つの範囲に分ける")
    a.add_argument("--name", help="結果を runs/名前.json に保存する（付けなくても runs/last.json には残り、その前の分は runs/prev.json になる）")
    a.add_argument("--cmp", nargs="+", metavar="名前", help="実行したあと、保存してある結果と比べる（複数可。last は直前の実行）")
    a.add_argument("--diff", nargs="+", metavar="名前", help="実行せず、保存した結果どうしを比べる。最後に書いたものが「今回」で、その前に書いたもの全部が基準（「対 名前」の行）になる。負けの大きいケースと --by の表は 1 つ目との比較")
    a.add_argument("--show", metavar="名前", help="実行せず、保存した結果を表示する")
    a.add_argument("--list", action="store_true", help="保存した結果の一覧")
    a.add_argument("-q", "--quiet", action="store_true", help="ケースごとの表を出さず、まとめだけ出す")
    a.add_argument("--csv", metavar="ファイル", help="ケースごとの結果を CSV に書く（case, 先頭行の値, score, sec, --stat の値, fail。--cmp があれば基準のスコアと比も）。kit/vis.html に貼ると点の図になる")
    a.add_argument("--json", action="store_true", help="結果を JSON で標準出力に出す（表は出さない）")
    o = a.parse_args()
    d = os.path.abspath(o.dir)
    if not os.path.isdir(d):
        alt = os.path.join(os.path.dirname(os.path.dirname(HERE)), "ahc", o.dir)
        if not os.path.isdir(alt):
            raise SystemExit("フォルダが無い: " + d)
        d = alt
    if o.list:
        listing(d)
        return
    c0 = config(d, {"min": o.min, "params": o.params})
    if o.diff or o.show:
        rs = [load(d, x) for x in (o.diff or [o.show])] + ([load(d, x) for x in o.cmp] if o.show and o.cmp else [])
        res = rs[-1] if o.diff else rs[0]
        bases = rs[:-1] if o.diff else rs[1:]
        res["minimize"] = bool(c0["min"]) if o.min is not None or "minimize" not in res else res["minimize"]
        res["params"] = c0["params"] or res.get("params", "")
        if o.csv:
            csvout(o.csv, res, bases)
        if o.json:
            print(json.dumps({"result": res, "compare": compare(res, bases, res["minimize"]) if bases else None}, ensure_ascii=False))
        else:
            report(res, bases, o.by, o.quiet)
        return
    bases = [load(d, x) for x in (o.cmp or [])]
    for spec in o.by or []:
        for k in spec.replace(",", " ").split():
            pidx({"params": c0["params"]}, k)
    over = {k: getattr(o, k) for k in ("src", "exe", "cmd", "args", "flags", "build", "inp", "out", "n", "start", "cases", "jobs", "tl", "kill", "score", "vis", "tester", "judge", "regex", "min", "params", "stat")}
    if o.env:
        over["env"] = dict(x.split("=", 1) for x in o.env)
    res = evaluate(d, quiet=o.json, **over)
    last = os.path.join(rundir(d), "last.json")
    if os.path.exists(last):
        os.replace(last, os.path.join(rundir(d), "prev.json"))
    save(d, "last", res)
    if o.name:
        save(d, o.name, res)
        res["name"] = o.name
    if o.csv:
        csvout(o.csv, res, bases)
    if o.json:
        res["compare"] = compare(res, bases, res["minimize"]) if bases else None
        print(json.dumps(res, ensure_ascii=False))
    else:
        report(res, bases, o.by, o.quiet)
        if o.name:
            print("保存: runs/" + o.name + ".json")


if __name__ == "__main__":
    main()
