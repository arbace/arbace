# The `LINESONLY` tail re-derived at `differing=143`: 48 classes, and the four
# mechanisms behind the forward-reachable half (2026-09-08)

Branch `linestail2-adb261` off master `78e0c775`, worktree
`agent-adb261af2489a0771`. Base re-derived in the worktree with one whole-module
decompile of its own build and the `cljhalf.sh` AOT of that tree:
**`class=2718 differing=143 caused=0`**. The tiers are `CODE` 36,
`LINESONLY` 103, `POOLIDX` 4, `POOLONLY` 0; netting the 30 `defdirectives`
classes and `genclass__init` leaves 73 classes and 325 rows, and the tail of
one, two or three rows is **48 classes and 82 rows**.

Against the 51-class tail of `2026-09-08-linesonly-tail-51.md`: five left with
the `(if ` cut rule, `core$load_all$fn__1$fn__1` left with `leadSunk`, and three
arrived -- `core$destmap_STAR_$bk__1` (3 rows), `core$add_annotations` (2, down
from 6) and `pprint$pprint_ns$fn__1` (1).

## What a hand patch closes, and what it does not

Five sites moved by hand in the emitted `.clj`, each putting a form on the line
the reference records for it, measured with `cljhalf.sh` against the same base:
**143 -> 138, 5 gained, 0 lost.**

| class | file | ref -> our | the move |
| --- | --- | --- | --- |
| `core$generate_class$fn__5` | genclass | 420 -> 418 | `(.loadArgs … gen)` off the end of 418 onto 420 |
| `core$generate_class$fn__6` | genclass | 420 -> 418 | the same site |
| `core$seque` | core | 5543 -> 5541 | `(java.util.concurrent.LinkedBlockingQueue. (int n-or-q))` onto 5543 |
| `core$to_array_2d` | core | 4020 -> 4018 | the `when`'s `(if xs …)` onto 4020 |
| `core/reducers$fn__6` | reducers | 318 -> 314 | `(combinef))` onto 318 |

`.tmp/lr2/patchD.py` is the patch; the target line must be **prepended**
to, not appended to, or the moved text lands after what already followed it and
`core.clj:5541` comes back `Too many arguments to if` with the AOT reporting
`class=0 differing=0`, which reads as 140 classes gained.

**`cloiure/zip$up` is not reachable by a placement move.** Its one row is
`132@229` against our `130@229`, and splitting our line 132 into the source's
own 129/130/132 layout leaves the row exactly where it was: `(meta loc)` is
direct-linked, `StaticInvokeExpr` writes no row, so the line in force at the
`with-meta` invoke is the `(if changed? …)`'s and no text arrangement of ours
puts 132 there.

## The four mechanisms, and none of them is a cut

An instrumented per-file decompile of `genclass.clj`, `core.clj` and
`reducers.clj` -- one writer per unit, so the dump is sequential -- names a
different mechanism behind each closed class. **Not one of the five is a
`cuts()` filter or an arbitration loss.**

**`hits()` drops the key on an occurrence-count mismatch (`generate_class$fn__5`
and `$fn__6`).** The placement is
`P 374 12972 28282 [374, 408, 420, 451, 471, 506, 510] (.loadArgs ^cloiure.asm.commons.GeneratorAdapter gen)`
-- seven recorded lines against **nine** occurrences of that exact key in the
enclosing `generate_class` body text. `hits()` pairs the i-th occurrence with
the i-th line only when the two counts are equal and otherwise emits **nothing
at all**, so line 420 never reaches `cuts()` and no filter is involved. This is
the duplicate-text channel of `doc/DEAD-ENDS.md`, whose three repairs have cost
2, 12, 49 and then one-for-one; the new fact here is the exact shape, 9 spots
against 7 lines, and that two of the nine occurrences are emissions of ours that
the reference records under a line already in the set.

**A rowless parent takes its own first offset (`core$seque`).** The placement is
`P 5541 73 73 (java.util.concurrent.LinkedBlockingQueue. (int n-or-q))`,
recorded at 5541 where the reference's row is 5543. Clojure's `NewExpr` writes
no `LineNumberTable` row, so the row at that pc is the `(int n-or-q)` cast's --
a `StaticMethodExpr` at the source's 5543 -- and `lineOf` on the `NewExpr` reads
the row in force at the `new`, which is the previous statement's. The clamp
attempts recorded in `doc/DEAD-ENDS.md` push a rowless parent's line *down* to
its children; this wants it **raised** to the first rowful child, which is the
opposite move and has not been measured.

**A placement whose key stops occurring (`core$to_array_2d`).**
`P 4020 -1 -1 (if xs (do (cloiure.lang.RT/aset ret (int i) (to-array (first xs))) (recur (inc i) (next xs))) ret)`
-- recorded at the right line, `at = -1`, the key is not in the emitted text.
This is the orphaned-key family of `2026-09-07-lines-owned-12.md` seen at a
`recur` rewrite rather than at a `^tag`, and it is a `rekey` question.

**A placement never recorded (`core/reducers$fn__6`).** There is no `P` record
at line 318 anywhere in the unit's dump: the `(combinef)` call inside
`extend-protocol`'s `nil` implementation gets no placement at all.

## The `thread` family is text-order unreachable, not a cut

`core/server$start_server` (106 -> 122), `$start_server$fn__2$fn__1`
(116 -> 118) and `core/server$remote_prepl` (321 -> 335) are one cause and it is
not a placement. `thread` expands to a `let` that constructs the `Thread` over a
`(fn [] body)` and then calls `.setDaemon` and `.start`, and the generated calls
inherit the `thread` form's own line -- 106. Our emission writes the body
*inside* the constructor argument and the `.setDaemon`/`.start` text after it,
at line 122, so reaching 106 from a cursor at 122 is backward. Nothing in
`Fn.cuts` reaches it; a `thread` resugar in `CloiureSugar` would, by putting the
whole form back on 106 the way the source has it.

## Where the 48 stand

| cause | classes | reachable by a placement move |
| --- | ---: | --- |
| `BACKROW` (the reference returns to a lower line) | 11 | no -- proved, see the 51-class table |
| text-reachable, closed by hand patch here | 5 | **yes, +5/-0** |
| `thread` text order | 3 | no, wants a resugar |
| `#()` class entry | 2 | write-off, radius 74 |
| `ROWCOUNT` (a row we never write) | 3 | no |
| `ROWPC` (right line, wrong pc) | 1 | no |
| unassigned remainder | 23 | not yet priced |

`ROWCOUNT`, with a diagnosis each: `core$array_map` and
`core$seq_to_map_for_destructuring` are the `(. cloiure.lang.PersistentArrayMap
EMPTY)` emission -- a `StaticFieldExpr` writes a row, our `{}` `ConstantExpr`
writes none, and the reverse emission is priced in CLAUDE.md at ten
`cljround.sh` classes; `core$Throwable__GT_map$base__1` is missing the first of
a pair of rows at one pc, `491@175` beside the `491@178` we do write, which is
the `PCTIE` shape from the writing side.

## Method

The five hand patches are `.tmp/lr2/patchD.py`, the tier and row
partition `.tmp/lr2/{tier,rows,tail,pair}.py`, and the mechanism reading
comes from `ALLIIN_LDUMP`-instrumented per-file decompiles, which are sequential
because a single-file input has one writer. Two failures cost a run each and are
worth repeating: `flock … env VAR=1 java …` produced a **0-byte dump with a
complete decompile** twice, where `VAR=1; export VAR` before the `flock` works;
and a whole-module `-Xmx24g` instrumented run under memory pressure exited
inside a minute with both logs empty and no output at all.
