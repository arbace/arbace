#!/usr/bin/env python3
"""The judge of bin/rust-front rust-diff: python3 -I judge.py WORK ROADS | --controls | --prune FILE.rs LOG | --run[1] EXE OUT | --smaller, --smallest (the shrinker's rounds).

Each case of WORK/NAME.rs on each road against rustc's -O0 output (WORK/NAME/D.out, where -O's, O.out, is the same: else the case has no
one right answer and is dropped). A verdict: equal; differs; missing (the case's lines are not all there: a crash, a time out, a
program the road has no executable of); refused (only what the front refuses by a name: a body of this case's module that is not its
own, whose case then ran on rustc's body, or the whole program; not counted as judged). A fault is differs or missing. An equal case
on the front's road may still rest on facts of rustc's record (a callee, a symbol, a layout, a vtable the front refused, a body of no case's module): counted apart, by
the program's `facts native` line, whose lack is a fault. What neither count says: std's bodies are mostly rustc's MIR here, and the link is
with rustc's std, so a name that we do not define and std does is found there. --controls:
the judge itself on two false roads, one with a case crashed, one that refuses every case, and on a log with facts of rustc's and one without its line.
"""
import os
import re
import subprocess
import sys
from collections import Counter


def cases(txt):
    """{seed: [family, lines, whole]} of a program's output; whole: the case's end was reached (another case or the end after it)."""
    out, cur = {}, None
    for l in txt.split("\n"):
        m = re.match(r"== (\d+) (\w+)$|== end$|ENDED ", l)
        if m:
            if cur:
                out[cur][2] = not l.startswith("ENDED")
            cur = m.group(1)
            if cur:
                out[cur] = [m.group(2), [], False]
        elif cur:
            out[cur][1].append(l)
    return out


def refusals(log, fallback):
    """{seed: [why]} of the bodies of the program's own that are not the front's, by build-run.log, or that its codegen refused, by the
    file codegen-fallback.txt (a body of no case's module: under "main")."""
    out = {}
    for l in log.split("\n"):
        m = re.match(r"record(?:-kept)? (.*)", l)
        if m and not re.search(r"\((core|alloc|std|hashbrown)'s body", l):
            c = re.search(r"\bc(\d+)::", l)
            out.setdefault(c.group(1) if c else "main", []).append(m.group(1))
    for l in fallback.split("\n"):
        if l:
            c = re.search(r"\bc(\d+)::", l)
            out.setdefault(c.group(1) if c else "main", []).append("codegen (" + l.split("\t")[-1] + ")")
    return out


def borrowed(log, main=()):
    """{kind: n} of what a program took from rustc's record: facts, by build-run.log's line `facts native vtables 6/7, ..` (None without the
    line), and MAIN, its bodies of no case's module."""
    m = re.search(r"^build-run: \w+: facts native ([^;\n]*)", log, re.M)
    return dict([(k, int(b) - int(a)) for k, a, b in re.findall(r"([\w-]+) (\d+)/(\d+)", m.group(1)) if a != b] + [("bodies", len(main))] * bool(main)) if m else None


def rests(rows, facts):
    """ROWS (NAME last) with a program's equal cases a fault where it has no line of its facts, and the line that tells the equal ones apart."""
    rows = [r[:2] + ("missing", "no line `facts native` in its build-run.log") + r[4:] if r[2] == "equal" and facts.get(r[-1]) is None else r for r in rows]
    eq = [facts[r[-1]] for r in rows if r[2] == "equal"]
    kinds = Counter()
    for n in {r[-1] for r in rows if r[2] == "equal"}:
        kinds.update(facts[n])
    own = sum(not f for f in eq)
    return rows, f"{own} equal with every fact ours, {len(eq) - own} in programs with some of rustc's" + (f" ({', '.join(f'{k} {v}' for k, v in sorted(kinds.items()))})" if kinds else "")


def verdicts(want, opt, got, ref):
    rows = []
    for c, (fam, lines, whole) in want.items():
        if not whole or c not in opt or opt[c][1] != lines:
            rows.append((c, fam, "dropped", "rustc's -O0 and -O differ"))
        elif c not in got or not got[c][2]:
            rows.append((c, fam, "missing", " / ".join(got[c][1][-2:]) if c in got else "not reached"))
        elif got[c][1] != lines:
            i = next((i for i, (a, b) in enumerate(zip(lines, got[c][1])) if a != b), min(len(lines), len(got[c][1])))
            at = lambda x: x[i] if i < len(x) else "(no line)"
            rows.append((c, fam, "differs", f"line {i + 1}: rustc {at(lines)!r}, ours {at(got[c][1])!r}"))
        elif c in ref:
            rows.append((c, fam, "refused", ref[c][0]))
        else:
            rows.append((c, fam, "equal", ""))
    return rows


def headless(src, want):
    """The cases of the program SRC that rustc's own output has no line `== N NAME` of (the case before ended without a newline): else they
    were judged within that case and counted nowhere (the 294's Bc3)."""
    return [(c, fam, "missing", "no header of its own in rustc's output") for c, fam in re.findall(r"^mod c(\d+) \{ // (\w+)", src, re.M) if c not in want]


def tell(road, rows):
    n = Counter(r[2] for r in rows)
    bad = n["differs"] + n["missing"]
    judged = n["equal"] + bad
    print(f"rust-diff: {road}: {judged} judged, {n['equal']} equal, {n['differs']} differ, {n['missing']} missing; {n['refused']} refused, {n['dropped']} dropped")
    if not judged:
        print(f"rust-diff: {road}: no case judged: a fault of the run")
    # a case dropped is judged by nobody: more than one in ten, and the run says too little (gen-seeds-1224; bin/lib/core/drop-floor.bash)
    few = n["dropped"] * 10 > len(rows)
    if few:
        print(f"rust-diff: {road}: {n['dropped']} of {len(rows)} cases dropped, more than one in ten: a fault of the run")
    return bad > 0 or judged == 0 or few


def read(p):
    return open(p, encoding="utf-8", errors="replace").read() if os.path.exists(p) else ""


FRONT = ("front", "clang", "clang2")  # the roads of the front's own IR


def judge(w, roads):
    st, out = 0, open(f"{w}/rows.tsv", "w")
    names = sorted((f[:-3] for f in os.listdir(w) if re.fullmatch(r"rd\d+\.rs", f)), key=lambda n: int(n[2:]))
    for road in roads:
        rows, whys, facts = [], Counter(), {}
        for n in names:
            d = f"{w}/{n}"
            ref = refusals(read(f"{d}/build-run.log"), read(f"{d}/{n}.codegen-fallback.txt")) if road in FRONT else {}
            main = ref.pop("main", [])
            facts[n] = borrowed(read(f"{d}/build-run.log"), main)
            for x in main:
                whys["of no case: " + x[:150]] += 1
            why = read(f"{d}/{road}.why").strip()
            if why:
                if re.match(r"run-built: \w+: (?:codegen )?refused \(", why):
                    whys["a whole program: " + why.split(": ", 2)[-1][:150]] += 1
                print(f"rust-diff: {road}: {n}: no executable: {why[:300]}")
            named = re.match(r"run-built: \w+: (?:codegen )?refused \(", why)  # the whole program, by a name: no case judged
            for c in ref.values():
                for x in c:
                    m = re.search(r"\((.*)\)$", x)
                    whys[re.sub(r"c\d+::|\d+", "N", m.group(1) if m else x)[:170]] += 1
            rows += [r + (n,) for r in headless(read(f"{w}/{n}.rs"), cases(read(f"{d}/D.out")))]
            rows += [r[:2] + ("refused", why) + (n,) if named and r[2] == "missing" else r + (n,) for r in verdicts(cases(read(f"{d}/D.out")), cases(read(f"{d}/O.out")), cases(read(f"{d}/{road}.out")), ref)]
        rows, rest = rests(rows, facts) if road in FRONT else (rows, None)
        for r in rows:
            out.write("\t".join((road, r[4], r[0], r[1], r[2], r[3])) + "\n")
            if r[2] in ("differs", "missing"):
                print(f"rust-diff: {road}: {r[4]} case {r[0]} ({r[1]}) {r[2]}: {r[3][:400]}")
        st |= tell(road, rows)
        if rest:
            print(f"rust-diff: {road}: {rest}")
        fam = Counter((r[1], r[2]) for r in rows)
        print("rust-diff: " + road + ": " + "; ".join(f"{f} " + " ".join(f"{v} {k}" for (g, k), v in sorted(fam.items()) if g == f) for f in sorted({r[1] for r in rows})))
        for x, k in whys.most_common(25):
            print(f"rust-diff: {road}: refused {k}: {x}")
    return int(st)


def controls():
    want = cases("== 1 a\nx\n== 2 b\ny\nz\n== end\n")
    a = [r[2] for r in verdicts(want, want, cases("== 1 a\nx\n== 2 b\ny\nz\nENDED -6\n"), {})]
    b = [r[2] for r in verdicts(want, want, want, {"1": ["w"], "2": ["w"]})]
    c = [r[2] for r in verdicts(want, want, cases("== 1 a\nx\n== 2 b\ny\nq\n== end\n"), {"2": ["w"]})]
    fact = "build-run: rd1: facts native callees 3/3, vtables %s; core's bodies from the pack 4\n"
    f = {"rd1": borrowed(fact % "2/2"), "rd2": borrowed(fact % "0/2"), "rd4": borrowed(fact % "2/2", ["main"]), "rd3": borrowed("run-built: rd3: ready\n")}
    f, said = rests([("1", "a", "equal", "", n) for n in f], f)
    f = [r[2] for r in f] == ["equal", "equal", "equal", "missing"] and said == "1 equal with every fact ours, 2 in programs with some of rustc's (bodies 1, vtables 2)"
    sys.stdout = open(os.devnull, "w")
    t = (tell("x", [("1", "a", v, "") for v in a]), tell("x", [("1", "a", v, "") for v in b]), tell("x", [("1", "a", "equal", "")]), tell("x", [("1", "a", "equal", "")] * 8 + [("1", "a", "dropped", "")]))
    sys.stdout = sys.__stdout__
    h = [r[0] for r in headless("mod c1 { // a\n}\nmod c2 { // b\n}\n", cases("== 1 a\nx== 2 b\ny\n== end\n"))]
    ok = h == ["2"] and a == ["equal", "missing"] and b == ["refused", "refused"] and c == ["equal", "differs"] and t == (True, True, False, True) and f
    print("rust-diff: the judge's controls: a crash is a fault, a wrong line of a refused case too, a road of refusals alone fails the run, and so does one case in nine dropped; facts of rustc's are told apart, a log without its facts is a fault, and so is a case without a header of its own" if ok else f"rust-diff: THE JUDGE'S CONTROLS FAILED {a} {b} {c} {t}")
    return 0 if ok else 1


def prune(f, log):
    """Drops the cases rustc's errors name from the program FILE; prints SEED and the error."""
    lines, where, c = open(f).read().split("\n"), {}, None
    for i, l in enumerate(lines, 1):
        m = re.match(r"mod c(\d+) ", l)
        c = m.group(1) if m else None if re.match(r"fn main|#\[unsafe\(no_mangle\)\]", l) else c
        where[i] = c
    bad = {}
    for l in read(log).split("\n"):
        m = re.match(r"\S+\.rs:(\d+):\d+: (error.*)", l)
        if m and where.get(int(m.group(1))):
            bad.setdefault(where[int(m.group(1))], m.group(2)[:200])
    if not bad:
        return 1
    txt = "\n".join(l for i, l in enumerate(lines, 1) if where[i] not in bad)
    for s, e in bad.items():
        txt = re.sub(rf"(?m)^    eq\({s}, .*\n", "", txt)  # a bare program's
        txt = re.sub(rf"\({s}, \"\w+\", c{s}::run\)(, )?", "", txt)
        print(f"{s}\t{e}")
    k = len(re.findall(r"^mod c\d+ ", txt, re.M))
    txt = re.sub(r"fn\(\)\); \d+\]", f"fn()); {k}]", txt).replace(", ];", "];")
    open(f, "w").write(txt)
    return 0


def smaller(best, w, at):
    """Up to twelve programs WORK/rdN.rs, each BEST without a run of its lines: from the place and at the length AT says; 1 when done."""
    lines, st = open(best).read().split("\n"), open(at).read().split()
    lo = next(i for i, l in enumerate(lines) if re.match(r"mod c\d+ ", l)) + 1
    n = len(lines) - lo
    pos, size = (0, max(1, n // 4)) if len(st) < 2 else (int(st[0]), int(st[1]))
    out = 0
    while out < 12:
        if pos >= n:
            if size == 1:
                break
            pos, size = 0, max(1, size // 2)
        out += 1
        open(f"{w}/rd{out}.rs", "w").write("\n".join(lines[:lo + pos] + lines[lo + pos + size:]))
        open(f"{w}/rd{out}.next", "w").write(f"{pos} {size}")
        pos += size
    open(at, "w").write(f"{pos} {size}")
    return 0 if out else 1


def smallest(w, best, at, what):
    """BEST the smallest of the round's programs with a fault still (WHAT, a text its verdict must hold), and the next round from its place."""
    ok = []
    for f in os.listdir(w):
        if re.fullmatch(r"rd\d+\.rs", f):
            d = f"{w}/{f[:-3]}"
            why = read(f"{d}/k2.why").strip()
            v = [(r[2], r[3]) for r in verdicts(cases(read(f"{d}/D.out")), cases(read(f"{d}/O.out")), cases(read(f"{d}/k2.out")), {})]
            if any(k in ("differs", "missing") and (what in x or what in why) and (what or not why) for k, x in v):
                ok.append((len(open(f"{d}.rs").read()), d))
    if ok:
        d = min(ok)[1]
        open(best, "w").write(open(f"{d}.rs").read())
        open(at, "w").write(read(f"{d}.next"))
    return 0


def run1(exe, out):
    """A bare program's output into OUT, a line ENDED STATUS after it where its status is not 0."""
    p = subprocess.run([exe], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=60)
    open(out, "wb").write(p.stdout + (f"\nENDED {p.returncode}\n".encode() if p.returncode else b""))
    return 0


def run(exe, out):
    """The program's output into OUT; where it ends before its end, a line ENDED STATUS and the rest from the case after."""
    txt, at = "", []
    while True:
        try:
            p = subprocess.run([exe] + at, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=60)
            o, st = p.stdout, p.returncode
        except subprocess.TimeoutExpired as e:
            o, st = (e.stdout or b"")[:1 << 20], "timeout"
        o = o.decode("utf-8", "replace")
        txt += o
        seen = re.findall(r"^== (\d+) ", o, re.M)
        if o.endswith("== end\n") and st == 0:
            break
        txt += f"\nENDED {st}\n"
        if not seen:
            break
        at = [str(int(seen[-1]) + 1)]
    open(out, "w").write(txt)
    return 0


if __name__ == "__main__":
    a = sys.argv[1:]
    sys.exit(controls() if a == ["--controls"] else smaller(*a[1:]) if a[0] == "--smaller" else smallest(*a[1:]) if a[0] == "--smallest" else run1(*a[1:]) if a[0] == "--run1" else prune(a[1], a[2]) if a[0] == "--prune" else run(a[1], a[2]) if a[0] == "--run" else judge(a[0], a[1].split(",")))
