"""確認用の偽の問題の採点。python judge.py 入力 出力 → Score = 数 を出す（公式の vis の代わり）"""
import math
import sys

a = open(sys.argv[1]).read().split()
n = int(a[0])
p = [(int(a[2 + 2 * i]), int(a[3 + 2 * i])) for i in range(n)]
try:
    o = [int(x) for x in open(sys.argv[2]).read().split()]
except ValueError:
    print("illegal output")
    print("Score = 0")
    sys.exit(0)
if sorted(o) != list(range(n)):
    print("not a permutation")
    print("Score = 0")
    sys.exit(0)
ln = sum(math.dist(p[o[i]], p[o[(i + 1) % n]]) for i in range(n))
print("Score = " + str(round(1e6 * n / max(ln, 1e-9))))
