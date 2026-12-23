#!/usr/bin/env python3
"""The roads' outputs against Java 26's: judge.py WORK ROADS SHOW (bin/lib/core/java-diff; rows.tsv: ROAD NAME VERDICT DETAIL)."""
import collections
import re
import sys


def programs(f):
    d, k = {}, None
    for l in open(f, encoding="utf-8", errors="replace").read().split("\n"):
        if l.startswith("== "):
            k = l[3:]
            d[k] = []
        elif k and l:
            d[k].append(l)
    return d


w, roads, show = sys.argv[1], sys.argv[2].split(","), int(sys.argv[3])
want = programs(w + "/want.txt")
rows = [l.rstrip("\n").split("\t") for l in open(w + "/rows.tsv")]
read = [r[1] for r in rows if r[0] == "read"]
bad = 0
why = collections.Counter(re.sub(r"\d+", "N", r[3])[:140] for r in rows if r[0] == "read")
print("core.kernel java-diff: read    %d refused%s" % (len(read), "".join("\n   refused read %d: %s" % (n, k) for k, n in why.most_common())))
for road in roads:
    got, n, shown = programs("%s/out/%s.txt" % (w, road)), collections.Counter(), 0
    why = collections.Counter()
    for name in want:
        if name in read:
            continue
        a, b = want[name], got.get(name)
        if b == a:
            v, det = "equal", ""
        elif b is None:
            v, det = "missing", "not run"
        elif b and b[-1].startswith("refused: "):
            v, det = "refused", b[-1][9:]
            why[re.sub(r"\d+", "N", det)[:140]] += 1
        else:
            i = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            v, det = "differs", "line %d: java %r, here %r" % (i + 1, a[i][:160] if i < len(a) else "its end", b[i][:160] if i < len(b) else "its end")
        n[v] += 1
        rows.append([road, name, v, det])
        if v in ("differs", "missing"):
            bad += 1
            shown += 1
            if shown <= show:
                print("   DIFFERS %s %s %s" % (road, name, det))
    print("core.kernel java-diff: %-7s %d equal, %d differ, %d refused, %d not run%s"
          % (road, n["equal"], n["differs"], n["refused"], n["missing"], "".join("\n   refused %s %d: %s" % (road, c, k) for k, c in why.most_common())))
with open(w + "/rows.tsv", "w") as f:
    f.writelines("\t".join(r) + "\n" for r in rows)
sys.exit(1 if bad or not want else 0)
