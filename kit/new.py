"""新しいコンテストの作業フォルダ ahc/名前/ を作る。公式ツールの展開、ビルド、入力の追加もここでやる。

使い方（C:\\competitive-programming で打つ）:
  python heuristic/kit/new.py ahc077 --zip C:\\Users\\s\\Downloads\\tools.zip --win C:\\Users\\s\\Downloads\\tools_x86_64-pc-windows-gnu.zip --tl 2
  python heuristic/kit/new.py ahc077 --zip C:\\Users\\s\\Downloads\\tools.zip      Windows 用の実行ファイルが無いので cargo でビルドする
  python heuristic/kit/new.py ahc077 --gen 500                                   入力を 0〜499 の 500 個に増やす
  python heuristic/kit/new.py ahc077                                             フォルダと a.cpp だけ作る

やること:
  1. ahc/名前/ を作り、ahctemplate.cpp を a.cpp として置く（もうあれば触らない）
  2. --zip を ahc/名前/tools/ に展開する（zip の中の一番上のフォルダは外す）
  3. --win の中の .exe を tools/ に置く。無ければ、gen / vis / tester の .exe が見つからないとき cargo build -r する
  4. --gen N で入力 0000.txt〜(N-1).txt を作る（seed は 0 から N-1。公式の in/ と同じ並び。もうある分は上書き）
  5. --tl --min --params を run.json に書く（run.py がこれを読む）

何度実行してもよい。a.cpp と run.json の今ある設定は消さない。
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
EXE = ".exe" if os.name == "nt" else ""


def utf8():
    for s in (sys.stdout, sys.stderr):
        try:
            s.reconfigure(encoding="utf-8", errors="replace")
        except Exception:
            pass


def unzip(z, dst, only_exe=False):
    with zipfile.ZipFile(z) as f:
        ns = [n for n in f.namelist() if not n.endswith("/")]
        tops = set(n.split("/")[0] for n in ns if "/" in n)
        strip = len(tops) == 1 and all("/" in n for n in ns)
        k = 0
        for n in ns:
            rel = n.split("/", 1)[1] if strip else n
            if only_exe:
                if not rel.lower().endswith(".exe"):
                    continue
                rel = os.path.basename(rel)
            p = os.path.normpath(os.path.join(dst, rel))
            if os.path.commonpath([os.path.abspath(dst), os.path.abspath(p)]) != os.path.abspath(dst):
                raise SystemExit("zip の中に外へ出るパスがある: " + n)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with f.open(n) as src, open(p, "wb") as out:
                shutil.copyfileobj(src, out)
            k += 1
    return k


def find(d, name):
    for sub in ("", "tools", "tools/target/release"):
        p = os.path.join(d, sub, name + EXE)
        if os.path.isfile(p):
            return os.path.normpath(p)
    return ""


def main():
    utf8()
    a = argparse.ArgumentParser(description="新しいコンテストの作業フォルダ ahc/名前/ を作る", epilog="公式ツールの zip は問題文の「ローカルテスタ」「入力ジェネレータとビジュアライザ」のリンクから落とす。Windows 用のコンパイル済みバイナリのリンクが別にあれば --win に渡す。")
    a.add_argument("name", help="コンテスト名（例: ahc077）。ahc/名前/ が作業フォルダになる")
    a.add_argument("--zip", help="公式ツールの zip（Rust のソースと in/ が入ったもの）")
    a.add_argument("--win", help="Windows 用のコンパイル済みバイナリの zip（gen.exe、vis.exe、tester.exe）")
    a.add_argument("--no-cargo", action="store_true", help=".exe が無くても cargo build -r をしない")
    a.add_argument("--gen", type=int, metavar="N", help="入力を seed 0〜N-1 の N 個にする（tools/in に出る。もうある分は上書き）")
    a.add_argument("--tl", type=float, help="時間制限（秒）を run.json に書く")
    a.add_argument("--min", action="store_true", help="スコアが小さいほど良い問題であることを run.json に書く")
    a.add_argument("--params", help="入力の先頭行の名前（例: \"N M K\"）を run.json に書く")
    a.add_argument("--base", default=os.path.join(ROOT, "ahc"), help="作業フォルダを作る場所。既定は C:\\competitive-programming\\ahc")
    o = a.parse_args()
    d = os.path.join(os.path.abspath(o.base), o.name)
    os.makedirs(d, exist_ok=True)
    print("作業フォルダ: " + d)
    src = os.path.join(d, "a.cpp")
    tpl = os.path.join(ROOT, "ahctemplate.cpp")
    if os.path.exists(src):
        print("a.cpp はもうある（そのまま）")
    elif os.path.exists(tpl):
        shutil.copyfile(tpl, src)
        print("a.cpp を ahctemplate.cpp から作った")
    else:
        print("ahctemplate.cpp が無いので a.cpp は作らない: " + tpl)
    tools = os.path.join(d, "tools")
    if o.zip:
        print("展開: " + o.zip + " → tools/ （" + str(unzip(o.zip, tools)) + " ファイル）")
    if o.win:
        print("展開: " + o.win + " → tools/ （.exe " + str(unzip(o.win, tools, True)) + " 個）")
    got = {n: find(d, n) for n in ("gen", "vis", "tester")}
    cargo = os.path.join(tools, "Cargo.toml")
    if not any(got.values()) and os.path.exists(cargo) and not o.no_cargo:
        if shutil.which("cargo"):
            print("実行ファイルが無いので cargo build -r する（初回は数分かかる）")
            r = subprocess.run(["cargo", "build", "-r"], cwd=tools)
            if r.returncode:
                print("ビルドに失敗。tools/ で cargo build -r を打って、出るメッセージを確かめる")
            got = {n: find(d, n) for n in ("gen", "vis", "tester")}
        else:
            print("cargo が無い。Windows 用バイナリの zip を --win で渡す")
    for n, p in got.items():
        print("  " + n + ": " + (os.path.relpath(p, d) if p else "無い"))
    if o.gen:
        if not got["gen"]:
            raise SystemExit("gen が無いので入力を作れない")
        os.makedirs(tools, exist_ok=True)
        sf = os.path.join(tools, "seeds_kit.txt")
        with open(sf, "w") as f:
            f.write("\n".join(str(i) for i in range(o.gen)) + "\n")
        cwd = tools if os.path.isdir(os.path.join(tools, "in")) or not os.path.isdir(os.path.join(d, "in")) else d
        with open(sf) as f:
            r = subprocess.run([got["gen"], sf], cwd=cwd, stdin=f)
        if r.returncode:
            raise SystemExit("gen が失敗した")
        k = len([f for f in os.listdir(os.path.join(cwd, "in")) if f.endswith(".txt")])
        print("入力: " + os.path.relpath(os.path.join(cwd, "in"), d) + " に " + str(k) + " 個")
    cf = os.path.join(d, "run.json")
    c = {}
    if os.path.exists(cf):
        with open(cf, encoding="utf-8-sig") as f:
            c = json.load(f)
    old = dict(c)
    if o.tl is not None:
        c["tl"] = o.tl
    if o.min:
        c["min"] = True
    if o.params:
        c["params"] = o.params
    if c != old or not os.path.exists(cf):
        with open(cf, "w", encoding="utf-8") as f:
            json.dump(c, f, ensure_ascii=False, indent=2)
            f.write("\n")
    print("run.json: " + json.dumps(c, ensure_ascii=False))
    indir = next((p for p in (os.path.join(tools, "in"), os.path.join(d, "in")) if os.path.isdir(p)), "")
    if indir:
        print("入力: " + str(len([f for f in os.listdir(indir) if f.endswith(".txt")])) + " 個（" + os.path.relpath(indir, d) + "）")
    else:
        print("入力フォルダがまだ無い（--zip で公式ツールを展開する）")
    how = "tester 経由（インタラクティブ）" if got["tester"] else "vis で採点" if got["vis"] else "解答が標準エラーに出す Score = 数 を読む"
    rel = os.path.relpath(d, ROOT).replace("\\", "/")
    print("スコアの取り方: " + how)
    print("次に打つ: python heuristic/kit/run.py " + rel + " -n 20")


if __name__ == "__main__":
    main()
