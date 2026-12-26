---
title: 手元の道具 kit の使い方（まとめて実行・採点・比較）
area: tool
words: [run.py, new.py, ローカルテスト, まとめて実行, 一括実行, 並列実行, 採点, スコア比較, 相対スコア, 勝ち負け, 公式ツール, tools.zip, vis, tester, gen, seeds.txt, 入力を増やす, 作業フォルダ, 環境構築, 時間超過, TLE, run.json, ケースごと, パラメータ別]
---

# 手元の道具 kit の使い方（まとめて実行・採点・比較）

手元で「100 ケースまとめて動かして、前の版と比べる」ための道具と、場面ごとに打つコマンド。コマンドは全部、VSCode のターミナルで `C:\competitive-programming` にいる状態で打つ。

| 道具 | すること |
|---|---|
| [kit/new.py](../kit/new.py) | 作業フォルダ `ahc/ahc077/` を作る。公式ツールの zip の展開、ビルド、入力の追加 |
| [kit/run.py](../kit/run.py) | 解答をコンパイルし、入力をまとめて実行して採点。結果を保存して前の版と比べる |
| [kit/tune.py](../kit/tune.py) | パラメータ調整（[tune.md](tune.md)） |
| [kit/vis.html](../kit/vis.html) | 汎用の可視化（[analysis.md](analysis.md)） |

以下、コンテスト名は `ahc077` で書く。自分のコンテスト名に読み替える。

## 開始直後にやること

1. 問題文のページから公式ツールの zip を落とす（「ローカルテスタ」や「入力ジェネレータとビジュアライザ」のリンク）。Windows 用のコンパイル済みバイナリのリンクが別にあれば、それも落とす。
2. 作業フォルダを作る。`--tl` は問題の時間制限（秒）、`--params` は入力の先頭行に並ぶ値の名前（あとでパラメータ別に成績を見るのに使う）。スコアが小さいほど良い問題なら `--min` も付ける。

```
python heuristic/kit/new.py ahc077 --zip $HOME\Downloads\tools.zip --win $HOME\Downloads\tools_x86_64-pc-windows-gnu.zip --tl 2 --params "N M K"
```

Windows 用バイナリが無いときは `--win` を省く。そのときは `cargo build -r` が自動で走る（初回は数分。その間に問題文を読む）。

これで次ができる。

```
ahc/ahc077/a.cpp        ahctemplate.cpp の写し。ここに解答を書く
ahc/ahc077/tools/       公式ツール。in/ に入力 0000.txt〜0099.txt、gen.exe・vis.exe・tester.exe
ahc/ahc077/run.json     run.py の設定（{"tl": 2.0, "params": "N M K"}）
```

3. まず何か正しい出力をする解（何もしない解でよい）を書いて、20 ケース流す。道具がつながっているかの確認が目的。

```
python heuristic/kit/run.py ahc077 -n 20
```

作業フォルダは `ahc/ahc077` と書いても、`ahc077` だけでも通る（`ahc/` の中を探す）。

`run.py` がやること: `a.cpp` を `g++ -std=c++23 -O2 -DLOCAL -I heuristic/src` でコンパイル → `tools/in` の先頭 20 ケースを 4 並列で実行 → 採点 → 表とまとめを出す。出力は `ahc/ahc077/out/0000.txt`（公式のウェブ版ビジュアライザに貼るのはこれ）、標準エラーは `out/0000.err` に残る。

スコアの取り方は自動で決まる。

| 状況 | 取り方 | 明示するとき |
|---|---|---|
| `tester.exe` がある（インタラクティブ問題） | tester 経由で解答を動かし、tester が出す `Score = 数` を読む | `--score tester` |
| `vis.exe` がある | 解答を動かしたあと `vis.exe 入力 出力` を呼び、`Score = 数` を読む | `--score vis` |
| どちらも無い | 解答が標準エラーに出した `Score = 数` を読む（自分でスコアを計算して `cerr` に出す） | `--score stderr` |
| 自作の採点プログラムを使う | `--judge "judge.exe {in} {out}"` の出力から読む | `--judge ...` |

`Score = 数` が複数あれば最後のものを使う。形が違うときは `--regex "score: (\d+)"` のように、数をかっこで囲んだ正規表現を渡す。vis と judge は、出力の最後の行が数だけならそれもスコアとして読む（AHC001 のような古いツール）。

4. 最初の解が動いたら、名前を付けて保存する。これが以後の比較の基準になる。

```
python heuristic/kit/run.py ahc077 --name base
```

## 出てくる表の読み方

```
case   score   sec
0000  17,410  0.37
0001  73,275  0.61  TLE
...
! 0001 TLE  0.61s
ケース 24  合計 977,057  平均 40,710.7  最小 5,035  最大 121,878  対数平均 10.1263
時間 最大 0.69s  平均 0.36s  |  時間超過 4  異常終了 0  採点不能 0  スコア0 0  |  judge、4 並列、大きいほど良い
```

- `!` の行は問題のあったケース。`TLE` は `--tl` を超えた、`RE` は異常終了（終了コードが 0 でない）、`KILL` は時間制限の 3 倍 + 2 秒でも終わらず強制終了した、`NOSCORE` はスコアが読めなかった、`score 0` はスコアが 0（不正な出力のことが多い。右に vis のメッセージが出る）。
- 「対数平均」はスコアの自然対数の平均。ケースによってスコアの桁が違う問題で、合計だと大きいケースしか見えないときに見る。
- `sec` は解答の起動から終了までを外から測った時間で、プログラムの起動の分だけ長く出る。何もしない解答で測ると、PC が空いているときは平均 0.02 秒・最大 0.07 秒（4 並列、24 ケース）だったが、ほかの重い処理が動いているときは平均 0.23 秒・最大 0.44 秒まで伸びた。時間超過が出たら、`out/0000.err` に自分で出した経過時間と見比べる。
- スコアが取れなかったケース（`RE` `KILL` `NOSCORE`）は、合計と平均では 0 点として数える。スコアが小さいほど良い問題では、失敗したケースがあると合計が良く見えてしまうので、先に「異常終了 0、採点不能 0」を確かめる（比較の勝ち負けと相対スコアでは、失敗は負け・0 として扱う）。
- ケースごとの表が要らないときは `-q`。

## 案を比べるとき

直す → 流す → 基準と比べる、を繰り返す。

```
python heuristic/kit/run.py ahc077 --cmp base
```

良くなっていたら、その版に名前を付けて次の基準にする（`--name` と `--cmp` は同時に書ける）。

```
python heuristic/kit/run.py ahc077 --cmp base --name sa1
```

名前を付けなくても、毎回の結果は `runs/last.json` に残り、その前の分は `runs/prev.json` に移る。「さっきのと比べる」だけなら `--cmp last` でよい。

比較の出力:

```
全体（共通 24 件）  相対スコア  勝  負  分  対数平均の差  合計の比
今回                     91.01
  対 base                99.67   2   6   0        -9.49%    0.9315
負けの大きいケース（今回 / base）: 0002 0.647  0007 0.825  0001 0.928  0006 0.946  0004 0.953
勝ちの大きいケース（今回 / base）: 0005 1.017  0000 1.010
```

- 勝・負・分: 今回が基準に勝ったケース数・負けた数・同点の数。
- 相対スコア: ケースごとに、比べたものの中で一番良いスコアを 100 として換算し、平均したもの（最大化は `自分 / 最良`、最小化は `最良 / 自分`）。行ごとにその版の値。順位表が相対評価の問題はこれを見る。
- 対数平均の差: 「今回のスコアは基準の何 % 増しか」をケースごとに出して、幾何平均（掛け算の平均）したもの。大きいケースに引きずられない。最小化の問題ではマイナスが改善。
- 合計の比: `今回の合計 / 基準の合計`。順位表がスコアの合計そのものの問題はこれを見る。
- 負けの大きいケース: `今回 / 基準` が悪い順に 5 つ。まずここのケースをビジュアライザで見て、何が起きているかを確かめる（`out/0002.txt` を貼る）。そのケースだけ流し直すなら `--cases 2,7`。

使い分け:

| やりたいこと | コマンド |
|---|---|
| 別のファイルの解を流す（`a.cpp` を残したまま `b.cpp` を試す） | `python heuristic/kit/run.py ahc077 --src b.cpp --cmp base --name b1` |
| 保存した結果どうしを、実行せずに比べる（最後に書いた `sa2` が「今回」、その前の `base` `sa1` が基準で「対 base」「対 sa1」の行になる。負けの大きいケースと `--by` の表は 1 つ目の `base` との比較） | `python heuristic/kit/run.py ahc077 --diff base sa1 sa2 -q` |
| 保存した結果の一覧（平均・合計・日時） | `python heuristic/kit/run.py ahc077 --list` |
| 保存した結果をもう一度表示 | `python heuristic/kit/run.py ahc077 --show sa1` |
| 入力の N ごとに、どこで勝ってどこで負けたかを見る | `python heuristic/kit/run.py ahc077 --cmp base --by N` |
| N と M の組み合わせごとに見る | `python heuristic/kit/run.py ahc077 --diff base sa1 --by N,M -q` |
| 負けたケースだけもう一度流す | `python heuristic/kit/run.py ahc077 --cases 3,17,40-49 --cmp base` |
| ケースを増やして確かめる（300 ケース） | `python heuristic/kit/new.py ahc077 --gen 300` のあと `python heuristic/kit/run.py ahc077 -n 300 -q --name sa1_300` |
| 反復回数など、解答が `cerr` に出した `iter = 数` も表にして平均を比べる | `python heuristic/kit/run.py ahc077 --stat iter --cmp base` |
| 基準の出力を上書きせずに残す（あとで見比べる） | `python heuristic/kit/run.py ahc077 --name base --out out_base` |
| 時間を気にせず比べる（ビーム幅を固定した実験、PC が混んでいるとき） | `python heuristic/kit/run.py ahc077 --tl 60 --cmp base` |
| 同じ作業フォルダで同時に 2 つ流す（出力先を分ける） | `python heuristic/kit/run.py ahc077 --src b.cpp --out out_b --name b1` |
| ケースごとの結果を CSV にして点の図で見る | `python heuristic/kit/run.py ahc077 --cmp base --stat iter --csv ahc/ahc077/r.csv -q` |
| 解答に引数や環境変数を渡して流す | `python heuristic/kit/run.py ahc077 --args "0.5 100" --env T0=30 -q` |

`--by N` は入力の先頭行の値で分ける。名前は `run.json` の `params`（先頭行の並び。例 `"N M K"`）で決まる。名前を教えていなければ `--by 0`（先頭行の 0 番目）のように番号で書く。値が 7 種類以上あるときは 4 つの範囲に分かれる。

```
N    件      平均   sec  勝  負  分    相対  基準の相対  対数平均の差
20    5  33,183.2  0.40   5   0   0  100.00       39.22      +157.96%
50    9  50,165.9  0.34   9   0   0  100.00       22.71      +341.87%
```

`--by` の表の「超過」は時間超過と強制終了（`TLE` と `KILL`）の件数、「失敗」は異常終了と採点不能（`RE` と `NOSCORE`）の件数。大きい N だけ時間が足りない、のような偏りがここで分かる。

時間を見ない実験の注意: 既定では、`--tl` の 3 倍 + 2 秒で終わらないケースは強制終了され、0 点として合計と平均に入る（対数平均には入らないので、平均だけ急に下がって対数平均が変わらないときはこれ）。計算量を固定して比べたい実験や、PC が混んでいて時間が当てにならないときは `--tl 60` のように大きくして流す。

同時に 2 つ流すときの注意: 出力はどちらも `out/0000.txt` に書くので、同じ作業フォルダで `run.py` を 2 つ同時に動かすと混ざる。片方に `--out out_b` を付ける。結果の `runs/last.json` も後から終わったほうで上書きされるので、両方に `--name` を付ける。`--src` に作業フォルダの外のソースを渡したときは、実行ファイルは作業フォルダの `bin/` にできる（中のソースなら隣にできる）。

`--csv ファイル` は、ケースごとの 1 行（`case`、先頭行の値、`score`、`sec`、`--stat` の値、`fail`、`--cmp` があれば基準のスコアと `ratio_基準名`）を、1 行目が見出しのカンマ区切りで書く。場所は打ったフォルダから見たパス。中身を [kit/vis.html](../kit/vis.html) に貼り、横に `N`、縦に `ratio_base` を選べば、「N が大きいほど負けている」が点の図で見える。スコアが取れなかったケースは `score` が 0、`fail` が 1。

```
case,N,W,score,sec,fail,a,ratio_a
0000,200,1000,1898,0.442,0,1898,1
0001,50,100,18290,0.21,0,18290,1
```

### 入力から計算した値で成績を分ける

`--by` が見るのは先頭行だけ。壁の割合のように入力全体から計算する値で分けたいときは、保存された結果（`runs/名前.json`。`--json` で出るものと同じ中身）を短い Python で集計する。次は、入力の中の `#` の割合を 0.2 刻みに分けて、範囲ごとの件数と平均を出す例。`f = ...` の行を自分の見たい値に変える。

```
import json, os, sys
r = json.load(open(sys.argv[1], encoding="utf-8"))
g = {}
for c in r["cases"]:
    t = open(os.path.join(r["inp"], c["id"] + ".txt")).read()
    f = t.count("#") / max(1, t.count("#") + t.count("."))
    k = min(int(f * 5), 4)
    g.setdefault(k, []).append(c["score"] or 0)
for k in sorted(g):
    print(f"{k * 0.2:.1f}-{k * 0.2 + 0.2:.1f}  n={len(g[k])}  mean={sum(g[k]) / len(g[k]):,.0f}")
```

`ahc/ahc077/feat.py` に保存して `python ahc/ahc077/feat.py ahc/ahc077/runs/last.json` と打つ。`r["inp"]` は入力フォルダ、`c["id"]` は `0000` のようなケース名、`c["score"]` はスコア（取れなかったら `None`）、`c["time"]` は秒、`c["stat"]` は `--stat` の値。2 つの結果を比べたいときは、もう 1 つ読んで `id` で突き合わせる。

`--stat iter` は、標準エラーの中の `iter = 数`（`iter: 数` でもよい。最後に出たもの）をケースごとの表に足し、平均を出す。`ahctemplate.cpp` は最後に `iter = 反復回数` を出すようになっている。高速化の効果は、スコアより反復回数の平均で比べるほうがはっきり出る。

```
標準エラーの値の平均  iter 114,637.6（base 179,407.5）
```

### 差が本物かどうか

時間で打ち切る解（焼きなましなど）は、同じコードでも実行のたびにスコアが変わる。小さな差を信じる前に、ぶれの大きさを一度測る。

```
python heuristic/kit/run.py ahc077 -q --name same1
python heuristic/kit/run.py ahc077 -q --no-build --cmp same1
```

同じコードどうしの「対数平均の差」がぶれの大きさ。改善がそれより十分大きくなければ、ケースを増やす（`--gen 300` と `-n 300`）か、並列数を減らす。勝ち負けが 55 対 45 くらいなら、まだ分からないと考える。

### 並列数

既定は 4 並列（`-j 4`）。この PC は 8 スレッドだが、時間で打ち切る解は、並列を増やすと 1 ケースが時間内にできる計算の量が減り、スコアが下がってぶれる。

- ふだんの比較: `-j 4`。比べる 2 つは必ず同じ並列数で流す
- 提出前の確認、時間ぎりぎりの確認: `-j 2` か `-j 1`
- 時間で打ち切らない解（貪欲など、決まった計算をするだけ）: `-j 8` でよい
- 流している間は、ほかの重い処理（ビルド、動画、別の実行）を止める

## 提出前

全ケースを、並列を減らして流し、まとめの行を確かめる。

```
python heuristic/kit/run.py ahc077 -j 2 --cmp base --name submit1
```

- 「時間超過 0、異常終了 0、採点不能 0、スコア0 0」になっているか
- 「時間 最大」が制限より小さく、余裕があるか（ジャッジのほうが手元より遅いこともある。ぎりぎりなら、解答の中の打ち切り時刻を早める）
- 基準に負けていないか

そのあと提出用に `#include` を展開してコピーし、貼って出す（ライブラリの部品を使っていないなら `a.cpp` をそのまま出してよい）。

```
python heuristic/tools/expand.py ahc/ahc077/a.cpp --clip
```

ほかの確認（デバッグ出力、乱数の種、提出する言語）は [check.md](check.md)。

## インタラクティブ問題

`tester.exe` があれば、何も指定しなくても tester 経由で動く。`run.py` が実行するのは `tester.exe a.exe < 入力 > 出力` と同じこと。

- `out/0000.txt` には tester が書いた出力（ビジュアライザに貼れる形）、`out/0000.err` には tester のメッセージと、解答が `cerr` に出したものが入る
- 時間は tester ごと測るので、少し長めに出る
- tester を使わず自分で採点したいとき（手元で答えを知っている版を書いて、解答自身がスコアを出すなど）は `--score stderr`

古い問題（AHC003 など）の tester は `tester.exe 入力ファイル 解答のコマンド` の形（入力を標準入力ではなく引数で受け取る）で、`run.py` の呼び方（`tester.exe 解答のコマンド < 入力`）と合わず、全ケース NOSCORE になる。そのときは、解答の中に手元用の審判を入れて標準エラーに `Score = 数` を出し、`--score stderr` で流す（[インタラクティブの入出力](../pattern/interactive_io.md)、実例は [AHC003 の通し例](../example/ahc003.md)）。

## 設定を固定する（run.json）

毎回同じオプションを打たないために、作業フォルダの `run.json` に書いておける。キーはオプション名と同じ。コマンドに書いたものが優先される。

```
{
  "tl": 2.0,
  "min": true,
  "params": "N M K",
  "jobs": 4,
  "n": 100
}
```

使えるキー: `src` `exe` `cmd` `args` `env` `flags` `build` `inp` `out` `n` `start` `cases` `jobs` `tl` `kill` `score` `vis` `tester` `judge` `regex` `min` `params` `stat`（`stat` は `["iter"]` のようにリストで書く）。全部の説明は `python heuristic/kit/run.py --help`。

## 手で作業フォルダを作るとき

`new.py` がやっていることを手でやる場合。

1. `ahc/ahc077/` を作り、`ahctemplate.cpp` を `a.cpp` として写す。
2. 公式ツールの zip を `ahc/ahc077/tools/` に展開する（`tools/Cargo.toml`、`tools/in/` ができる形）。
3. Windows 用バイナリの zip があれば、中の `gen.exe`・`vis.exe`・`tester.exe` を `tools/` に置く。無ければ `tools/` で `cargo build -r`（`tools/target/release/` に .exe ができる。`run.py` はここも探す）。
4. 入力を増やす: 0 から 299 までを 1 行ずつ書いたファイル `seeds.txt` を作り、`tools/` で `gen.exe seeds.txt`（ビルドした場合は `target\release\gen.exe seeds.txt`）。`tools/in/` に 0000.txt〜0299.txt ができる。

## ほかの道具から呼ぶ

`run.py` は、1 回の評価を関数として呼べる。引数はオプション名と同じで、結果は辞書で返る。

```
import sys
sys.path.insert(0, "heuristic/kit")
import run
r = run.evaluate("ahc/ahc077", n=50, jobs=4, build=False, args="0.5 100", env={"T0": "30"})
print(r["mean"], r["logmean"], r["tle"], r["cases"][0]["score"])
```

コマンドからは `--json` で同じ中身が標準出力に出る。主なキー: `inp`（入力フォルダ）、`n` `sum` `mean` `min` `max` `logmean` `tmax` `tmean` `tle` `re` `noscore` `zero`、`stat`（`--stat` の値の平均）、`cases`（`id` `score` `time` `st` `msg` `head` `stat`。`st` は `ok` `TLE` `RE` `KILL` `NOSCORE`、`head` は入力の先頭行の値）。スコアが取れなかったケースの `score` は `null` で、合計や平均では 0 として数える。

## うまく動かないとき

| 症状 | 見るところ |
|---|---|
| 全部 `NOSCORE` | vis の出力の形が違う。`tools\vis.exe tools\in\0000.txt out\0000.txt` を手で打って出力を見て、`--regex` を合わせる。公式の vis は、打った場所に `out.svg` か `vis.html` を書くので、作業フォルダの中で打つ（`run.py` 経由なら一時フォルダに書かれて残らない） |
| `実行ファイルが無い: …（探した場所: …）` と出て止まる | `--exe` `--src` `--inp` `--vis` `--tester` の相対パスは、作業フォルダから探し、無ければコマンドを打った場所から探す。出ている「探した場所」のどちらにも無い |
| 全部 `RE` | `out/0000.err` を見る。`.at()` の範囲外なら例外のメッセージが出ている |
| 全部 `score 0` | `!` の行の右に出る vis のメッセージを読む（出力の形の間違いが多い） |
| 手元だけ異常終了する | 再帰が深いとスタックが足りなくなる。`run.py` はスタックを 256MB に広げてコンパイルしている（`-Wl,--stack,268435456`）が、VSCode から普通にビルドした a.exe は小さいまま |
| `コンパイルに失敗` と出て、エラーが `Permission denied` | 前の `a.exe` がまだ動いている。タスクマネージャーで止める |
| 時間超過が手元だけ出る | 並列数を減らす（`-j 1`）。ほかの重い処理を止める |
| 時間で打ち切る解を比べると、PC の混み具合で勝ち負けが入れ替わる | 解答に「回数を固定する引数」を 1 つ作り（引数があれば時間ではなく回数で止める）、比較はそれで流す。提出するのは時間で打ち切る形 |
| ほかの処理が動いていて `sec` が 1 秒以上伸び、`TLE` だらけになる | `sec` は起動の待ちも含めて外から測った時間。解答の最後で `cerr << "ms = " << timer.ms() << endl;` を出し、`--stat ms` で解答の中の時間を見る。それが制限内なら解答は間に合っている |
| `--src` に作業フォルダの外のソースを渡したら、実行ファイルがソースの隣にできた | そういう動き。要らなければ手で消す |
| 文字が化ける | 表示だけの問題。`--json` の中身や `runs/` のファイルは UTF-8 で正しい |
