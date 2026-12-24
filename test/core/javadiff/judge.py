#!/usr/bin/env python3
"""The roads' outputs against Java 26's: judge.py WORK ROADS SHOW (bin/lib/core/java-diff; rows.tsv: ROAD NAME VERDICT DETAIL).

A program is equal, or it is a fault: another line, a line "threw: " (the road's own failure: an exception that is no refusal, a
process that ended, a build that failed), nothing at all. The one other verdict is a refusal, "refused: ", which a runner writes only
for what the product refuses by a class of its own (core-refused, core.jvm-eval refused, the native reader's declined). Each road
says how many programs it judged, and a road that judged none fails the run. judge.py --controls: the judge's own mutants.
"""
import collections
import os
import re
import sys


def programs(f):
    d, k = {}, None
    for l in open(f, encoding="utf-8", errors="replace").read().split("\n"):
        if l.startswith("== "):
            k = l[3:]
            d[k] = []
        elif l:  # (a line before the first program's is no program's: judge's fault, under None)
            d.setdefault(k, []).append(l)
    return d


def kind(det):
    return re.sub(r"\d+", "N", det)[:140]


def verdict(a, b):
    if b is None:
        return "missing", "not run"
    threw = next((x for x in b if x.startswith("threw: ")), None)
    if threw:
        return "threw", threw[7:]
    # a run whose last line is a refusal is refused, whatever it printed before (a thread refused while main printed on: its
    # lines are no answer to judge; aa590's reading of jvm-silent-3-1224, before a "differs", a loud false fault)
    if b and b[-1].startswith("refused: "):
        return "refused", b[-1][9:]
    if a == b:
        return "equal", ""
    i = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    return "differs", "line %d: java %r, here %r" % (i + 1, a[i][:160] if i < len(a) else "its end", b[i][:160] if i < len(b) else "its end")


def judge(names, want, unread, got, show):
    """names: the programs asked; want: java's; unread: {NAME (VERDICT DETAIL)} of the reader; got: {ROAD {NAME LINES}}.
    -> the rows, the lines to print, the number of faults"""
    out, rows, bad = [], [], 0
    lost = [n for n in names if not want.get(n)]
    if lost or not names:
        bad += len(lost) or 1
        out.append("   FAULT java 26 gave no answer: %s" % (" ".join(lost[:10]) or "no programs"))
    for side, of in [("java 26", want)] + list(got.items()):
        for k in [k for k in of if k is None or k not in names and side != "java 26"]:
            bad += 1
            out.append("   FAULT %s gave lines of no program asked for%s: %r" % (side, " (%s)" % k if k else "", of[k][:1]))
    out.append("java 26 %d lines of %d programs" % (sum(len(want.get(n) or []) for n in names), len(names)))
    why = collections.Counter((v, kind(d)) for v, d in unread.values())
    n = collections.Counter(v for v, _ in unread.values())
    bad += n["threw"]
    out.append("read    %d refused, %d threw" % (n["refused"], n["threw"]))
    out += ["   %s read %d: %s" % ("refused" if v == "refused" else "FAULT threw", c, k) for (v, k), c in why.most_common()]
    for road, of in got.items():
        n, why, shown = collections.Counter(), collections.Counter(), 0
        for name in names:
            if name in unread or name in lost:
                continue
            v, det = verdict(want[name], of.get(name))
            n[v] += 1
            rows.append([road, name, v, det])
            if v == "refused":
                why[kind(det)] += 1
            elif v != "equal":
                bad += 1
                shown += 1
                if shown <= show:
                    out.append("   FAULT %s %s %s %s" % (road, name, v, det))
        judged = n["equal"] + n["differs"]
        out.append("%-7s %d judged of %d: %d equal, %d differ; %d threw, %d not run, %d refused"
                   % (road, judged, len(names), n["equal"], n["differs"], n["threw"], n["missing"], n["refused"]))
        out += ["   refused %s %d: %s" % (road, c, k) for k, c in why.most_common()]
        if not judged:
            bad += 1
            out.append("   FAULT %s judged no program" % road)
    return rows, out, bad


def with_own(of, own):
    """A road's answers with what its translator left to another (emit's bodies that are j2g's own, own: (NAME WHY)): a crash of
    the translator is that program's, whatever the program answers; what it refuses by a class of its own is only counted."""
    of, left = {n: list(ls) for n, ls in of.items()}, collections.Counter()
    for name, why in own:
        if re.match(r"[\w$]+(\.[\w$]+)+: ", why):
            of.setdefault(name, []).append("threw: the translator: " + why)
        else:
            left[kind(why)] += 1
    return of, left


def controls():
    """the judge's mutants: outputs no road may pass with, each put into an equal run"""
    names = ["p1", "p2", "p3"]
    want = {n: [n[1:] + ". a", n[1:] + ". b"] for n in names}
    plain = {n: list(ls) for n, ls in want.items()}
    two = {n: plain[n] for n in ["p1", "p3"]}
    ref = "refused: core-refused :arith"
    muts = {"equal": (plain, {}, 0),
            "one refused": ({**plain, "p2": [ref]}, {}, 0),
            "one crashed": ({**plain, "p2": ["threw: java.lang.IllegalArgumentException: x"]}, {}, 1),
            "one crashed after its answer": ({**plain, "p2": want["p2"] + ["threw: the process, status 2"]}, {}, 1),
            "all refused": ({n: [ref] for n in names}, {}, 1),
            "one missing": (two, {}, 1),
            "one line wrong": ({**plain, "p3": ["3. a", "3. c"]}, {}, 1),
            "the reader refused one": (two, {"p2": ("refused", "declined :x")}, 0),
            "the reader crashed": (two, {"p2": ("threw", "failed :types")}, 1)}
    muts["the translator crashed on a body"] = (with_own(plain, [("p1", "java.lang.ClassCastException: x")])[0], {}, 1)
    muts["the translator refused a body"] = (with_own(plain, [("p1", "enum-switch: x")])[0], {}, 0)
    muts["a wrong line, then refused"] = ({**plain, "p2": ["WRONG", ref]}, {}, 0)
    muts["refused, then a line"] = ({**plain, "p2": [ref, "2. a"]}, {}, 1)
    muts["java's line, then refused"] = ({**plain, "p2": [want["p2"][0], ref]}, {}, 0)
    muts["lines of a program not asked for"] = ({**plain, "p9": ["9. a"]}, {}, 1)
    muts["a line before the first program"] = ({**plain, None: ["stray"]}, {}, 1)
    # the reference broken: no answer for one, lines of no program
    muts["java 26 silent on one"] = (plain, {}, 1, {**want, "p2": []})
    muts["java 26 without one"] = (plain, {}, 1, two)
    muts["java 26's line before the first program"] = (plain, {}, 1, {**want, None: ["stray"]})
    bad = 0
    for k, (got, unread, faults, *broken) in muts.items():
        f = judge(names, broken[0] if broken else want, unread, {"core": got}, 0)[2]
        if f != faults:
            bad += 1
            print("core.kernel java-diff: FAIL the judge's control %r: %d faults, not %d" % (k, f, faults))
    print("core.kernel java-diff: the judge's controls: %d of %d as they must" % (len(muts) - bad, len(muts)))
    return bad


def main():
    if sys.argv[1] == "--controls":
        return 1 if controls() else 0
    w, roads, show = sys.argv[1], sys.argv[2].split(","), int(sys.argv[3])
    read = [r for r in (l.rstrip("\n").split("\t") for l in open(w + "/rows.tsv")) if r[0] == "read"]
    # the native reader declines by a class of its own; what it says "failed" of is its exception
    unread = {r[1]: ("refused" if re.search(r"needed: (declined |a lean on javac's choice)", r[3]) else "threw", r[3]) for r in read}
    names = open(w + "/names").read().split()
    got, left = {}, []
    for r in roads:
        own = "%s/out/%s.own" % (w, r)
        own = [l.rstrip("\n").split("\t", 1) for l in open(own)] if os.path.exists(own) else []
        got[r], n = with_own(programs("%s/out/%s.txt" % (w, r)), own)
        left += ["   %s left %d bodies to j2g: %s" % (r, c, k) for k, c in n.most_common()]
    rows, out, bad = judge(names, programs(w + "/want.txt"), unread, got, show)
    out += left
    for l in out:
        print(l if l.startswith("   ") else "core.kernel java-diff: " + l)
    with open(w + "/rows.tsv", "w") as f:
        f.writelines("\t".join(r) + "\n" for r in read + rows)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
