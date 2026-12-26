"""パラメータ調整。解答にパラメータを渡して何ケースも実行し、成績が良くなる値を探す。

使い方（スコアが小さいほど良い問題。大きいほど良いなら --min を --max に）:
  python kit/tune.py --cmd "a.exe" --in in --min --param T0=log:1:1000:100 --param T1=log:0.01:10:1 --param K=int:2:20:8

解答の側:
  パラメータは環境変数で届く。  double t0 = getenv("T0") ? atof(getenv("T0")) : 100;
  コマンド引数で受けたいなら --cmd "a.exe {T0} {T1}" のように {名前} を書くと値に置き換わる。
  入力は標準入力に入る。スコアは標準エラーに「Score = 数」の形で出す（最後に出たものを使う）。
  解答が自分でスコアを出せないときは --judge "tools/vis.exe {in} {out}" で採点コマンドを指定する
  （{in} は入力ファイル、{out} は解答の出力を書いたファイル。採点コマンドが出す「Score = 数」を読む。
  採点コマンドは一時フォルダの中で動かすので、公式の vis が書く vis.html は残らない）。
  インタラクティブ問題は --cmd "tools/tester.exe a.exe" とすれば、tester が標準エラーに出す Score を読む。

--param の書き方（名前=種類:下限:上限:今の値。今の値を省くと範囲のまん中）:
  T0=log:1:1000:100     実数。桁で探す（温度、重みなど、10倍 100倍で変わるもの）
  W=float:0:1:0.5       実数。等間隔に探す（確率、割合）
  K=int:2:20:8          整数
  B=logint:10:10000:500 整数。桁で探す（ビーム幅など）
  M=choice:a,b,c:a      どれか1つ

やること:
  1. 入力をファイル名の順に並べ、前半を調整用、後半を確認用に分ける（--train で調整用の数を変える）。
  2. 今の値で調整用を全部実行し、ケースごとのスコアを基準にする。
  3. 値を変えて実行し、「スコア ÷ 基準」の平均で比べる。前半は範囲全体から選び、後半は良かった値の近くを探す。
  4. 最良の値と今の値を、確認用（探すのに使っていないケース）で比べて表示する。
     確認用で良くなっていなければ、調整用に合わせすぎただけなので、その値は使わない。

時間で打ち切る解答は、同時に動かす数（--jobs）が多いと 1 本あたりの反復回数が減る。CPU の数の半分までにする。
"""
import argparse
import concurrent.futures
import csv
import glob
import math
import os
import random
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import time

SCORE = re.compile(r"score\s*[=:]\s*(-?\d+(?:\.\d+)?(?:[eE][-+]?\d+)?)", re.I)
note = []


def die(msg):
    print("エラー: " + msg)
    sys.exit(1)


class Param:
    def __init__(self, text):
        name, eq, rest = text.partition("=")
        f = rest.split(":")
        self.name = name.strip()
        self.kind = f[0].strip()
        if not eq or self.kind not in ("int", "float", "log", "logint", "choice"):
            die("--param の形が違う: " + text + "（例: T0=log:1:1000:100）")
        if self.kind == "choice":
            if len(f) < 2:
                die("choice には候補が要る: " + text)
            self.vals = f[1].split(",")
            self.dflt = f[2] if len(f) > 2 else self.vals[0]
            if self.dflt not in self.vals:
                die("今の値が候補に無い: " + text)
            return
        if len(f) < 3:
            die("--param に下限と上限が要る: " + text)
        self.lo, self.hi = float(f[1]), float(f[2])
        if self.lo >= self.hi:
            die("下限が上限以上: " + text)
        if self.kind in ("log", "logint") and self.lo <= 0:
            die("log と logint の下限は 0 より大きくする: " + text)
        self.dflt = self.cast(float(f[3])) if len(f) > 3 else self.dec(0.5)

    def cast(self, v):
        return int(round(v)) if self.kind in ("int", "logint") else v

    def dec(self, u):
        u = min(1.0, max(0.0, u))
        if self.kind == "choice":
            return self.vals[min(len(self.vals) - 1, int(u * len(self.vals)))]
        if self.kind in ("log", "logint"):
            v = math.exp(math.log(self.lo) + u * (math.log(self.hi) - math.log(self.lo)))
        else:
            v = self.lo + u * (self.hi - self.lo)
        return self.cast(min(self.hi, max(self.lo, v)))

    def enc(self, v):
        if self.kind == "choice":
            return (self.vals.index(v) + 0.5) / len(self.vals)
        if self.kind in ("log", "logint"):
            u = (math.log(max(v, 1e-300)) - math.log(self.lo)) / (math.log(self.hi) - math.log(self.lo))
        else:
            u = (v - self.lo) / (self.hi - self.lo)
        return min(1.0, max(0.0, u))

    def fmt(self, v):
        return "%.6g" % v if isinstance(v, float) else str(v)


class Tuner:
    def __init__(self, a, params):
        self.a = a
        self.params = params
        self.sign = 1 if a.min else -1
        self.rel = a.obj == "rel"
        self.ex = concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs)
        self.tmp = tempfile.mkdtemp(prefix="tune_")
        self.hist = []
        self.seen = {}
        self.base = None
        self.best = None
        self.fails = 0

    def key(self, vals):
        return tuple(p.fmt(vals[p.name]) for p in self.params)

    def show(self, vals):
        return " ".join(p.name + "=" + p.fmt(vals[p.name]) for p in self.params)

    def one(self, vals, path):
        a = self.a
        env = dict(os.environ)
        cmd = a.cmd
        for p in self.params:
            s = p.fmt(vals[p.name])
            env[p.name] = s
            cmd = cmd.replace("{" + p.name + "}", s)
        try:
            with open(path, "rb") as fin:
                r = subprocess.run(cmd if os.name == "nt" else shlex.split(cmd), stdin=fin, capture_output=True, env=env, timeout=a.timeout)
        except subprocess.TimeoutExpired:
            note.append(os.path.basename(path) + ": 時間切れ（--timeout " + str(a.timeout) + " 秒）")
            return None
        except OSError as e:
            note.append("解答を実行できない: " + cmd + " (" + str(e) + ")")
            return None
        err = r.stderr.decode("utf-8", "replace")
        if r.returncode != 0:
            note.append(os.path.basename(path) + ": 終了コード " + str(r.returncode) + " " + err[-300:].strip())
            return None
        text = err
        if a.judge:
            fd, out = tempfile.mkstemp(dir=self.tmp, suffix=".out")
            with os.fdopen(fd, "wb") as f:
                f.write(r.stdout)
            j = a.judge.replace("{in}", '"' + path + '"').replace("{out}", '"' + out + '"')
            try:
                r2 = subprocess.run(j if os.name == "nt" else shlex.split(j), capture_output=True, timeout=a.timeout, cwd=self.tmp)
                text = r2.stdout.decode("utf-8", "replace") + "\n" + r2.stderr.decode("utf-8", "replace")
            except (subprocess.TimeoutExpired, OSError) as e:
                note.append("採点コマンドを実行できない: " + j + " (" + str(e) + ")")
                return None
            finally:
                if os.path.exists(out):
                    os.remove(out)
        m = SCORE.findall(text)
        if not m:
            note.append(os.path.basename(path) + ": 「Score = 数」が見つからない。出力の末尾: " + text[-200:].strip())
            return None
        return float(m[-1])

    def fix(self, s, b):
        if s is not None:
            return s
        self.fails += 1
        if self.a.min:
            return 2 * abs(b) + 1
        return 0.0 if b > 0 else 2 * b - 1

    def val(self, scores, base):
        if self.rel:
            return sum(s / b for s, b in zip(scores, base)) / len(scores)
        return sum(scores) / len(scores)

    def measure(self, vals, cases, base, ref):
        a = self.a
        scores = []
        n = len(cases)
        need = max(a.jobs, (n + 3) // 4)
        for s in range(0, n, a.jobs):
            part = list(self.ex.map(lambda p: self.one(vals, p), cases[s:s + a.jobs]))
            for k, sc in enumerate(part):
                scores.append(self.fix(sc, base[s + k]) if base else sc)
            m = len(scores)
            if ref is not None and a.prune > 0 and need <= m < n:
                mine = self.val(scores, base[:m])
                theirs = self.val(ref[:m], base[:m])
                gap = (mine - theirs) * self.sign
                if gap > a.prune * (abs(theirs) if abs(theirs) > 0 else 1):
                    return scores, False
        return scores, True

    def trial(self, vals):
        k = self.key(vals)
        if k in self.seen:
            return self.seen[k]
        ref = self.best["scores"] if self.best else None
        scores, full = self.measure(vals, self.train, self.base, ref)
        v = self.val(scores, self.base[:len(scores)])
        rec = {"vals": dict(vals), "val": v, "full": full, "scores": scores, "no": len(self.hist) + 1}
        self.hist.append(rec)
        self.seen[k] = v
        mark = ""
        if full and (self.best is None or (v - self.best["val"]) * self.sign < 0):
            self.best = rec
            mark = "  ← 最良"
        if not full:
            mark = "  （" + str(len(scores)) + "/" + str(len(self.train)) + " ケースで打ち切り）"
        print("%4d/%d  %s  %s%s" % (rec["no"], self.a.trials, self.num(v), self.show(vals), mark), flush=True)
        return v

    def num(self, v):
        return "%.4f" % v if self.rel else "%.6g" % v

    def baseline(self, cases):
        dflt = {p.name: p.dflt for p in self.params}
        scores, _ = self.measure(dflt, cases, None, None)
        return scores

    def setup(self, train, valid):
        a = self.a
        t = time.time()
        b = self.baseline(train)
        ok = [i for i, s in enumerate(b) if s is not None]
        if not ok:
            for x in note[:5]:
                print("  " + x)
            die("今の値で、調整用のケースが1つも採点できない。上の理由を直す。解答は標準エラーに「Score = 数」を出しているか")
        if len(ok) < len(b):
            print("注意: 今の値で失敗したケース " + str(len(b) - len(ok)) + " 個を調整用から外した")
            for x in note[:3]:
                print("  " + x)
        self.train = [train[i] for i in ok]
        self.base = [b[i] for i in ok]
        self.valid = valid
        if self.rel and any(s <= 0 for s in self.base):
            print("注意: 基準のスコアに 0 以下があるので、比ではなくスコアの平均で比べる（--obj mean と同じ）")
            self.rel = False
        dt = time.time() - t
        print("基準（今の値）: " + self.show({p.name: p.dflt for p in self.params}) + "  スコアの平均 %.6g" % (sum(self.base) / len(self.base)))
        print("1 回の試行が約 %.1f 秒、%d 回で約 %.0f 秒（悪い値は途中で打ち切るので、これより短い）" % (dt, a.trials, dt * a.trials))
        print()
        print(" 回      " + ("基準比" if self.rel else "平均") + "  値")
        dflt = {p.name: p.dflt for p in self.params}
        rec = {"vals": dflt, "val": self.val(self.base, self.base), "full": True, "scores": list(self.base), "no": 1}
        self.hist.append(rec)
        self.seen[self.key(dflt)] = rec["val"]
        self.best = rec
        print("%4d/%d  %s  %s  （今の値）" % (1, a.trials, self.num(rec["val"]), self.show(dflt)), flush=True)

    def search(self):
        a = self.a
        rnd = random.Random(a.seed)
        n1 = min(a.trials, max(1 + int(a.trials * a.wide), 1))
        tries = 0
        while len(self.hist) < a.trials and tries < a.trials * 30:
            tries += 1
            no = len(self.hist)
            if no < n1:
                u = [rnd.random() for _ in self.params]
            else:
                top = sorted([h for h in self.hist if h["full"]], key=lambda h: h["val"] * self.sign)[:3]
                par = top[min(len(top) - 1, rnd.choices([0, 1, 2], [6, 3, 1])[0])]
                f = (no - n1) / max(1, a.trials - n1)
                sg = 0.2 * (1 - f) + 0.04 * f
                u = []
                for p in self.params:
                    x = p.enc(par["vals"][p.name])
                    if p.kind == "choice":
                        u.append(rnd.random() if rnd.random() < 2 * sg else x)
                    else:
                        u.append(min(1.0, max(0.0, x + rnd.gauss(0, sg))))
            vals = {p.name: p.dec(x) for p, x in zip(self.params, u)}
            if self.key(vals) in self.seen:
                continue
            self.trial(vals)

    def optuna(self):
        try:
            import optuna
        except ImportError:
            die("optuna が入っていない。pip install optuna で入れるか、--optuna を外す（外しても調整はできる）")
        optuna.logging.set_verbosity(optuna.logging.WARNING)
        st = optuna.create_study(direction="minimize" if self.a.min else "maximize", sampler=optuna.samplers.TPESampler(seed=self.a.seed))
        st.enqueue_trial({p.name: p.dflt for p in self.params})

        def f(t):
            vals = {}
            for p in self.params:
                if p.kind == "choice":
                    vals[p.name] = t.suggest_categorical(p.name, p.vals)
                elif p.kind in ("int", "logint"):
                    vals[p.name] = t.suggest_int(p.name, int(math.ceil(p.lo)), int(math.floor(p.hi)), log=p.kind == "logint")
                else:
                    vals[p.name] = t.suggest_float(p.name, p.lo, p.hi, log=p.kind == "log")
            return self.trial(vals)

        st.optimize(f, n_trials=self.a.trials)

    def report(self):
        a = self.a
        full = sorted([h for h in self.hist if h["full"]], key=lambda h: h["val"] * self.sign)
        print()
        print("良かった順（調整用 " + str(len(self.train)) + " ケース）")
        for h in full[:a.top]:
            print("  %s  %s" % (self.num(h["val"]), self.show(h["vals"])))
        dflt = {p.name: p.dflt for p in self.params}
        d0 = [h for h in self.hist if self.key(h["vals"]) == self.key(dflt)][0]
        best = self.best
        print()
        print("調整用 %d ケース: 今の値 %s → 最良 %s（%s）" % (len(self.train), self.num(d0["val"]), self.num(best["val"]), self.gain(d0["val"], best["val"])))
        gt = (d0["val"] - best["val"]) * self.sign
        if self.key(best["vals"]) == self.key(dflt):
            print("今の値より良い値は見つからなかった。範囲を広げるか、パラメータではなく解法を直す。")
            return
        if not self.valid:
            print("確認用のケースが無い。この伸びは調整用に合わせすぎただけかもしれない。別のケースで確かめてから使う。")
        else:
            b0 = self.baseline(self.valid)
            ok = [i for i, s in enumerate(b0) if s is not None]
            cases = [self.valid[i] for i in ok]
            b0 = [b0[i] for i in ok]
            if not cases:
                print("確認用のケースが今の値で採点できなかった。")
            else:
                s1, _ = self.measure(best["vals"], cases, b0, None)
                v0, v1 = self.val(b0, b0), self.val(s1, b0)
                win = sum(1 for x, y in zip(s1, b0) if (x - y) * self.sign < 0)
                lose = sum(1 for x, y in zip(s1, b0) if (x - y) * self.sign > 0)
                print("確認用 %d ケース: 今の値 %s → 最良 %s（%s）、良くなった %d・悪くなった %d・同じ %d" % (len(cases), self.num(v0), self.num(v1), self.gain(v0, v1), win, lose, len(cases) - win - lose))
                gv = (v0 - v1) * self.sign
                if gv <= 0:
                    print("判定: 確認用では良くなっていない。調整用に合わせすぎただけ。この値は使わない（ケースを増やすか、範囲を狭めてやり直す）。")
                elif win <= lose:
                    print("判定: 平均は良いが、良くなったケースが悪くなったケースより多くない。少数のケースに引っぱられている。ケースを増やして確かめる。")
                elif gv < gt / 2:
                    print("判定: 確認用での伸びが調整用の半分より小さい。本当の伸びは確認用のほうの数字と考える。")
                else:
                    print("判定: 確認用でも良くなっている。この値を使ってよい。")
        print()
        print("最良の値: " + self.show(best["vals"]))
        if self.fails:
            print("失敗した実行が " + str(self.fails) + " 回あった（最悪のスコアとして数えた）。例: " + (note[-1] if note else ""))
        edge = []
        for p in self.params:
            if p.kind != "choice":
                u = p.enc(best["vals"][p.name])
                if u < 0.03 or u > 0.97:
                    edge.append(p.name)
        if edge:
            print("範囲の端に来ている: " + ", ".join(edge) + "。もっと外に良い値があるかもしれないので、範囲を広げてやり直す。")

    def gain(self, v0, v1):
        g = (v0 - v1) * self.sign
        if self.rel:
            return "%.2f%% %s" % (abs(g) * 100, "良い" if g >= 0 else "悪い")
        return "%.6g %s" % (abs(g), "良い" if g >= 0 else "悪い")

    def save(self, path):
        with open(path, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f)
            w.writerow(["no", "value", "full"] + [p.name for p in self.params])
            for h in self.hist:
                w.writerow([h["no"], "%.6g" % h["val"], int(h["full"])] + [p.fmt(h["vals"][p.name]) for p in self.params])
        print("全部の試行を " + path + " に書いた（kit/vis.html のグラフに貼ると、値と成績の関係が見られる）")


def local(cmd):
    out = []
    for k, t in enumerate(re.findall(r'"[^"]*"|\S+', cmd)):
        x = t.strip('"')
        hit = [y for y in ((x, x + ".exe") if k == 0 else (x,)) if os.path.isfile(y)]
        out.append('"' + os.path.abspath(hit[0]) + '"' if hit else t)
    return " ".join(out)


def files(a):
    if os.path.isdir(a.inp):
        fs = sorted(p for p in glob.glob(os.path.join(a.inp, "*")) if os.path.isfile(p))
    else:
        fs = sorted(p for p in glob.glob(a.inp) if os.path.isfile(p))
    if not fs:
        die("入力ファイルが無い: " + a.inp)
    if a.where:
        f = a.where.split(":")
        if len(f) != 3:
            die("--where は「何番目:下限:上限」の形（例: 0:50:100 は1行目の最初の数が 50 以上 100 以下）")
        k, lo, hi = int(f[0]), float(f[1]), float(f[2])
        keep = []
        for p in fs:
            with open(p, encoding="utf-8", errors="replace") as g:
                t = g.readline().split()
            try:
                if lo <= float(t[k]) <= hi:
                    keep.append(p)
            except (IndexError, ValueError):
                pass
        fs = keep
        if not fs:
            die("--where に合う入力が無い")
    if a.limit:
        fs = fs[:a.limit]
    return [os.path.abspath(p) for p in fs]


def main():
    for s in (sys.stdout, sys.stderr):
        if hasattr(s, "reconfigure"):
            s.reconfigure(encoding="utf-8", errors="replace")
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--cmd", required=True, help="解答のコマンド。{名前} を書くとパラメータの値に置き換わる")
    ap.add_argument("--in", dest="inp", required=True, help="入力のフォルダ（中のファイル全部）か、in/00*.txt のような形")
    ap.add_argument("--param", action="append", default=[], help="名前=種類:下限:上限:今の値。何個でも書ける")
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--min", action="store_true", help="スコアが小さいほど良い")
    g.add_argument("--max", action="store_true", help="スコアが大きいほど良い")
    ap.add_argument("--judge", default="", help="採点コマンド。{in} と {out} がファイル名に置き換わる。省くと解答の標準エラーの Score = 数 を使う")
    ap.add_argument("--trials", type=int, default=60, help="試す値の組の数（既定 60）")
    ap.add_argument("--train", type=int, default=0, help="調整用に使うケース数（既定は全体の半分）。残りが確認用")
    ap.add_argument("--valid", type=int, default=0, help="確認用に使うケース数の上限（既定は残り全部）")
    ap.add_argument("--limit", type=int, default=0, help="入力を先頭からこの数だけ使う")
    ap.add_argument("--where", default="", help="入力を絞る。「何番目:下限:上限」で、1行目のその番目（0 始まり）の数が範囲内のケースだけ使う")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2), help="同時に動かす数（既定は CPU の数の半分）")
    ap.add_argument("--timeout", type=float, default=30, help="1 回の実行の制限（秒、既定 30）")
    ap.add_argument("--obj", choices=["rel", "mean"], default="rel", help="rel: ケースごとに今の値のスコアで割った比の平均（既定）。mean: スコアの平均")
    ap.add_argument("--wide", type=float, default=0.4, help="範囲全体から選ぶ試行の割合（既定 0.4。残りは良い値の近く）")
    ap.add_argument("--prune", type=float, default=0.03, help="途中までの成績が最良よりこの割合だけ悪ければ残りのケースを省く（既定 0.03、0 で省かない）")
    ap.add_argument("--optuna", action="store_true", help="optuna が入っていれば、それで探す")
    ap.add_argument("--seed", type=int, default=0, help="探し方の乱数の種")
    ap.add_argument("--top", type=int, default=5, help="最後に表示する上位の数")
    ap.add_argument("--log", default="", help="全部の試行を書き出す CSV のファイル名")
    a = ap.parse_args()
    if not a.param:
        die("--param が1つも無い")
    a.jobs = max(1, a.jobs)
    a.cmd = local(a.cmd)
    a.judge = local(a.judge)
    params = [Param(x) for x in a.param]
    if len({p.name for p in params}) < len(params):
        die("同じ名前の --param が2つある")
    fs = files(a)
    nt = a.train if a.train else (len(fs) + 1) // 2
    nt = min(nt, len(fs))
    train, valid = fs[:nt], fs[nt:]
    if a.valid:
        valid = valid[:a.valid]
    print("入力 %d 個: 調整用 %d（%s 〜）、確認用 %d%s" % (len(fs), len(train), os.path.basename(train[0]), len(valid), "（" + os.path.basename(valid[0]) + " 〜）" if valid else ""))
    if len(train) < 10:
        print("注意: 調整用が " + str(len(train)) + " ケースしか無い。少ないと、たまたまそのケースに合った値を選んでしまう。30 以上を勧める。")
    t = Tuner(a, params)
    t.setup(train, valid)
    try:
        if a.optuna:
            t.optuna()
        else:
            t.search()
    except KeyboardInterrupt:
        print("中断。ここまでの結果を出す。")
    if t.best:
        t.report()
    if a.log:
        t.save(a.log)
    shutil.rmtree(t.tmp, ignore_errors=True)


main()
