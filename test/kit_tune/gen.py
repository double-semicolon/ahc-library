"""sol.cpp 用の入力を作る。

使い方: python test/kit_tune/gen.py 出力フォルダ 個数
  0000.txt から順に、点の数 N（100〜300）と N 個の座標（0〜999）を書く。
"""
import os
import random
import sys


def main():
    out, cnt = sys.argv[1], int(sys.argv[2])
    os.makedirs(out, exist_ok=True)
    for s in range(cnt):
        r = random.Random(s)
        n = r.randint(100, 300)
        with open(os.path.join(out, "%04d.txt" % s), "w", newline="\n") as f:
            f.write(str(n) + "\n")
            for _ in range(n):
                f.write("%d %d\n" % (r.randint(0, 999), r.randint(0, 999)))


main()
