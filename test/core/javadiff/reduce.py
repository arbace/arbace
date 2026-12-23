#!/usr/bin/env python3
"""A Java program a road runs wrong or refuses, made smaller (doc/core/SPEC.md §24, "Random Java programs over the roads").

Usage: python3 -I reduce.py DIR/NAME/Main.java ROAD PATTERN OUT.java [--batch N] [--rounds N]

The program is one gen.py prints (a statement a line); PATTERN a regular expression its row of bin/core-kernel java-diff --dir (ROAD NAME
VERDICT DETAIL) must match, as "differs", "threw" or "refused.*immutable". Each round makes N smaller texts (a statement, a member or a block
gone, a block unwrapped, a parenthesized part made a literal or its own operand), a package each, in one run: javac drops those that are no
program, java 26 gives each its answer again, and those that still match are kept, their cuts together when that matches too. A road
that builds (j2g, emit) builds once a round. The work is under $CORE_KERNEL_WORK (required, below the checkout's .tmp).
"""
import os
import re
import shutil
import subprocess
import sys

root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
work = os.environ["CORE_KERNEL_WORK"]
tmp = work + ".reduce"


def end_of(ls, i):
    """the line after the block line i opens: the one that closes it at its indentation"""
    ind = len(ls[i]) - len(ls[i].lstrip())
    j = i + 1
    while j < len(ls) and not (ls[j].startswith(" " * ind + "}") and not ls[j].rstrip().endswith("{")):
        j += 1
    return j + 1


def variants(ls):
    us = []
    for i, l in enumerate(ls):
        s = l.strip()
        if not s or s.startswith(("package", "import", "@Supp", "public class", "}")):
            continue
        d = l.count("{") - l.count("}")
        us.append((i, end_of(ls, i) if d > 0 else i + 1))
    us.sort(key=lambda x: x[0] - x[1])
    for a, b in us:
        yield ("cut", a, b), ls[:a] + ls[b:]
    for a, b in us:
        if b - a > 2 and ls[a].startswith("    "):
            ind = ls[a][:len(ls[a]) - len(ls[a].lstrip())]
            m = [k for k in range(a + 1, b - 1) if ls[k].startswith(ind + "}")]
            yield ("body", a, b), ls[:a] + ls[a + 1:(m or [b - 1])[0]] + ls[b:]
            if m:
                yield ("tail", a, b), ls[:a] + ls[m[-1] + 1:b - 1] + ls[b:]
                yield ("arm", a, b), ls[:m[0]] + ls[m[-1]:] if len(m) > 1 else ls[:m[0]] + [ind + "}"] + ls[b:]
    for i, l in enumerate(ls):
        if l.startswith(("package", "import", "@", "public")):
            continue
        # one of a line's own statements
        for m in re.finditer(r"(?<=[;{}]) [^;{}\"]*;", l):
            yield ("stmt", i, m.start()), ls[:i] + [l[:m.start()] + l[m.end():]] + ls[i + 1:]
        st = []
        for j, c in enumerate(l):
            if c in "({":
                st.append(j)
            elif c in ")}" and st:
                k = st.pop()
                t = l[k + 1:j]
                if c == "}":
                    if len(t) > 2 and ";" in t:
                        yield ("braces", i, k, j), ls[:i] + [l[:k + 1] + " " + l[j:]] + ls[i + 1:]
                    continue
                if re.fullmatch(r"-?[\w.]*", t) or re.search(r"\b(if|for|while|switch|catch|synchronized|try)$", l[:k].rstrip()):
                    continue
                if not re.search(r"\w$", l[:k]):
                    inner = [t] if t.startswith("(") else []
                    for x in inner + ["1", "0", "true", "false", "s_i", "null"]:
                        yield ("paren", i, k, j, x), ls[:i] + [l[:k] + x + l[j + 1:]] + ls[i + 1:]
        # one operand and its operator
        for m in re.finditer(r" (?:[-+*/%&|^]|<<|>>>?|&&|\|\||[<>=!]=|[<>]) ", l):
            t = re.match(r"[-~!+]*(\([\w.]+\) )?(\w[\w.]*(\[[^][]*\]|\([^()]*\)|\.\w+)*|\([^()]*\)|\"[^\"]*\")", l[m.end():])
            if t:
                yield ("rop", i, m.start()), ls[:i] + [l[:m.start()] + l[m.end() + t.end():]] + ls[i + 1:]
            t = re.search(r"[-~!+]*(\w[\w.]*(\[[^][]*\]|\([^()]*\)|\.\w+)*|\([^()]*\)|\"[^\"]*\")$", l[:m.start()])
            if t:
                yield ("lop", i, m.start()), ls[:i] + [l[:t.start()] + l[m.end():]] + ls[i + 1:]


def judge(texts, road, pat):
    """which of the texts still show it"""
    shutil.rmtree(tmp, ignore_errors=True)
    for i, t in enumerate(texts):
        os.makedirs("%s/p%d" % (tmp, i))
        with open("%s/p%d/Main.java" % (tmp, i), "w") as f:
            f.write(re.sub(r"\Apackage \w+;", "package p%d;" % i, t))
    r = subprocess.run([root + "/bin/lib/core/java-diff", "--dir", tmp, "--roads", road], capture_output=True, text=True)
    if not os.path.exists(work + "/rows.tsv"):
        print(r.stdout[-500:], r.stderr[-500:])
    ok = set()
    for l in open(work + "/rows.tsv"):
        r = l.rstrip("\n").split("\t")
        if r[0] in (road, "read") and re.search(pat, "\t".join(r[2:])):
            ok.add(int(r[1][1:]))
    return ok


def main():
    a = sys.argv[1:]
    opt = {"--batch": 40, "--rounds": 30}
    for o in opt:
        while o in a:
            i = a.index(o)
            opt[o] = int(a[i + 1])
            del a[i:i + 2]
    src, road, pat, out = a
    ls = open(src).read().split("\n")
    if 0 not in judge(["\n".join(ls)], road, pat):
        print("reduce: %s does not match %s on %s" % (src, pat, road))
        return 1
    tried = set()
    for rnd in range(opt["--rounds"]):
        vs = []
        for key, v in variants(ls):
            t = "\n".join(v)
            if t in tried or len(t) >= len("\n".join(ls)):
                continue
            tried.add(t)
            vs.append((key, v))
            if len(vs) >= opt["--batch"]:
                break
        if not vs:
            break
        ok = judge(["\n".join(v) for _, v in vs], road, pat)
        if ok:
            best = [vs[i] for i in sorted(ok)]
            cuts = [k for k, _ in best if k[0] == "cut"]
            cand = []
            for part in (cuts, cuts[:len(cuts) // 2], cuts[len(cuts) // 2:], cuts[:len(cuts) // 4]):
                used = set(x for k in part for x in range(k[1], k[2]))
                if len(part) > 1:
                    cand.append([l for i, l in enumerate(ls) if i not in used])
            good = judge(["\n".join(c) for c in cand], road, pat) if cand else set()
            cand = [cand[i] for i in good] + [v for _, v in best]
            ls = min(cand, key=lambda v: len("\n".join(v)))
        with open(out, "w") as f:
            f.write("\n".join(ls))
        print("round %d: %d of %d kept it, %d lines, %d bytes" % (rnd, len(ok), len(vs), len(ls), len("\n".join(ls))), flush=True)
    return 0


sys.exit(main())
