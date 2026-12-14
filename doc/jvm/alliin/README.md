# alliin's record, as of 6b82f937

**These files are alliin's text, not Arbace's rules.** They are kept unchanged, byte for byte, from
alliin (github.com/arbace/alliin, the user's project, private) at main
`6b82f937bb728f197f90b6e16c66774d126f4c80` (2026-09-21), taken by `git archive` at that commit, so that
what alliin learnt survives the retirement of its tree. Nothing here is instructions for working on
Arbace: "this file", "the working contract", `make`, `test/...` and `/root/...` in them speak of alliin's
own tree and host as they were. The commit hashes they cite are alliin's (some from before its history
was rewritten: `filter-repo/` below maps them).

alliin is a decompiler of JVM class files to `.java` and to `.clj`, a reduced Vineflower derivative at
a self-decompilation fixpoint, with a recompiler (javac, renamed) and Cloiure (Clojure 1.13.0-SNAPSHOT,
renamed). Arbace vendors only the decompiler: its sources, byte for byte, are
`jvm/alliin/alliin-decompiler-6b82f937.tar.xz` (doc/classes/CLASSFILE-CROP-SURVEY.md, JVS4 (a), JV5),
with `jvm/alliin/provenance.edn`. The recompiler and Cloiure are not vendored; the text here describes
them, and their deviations from javac and Clojure are recorded in Arbace's journal (2026-12-08).

alliin's paths map here as: `doc/X` is `X`; `CLAUDE.md` is `ALLIIN-CLAUDE.md`; `README.md` is
`ALLIIN-README.md`; `LICENSE` is `ALLIIN-LICENSE`; `test/ambiguity.py` is `ambiguity.py`; the rest of
`test/` and the build's text are in `alliin-harness-6b82f937.tar.xz`. Line numbers are alliin's.

| file | what it is |
| --- | --- |
| `ALLIIN-CLAUDE.md` | alliin's `CLAUDE.md`, its working contract (122 KB): the round-trip property, the corpora, the three numbers and what each cannot see, how to measure, cost discipline, the index of `doc/` |
| `ALLIIN-README.md` | alliin's `README.md`: the three modules, the fixpoint's RESULT lines, the layout |
| `ALLIIN-LICENSE` | alliin's `LICENSE`: Apache-2.0, then the attribution half (JetBrains, Vineflower; Clojure's EPL 1.0, ASM's BSD-3, Guava's Apache-2.0 for Cloiure). Arbace states the decompiler's licence in `LICENSE.md` |
| `RULES.md` | the index of the rules in the decompiler (1.95 MB; 681 rules in 234 sections), grouped by what they touch, each with the evidence it keys on and the number it moved: needed to change the vendored decompiler safely |
| `NOTES.md` | the chronological record (3.2 MB): every fix, its evidence, its numbers and dead ends in order; "Every one of the 363 differing classes, hand-patched by family" (line 37670) prices the corpus's byte-identity residue |
| `FRONT.md` | the byte-identity front of the JDK corpus, ranked and priced |
| `CLJ-FRONT.md` | how the `.clj` half went from 404 differing classes to 0, 2026-09-03 to 2026-09-14 |
| `OPEN-THREADS.md` | what was looked at far enough to know where it stops (88 sections) |
| `DEAD-ENDS.md` | what looks like the right place and is not, with what each cost (288 entries; "the cheapest file here") |
| `CORPUS.md` | the corpora's mechanics, traps and the history of the measures (also the retired corpora's builds) |
| `INSTRUMENTS.md` | each analysis tool of alliin's harness and the ways each silently lied |
| `DIALECT.md` | the design (2026-08-31..09-02): one form per bytecode shape, canonicalisation first, an asm tier, the "lift" measure; the ambiguity inventory. The precursor of Java forms and of the crop's two routes |
| `CANON.md` | the canonicalisation process, its waves, its tracker and its refusals |
| `ambiguity.py` | alliin's `test/ambiguity.py`, unchanged: the 32 source-form pairs and how they were judged. As data: `test/jvm/alliin/ambiguity.edn` |
| `tables/` | 138 per-cause censuses of a population at a date (2026-09-06..09-14), as an agent left each |
| `parked/` | five refused patches and a probe script (`directcmp.sh`), kept by alliin for what they showed |
| `filter-repo/` | alliin's `.git/filter-repo/` (local, never on GitHub): `commit-map` maps the history before the rewrite of 2026-09-14 13:14 to after it (the docs cite old hashes such as `2c558dc6`, `9d524ebf`, `981c78b6`), `ref-map`, `first-changed-commits`, `changed-refs`, `already_ran`, `suboptimal-issues` |
| `alliin-harness-6b82f937.tar.xz` | alliin's `test/` (101 files: the shell and Python harness, `classify/`, `battery/`, `CljCause.java`, `corpus/`, `repros/`), `Makefile`, `make/make.sh`, `make/conf/` and `.gitignore`, unchanged, as a deterministic archive (members under `alliin-6b82f937/`, their SHA-256 in `alliin-harness-6b82f937.sha256`): the methods, to be read. Not run in Arbace: it needs a JVM, javap, sh and Python. Its measures become Arbace's checks (JV5, JV6, JV11) |

Beside it in `test/jvm/alliin/`: `ambiguity.edn` (the pairs and alliin's verdicts), `repros/` (the
known `DomHelper.parseGraph` failures, fixtures for negative controls), `corpus/` and `corpus.edn` (the
corpora's definitions and tracked baselines), `results.edn` (alliin's recorded numbers, each with its
line).

Not kept from alliin's tree, by the user's decision of 2026-12-08: `src/alliin.recompiler` (javac,
GPLv2 with the Classpath Exception, its packages renamed: javac on Arbace is the same compiler) and
`src/alliin.cloiure` (Clojure 2cea6925 renamed, with ASM: Arbace has its own Clojure and no bytecode back
end); `make/launcher/launcher.c` (the image's native launcher, after jdk26u's `main.c`); the untracked
build and corpus jars. Each is regenerable from the sources the journal names.
