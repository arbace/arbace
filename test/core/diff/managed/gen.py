#!/usr/bin/env python3
"""Random programs in the managed languages, each fixed by its language's definition (doc/core/SPEC.md §32.60).

Usage: python3 -I gen.py --lang scheme|ocaml|python|js|haskell [--out FILE] [--counts FILE] [--no-extra] [--more] SEED|LO-HI...

One program a seed, all of a call in one file; a line of its output begins with its seed. The program is made as a small typed tree
(tree.py), the same for every language but for its literals and what only the language has (the extras), and printed by the
language's printer (print_LANG.py). --more: other programs, whose extras are the second part's (more.py, more_LANG.py) and stand
more often; a seed without it makes what it made before there was a second part. --counts: the features' counts over the programs, a line each.
"""
import collections
import importlib.util
import os
import sys

here = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, here)


def load(name):
    if name not in sys.modules:
        spec = importlib.util.spec_from_file_location(name, os.path.join(here, name + ".py"))
        sys.modules[name] = m = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(m)
    return sys.modules[name]


def seeds(args):
    for a in args:
        lo, _, hi = a.partition("-")
        yield from range(int(lo), int(hi or lo) + 1)


def main(argv):
    opt, rest = {"--lang": None, "--out": None, "--counts": None}, []
    extra, more = True, False
    i = 0
    while i < len(argv):
        if argv[i] in opt:
            opt[argv[i]] = argv[i + 1]
            i += 1
        elif argv[i] == "--no-extra":
            extra = False
        elif argv[i] == "--more":
            more = True
        else:
            rest.append(argv[i])
        i += 1
    tree = load("tree")
    p = load("print_" + opt["--lang"])
    if more:
        q = load("more_" + opt["--lang"])
        ex, prelude = load("more").load(q), getattr(q, "PRELUDE", "")
    counts, texts = collections.Counter(), []
    for s in seeds(rest):
        g = tree.Gen(s, opt["--lang"], (ex if more else p.EXTRAS) if extra else [], more)
        prog = g.program()
        for k, n in g.count.items():
            counts[k] += 1
        texts.append(p.Printer(prog).text())
    text = p.file(([prelude] if more and prelude else []) + texts, [int(s) for s in seeds(rest)])
    if opt["--out"]:
        with open(opt["--out"], "w") as f:
            f.write(text)
    else:
        sys.stdout.write(text)
    if opt["--counts"]:
        with open(opt["--counts"], "w") as f:
            for k, n in sorted(counts.items()):
                f.write(f"{k}\t{n}\n")


if __name__ == "__main__":
    main(sys.argv[1:])
