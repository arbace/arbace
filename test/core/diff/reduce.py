#!/usr/bin/env python3
"""A program that a road runs wrong or refuses, made smaller (doc/core/SPEC.md §50).

Usage: python3 -I reduce.py FILE.c ROAD PATTERN OUT.c [--batch N] [--rounds N]      (FILE.cpp: a C++ program, by gen_cpp.py and cpp-diff)

FILE.c is one program as gen.py prints it (a statement a line); PATTERN a regular expression its row of bin/core-kernel c-diff
--files (ROAD ID VERDICT DETAIL) must match, as "differs" or "refused.*an expression". Each round tries N smaller texts at once
(a statement or block removed, a block unwrapped, a parenthesized part or a call's argument made a constant), keeps those that
still match together when that matches too, else the first. gcc's own judgement stands in c-diff (the runs at -O0, -O2 and
under the sanitizer agree) and here (no object read before it is set, no function without its return). CDIFF is the command
(default bin/core-kernel c-diff), its work under $CORE_KERNEL_WORK.
"""
import os
import re
import subprocess
import sys

root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
cxx = any(a.endswith(".cpp") for a in sys.argv[1:])  # a C++ program: g++, and cpp-diff
ext = ".cpp" if cxx else ".c"
gcc = os.environ["ARBACE_GXX" if cxx else "ARBACE_GCC"]
work = os.environ["CORE_KERNEL_WORK"]
cmd = os.environ.get("CDIFF", os.path.join(root, "bin/lib/core/cpp-diff" if cxx else "bin/lib/core/c-diff")).split()
tmp = work + ".reduce"


def units(ls):
    """the (start, end) of each statement or block that may go, the larger first"""
    out = []
    for i, l in enumerate(ls):
        s = l.strip()
        if not s or s.startswith(("#", "}", "case", "default")) and not s.startswith("#include <stdarg"):
            continue
        d = l.count("{") - l.count("}")
        if d > 0:
            ind = len(l) - len(l.lstrip())
            j = i + 1
            while j < len(ls) and not (ls[j].startswith(" " * ind + "}") and "{" not in ls[j]):
                j += 1
            out.append((i, j + 1))
        elif d == 0:
            out.append((i, i + 1))
    return sorted(out, key=lambda x: x[0] - x[1])


def variants(ls):
    us = units(ls)
    for a, b in us:
        yield ("cut", a, b), ls[:a] + ls[b:]
    for a, b in us:
        if b - a > 2 and ls[a].startswith("  "):
            m = [k for k in range(a + 1, b - 1) if ls[k].startswith(ls[a][:len(ls[a]) - len(ls[a].lstrip())] + "}")]
            yield ("body", a, b), ls[:a] + ls[a + 1:(m or [b - 1])[0]] + ls[b:]
            if m:
                yield ("else", a, b), ls[:a] + ls[m[-1] + 1:b - 1] + ls[b:]
    for i, l in enumerate(ls):
        if l.startswith(("#", "static void ck", "  h = (h", "  h ^=")) or "printf" in l:
            continue
        st = []
        for j, c in enumerate(l):
            if c in "({":
                st.append(j)
            elif c in ")}" and st:
                k = st.pop()
                t = l[k + 1:j]
                if c == ")" and re.fullmatch(r"-?[\w.]*", t):
                    continue
                before = l[:k].rstrip()
                if c == "}":
                    if t and t != "0" and "=" in l[:k]:
                        yield ("init", i, k, j), ls[:i] + [l[:k + 1] + "0" + l[j:]] + ls[i + 1:]
                    continue
                if re.search(r"(\bif|\bfor|\bwhile|\bswitch|__attribute__)$", before) or l[k:j + 1] == "()":
                    if before.endswith(("if", "switch", "while")):
                        for x in "10":
                            yield ("cond", i, k, j, x), ls[:i] + [l[:k + 1] + x + l[j:]] + ls[i + 1:]
                    continue
                if not re.search(r"\w$", before):
                    for x in "10":
                        yield ("paren", i, k, j, x), ls[:i] + [l[:k] + x + l[j + 1:]] + ls[i + 1:]
        # one operand and its operator, or a member of a list
        for m in re.finditer(r"( (?:[-+*/%&|^<>=!]=?|<<|>>|&&|\|\||<<=|>>=) )", l):
            if m.group(1).strip().endswith("=") and m.group(1).strip() not in ("==", "!=", "<=", ">="):
                continue
            t = re.match(r"[-~!+]*(\w[\w.]*(\[[^][]*\]|\([^()]*\)|->\w+|\.\w+)*|\([^()]*\))", l[m.end():])
            if t:
                yield ("rop", i, m.start()), ls[:i] + [l[:m.start()] + l[m.end() + t.end():]] + ls[i + 1:]
            t = re.search(r"[-~!+]*(\w[\w.]*(\[[^][]*\]|\([^()]*\)|->\w+|\.\w+)*|\([^()]*\))$", l[:m.start()])
            if t:
                yield ("lop", i, m.start()), ls[:i] + [l[:t.start()] + l[m.end():]] + ls[i + 1:]
        for m in re.finditer(r"(, )(\.?[\w.]+(\[\d+\])? = )?([^,(){}]|\([^()]*\)|\{[^{}]*\})+(?=[,}])", l):
            if "{" in l[:m.start()]:
                yield ("item", i, m.start()), ls[:i] + [l[:m.start()] + l[m.end():]] + ls[i + 1:]
        for m in re.finditer(r" \? ", l):
            t = re.match(r"((?:[^?:(){}]|\([^()]*\))*) : ((?:[^?:(){},;]|\([^()]*\))*)", l[m.end():])
            c = re.search(r"((?:[^?:(){},;=]|\([^()]*\))*)$", l[:m.start()])
            if t and c:
                for g in (1, 2):
                    yield ("arm", i, m.start(), g), ls[:i] + [l[:c.start()] + " " + t.group(g) + l[m.end() + t.end():]] + ls[i + 1:]


def sane(text, n):
    p = "%s/s%d%s" % (tmp, n, ext)
    with open(p, "w") as f:
        f.write(text)
    c = ["-Werror=implicit-function-declaration", "-Werror=int-conversion", "-Werror=incompatible-pointer-types"]
    r = subprocess.run([gcc, "-std=c++23" if cxx else "-std=gnu23", "-O2", "-Werror=uninitialized", "-Werror=maybe-uninitialized", "-Werror=return-type"] + ([] if cxx else c) +
                       ["-c", p, "-o", p + ".o"], capture_output=True)
    return r.returncode == 0


def judge(texts, road, pat):
    """which of the texts still show it"""
    for f in os.listdir(tmp):
        if f.startswith("v"):
            os.unlink(os.path.join(tmp, f))
    with open(tmp + "/list", "w") as g:
        for i, t in enumerate(texts):
            with open("%s/v%d%s" % (tmp, i, ext), "w") as f:
                f.write(t)
            g.write("%s/v%d%s\n" % (tmp, i, ext))
    subprocess.run(cmd + ["--files", tmp + "/list", "--roads", road, "--threads", "1" if cxx else "5", "--jobs", "5"], capture_output=True)
    ok = set()
    try:
        for l in open(work + "/rows.tsv"):
            r = l.rstrip("\n").split("\t")
            if re.search(pat, "\t".join(r[2:])) and r[1][1:].isdigit():
                ok.add(int(r[1][1:]))
    except FileNotFoundError:
        pass
    return ok


def main():
    a = sys.argv[1:]
    batch, rounds = 24, 40
    while "--batch" in a:
        i = a.index("--batch")
        batch = int(a[i + 1])
        del a[i:i + 2]
    while "--rounds" in a:
        i = a.index("--rounds")
        rounds = int(a[i + 1])
        del a[i:i + 2]
    src, road, pat, out = a
    os.makedirs(tmp, exist_ok=True)
    ls = open(src).read().split("\n")
    if 0 not in judge(["\n".join(ls)], road, pat):
        print("reduce: %s does not match %s on %s" % (src, pat, road))
        return 1
    tried = set()
    for rnd in range(rounds):
        vs, seen = [], 0
        for key, v in variants(ls):
            t = "\n".join(v)
            if t in tried or len(t) >= len("\n".join(ls)):
                continue
            tried.add(t)
            seen += 1
            if sane(t, 0):
                vs.append((key, v))
            if len(vs) >= batch or seen > 400:
                break
        if not vs:
            if seen <= 400:
                break
            continue
        ok = judge(["\n".join(v) for _, v in vs], road, pat)
        if ok:
            best = [vs[i] for i in sorted(ok)]
            # the cuts that touch nothing of each other, all at once
            cuts, used = [], set()
            for k, v in best:
                if k[0] == "cut" and not used & set(range(k[1], k[2])):
                    cuts.append(k)
                    used |= set(range(k[1], k[2]))
            new = [l for i, l in enumerate(ls) if i not in used]
            one = min((v for _, v in best), key=lambda v: len("\n".join(v)))
            cand = [new] if len(cuts) > 1 and sane("\n".join(new), 0) else []
            if len(cuts) > 3:
                h = set(x for k in cuts[:len(cuts) // 2] for x in range(k[1], k[2]))
                w = [l for i, l in enumerate(ls) if i not in h]
                cand += [w] if sane("\n".join(w), 0) else []
            good = judge(["\n".join(c) for c in cand], road, pat) if cand else set()
            ls = cand[min(good)] if good else one
        with open(out, "w") as f:
            f.write("\n".join(ls))
        print("round %d: %d of %d kept it, %d lines, %d bytes" % (rnd, len(ok), len(vs), len(ls), len("\n".join(ls))), flush=True)
    return 0


sys.exit(main())
