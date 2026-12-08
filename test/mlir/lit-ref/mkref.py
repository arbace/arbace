# JSON of lit's -o (argv[1]) to the reference file's EDN (argv[2] the work directory whose src/ and out/ are normalized).
import json, sys
d = json.load(open(sys.argv[1]))
work = sys.argv[2]
def norm(s):
    return s.replace(work + "/src", "@SRC@").replace(work + "/out", "@OUT@")
print(";; lit's own results on llvm/test/FileCheck at llvmorg-23.1.5 (the VM's lit 23.1.7 by hand: test/mlir/lit-ref/run.sh), read with the")
print(";; Clojure reader: test id -> {:status lit's result code, :runs [[line text-after-substitutions]...]}; @SRC@ the tests' directory's")
print(";; parent, @OUT@ the exec root. A reference only: no check's verdict (arbace.mlir.lit self-check compares its own run to it).")
print("{")
for t in sorted(d["tests"], key=lambda t: t["name"]):
    name = t["name"].split(" :: ", 1)[1]
    lines = t["output"].split("\n")
    runs = []
    i = 0
    while i < len(lines):
        if lines[i].startswith("# RUN: at line "):
            n = int(lines[i][len("# RUN: at line "):])
            runs.append((n, norm(lines[i + 1])))
            i += 2
        else:
            i += 1
    print(" %s {:status :%s :runs [%s]}" % (json.dumps(name), t["code"].lower(), " ".join("[%d %s]" % (n, json.dumps(c)) for n, c in runs)))
print("}")
