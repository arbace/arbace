#!/usr/bin/env python3
"""A random program of gen.py that a road runs otherwise than the reference, made smaller (doc/core/SPEC.md §32.60).

Usage: python3 -I reduce.py --lang L --seed N --road eval|compiled [--match RE] [--batch N] [--rounds N] [--out FILE] [--no-extra|--more]

Each round prints N smaller trees (a statement gone or replaced by its block, an expression by a constant or by a part of its type)
as the programs of one file, so that one build judges them all (bin/core-kernel managed-diff --files), and goes on from the
smallest that still differs, with the other changes that kept the difference tried together first. A tree with a name out of its
scope is never printed. The work is .tmp/core-managed-diff/L's.
"""
import os
import re
import subprocess
import sys

here = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, here)
import gen  # noqa: E402

root = os.path.abspath(os.path.join(here, "../../../.."))
EXT = {"scheme": "sps", "ocaml": "ml", "python": "py", "js": "js", "haskell": "hs"}
STMT = {"let", "letfn", "return", "raise", "break", "continue", "if", "for", "try", "finally", "guard", "set", "aset", "print", "tick", "raw", "fn", "fns"}
ZERO = {"I": ("int", "I", 1), "F": ("flt", "F", "0.5"), "B": ("bool", "B", True), "S": ("str", "S", "a"), "L": ("list", "L", []),
        "V": ("va", "V", ("int", "I", 0))}


def is_block(x):
    return isinstance(x, list) and all(isinstance(s, tuple) and s and s[0] in STMT for s in x)


def is_expr(x):
    return isinstance(x, tuple) and len(x) > 2 and x[0] not in STMT and x[1] in tuple("IFBSLAVC") and isinstance(x[0], str)


def at(x, path):
    for i in path:
        x = x[i]
    return x


def put(x, path, v):
    if not path:
        return v
    i = path[0]
    y = list(x)
    y[i] = put(x[i], path[1:], v)
    return y if isinstance(x, list) else tuple(y) if not isinstance(x, dict) else {**x, i: put(x[i], path[1:], v)}


def replace(prog, path, v):
    return {**prog, path[0]: put(prog[path[0]], path[1:], v)}


def paths(x, here=()):
    yield here, x
    if isinstance(x, (list, tuple)):
        for i, y in enumerate(x):
            if isinstance(y, (list, tuple)):
                yield from paths(y, here + (i,))


def size(x):
    return 1 + sum(size(y) for y in x) if isinstance(x, (list, tuple)) else 1


def numbered(prog, old, new):
    """the program under another number: an extra's own text prints the one it was made with"""
    def go(x, inraw):
        if isinstance(x, str):
            return re.sub(rf"(?<![\w.]){old}(?![\w.])", str(new), x) if inraw else x
        if isinstance(x, tuple) and x and x[0] == "raw":
            return ("raw", [go(y, True) for y in x[1]])
        if isinstance(x, (tuple, list)):
            return type(x)(go(y, False) for y in x)
        return x
    return {**prog, "tops": go(prog["tops"], False), "main": go(prog["main"], False), "seed": new}


def scoped(prog, trees):
    """whether every name of the program's own trees is in scope (trees: the names they declare)"""
    ok = True

    def ex(e, env, inraw):
        nonlocal ok
        if not isinstance(e, tuple) or not e:
            return
        k = e[0]
        if k == "var":
            ok &= e[2] in env or (inraw and e[2] not in trees)
        elif k == "call":
            ok &= e[2] in env
            for x in e[3]:
                ex(x, env, inraw)
        elif k == "lam":
            ex(e[3], env | {e[2]}, inraw)
        elif k in ("map", "filter"):
            ex(e[3], env | {e[2]}, inraw)
            ex(e[4], env, inraw)
        elif k == "fold":
            ex(e[4], env | {e[2], e[3]}, inraw)
            ex(e[5], env, inraw)
            ex(e[6], env, inraw)
        elif k == "match":
            ex(e[2], env, inraw)
            ex(e[4], env | {e[3]}, inraw)
            ex(e[7], env | {e[5], e[6]}, inraw)
            ex(e[10], env | {e[8], e[9]}, inraw)
        elif k == "lcase":
            ex(e[2], env, inraw)
            ex(e[3], env, inraw)
            ex(e[6], env | {e[4], e[5]}, inraw)
        else:
            for x in e[2:]:
                for y in x if isinstance(x, list) else [x]:
                    ex(y, env, inraw)

    def bl(b, env, inraw):
        nonlocal ok
        for s in b:
            k = s[0]
            if k == "let":
                ex(s[3], env, inraw)
                env = env | {s[1]}
            elif k == "letfn":
                bl(s[3], env | {s[2]}, inraw)
                env = env | {s[1]}
            elif k == "fn":
                bl(s[4], env | {s[1]} | {q for q, _ in s[2]}, inraw)
                env = env | {s[1]}
            elif k == "fns":
                env = env | {f[1] for f in s[1]}
                bl(s[1], env, inraw)
            elif k == "set":
                ok &= s[1] in env
                ex(s[3], env, inraw)
            elif k == "for":
                bl(s[3], env | {s[1]}, inraw)
            elif k == "try":
                bl(s[1], env, inraw)
                bl(s[4], env | {s[3]}, inraw)
            elif k == "raw":
                for x in s[1]:
                    if isinstance(x, tuple):
                        (bl if isinstance(x[1], list) else ex)(x[1], env, True)
            else:
                for x in s[1:]:
                    (bl if isinstance(x, list) else ex)(x, env, inraw)
        return env
    env = bl(prog["tops"], frozenset(), False)
    bl(prog["main"], env, False)
    return ok


def leaves(b):
    return bool(b) and b[-1][0] in ("return", "raise", "break", "continue")


def ends_fn(prog):
    """whether each function still ends by leaving, and no break or continue stands out of a loop"""
    def fns(x):
        if isinstance(x, tuple) and x and x[0] in ("fn", "letfn"):
            b = x[4] if x[0] == "fn" else x[3]
            if not leaves(b) or b[-1][0] in ("break", "continue"):
                return False
        return all(fns(y) for y in x) if isinstance(x, (tuple, list)) else True

    def loops(x, on):
        if isinstance(x, tuple) and x and x[0] in ("break", "continue"):
            return on
        if isinstance(x, tuple) and x and x[0] in ("letfn", "fn"):
            on = False
        if isinstance(x, tuple) and x and x[0] in ("for", "raw"):
            on = True
        return all(loops(y, on) for y in x) if isinstance(x, (tuple, list)) else True
    return fns(prog["tops"]) and fns(prog["main"]) and loops(prog["main"], False) and loops(prog["tops"], False)


def edits(prog):
    out = []
    for part in ("main", "tops"):
        for p, x in paths(prog[part], (part,)):
            if is_block(x) and x:
                n = len(x)
                if n > 3:
                    out += [(p, y) for y, gone in ((x[n // 2:], x[:n // 2]), (x[:n // 2], x[n // 2:])) if ("tick",) not in gone]
                for i in range(n):
                    if x[i][0] == "tick":  # what bounds a recursion stays
                        continue
                    out.append((p, x[:i] + x[i + 1:]))
                    for y in x[i][1:]:
                        if is_block(y) and y and x[i][0] not in ("letfn", "fn", "fns"):
                            out.append((p, x[:i] + y + x[i + 1:]))
            elif is_expr(x):
                z = ZERO.get(x[1])
                if z and x != z and x[0] not in ("int", "flt", "str", "bool", "var") and size(x) > size(z):
                    out.append((p, z))
                for _, y in paths(x):
                    if y is not x and is_expr(y) and y[1] == x[1] and size(y) < size(x):
                        out.append((p, y))
    return sorted(out, key=lambda e: size(e[1]) - size(at(prog[e[0][0]], e[0][1:])))


def main(argv):
    o = {"--lang": None, "--seed": None, "--road": "compiled", "--match": ".", "--batch": "40", "--rounds": "30", "--out": None}
    extra, more = "--no-extra" not in argv, "--more" in argv
    argv = [a for a in argv if a not in ("--no-extra", "--more")]
    for i in range(0, len(argv), 2):
        o[argv[i]] = argv[i + 1]
    lang, seed = o["--lang"], int(o["--seed"])
    tree, pr = gen.load("tree"), gen.load("print_" + lang)
    q = gen.load("more_" + lang) if more else None
    pre = [q.PRELUDE] if hasattr(q, "PRELUDE") else []
    prog = tree.Gen(seed, lang, (gen.load("more").load(q) if more else pr.EXTRAS) if extra else [], more).program()
    prog["style"] = seed
    names = {x[1] for x in tree.walk([prog["tops"], prog["main"]]) if x and x[0] in ("let", "letfn", "fn", "for")}
    names |= {q for x in tree.walk(prog["tops"]) if x and x[0] == "fn" for q, _ in x[2]}
    tmp = os.path.join(root, ".tmp", "core-managed-reduce")
    os.makedirs(tmp, exist_ok=True)
    src = os.path.join(tmp, "reduce." + EXT[lang])
    listing = os.path.join(tmp, "list")
    rows = os.path.join(root, ".tmp/core-managed-diff", lang, "rows.tsv")

    def judge(ps):
        with open(src, "w") as f:
            f.write(pr.file(pre + [pr.Printer(numbered(p, seed, i)).text() for i, p in enumerate(ps)], list(range(len(ps)))))
        with open(listing, "w") as f:
            f.write(src + "\n")
        roads = "own," + o["--road"] + (",compiled" if lang == "js" and o["--road"] == "eval" else "")
        r = subprocess.run([os.path.join(root, "bin/lib/core/managed-diff"), "--lang", lang, "--files", listing, "--roads", roads],
                           env={"MANAGED_DIFF_SECONDS": "20", **os.environ}, capture_output=True, text=True)
        bad = set()
        with open(rows) as f:
            for line in f:
                road, i, v, d = (line.rstrip("\n").split("\t") + [""] * 3)[:4]
                if road == o["--road"] and v == "differs" and re.search(o["--match"], d):
                    bad.add(int(i))
                if v == "refused":
                    print("   refused: " + d[:300])
        if r.returncode > 1:
            print(r.stdout[-500:], r.stderr[-500:])
        return bad

    todo = [prog]
    if 0 not in judge(todo):
        print("the program does not differ alone")
        return 1
    done, start = set(), 0
    for n in range(int(o["--rounds"])):
        cand, es = [], [e for e in edits(prog)]
        for p, v in es[start:]:
            q = replace(prog, p, v)
            key = repr((q["tops"], q["main"]))
            if key in done or not scoped(q, names) or not ends_fn(q):
                continue
            done.add(key)
            cand.append((q, p, v))
            if len(cand) == int(o["--batch"]):
                break
        if not cand:
            break
        bad = judge([c[0] for c in cand])
        good = [c for i, c in enumerate(cand) if i in bad]
        print(f"round {n}: size {size(prog['main']) + size(prog['tops'])}, {len(good)} of {len(cand)} smaller ones differ", flush=True)
        if not good:
            continue
        # every change that kept it, taken in turn where it still applies, then halves of them
        tries = []
        for part in (good, good[:len(good) // 2], good[len(good) // 2:], good[:len(good) // 4]):
            q, used = prog, []
            for _, p, v in part:
                if any(p[:len(u)] == u or u[:len(p)] == p for u in used):
                    continue
                q2 = replace(q, p, v)
                if scoped(q2, names) and ends_fn(q2):
                    q = q2
                    used.append(p)
            if len(used) > 1:
                tries.append(q)
        tries += [c[0] for c in good[:3]]
        bad = judge(tries)
        prog = min((t for i, t in enumerate(tries) if i in bad), key=lambda t: size(t["main"]) + size(t["tops"]), default=good[0][0])
        done = set()
    text = pr.file(pre + [pr.Printer(prog).text()], [seed])
    if o["--out"]:
        with open(o["--out"], "w") as f:
            f.write(text)
    print("\n".join(pr.Printer(prog).text().split("\n")))


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
