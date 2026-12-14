# The monotone floor and `emit`'s arbitration at `class=2718 differing=156` (2026-09-07)

Branch `lines-floor-a37507` off master `5df94740`, worktree
`agent-a37507e27aabdd5d7`. **The base is 156**, `cljhalf.sh class=2718
differing=156 caused=0` over this worktree's own build and its own decompile,
re-derived rather than trusted -- the brief carried 157. One whole-module instrumented decompile of this
worktree's own build, `diff -rq`-identical to the uninstrumented decompile of
the same build (**0 files**), so every number below is taken off the tree that
was measured. Two free `-e=`-context slice decompiles -- 782 classes without
`cloiure/core`, `cloiure/pprint`, `cloiure/lang` and `cloiure/asm`, and the 439
`cloiure/pprint` classes -- for the radius of each candidate before it cost a
gate.

## The build-wide cut census on this base

| stage | cuts |
| --- | ---: |
| reaching `emit` | 17440 |
| fired -- moved the cursor forward | 3560 |
| skipped, cursor already on that line | 11724 |
| **skipped wanting an earlier line -- genuinely lost** | **2156** |

321 of the 2156 are `hard` (exact placements) and **0** carry a column anchor.

## The 2156 partitioned by what a rule would have to change

| | cuts | share |
| --- | ---: | ---: |
| blocked by a `hard` cut earlier in the same `emit` | 921 | 42.7% |
| blocked by a soft cut earlier in the same `emit` | 763 | 35.4% |
| **no cut had fired -- the cursor was already past it at `emit` entry** | **472** | **21.9%** |

Split instead on the cursor at `emit` entry, which is the brief's split:
`want < entry` 478, `want == entry` 489, `want > entry` 1189. The two agree:
472 of the 478 below-entry cuts have no earlier firing cut, so **head placement
is 22% of this population build-wide** and the arbitration question is 78%,
where on the 962-class non-`core`/non-`pprint` slice of 2026-09-07 the ratio was
the other way round. The difference is `cloiure/core` and `cloiure/pprint`,
which the slice excluded and which carry the long blocks.

Line gap of the 1684 blocked: 516 at 1, 259 at 2, 115 at 3, 77 at 4, 87 at 5,
630 above 5.

## `settled`'s floor is exactly the cuts at or above the cursor, in the branch that uses it

`settled` returns the cuts at or above the lowest line floor whose remainder is
non-decreasing. Its kept list is non-decreasing and the floor is one of the cut
lines, so **the first kept cut's line is the floor**, and `head` -- which the
plain-`def` path takes from `valueCuts.get(0)[1]` -- **is the floor**. Every cut
`settled` discarded therefore has a line strictly below `head`, and
`gap(out, head, …)` puts the cursor at `head` before `emit` runs.

**So in the early-open branch, passing `raw` to `emit` instead of `settled(raw)`
is inert by construction**: every cut the floor removed is below the cursor and
`emit` would skip it anyway. Measured as well as proved -- the narrow candidate
that widens only the `!opened` fallback has **radius 0 files** over the
782-class slice.

The same argument covers the `opened` arm of the else branch, where `head` is
reset to `at` and `opened` requires `floor >= at`: the discarded cuts are below
`floor` but the cursor is at `at <= floor`, so a discarded cut can fire only if
its line lies strictly between them. Build-wide that is **4 blocks**:

| `at` | floor | cuts | fired under `settled` | fired under `raw` |
| ---: | ---: | ---: | ---: | ---: |
| 77 | 81 | 6 | 1 | 2 |
| 85 | 102 | 34 | 1 | 2 |
| 421 | 423 | 30 | 1 | 2 |
| **1327** | **1584** | **264** | **8** | **69** |

The last is `cl_format.clj`'s `directive-table`, the head of the
`DEFDIRECTIVES` write-off. `settled` walks its floors up past every wanted line
to the junk cut at 1584 and keeps 8; from the cursor the form is actually opened
at, 1327, the greedy prefix keeps 69.

## `emit`'s greedy arbitration against the maximum-cardinality selection

`emit` fires a cut when `cut[1] > out.line` and the cursor never moves back, so
it takes the greedy increasing subsequence of the cut lines in text order. The
maximum-cardinality one is a different selection, and re-scored offline over
every block of this build it beats greedy in **6 blocks of 2064 and by 115
cuts of 2156 lost**, of which **one block carries 107**: `gvec.clj`'s
`(deftype Vec …)` at line 169, 335 cuts, greedy 39 against 146. The other five
are +1, +1, +1, +2, +3. `cloiure/core$generate_class`'s 328-cut body is +1.

That re-derives `doc/DEAD-ENDS.md`, "The longest non-decreasing chain of cuts
instead of the greedy prefix (2026-09-04)" -- **12 gained, 31 lost** at
`differing=1117` -- at a base 960 classes lower, and the reachability has not
grown.

Weighting the selection so a `hard` cut counts three (or ten) instead of one
changes the chosen set in **190 blocks** and still nets **+115 cuts**, dropping
**270** greedy cuts to do it. `doc/FRONT.md`'s eleven-discriminator table
already scores the pairwise form of that preference -- `victim hard` fires 9,
gains 3, loses 6 -- so the global form is the same trade at scale.

## `to()` cannot go backwards, and the selection is the only escape

`CloiureWriter.Lines` is a cursor over an append-only `TextBuffer`: `to(target)`
appends line separators while `line < target` and there is no operation that
un-emits. Within one `emit` call the cursor moves only through `to()`, because
`append` never counts a newline and the emitted bodies are single-line by
construction (`preferred-line-length` is `Integer.MAX_VALUE`). So an `emit` call
is exactly "choose an increasing subsequence of the cut lines above the entry
line", and every question about going back to a lower line is the selection
question above. There is no third thing to change.

## The `DEFDIRECTIVES` write-off priced: 16 gained against 19 lost

The `!opened` arm of the plain-`def` path falls back to
`rising(raw) ? raw : Collections.emptyList()`, and `directive-table` is
`!opened` because `declared` is false: its 264-cut list descends, so **every cut
is thrown away and the whole table comes out on 1327**. Replacing that fallback
with `raw` -- which is the greedy prefix from the cursor, since `emit` fires a
cut only when `cut[1] > out.line` -- fires 69 of them and puts the directive
functions on the lines the reference wants: the emitted text carries content at
1367, 1368, 1369, 1370 and 1371, which is exactly `pprint$fn__26`'s reference
table `[1327, 1367..1371]`.

Measured by substituting that one emitted `cl_format.clj` into an otherwise
original tree with `cljone.sh`'s harness and `cmp`-ing all 429 `cloiure/pprint`
classes against `build/modules/alliin.cloiure`: **base 45 differing, candidate
48 -- 16 gained and 19 lost.**

| | classes |
| --- | --- |
| gained | `pprint$fn__26$fn__1`, `$fn__27$fn__1`, `$fn__33$fn__1`, `$fn__34$fn__1`, `$fn__35$fn__1`, `$fn__36$fn__1`, `$fn__37$fn__1`, `$fn__38$fn__1`, `$fn__38$fn__2`, `$fn__39$fn__1`, `$fn__39$fn__2`, `$fn__40$fn__1`, `$fn__40$fn__2`, `$fn__41$fn__1`, `$fn__51$fn__1`, `$fn__51$fn__2` |
| lost | `pprint$fn__27`, `$fn__29`, `$fn__30`, `$fn__31`, `$fn__32`, `$fn__33`, `$fn__34`, `$fn__35`, `$fn__36`, `$fn__37`, `$fn__42`, `$fn__44`, `$fn__45`, `$fn__47`, `$fn__48`, `$fn__49`, `$fn__50`, `$fn__52`, `$fn__53` |

Build-wide the same swap reads **`class=2718 differing=159`** against the base's
156, which is the +3 the isolated substitution predicted and the radius of the
change is one emitted file.

**All 19 lost were byte-identical before it**, `pprint$fn__52` and `$fn__53`
among them for the fifth time. The gained are the inner closures, whose lines
are the macro's *arguments*; the lost are the outer functions, whose line is the
`(defdirectives` call at 1327. The expansion interleaves them -- a 1327 form,
then a 1367 form, then another 1327 form -- so a forward-only cursor can honour
one set or the other and not both. **Today's side of that trade is the better
one by three classes**, which is the first number anyone has put on
`doc/OPEN-THREADS.md`'s "`defdirectives` is not invertible".

The narrow form of the change -- widening only the `!opened` fallback -- and the
wide form -- `valueCuts = raw` for the whole else branch -- produce a
**byte-identical `cl_format.clj`**, so the price is the same either way.

## The ceiling of `emit`'s arbitration, with an oracle: +496 of 2156

Since an `emit` call is exactly "choose an increasing subsequence of the cut
lines above the entry line", the best any rule inside `emit` could do is
computable. A DP over the cuts in offset order, with the cursor line as the
state and a cut counted as honoured whenever the cursor equals its line --
whether it fired or was already there -- gives the maximum honoured count per
block.

| | honoured | missed |
| --- | ---: | ---: |
| `emit` today (greedy) | 15284 | 2156 |
| **the optimum, oracle-chosen per block** | **15780** | **1660** |

**+496 cuts over 102 blocks of 2064**, and **247 of the 496 are one block** --
`gvec.clj`'s `(deftype Vec …)` at entry 169, 335 cuts. The next seven are +14,
+14, +9, +8, +7, +7 and +7; outside the `Vec` block the ceiling is +249 over
101 blocks, **2.5 cuts each**. So no arbitration rule inside `emit`, however
clever, can reach more than **23% of the lost cuts**, and half of that is one
`deftype`.

Two implementable families were scored against that ceiling and both are below
greedy, not merely below the optimum:

| policy | honoured | against greedy |
| --- | ---: | ---: |
| greedy (today) | 15284 | -- |
| maximum-cardinality subsequence | 15399 | +115 |
| suppress the cut prefix before the last cut wanting `<= entry` | 14314 | **-970** |
| the same, `== entry` only | 14385 | **-899** |
| the same, protecting only `hard` cuts | 15188 | **-96** |
| the best suppression point per block, oracle-chosen | 15398 | +114 |

The suppression family was the one idea the census suggested -- 489 lost cuts
want exactly the entry line, and a cut wanting the line the cursor is already on
is free -- and it is **worse than greedy in every form**, because the last cut
wanting `<= entry` is usually near the end of a long block, so protecting it
silences almost the whole block. Its oracle ceiling, +114, is the same order as
the maximum-cardinality one and both are a quarter of the true ceiling, which
means the reachable optimum is not a prefix rule and not a cardinality rule.
