# The 268 rows where a cut never fired, by pipeline stage (2026-09-08)

Master `cbf4c9a3`, `class=2718 differing=123`. Over the 84 `LINESONLY` classes,
405 rows sit at a pc both sides carry a row for and disagree on the line. 134 are
within three lines -- the two `lineAt` readings, all now refused -- and **268 are
further out**: the block that had only ever been counted.

The census is a whole-module decompile with `--thread-count=1` and a
`PIPEDUMP`-gated print at four stages, joined to the rows by `(unit, reference
line)`. The instrumented tree is `diff -rq`-identical to the uninstrumented one,
so the dump is inert. 45 units, 38222 `hits()` entries, 473 `cuts()` refusals,
17710 `emit` decisions.

## Which stage lost each row

| stage | rows | share |
| --- | --- | --- |
| no placement was ever recorded with that line | **130** | 48.5% |
| the key occurs more than once and was dropped (`dup`) | **54** | 20.1% |
| the key no longer occurs in the text (`miss`) | **45** | 16.8% |
| a cut reached `emit` and was declined (`lost`) | **15** | 5.6% |
| a cut was dropped at the monotone floor | **13** | 4.9% |
| the class's unit is not in the dump (`genclass__init`) | 7 | 2.6% |
| a cut with that line fired elsewhere in the unit | 3 | 1.1% |
| the key's occurrence count did not match (`count`) | 1 | 0.4% |

**229 of the 268, 85%, are a placement that never reached the cut list at all**,
and **arbitration is 15 rows, 5.6%**. At line granularity the same front read
52 arbitration / 22 deficit / 15 reachable over 96 distinct lines; weighted by
rows the proportions invert completely.

For contrast, the 134 rows within three lines are 48 `fire` (a cut with that
line fired and the row is still wrong -- the `lineAt` readings), 29 `lost`, 19
`count`, 16 `floor`, 11 `dup`, 9 no placement.

## And 246 of the 268 are one file

| unit | rows | stages |
| --- | --- | --- |
| `cloiure/pprint/cl_format.clj` | **246** | no placement 130, dup 53, miss 45, floor 13, lost 3, fire 2 |
| (`genclass__init`, no unit) | 7 | |
| `cloiure/core.clj` | 5 | lost 4, dup 1 |
| `cloiure/main.clj` | 3 | lost 3 |
| `cloiure/genclass.clj` | 2 | count 1, fire 1 |
| `cloiure/pprint/dispatch.clj` | 2 | lost 2 |
| `cloiure/core_deftype.clj` | 2 | lost 2 |
| `cloiure/pprint/pprint_base.clj` | 1 | lost 1 |

**All 130 no-placement rows collapse onto one emitted line: `cl_format.clj:1327`.**

## The form is `(defdirectives …)` and it is 30 of the 123 differing classes

`cl_format.clj:1327` opens `(defdirectives (\A …) (\S …) …)`, a private macro
defined 6 lines above it whose expansion is
`(def ^{:private true} directive-table (hash-map ~@(mapcat process-directive-table-element directives)))`.
We emit the **expansion**: one `def` whose value is a 10760-character `hash-map`
literal, on one line, covering source lines 1327 to about 1620. Our emitted file
has **6 non-blank lines** in that whole range.

44 of the 123 differing classes are compiled from `cl_format.clj`, and **30 of
them have every reference row inside 1327-1625 and every one of our rows on line
1327**:

```
fn__26 fn__28 fn__38 fn__39 fn__40 fn__41 fn__43 fn__46 fn__51
fn__26$fn__1..5 fn__27$fn__1 fn__33$fn__1 fn__34$fn__1 fn__35$fn__1
fn__36$fn__1 fn__37$fn__1 fn__38$fn__1 fn__38$fn__2 fn__39$fn__1 fn__39$fn__2
fn__40$fn__1 fn__40$fn__2 fn__41$fn__1 fn__50$fn__1 fn__51$fn__1 fn__51$fn__2
```

That is **24% of the whole clj front in one top-level form**, and it is the
largest single reachable population found on this front.

## Where the placements go

Placements inside the form are not absent -- 289 reach `hits()`, of which 199
hit, 63 miss and 27 are dropped as duplicates, over 76 distinct wanted lines.
But **only 6 cuts with a line in that range ever reach `emit`** (3 no-ops, 3
lost) and 12 more are dropped at the monotone floor, so about 180 of the 199
surviving hits are collapsed inside `cuts()` before any filter runs -- `raw` and
`found` both `merge(..., Math::min)` onto a position, so an interior placement
that lands on a position the enclosing form already owns is minned down to the
form's own 1327.

Two directions follow and they are very different in cost. Resugaring
`defdirectives` puts each directive back on its own lines and is a genuine
inverse -- each map entry is `\A {:directive \A :params (array-map …) :flags
#{…} :bracket-info {} :generator-fn (fn …)}` and the macro call is
`(\A [ … ] #{…} {} #(…))` -- but it has to reproduce the expansion exactly and
it is a new resugarer. Giving the interior bodies cuts inside the emitted `def`
does not reproduce the source's text but would put the 30 classes' rows on the
right lines, which is all they differ in; it needs the `Math::min` collapse
understood first, and that is a change to `cuts()` with the whole module behind
it, so it wants the at-risk score before anything is built.
