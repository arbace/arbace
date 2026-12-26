#!/usr/bin/env python3
"""The runs of bin/lib/core/go-diff (doc/core/SPEC.md §28.13), which gives the environment (ROOT, WORK, EXE, GO, SERVE).

diff.py run [--seeds LO-HI] [--bundle N] [--roads R,...] [--jobs N]      random programs over the roads, against Go's toolchain
diff.py shrink SEED ROAD [--steps N]                                      a program of a road's difference made small
diff.py sample                                                            the committed program, its forms and answer, written again
diff.py files DIR [--roads R,...]                                         DIR's Go files (package main) in place of the generator's
"""
import concurrent.futures as cf
import os
import re
import shutil
import subprocess
import sys
import time

ROOT, WORK, EXE, GO = (os.environ[k] for k in ("ROOT", "WORK", "EXE", "GO"))
GEN = ROOT + "/test/core/godiff/gen.py"
ENV = dict(os.environ, CGO_ENABLED="0", GOTOOLCHAIN="local", GOFLAGS="-mod=mod", GOPROXY="off", GOENV="off")
AVOID = os.environ.get("GODIFF_AVOID", "")
FOCUS = os.environ.get("GODIFF_FOCUS", "")
MUTANT = os.environ.get("GODIFF_MUTANT", "")  # the judge's own controls (doc/core/SPEC.md §28.13): a run with one must fail
T0 = time.time()


def say(*a):
    print("[%4d s]" % (time.time() - T0), *a, flush=True)


def sh(cmd, out=None, err=None, limit=600, env=None):
    with open(out or os.devnull, "wb") as o, open(err or os.devnull, "wb") as e:
        p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, stdout=o, stderr=e, env=env or ENV, start_new_session=True)
        try:
            return p.wait(limit)
        except subprocess.TimeoutExpired:
            os.killpg(p.pid, 9)
            p.wait()
            return "limit"


class Tools:
    """test/core/godiff/serve.ae, started at the first command"""

    def __init__(self):
        self.p = None

    def cmd(self, *a):
        if not self.p:
            self.log = open(WORK + "/serve.err", "wb")
            self.p = subprocess.Popen([EXE, ROOT + "/test/core/godiff/serve.ae"], cwd=ROOT, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=self.log,
                                      env=dict(ENV, ARBACE_PATH=ROOT, GOMEMLIMIT=os.environ.get("GOMEMLIMIT", "3GiB")))
            self.wait()
        self.p.stdin.write(("\t".join(a) + "\n").encode())
        self.p.stdin.flush()
        return self.wait()

    def wait(self):
        ls = []
        for l in self.p.stdout:
            l = l.decode("latin1").rstrip("\n")
            if l.startswith("== "):
                return l[3:], ls
            ls.append(l)
        raise SystemExit("go-diff: the tools' process ended (%s/serve.err)" % WORK)

    def close(self):
        if self.p:
            self.p.stdin.close()
            self.p.wait()


TOOLS = Tools()


def parts(path):
    """a run's output by program: {seed: [line ...]} (a line of no tag belongs to the one before); None's lines, when there are
    any, come before the first tag and belong to no program: a fault of whoever wrote them (strays)"""
    res, cur = {}, None
    if not os.path.exists(path):
        return res
    with open(path, "rb") as f:
        t = f.read()
        for l in t[:-1 if t.endswith(b"\n") else len(t)].split(b"\n") if t else []:
            m = re.match(rb"(\d+)(?:\.\d+)?(?: |$)", l)
            if m and (cur is None or m.group(1) == cur or b"." in l[:len(m.group(1)) + 1] or l.endswith(b" done") or b" panic" in l):
                cur = m.group(1)
            res.setdefault(cur, []).append(l)
    return {int(k) if k else None: v for k, v in res.items()}


def strays(got, want):
    """what of a run's output (parts') belongs to no program of the file: a text, or None"""
    n = ["%d lines before the first program's: %s" % (len(got[None]), got[None][0].decode("latin1")[:150])] if None in got else []
    n += ["lines of a program %d the file has not: %s" % (s, got[s][0].decode("latin1")[:150]) for s in got if s is not None and s not in want]
    return "; ".join(n) or None


def errs(path):
    """a run's standard error: the program's own lines, then the panic's or the fatal error's first line (the class); the
    goroutines' traces and gc's `exit status` are each runtime's own"""
    res = []
    for l in open(path, encoding="latin1").read().split("\n") if os.path.exists(path) else []:
        if re.match(r"goroutine \d+ |\[signal |exit status ", l):
            break
        if l:
            res.append(re.sub(r"0x[0-9a-f]+", "0x?", l))
        if re.match(r"panic: |fatal error: ", l):
            break
    return res


def gc(src, exe, *flags):
    """built by Go's toolchain at its pin: None, or the first errors"""
    p = subprocess.run([GO, "build", *flags, "-o", exe, src], env=ENV, capture_output=True, stdin=subprocess.DEVNULL)
    return None if p.returncode == 0 else p.stderr.decode("latin1")


def reference(d, i, whole=False):
    """the toolchain's answer, optimized and not, the same: WORK/want/ID.out; or why not. WHOLE: a file given, any program; its
    status and standard error are kept beside it (.st, .err)"""
    src, w = "%s/src/%s.go" % (d, i), "%s/want/%s" % (d, i)
    e = gc(src, w + ".exe")
    if e:
        return "gc: " + e[:400]
    st = sh([w + ".exe"], w + ".out", w + ".err", 60)
    if st == "limit" or st != 0 and not whole:
        return "gc: status %s: %s" % (st, open(w + ".err", encoding="latin1").read(200))
    e = gc(src, w + ".N.exe", "-gcflags=-N -l")
    sn = sh([w + ".N.exe"], w + ".N.out", w + ".N.err", 60) if not e else e
    if sn != st or errs(w + ".N.err") != errs(w + ".err") or open(w + ".N.out", "rb").read() != open(w + ".out", "rb").read():
        return "gc -N -l differs (%s)" % sn
    if whole:
        open(w + ".st", "w").write(str(st))
    else:
        n = strays(parts(w + ".out"), parts(w + ".out"))
        if n:
            return "gc: " + n
    for x in (".exe", ".N.exe", ".N.out", ".N.err") + (() if whole else (".err",)):
        os.path.exists(w + x) and os.remove(w + x)
    return None


def read(d, ids, mode="read"):
    """the forms: {id: error or None}"""
    f = "%s/%s" % (d, "forms" if mode == "read" else "lines")
    shutil.rmtree(f, True)
    shutil.rmtree(f + ".print", True)
    with open(f + ".list", "w") as o:
        o.writelines(i + ".go\n" for i in ids)
    with open(f + ".spec", "w") as o:
        o.write('{:name "d" :dumps "%s.d" :tsv "%s.d.tsv" :loads [{:goroot "%s" :goos "linux" :goarch "amd64" :mode :files :cwd "%s/src" :args-file "%s.list"}]}\n'
                % (f, f, os.path.dirname(os.path.dirname(GO)), d, f))
    if os.path.exists(f + ".tsv"):
        os.remove(f + ".tsv")
    r, ls = TOOLS.cmd(mode, f + ".spec", f, f + ".tsv", f + ".edn")
    if r != "done":
        return {i: "read: " + r for i in ids}
    res = {i: "read: no row" for i in ids}
    for l in open(f + ".tsv", encoding="latin1"):
        c = l.rstrip("\n").split("\t")
        if len(c) > 1 and c[1].endswith(".go"):
            res[c[1][:-3]] = None if c[0] == "ok" else "read: " + " ".join(c[6:])[:300]
    for l in ls:
        m = re.match(r"(BAD|FAIL) \S*?/(\S+?)\.(?:go\.)?edn (.*)", l)
        if m and m.group(2) in res:
            res[m.group(2)] = "read: " + l[:300]
    return res


def pkg(d, i):
    return "%s/forms/go/test/%s.ae" % (d, i)


def lower(d, ids):
    with open(d + "/lower.in", "w") as o:
        o.writelines("%s\t%s/forms\t%s\t%s/unit/%s.core\n" % (i, d, pkg(d, i), d, i) for i in ids)
    os.makedirs(d + "/unit", exist_ok=True)
    r, _ = TOOLS.cmd("lower", d + "/lower.in", d + "/lower.tsv")
    if r != "done":
        return {i: "lower: " + r for i in ids}
    res = {}
    for l in open(d + "/lower.tsv", encoding="latin1"):
        c = l.rstrip("\n").split("\t")
        res[c[0]] = None if c[1] != "-" else "lower: %s %s" % (c[2], c[3][:300])
    return res


def road(d, i, r, past=None):
    """road R's run of ID (the programs past a seed alone): its output's path, status and what it says of itself"""
    o = "%s/out/%s/%s%s" % (d, r, i, "" if past is None else ".%d" % past)
    args = [] if past is None else [str(past)]
    os.makedirs(os.path.dirname(o), exist_ok=True)
    env = dict(ENV, ARBACE_PATH=ROOT, GOMEMLIMIT=os.environ.get("GOI_GOMEMLIMIT", "1500MiB"))
    if r in ("goi", "core"):
        ns = "go.test." + i
        if r == "goi":
            st = sh([EXE, "-m", "arbace.go.run", d + "/forms", ns] + args, o + ".out", o + ".err", 900, env)
        else:
            if os.path.exists(o + ".log"):
                os.remove(o + ".log")
            env["CORE_GO_LOG"] = o + ".log"
            st = sh([EXE, "-m", "arbace.kernel.corego", d + "/forms", ns, "%s/unit/%s.core" % (d, i)] + args, o + ".out", o + ".err", 900, env)
    else:  # print, lines: the forms printed back, built by the toolchain
        f = "%s/%s.print" % (d, "forms" if r == "print" else "lines")
        src = [os.path.join(a, x) for a, _, xs in os.walk(f) for x in xs if x == i + ".go"]
        if not src:
            return o, "not printed", ""
        e = gc(src[0], o + ".exe")
        if e:
            return o, "no build", e[:600]
        st = sh([o + ".exe"] + args, o + ".out", o + ".err", 60)
        os.remove(o + ".exe")
    if MUTANT and r == "goi" and past is None:
        t = open(o + ".out", "rb").read()
        if MUTANT in ("crash", "cut"):  # a run cut short, that ends with status 2 or as if nothing were wrong
            open(o + ".out", "wb").write(t[:len(t) // 2])
            st = 2 if MUTANT == "crash" else st
        elif MUTANT == "stray":  # a line before the first program's
            open(o + ".out", "wb").write(b"a line of no program\n" + t)
        elif MUTANT == "stderr":  # another panic than the program's
            e = open(o + ".err", encoding="latin1").read()
            open(o + ".err", "w", encoding="latin1").write("panic: a mutant's\n" + e)
        elif MUTANT == "status":
            st = 7
    return o, st, open(o + ".err", encoding="latin1").read(600)


# what a road may answer with instead of a program's output: a refusal by a class of its own. All else that is no output (a thrown
# tool, a status, a missing row) is a fault. LOWER: arbace.kernel.go's :core/go classes, and not its "lower" (it threw) or
# "not-checked" (goi's checker refused what Go's compiler takes); CORE: corego's, and not its "build" (goi's builder refused a tree)
FAULTS = {"lower", "not-checked", "build", "no-log", "threw", "-"}


def refusals(o, seeds, r, i, V):
    """what the evaluator logged at o: each function it left to goi against its program (a file's: every one of SEEDS)"""
    logs = open(o + ".log", encoding="latin1").read().split("\n") if os.path.exists(o + ".log") else []
    for l in logs:
        c = l.split(" ")
        if c[0] == "goi" and not l.rstrip().endswith("var-init -"):
            m = re.match(r"goi (?:var )?(?:p(\d+)_\w*|\S+)", l)
            k = c[4] if c[1] == "var" and len(c) > 4 else c[3] if len(c) > 3 else "-"
            for s in [int(m.group(1))] if m.group(1) and seeds != [i] else seeds:
                V[(r, s)] = ("fault" if k in FAULTS else "refused", "%s: %s" % (k, l[4:220]))
    return any(l.startswith("core ") for l in logs)


def whole(d, i, r, V):
    """a file given: its run's whole standard output, its status and its standard error's class (errs)"""
    w = "%s/want/%s" % (d, i)
    o, st, err = road(d, i, r)
    if r == "core" and not refusals(o, [i], r, i, V):
        V[(r, i)] = ("fault", "the evaluator logged no function: status %s %s" % (st, err[:300]))
    if (r, i) in V:
        return
    a, b = (open(x, "rb").read() if os.path.exists(x) else b"" for x in (w + ".out", o + ".out"))
    n = []
    if a != b:
        x, y = a.split(b"\n"), b.split(b"\n")
        k = [k for k in range(max(len(x), len(y))) if x[k:k + 1] != y[k:k + 1]]
        n.append("output: %d lines differ, the first %d: want %s | got %s" % (len(k), k[0] + 1, *((t[k[0]:k[0] + 1] or [b"(end)"])[0].decode("latin1")[:150] for t in (x, y))))
    if open(w + ".st").read() != str(st):
        n.append("status: want %s | got %s" % (open(w + ".st").read(), st))
    if errs(w + ".err") != errs(o + ".err"):
        n.append("stderr: want %s | got %s" % (errs(w + ".err")[-3:], errs(o + ".err")[-3:]))
    V[(r, i)] = ("differs", "; ".join(n)) if n else ("equal", "")


def compare(d, i, r, V):
    """V gets (road, seed) -> (kind, detail) for each program of ID, and (road, "ID's strays") for lines of no program"""
    want = parts("%s/want/%s.out" % (d, i))
    past, seen, end = None, {}, None
    for _ in range(12):
        o, st, err = road(d, i, r, past)
        got = parts(o + ".out")
        n = strays(got, want)
        if n:
            V[(r, "%s's strays" % i)] = ("stray", n)
            got = {s: ls for s, ls in got.items() if s in want}
        seen.update(got)
        if r == "core" and not refusals(o, list(want), r, i, V):
            end = end or (None, "the evaluator logged no function: status %s %s" % (st, err[:300]))
        if st == 0:
            break
        why = "status %s: %s" % (st, err.replace("\n", " ")[:400])
        if not got:
            end = (None, why)
            break
        # the program the run ended in: a fault; the ones after it judged by a run of their own
        past = list(got)[-1]
        V[(r, past)] = ("crash", why)
        if past == list(want)[-1]:
            break
    for s in want:
        a, b = want[s], seen.get(s)
        if V.get((r, s), ("",))[0] in ("crash", "fault"):
            continue
        if b is None:
            V[(r, s)] = ("missing", end[1] if end else "no line of it")
        elif a != b:
            n = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            V[(r, s)] = ("differs", "want %s | got %s" % tuple((x[n:n + 1] or [b"(end)"])[0].decode("latin1")[:150] for x in (a, b)))
        elif (r, s) not in V:
            V[(r, s)] = ("equal", "")


def opt(a, name, default):
    if name in a:
        k = a.index(name)
        v = a[k + 1]
        del a[k:k + 2]
        return v
    return default


def fresh(d):
    shutil.rmtree(d, True)
    for x in ("src", "want", "out"):
        os.makedirs("%s/%s" % (d, x))


def gen(d, i, lo, hi, drop=()):
    subprocess.run([sys.executable, "-I", GEN, "--out", "%s/src/%s.go" % (d, i), "--drop", ",".join(map(str, drop)), "--features", d + "/features.tsv", "--avoid", AVOID, "--focus", FOCUS, "%d-%d" % (lo, hi)], check=True)


def run(a):
    seeds, bundle, jobs = opt(a, "--seeds", "1-100"), int(opt(a, "--bundle", "25")), int(opt(a, "--jobs", "2"))
    roads = opt(a, "--roads", "goi,core,print,lines").split(",")
    lo, hi = map(int, seeds.split("-"))
    d = WORK + "/run"
    fresh(d)
    V = {}
    spans = {}
    for s in range(lo, hi + 1, bundle):
        spans["b%d_%d" % (s, min(s + bundle - 1, hi))] = (s, min(s + bundle - 1, hi))
    for i, (x, y) in spans.items():
        gen(d, i, x, y)
    with cf.ThreadPoolExecutor(4) as ex:
        for i, e in zip(list(spans), ex.map(lambda i: reference(d, i), list(spans))):
            if e:
                V[("gc", i)] = ("generator", e)
                del spans[i]
    say("%d programs in %d files built and run by Go's toolchain" % (sum(y - x + 1 for x, y in spans.values()), len(spans)))
    execute(d, spans, roads, jobs, V, [s for x, y in spans.values() for s in range(x, y + 1)])


def execute(d, spans, roads, jobs, V, seeds):
    """the files of spans (ID -> (LO, HI), or None: a file given, one program, ID its seed) over the roads; V: (road, seed) ->
    (kind, detail)"""
    ids = list(spans)

    def step(ids, f, rs, kind):
        """f over the files; a file it refuses: each program of it alone, the refused ones out of their file and (kind) recorded"""
        r = f(d, ids)
        for i in [i for i in ids if r.get(i)]:
            if spans[i] is None:
                ids = [x for x in ids if x != i]
                for x in rs:
                    V[(x, i)] = kind(r[i])
                continue
            lo, hi = spans[i]
            one = {"one%d" % s: s for s in range(lo, hi + 1)}
            sub, q = d + ".one", {}
            if lo != hi:
                fresh(sub)
                for o, s in one.items():
                    gen(sub, o, s, s)
                q = read(sub, list(one))
                if f is lower:
                    q.update(lower(sub, [o for o in one if not q[o]]))
            drop = [s for o, s in one.items() if q.get(o)]
            for s in drop:
                for x in rs:
                    V[(x, s)] = kind(q["one%d" % s])
            left = len(one) > len(drop) > 0
            if left:
                gen(d, i, lo, hi, drop)
                left = not (reference(d, i) or again(i) or (f is lower and lower(d, [i]).get(i)))
            if not left:
                ids = [x for x in ids if x != i]
                for s in [s for s in range(lo, hi + 1) if s not in drop]:
                    for x in rs:
                        V[(x, s)] = kind(r[i])
        return ids

    def again(i):
        """one file's forms read again beside the others'"""
        t = d + ".again"
        fresh(t)
        shutil.copy("%s/src/%s.go" % (d, i), t + "/src/")
        e = read(t, [i]).get(i)
        if not e:
            for x in ("forms", "forms.print"):
                shutil.copytree(t + "/" + x, d + "/" + x, dirs_exist_ok=True)
        return e

    ids = step(ids, read, roads, lambda e: ("fault", e))
    say("read into forms: %d files" % len(ids))
    core = ids
    if "core" in roads:
        core = step(ids, lower, ["core"], lambda e: ("fault" if e.split(" ")[1] in FAULTS or not e.startswith("lower: ") else "refused", e))
        say("lowered: %d files" % len(core))
    if "lines" in roads:
        for i, e in read(d, ids, "lines").items():
            if e:
                for s in [i] if spans[i] is None else parts("%s/want/%s.out" % (d, i)):
                    V[("lines", s)] = ("fault", e)
        say("read in mode :lines")
    TOOLS.close()
    TOOLS.p = None
    with cf.ThreadPoolExecutor(jobs) as ex:
        list(ex.map(lambda x: (compare if spans[x[0]] else whole)(d, x[0], x[1], V), [(i, r) for i in ids for r in roads if r != "core" or i in core]))
    if MUTANT == "refuse":  # the judge's mutant: a road whose every row is a refusal
        for s in seeds:
            V[("goi", s)] = ("refused", "mutant: every row")
    for r in roads:
        for s in seeds:
            V.setdefault((r, s), ("missing", "no row"))
    with open(WORK + "/rows.tsv", "w") as f:
        for (r, s), (k, t) in sorted(V.items(), key=str):
            f.write("%s\t%s\t%s\t%s\n" % (r, s, k, t.replace("\t", " ").replace("\n", " ")))
    bad = [(r, s, k, t) for (r, s), (k, t) in V.items() if k not in ("equal", "refused")]
    for x in sorted(bad, key=str):
        print("   %s %s %s: %s" % x)
    cls = {}
    for (r, s), (k, t) in V.items():
        if k == "refused":
            cls.setdefault((r, t.split(" ")[1] if t.startswith("lower: ") else t.split(":")[0]), []).append((s, t))
    for k, v in sorted(cls.items(), key=lambda t: -len(t[1])):
        print("   refused %s %s: %d (%s: %s)" % (k[0], k[1], len(v), v[0][0], v[0][1][:200]))
    none = []
    for r in roads:
        n = {}
        for (x, s), (k, _) in V.items():
            if x == r:
                n[k] = n.get(k, 0) + 1
        judged = n.get("equal", 0) + n.get("differs", 0)
        if not judged:
            none.append(r)
        say("%-5s judged %d of %d programs: %s%s" % (r, judged, len(seeds), ", ".join("%d %s" % (v, k) for k, v in sorted(n.items())), "" if judged else " -- FAIL: a road that judged none"))
    raise SystemExit(1 if bad or none else 0)


def files(a):
    roads = opt(a, "--roads", "goi,core,print,lines").split(",")
    d = WORK + "/files"
    fresh(d)
    V, spans, seeds = {}, {}, []
    for f in sorted(os.listdir(a[0])):
        if f.endswith(".go"):
            shutil.copy(a[0] + "/" + f, d + "/src/")
            i = f[:-3]
            e = reference(d, i, True)
            if e:
                V[("gc", i)] = ("generator", e)
            else:
                spans[i] = None
                seeds.append(i)
    execute(d, spans, roads, 2, V, seeds)


# ------------------------------------------------------------------------------------------------------------ shrinking
def blocks(ls):
    """the ranges of lines [a, b) that a statement or a declaration takes: a line, or a brace's block to its close"""
    st, res = [], []
    for k, l in enumerate(ls):
        s = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])+\'', "", l).strip()
        o, c = s.count("{"), s.count("}")
        if s.startswith("}") and st:
            a = st.pop()
            if s.endswith("{") and o:
                st.append(a)
            else:
                res.append((a, k + 1))
        elif o > c and s.endswith("{"):
            st.append(k)
        else:
            res.append((k, k + 1))
    return res


def cands(ls):
    """smaller programs: a statement left out, runs of statements, a block's body in its place, an expression made simpler"""
    bs = blocks(ls)
    res = []
    for a, b in bs:
        res.append(ls[:a] + ls[b:])
        if b - a > 2 and not ls[a].startswith(("func", "type")):
            res.append(ls[:a] + ls[a + 1:b - 1] + ls[b:])
    n = len(ls)
    w = n // 2
    while w > 1:
        for a in range(0, n, w):
            res.append(ls[:a] + ls[a + w:])
        w //= 2
    for k, l in enumerate(ls):
        for m in re.finditer(r"\(", l):  # f(x, y), (x): x
            dd, q, cs = 0, m.start(), []
            for j in range(m.start(), len(l)):
                if l[j] in "([{":
                    dd += 1
                elif l[j] in ")]}":
                    dd -= 1
                    if dd == 0:
                        cs.append(l[q + 1:j])
                        break
                elif l[j] == "," and dd == 1:
                    cs.append(l[q + 1:j])
                    q = j
            else:
                continue
            b = re.search(r"[\w.\]\[]*$", l[:m.start()]).start()
            if len(l) < 400 or m.start() < 200:
                for c in cs[:4]:
                    if c.strip():
                        res.append(ls[:k] + [l[:b] + c.strip() + l[j + 1:]] + ls[k + 1:])
                if len(cs) > 1:
                    for x in range(len(cs)):
                        res.append(ls[:k] + [l[:m.start() + 1] + ",".join(cs[:x] + cs[x + 1:]) + l[j:]] + ls[k + 1:])
        for op in (" + ", " - ", " * ", " && ", " || ", " & ", " | ", " ^ ", " % ", " == ", ", "):
            for m in re.finditer(re.escape(op), l):
                res.append(ls[:k] + [l[:m.start()]] + ls[k + 1:])
    seen, out = set(), []
    for c in sorted(res, key=lambda c: sum(map(len, c))):
        t = "\n".join(c)
        if t not in seen:
            seen.add(t)
            out.append(c)
    return out


def removed(ls, c):
    """the lines of ls that c leaves out, or None when c changes a line"""
    j, gone = 0, set()
    for k, l in enumerate(ls):
        if j < len(c) and c[j] == l:
            j += 1
        else:
            gone.add(k)
    return gone if j == len(c) else None


def shrink(a):
    steps, most = int(opt(a, "--steps", "14")), int(opt(a, "--most", "150"))
    what, r = a[0], a[1]
    d = WORK + "/shrink"
    fresh(d)
    if what.isdigit():
        gen(d, "x", int(what), int(what))
        s = open(d + "/src/x.go").read()
        pre, body = s.split("\n// program %s\n" % what)
        body = body[:body.index("\nfunc main() {")]
        name = "p%s_" % what
    else:
        raise SystemExit("shrink: a seed")
    ls = [l for l in body.split("\n") if l.strip()]

    def trial(cs):
        """the candidates that still differ, all in one file: each its names and tags renamed"""
        good = list(range(len(cs)))
        for _ in range(12):
            t, at = pre + "\n", []
            for k in good:
                x = "\n".join(cs[k]).replace(name, "p%d_" % (k + 1)).replace('"%s.' % what, '"%d.' % (k + 1))
                at.append((t.count("\n"), k))
                t += x + "\n"
            t += "func main() {\n%s}\n" % "".join('\trun(%d, p%d_main)\n' % (k + 1, k + 1) for k in good)
            open(d + "/src/c.go", "w").write(t)
            e = gc(d + "/src/c.go", d + "/c.exe", "-gcflags=-e")
            if not e:
                break
            bad = set()
            for m in re.finditer(r"c\.go:(\d+):", e):
                n = int(m.group(1))
                ks = [k for q, k in at if q < n]
                if ks:
                    bad.add(ks[-1])
            if not bad:
                return []
            good = [k for k in good if k not in bad]
            if not good:
                return []
        if reference(d, "c"):
            # a program that does not end or differs by itself: halves
            if len(cs) == 1:
                return []
            h = len(cs) // 2
            return trial(cs[:h]) or trial(cs[h:])
        want = parts(d + "/want/c.out")
        e = read(d, ["c"], "read").get("c")
        if e:
            return ([cs[good[0]]] if len(good) == 1 else trial([cs[k] for k in good[:len(good) // 2]]) or trial([cs[k] for k in good[len(good) // 2:]])) if r == "read" else []
        if r == "read":
            return []
        if r == "core" or r == "lower":
            e = lower(d, ["c"]).get("c")
            if e:
                return ([cs[good[0]]] if len(good) == 1 else trial([cs[k] for k in good[:len(good) // 2]]) or trial([cs[k] for k in good[len(good) // 2:]])) if r == "lower" else []
            if r == "lower":
                return []
        if r == "lines":
            read(d, ["c"], "lines")
        o, st, err = road(d, "c", r)
        got = parts(o + ".out")
        res = []
        for k in good:
            g = got.get(k + 1)
            if g is None and st != 0 and len(good) > 1:
                continue
            if g != want.get(k + 1):
                res.append(cs[k])
        return res

    if not trial([ls]):
        raise SystemExit("shrink: %s does not differ on %s" % (what, r))
    for step in range(steps):
        cs = cands(ls)
        got, k = [], 0
        while k < len(cs) and not got:
            got = trial(cs[k:k + most])
            k += most
        if not got:
            break
        # the cuts that keep the difference, together: all of them, the first half, the first quarter, ...; else the smallest alone
        cut = [c for c in (removed(ls, c) for c in sorted(got, key=lambda c: sum(map(len, c)))) if c]
        sets = []
        while len(cut) > 1:
            gone = set().union(*cut)
            sets.append([l for k, l in enumerate(ls) if k not in gone])
            cut = cut[:len(cut) // 2]
        ls = min(got + (trial(sets) if sets else []), key=lambda c: sum(map(len, c)))
        say("step %d: %d lines, %d bytes" % (step, len(ls), sum(map(len, ls))))
        open(WORK + "/small-%s.go" % what, "w").write(pre + "\n" + "\n".join(ls) + '\nfunc main() { run(%s, p%s_main) }\n' % (what, what))
    TOOLS.close()
    print("\n".join(ls))


def sample(a):
    """test/core/kernel/go_diff_sample, or the sample named, written again: its forms and the answer Go's own toolchain gives its Go file"""
    d, i = WORK + "/sample", a[0] if a else "go_diff_sample"
    if not re.fullmatch(r"go_\w+_sample", i):
        raise SystemExit("sample: no sample of test/core/kernel: " + i)
    t = "%s/test/core/kernel/%s" % (ROOT, i)
    fresh(d)
    shutil.copy("%s/%s.go" % (t, i), d + "/src")
    e = reference(d, i, True) or read(d, [i])[i]
    TOOLS.close()
    if e or open("%s/want/%s.st" % (d, i)).read() != "0":
        raise SystemExit("sample: %s" % (e or "a status not 0"))
    shutil.copy("%s/want/%s.out" % (d, i), t)
    shutil.rmtree(t + "/forms", True)
    os.makedirs(t + "/forms/go/test")
    shutil.copy("%s/forms/go/test/%s.ae" % (d, i), t + "/forms/go/test")
    shutil.copytree("%s/forms/go/test/%s" % (d, i), t + "/forms/go/test/" + i)
    say(i, "written: %d lines of output" % len(open("%s/%s.out" % (t, i), encoding="latin1").readlines()))


{"run": run, "sample": sample, "shrink": shrink, "files": files}[sys.argv[1]](sys.argv[2:])
