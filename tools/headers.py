"""全部の部品を同時に include するテスト test/misc/all_headers_test.cpp を作り直す。"""
import glob
import os

import lib

lib.utf8()
hs = sorted(lib.rel(h)[len("src/"):] for h in glob.glob(os.path.join(lib.ROOT, "src", "*", "*.h")))
text = "".join('#include "' + h + '"\n' for h in hs) + "\nint main()\n{\n    cout << \"ok all headers\" << endl;\n    return 0;\n}\n"
with open(os.path.join(lib.ROOT, "test", "misc", "all_headers_test.cpp"), "w", encoding="utf-8", newline="\n") as f:
    f.write(text)
print(len(hs), "個")
