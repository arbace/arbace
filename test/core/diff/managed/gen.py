#!/usr/bin/env python3
"""Random programs in the managed languages, each fixed by its language's definition (doc/core/SPEC.md §32.60).

Usage: python3 -I gen.py --lang scheme|ocaml|python|js|haskell [--out FILE] [--counts FILE] [--no-extra] [--first-drawing] [--more | --literals] [--split N PREFIX] SEED|LO-HI...

One program a seed, all of a call in one file; a line of its output begins with its seed. The program is made as a small typed tree
(tree.py), the same for every language but for its literals and what only the language has (the extras), and printed by the
language's printer (print_LANG.py). --more: other programs, whose extras are the second part's (more.py, more_LANG.py) and stand
more often; --literals: the literals at the language's edges (literals.py; no SEED: all); a seed without it makes what it made before there was a second part. --split: files of N programs, PREFIX_000.EXT on, in one run.
--counts: the features' counts over the programs, a line each.

A value that nothing reads shows no fault of a road: two lets in three were such. Each of a type that prints (I F B S L V) is
printed where it is bound (tree.shown). --first-drawing: without that, the programs as they were until 2026-12-24, which the
hosts' record (host/) is of.
"""
import collections
import importlib.util
import os
import sys

here = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, here)
EXT = {"scheme": "sps", "ocaml": "ml", "python": "py", "js": "js", "haskell": "hs"}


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


def emit(opt, split, p, prelude, texts, ids):
    n = split[0] if split else max(1, len(ids))
    for k in range(0, len(ids), n):
        text = p.file(prelude + texts[k:k + n], ids[k:k + n])
        name = f"{split[1]}_{k // n:03d}.{EXT[opt['--lang']]}" if split else opt["--out"]
        if name:
            with open(name, "w") as f:
                f.write(text)
        else:
            sys.stdout.write(text)


def main(argv):
    opt, rest = {"--lang": None, "--out": None, "--counts": None}, []
    extra, more, literals, first = True, False, False, False
    split = None
    i = 0
    while i < len(argv):
        if argv[i] in opt:
            opt[argv[i]] = argv[i + 1]
            i += 1
        elif argv[i] == "--split":
            split = (int(argv[i + 1]), argv[i + 2])
            i += 2
        elif argv[i] == "--no-extra":
            extra = False
        elif argv[i] == "--first-drawing":
            first = True
        elif argv[i] == "--more":
            more = True
        elif argv[i] == "--literals":
            literals = True
        else:
            rest.append(argv[i])
        i += 1
    tree = load("tree")
    p = load("print_" + opt["--lang"])
    if literals:
        ts = load("literals").programs(opt["--lang"])
        ns = list(seeds(rest)) or list(range(1, len(ts) + 1))
        emit(opt, split, p, [], [ts[n - 1] for n in ns], ns)
        return
    if more:
        q = load("more_" + opt["--lang"])
        ex, prelude = load("more").load(q), getattr(q, "PRELUDE", "")
    counts, texts = collections.Counter(), []
    for s in seeds(rest):
        g = tree.Gen(s, opt["--lang"], (ex if more else p.EXTRAS) if extra else [], more)
        prog = g.program()
        for k, n in g.count.items():
            counts[k] += 1
        texts.append(p.Printer(prog if first else tree.shown(prog)).text())
    emit(opt, split, p, [prelude] if more and prelude else [], texts, [int(s) for s in seeds(rest)])
    if opt["--counts"]:
        with open(opt["--counts"], "w") as f:
            for k, n in sorted(counts.items()):
                f.write(f"{k}\t{n}\n")


if __name__ == "__main__":
    main(sys.argv[1:])
