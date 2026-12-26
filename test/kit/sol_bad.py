"""確認用のわざと壊れた解答。ケースによって異常終了・時間超過・不正な出力・無限ループになる"""
import sys
import time

n, w = map(int, sys.stdin.readline().split())
pts = sys.stdin.read().split()
k = (int(pts[0]) + int(pts[1])) % 5
if k == 0:
    sys.exit(3)
if k == 1:
    time.sleep(0.8)
if k == 2:
    print("0\n0")
    sys.exit(0)
if k == 3 and n == 20:
    while True:
        time.sleep(1)
print("\n".join(str(i) for i in range(n)))
