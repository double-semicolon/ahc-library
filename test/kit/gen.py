"""確認用の偽の問題の入力を作る。python gen.py 出力フォルダ 個数

問題: W×W の正方形の中の N 点を全部 1 回ずつ回る順番を出力する（1 行に 1 つ、0 始まりの番号）。
スコア = round(1e6 * N / 一周の長さ)。大きいほど良い。先頭行は「N W」。
"""
import os
import random
import sys

d = sys.argv[1]
k = int(sys.argv[2]) if len(sys.argv) > 2 else 20
os.makedirs(d, exist_ok=True)
for s in range(k):
    r = random.Random(s)
    n = r.choice([20, 50, 100, 200])
    w = r.choice([100, 1000])
    with open(os.path.join(d, format(s, "04d") + ".txt"), "w") as f:
        f.write(str(n) + " " + str(w) + "\n")
        for _ in range(n):
            f.write(str(r.randrange(w)) + " " + str(r.randrange(w)) + "\n")
