"""kit/run.py の確認。偽の問題（gen.py・judge.py・sol_a.cc・sol_b.cc・sol_bad.py）で一通り動かして確かめる。

使い方（どこで打ってもよい）: python heuristic/test/kit/check.py
作業用のファイルは heuristic/log/tmp/kit/check/ にできる。全部通ると最後に ok と出る。
"""
import json
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
RUN = os.path.join(ROOT, "kit", "run.py")
W = os.path.join(ROOT, "log", "tmp", "kit", "check")
JUDGE = '"' + sys.executable + '" "' + os.path.join(HERE, "judge.py") + '"'

sys.path.insert(0, os.path.join(ROOT, "kit"))
import run


def sh(*a):
    r = subprocess.run([sys.executable, RUN, W] + list(a), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    out = r.stdout.decode("utf-8", errors="replace")
    if r.returncode:
        print(out)
        print(r.stderr.decode("utf-8", errors="replace"))
        raise SystemExit("失敗: " + " ".join(a))
    return out


shutil.rmtree(W, ignore_errors=True)
os.makedirs(W)
subprocess.run([sys.executable, os.path.join(HERE, "gen.py"), os.path.join(W, "in"), "16"], check=True)
for f in ("sol_a.cc", "sol_b.cc"):
    shutil.copyfile(os.path.join(HERE, f), os.path.join(W, f))
with open(os.path.join(W, "run.json"), "w", encoding="utf-8") as f:
    json.dump({"params": "N W", "judge": JUDGE, "jobs": 4}, f)

a = json.loads(sh("--src", "sol_a.cc", "--name", "a", "--json"))
assert a["n"] == 16 and a["score"] == "judge" and a["zero"] == 0 and a["re"] == 0 and a["noscore"] == 0, a
assert a["sum"] == sum(x["score"] for x in a["cases"]) and a["min"] == min(x["score"] for x in a["cases"])
assert all(len(x["head"]) == 2 for x in a["cases"])

b = json.loads(sh("--src", "sol_b.cc", "--name", "b", "--cmp", "a", "--json"))
v = b["compare"]["vs"][0]
assert v["win"] == 16 and v["lose"] == 0 and v["logdiff"] > 0 and abs(b["compare"]["rel"][0] - 1) < 1e-9, b["compare"]
assert os.path.exists(os.path.join(W, "runs", "a.json")) and os.path.exists(os.path.join(W, "runs", "prev.json"))

e = json.loads(sh("--src", "sol_b.cc", "--no-build", "--score", "stderr", "--judge", "", "--json", "--args", "20"))
assert e["score"] == "stderr" and e["noscore"] == 0 and e["mean"] > a["mean"], e

e = json.loads(sh("--src", "sol_b.cc", "--no-build", "--score", "stderr", "--judge", "", "--json", "--stat", "iter", "-n", "4"))
assert e["stat"]["iter"] > 0 and all(x["stat"]["iter"] > 0 for x in e["cases"]), e

t = sh("--diff", "a", "b", "--by", "N", "--by", "N,W", "-q")
assert "対 a" in t and "勝" in t and "N W" in t, t
t = sh("--diff", "b", "a", "--min", "-q")
assert "  16   0   0" in t, t
assert "a" in sh("--list") and "ケース 16" in sh("--show", "a", "-q")

bad = json.loads(sh("--src", os.path.join(HERE, "sol_bad.py"), "--kill", "4", "--json", "--name", "bad"))
st = [x["st"] for x in bad["cases"]]
assert "RE" in st and bad["zero"] > 0 and bad["re"] > 0, st
k = [x for x in bad["cases"] if x["head"][0] == 20 and x["st"] == "KILL"]
assert all(x["score"] is None for x in k)

r = run.evaluate(W, src="sol_b.cc", build=False, n=4, jobs=2, score="stderr", judge="", env={"KIT_TL": "5"})
assert r["n"] == 4 and r["noscore"] == 0 and r["jobs"] == 2 and [x["id"] for x in r["cases"]] == ["0000", "0001", "0002", "0003"], r
r = run.evaluate(W, src="sol_b.cc", build=False, cases="3,5-6", tl=0.0001)
assert [x["id"] for x in r["cases"]] == ["0003", "0005", "0006"] and r["tle"] == 3, r

ext = os.path.join(os.path.dirname(W), "check_ext")
shutil.rmtree(ext, ignore_errors=True)
os.makedirs(ext)
shutil.copyfile(os.path.join(HERE, "sol_a.cc"), os.path.join(ext, "outer.cc"))
cf = os.path.join(W, "r.csv")
t = sh("--src", os.path.join(ext, "outer.cc"), "-n", "4", "--cmp", "a", "--by", "N", "--csv", cf, "-q")
assert os.path.exists(os.path.join(W, "bin", "outer.exe")) and os.listdir(ext) == ["outer.cc"], os.listdir(ext)
assert "超過" in t and "失敗" in t, t
with open(cf, encoding="utf-8") as f:
    rows = [ln.split(",") for ln in f.read().split()]
assert rows[0] == ["case", "N", "W", "score", "sec", "fail", "a", "ratio_a"] and len(rows) == 5 and all(float(r[7]) == 1 for r in rows[1:]), rows
os.remove(os.path.join(W, "bin", "outer.exe"))

for opt in ("--exe", "--src", "--inp", "--vis", "--tester"):
    r = subprocess.run([sys.executable, RUN, W, opt, "no_such/zzz.exe", "--json"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    assert r.returncode != 0 and "zzz.exe" in r.stderr.decode("utf-8", errors="replace") and not r.stdout.strip(), opt
r = subprocess.run([sys.executable, RUN, W, "--src", os.path.relpath(os.path.join(ext, "outer.cc"), ROOT), "-n", "2", "--json"], stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=ROOT)
assert r.returncode == 0 and json.loads(r.stdout.decode("utf-8"))["re"] == 0, r.stderr
os.remove(os.path.join(W, "bin", "outer.exe"))

x = {"cases": [{"id": "0", "score": 10}, {"id": "1", "score": 30}, {"id": "2", "score": None}]}
y = {"cases": [{"id": "0", "score": 20}, {"id": "1", "score": 30}, {"id": "2", "score": 5}]}
c = run.compare(x, [y], False)
assert c["vs"][0]["win"] == 0 and c["vs"][0]["lose"] == 2 and c["vs"][0]["draw"] == 1 and abs(c["rel"][0] - 0.5) < 1e-9 and abs(c["rel"][1] - 1) < 1e-9, c
c = run.compare(x, [y], True)
assert c["vs"][0]["win"] == 1 and c["vs"][0]["lose"] == 1 and abs(c["rel"][0] - 2 / 3) < 1e-9 and abs(c["rel"][1] - 5 / 6) < 1e-9, c
for f in os.listdir(W):
    if f.endswith(".exe"):
        os.remove(os.path.join(W, f))
print("ok")
