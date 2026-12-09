# `core/VecSeq`'s two heads are the nesting lowering taking a junk kid line, and
# the guard is the running maximum: 14 -> 13 (2026-09-13)

Base `8cdaa4ea`, worktree `alliin-vecseqhead`, branch `vecseq-head`. Build, both
module decompiles and every AOT in this worktree. Re-derived base:
`class=2718 differing=14 round-only=0 reference-only=16 caused=0`, **99.48%** --
the banner says 16 and `test/cljhalf.sh` over this worktree's own module
decompile says 14. `core$build_positional_factory` is **not** in the 14; it
closed with the reader-macro lowering on 2026-09-13 and the brief naming it as a
head-hoist target is stale.

Final: `class=2718 differing=13`, **99.52%**, **1 gained, 0 lost**, radius **9
emitted files**.

## 1. The two wanted rows are not a missing hoist

`doc/tables/2026-09-13-paired-placement-exactness.md` left `cloiure/core/VecSeq`
wanting `104:20` and `99:46`, called them "the form's head left at the end of the
previous line", and priced the fix as the head hoist -- a form with no placement
of its own inheriting its sub-form's cut. **Both forms have a placement, and both
have a cut at their own opening paren carrying the right line.** A print of the
whole cut list of the `VecSeq` `deftype` body, taken after `cuts.sort` and before
the lowering loop, reads

```
i=42 pos=1484 line=98  hard=1  (+ i (.count ^…IPersistentCollection s))
i=43 pos=1489 line=98  hard=1  (.count ^…IPersistentCollection s)
i=44 pos=1537 line=99  hard=0  (recur (inc i) (next s))
i=45 pos=1544 line=56  hard=0  (inc i)
i=46 pos=1552 line=99  hard=0  (next s)
...
i=48 pos=1611 line=102 hard=0  (cond (identical? this o) true (or …
i=49 pos=1617 line=103 hard=0  (identical? this o)
i=50 pos=1642 line=104 hard=0  (or (instance? …Sequential o) (instance? java.util.List o))
i=51 pos=1646 line=102 hard=0  (instance? cloiure.lang.Sequential o)
i=52 pos=1684 line=104 hard=0  (instance? java.util.List o)
```

Cut 44 is the `recur` form's own cut at the line the reference wants, and cut 50
is the `or`'s. Both are destroyed by the **nesting lowering loop** in
`CloiureWriter.Fn.cuts`, which gives an outer cut the lowest line of the cuts
nested inside it: cut 44 is lowered `99 -> 56` by `(inc i)` and cut 50 is lowered
`104 -> 102` by `(instance? …Sequential o)`. A lowered cut then cannot fire --
`emit` tests `cut[1] > out.line` and the cursor is already on 98 and 103 -- so
the head stays where it is and the *next* cut inside the form breaks the line
instead. That is what produced `(recur (inc i)` at the end of 98 and
`(or (instance? …Sequential o)` at the end of 103.

**56 and 102 are junk readings**, not lines those sub-forms are written on:
`gvec.clj:56` is in a different `deftype` and 102 is the `equiv` method's own
line. The lowering had no business taking either.

## 2. The general head hoist, built and refused, 0 gained

Built first as the group label suggests: for every cut, if its innermost
enclosing bracket is a `(`, no cut lies between that paren and the cut, the paren
is `cuttable` and `!owned(text, open, places)`, move the cut back to the paren.
Module-wide that is **847 hoists** in **29 of the 45 emitted files**, headed by
`do` 295, `throw` 123, `finally` 42, `let` 40, `loop` 24, `recur` 18.

**It does not touch either of the two target sites**, because `(recur …)` and
`(or …)` each already have a cut at their own paren -- `prev=1537` for the
`(inc i)` cut and `prev=1642` for the second `instance?` -- so the "no cut in
between" guard refuses. A rule aimed at a symptom label reached 847 decisions
and 0 of the two it was written for. Not measured further; 29 files of radius for
a rule that provably misses its target is not worth an AOT.

## 3. The guard, and the one it beat

The lowering must leave a cut that can still fire. `emit` is forward-only and
`out.line` before cut *i* is exactly the running maximum of the lines of the cuts
before it, so the test is available at the point of decision:

```java
int top = 0;
…
    int before = Math.max(top - 1, i > 0 && "`~'@#".indexOf(text.charAt(outer[0])) >= 0 ? cuts.get(i - 1)[1] : 0);
…
    if (outer[1] > top) {
        top = outer[1];
    }
```

`kid[1] > before` therefore means `kid[1] >= top`: a lowering may take the outer
down to the line the cursor will already be on -- which is a free no-op -- and no
further. The existing reader-macro clause of `before` is kept; it is strictly
`>` where this is `>=`, and the two are not the same test.

**The first version used the host's own line instead of the running maximum and
it cost a class.** `owner = hosts[i]`, `root = cuts.get(owner)[1]`,
`before = max(root, …)`: 1 gained (`core/VecSeq`) and 1 lost
(`core$_cache_protocol_fn`), `differing` 14 -> 14, radius 10 files. At
`core_deftype.clj:596` the `^java.lang.String (str …)` cut is lowered `598 -> 596`
by the string literal inside the `str`, and 596 is the line of its host
`(throw (java.lang.IllegalArgumentException. …` -- so the host test refuses it
while the running maximum, also 596, allows it. **The lowering that lands on the
cursor's own line is the common case and must stay**; only a lowering strictly
below it is dead.

| | outer | its cut | the kid that lowers it | host line | running max | right answer |
| --- | --- | ---: | --- | ---: | ---: | --- |
| `core/VecSeq` count | `(recur (inc i) (next s))` | 99 | `(inc i)` 56 | 97 | 99 | refuse |
| `core/VecSeq` equiv | `(or (instance? …) (instance? …))` | 104 | `(instance? …Sequential o)` 102 | 102 | 103 | refuse |
| `core$_cache_protocol_fn` | `^java.lang.String (str …)` | 598 | `"No implementation of method: "` 596 | 596 | 596 | **accept** |

## 4. Measured

| | class | differing | round-only | reference-only |
| --- | ---: | ---: | ---: | ---: |
| master `8cdaa4ea`, module decompile + `cljhalf.sh` | 2718 | **14** | 0 | 16 |
| + the guard on the host's line | 2718 | 14 | 0 | 16 |
| + the guard on the running maximum | 2718 | **13** | 0 | 16 |

Gained `cloiure/core/VecSeq`. Lost nothing.

| | master | `vecseq-head` |
| --- | --- | --- |
| `cljhalf.sh` | `class=2718 differing=14 round-only=0 reference-only=16 caused=0` | `class=2718 differing=13 round-only=0 reference-only=16 caused=0` |
| `mass.py` | `classes=14 total-delta=1182` | `classes=13 total-delta=1182` |
| `cdelta.py` | `2 classes, extra 1, missing 1, net +0` | identical |
| `cljround.sh` | -- | `117 of 117, 100.00% inverted, **100.00% byte identical**, byte baseline 41: 41 match 0 newly differ, instruction baseline 6: 6 match 0 newly differ`; control `2878 classes, names all reproduced, 0 not in the jar`, `control byte differ=2 instruction differ=0` |
| `shape.sh` | -- | `shape ok` on `CloiureWriter` |
| `grep -rn 'getenv(' src` | 2 | 2 |
| radius | -- | 9 emitted files |

The mass total does not move, which is the right reading: `core/VecSeq` was
line-only and `mass.py` scored it `delta 0`.

The nine files whose text moves are `core.clj`, `core_deftype.clj`,
`core_print.clj`, `gvec.clj`, `main.clj`, `pprint/cl_format.clj`,
`pprint/dispatch.clj`, `repl.clj` and `test.clj`.

## 5. What the emitted `gvec.clj` becomes

```
(^int count [this] (loop [i 1 s (next this)] (if s
(if (instance? cloiure.lang.Counted s)
(+ i (.count ^cloiure.lang.IPersistentCollection s))
(recur (inc i) (next s))) i)))
…
(^boolean equiv [this ^java.lang.Object o] (cond
(identical? this o) true
(or (instance? cloiure.lang.Sequential o) (instance? java.util.List o)) (loop [me this you (seq o)] …
```

which is the hand-written preimage of
`doc/tables/2026-09-13-paired-placement-exactness.md` §5 character for
character, produced by the emitter rather than by an edit.

## 6. The population after the round, 13 classes

```
core$condp$emit__1   core$fn__82          core$generate_class  core$with_open
core/Vec             core/server__init    core__init
java/io$escaped_utf8_urlstring__GT_str
main$ex_triage       main$repl$fn__2
pprint$exponential_float  pprint$translate_param
reflect/AsmReflector$fn__6
```
