# The arbitration side of the line tier, re-derived at `class=2718 differing=159` (2026-09-07)

Branch `lines-arbitration-a02bd8` off master `c68dacae`, worktree
`agent-a02bd8ea58fb1ed7f`. One whole-module instrumented decompile of this
worktree's own build for the build-wide census, one single-threaded instrumented
decompile of a 962-class slice for everything that needs the emitted text, and
`cljhalf.sh` over both for the class-level verdicts.

**The base is 159, not the 165 the brief carried nor the 161 the merged
`CLAUDE.md` had.** `CODE` 61, `LINES` 98 -- `pprint` 47 and non-`pprint` 51, the
same 51 the `lines-core-51` table names.

## The build-wide cut census on this base

| stage | cuts |
| --- | ---: |
| candidate positions reaching `cuts()` | 18341 |
| dropped, not `cuttable` | 350 |
| surviving to the filters | 17991 |
| dropped by the backward-`nail` reach filter | 27 |
| dropped by the monotone floor | 142 |
| reaching `emit` | 17387 |
| fired -- moved the cursor forward | 3550 |
| skipped, cursor already on that line | 11654 |
| **skipped wanting an earlier line -- genuinely lost** | **2183** |

2183 against the 2130 `doc/FRONT.md` records is the same population at a
different base. The three filter columns are far below the 1113 / 913 / 17 that
census reports because they are counted at the removal site rather than at the
position; the `emit` columns are the same question and they agree.

## 70% of the lost cuts are not lost to another cut

Over the single-threaded slice -- 962 classes, everything but `cloiure/core`,
`cloiure/pprint`, `cloiure/lang` and `cloiure/asm` -- 853 blocks, 6321 cuts and
**1687 lost**:

| the cut that blocked it | lost cuts | share |
| --- | ---: | ---: |
| **no cut at all -- the cursor was already past it when `emit` began** | **1180** | **69.9%** |
| a `hard` (exact) cut earlier in the same pass | 299 | 17.7% |
| a soft cut earlier in the same pass | 208 | 12.3% |

`Fn.write` enters `emit` with `out.line` at `max(previous, arityLine)`, so a cut
wanting a line below the arity's own recorded line is lost before a single
character of the body is written. **The arbitration question -- which of two
cuts wins -- is 507 of the 1687, not all of it**, and `doc/FRONT.md`'s eleven
scored discriminators already cover exactly that 507-shaped population. The
recorded census put "no blocker in the pass" at 316 of 2130; on this slice it is
1180 of 1687, and the difference is that this count resets the blocker per
`emit` call, which is once per arity.

Line-gap histogram of the 1687: gap 1 is 395, gap 2 is 380, gap 3 is 140, gap 4
is 78, gap 5 is 38. 59 have a gap of 452, all in one `def`-path block.

`settled` returns a kept prefix in 29 blocks of the slice and nothing in 9.
`DROPNAIL` fires 15 times and `DROPFLOOR` 54.

## The twelfth discriminator: the parent-line invariant, one form landed and one rejected

`LispReader.ListReader` attaches `:line` to a list at its **opening paren**, so a
list's recorded line is never greater than any list nested inside it. A cut
whose line exceeds a nested cut's line therefore has a wrong line, and the
obvious repair is to lower it to the nested minimum. `main$ex_str` is the shape
that suggests it: `(format "Syntax error macroexpanding ..." (if symbol ...) loc
(if spec ...))` is placed at **289** because `format` is direct-linked and writes
no row of its own, so `lineAt` at the invoke pc returns the line of its *last*
argument; the reference table has 281, 287, 289 at pcs 466, 572, 621 and we
produce 281, 289, 289.

**Two forms of the rule were built and measured build-wide.**

| variant | what it lowers a cut to | `differing=` | gained | lost |
| --- | --- | ---: | ---: | ---: |
| master | -- | **159** | -- | -- |
| v1 | the minimum line of any `(`-headed cut inside its `reach`, excluding its own binding vector | **162** | 6 | 9 |
| v2 | the same, restricted to *direct* `(`-headed children | **158** | 3 | 2 |

v1's six gains are `core$filter_methods$fn__1`,
`core$generate_class$emit_unsupported__1`, `core$load_data_reader_file$fn__1`,
`core$partition_by$fn__1$fn__1`, `pprint$check_flags` and `zip$up`; its nine
losses are `core$fn__88$fn__1$fn__1`, `core$load_lib`,
`java/basis/impl$read_edn`, `java/process$start$to_redirect__1`,
`pprint$pll_mod_body$inner__1`, `pprint$pprint_set$fn__1`,
`pprint$pprint_simple_code_list$fn__1`, `pprint$pprint_simple_list$fn__1` and
`pprint$pprint_vector$fn__1`. Seven of the nine were byte-identical before it.
Five of the six gains -- all but `pprint$check_flags` -- are in the 51-class
non-`pprint` `LINES` population, and all five are `other=0`, a pure
`LineNumberTable` difference.

v2's three gains are `core$filter_methods$fn__1`,
`core$partition_by$fn__1$fn__1` and `pprint$check_flags`; its two losses are
`pprint$pll_mod_body$inner__1` and `repl$pst`, both byte-identical before it.
`repl$pst` is the shape to beat: `repl.clj:255` is `(println (str (-> e class
.getSimpleName) " "` with both forms on one line, and v2 lowers the outer to 254,
which lets the `(str ...)` cut at 255 fire and break a line the source does not
break.

**The rule's reachability is small and was measurable before the build-wide
run.** Over the 6321 cuts of the slice, **5** violate the direct-child form of
the invariant and **13** the any-descendant form, and of the 1687 lost cuts
exactly **8** are freed by lowering the blocker. It will not grow. And v2 is not
a subset of v1 in its output even though it is strictly more restrictive in what
it lowers: lowering a cut changes which cuts the monotone floor keeps, so v2
perturbs `cloiure/repl.clj`, which v1 leaves alone.

**Why the losses happen even though the invariant is true.** The invariant holds
of the *source*, and both sides of the comparison are cut lines, either of which
can be the wrong one. `java/basis/impl$read_edn` is the case: the source has
`(with-open [rdr (PushbackReader. reader)] (let [val (edn/read ...)] ...))` at
line 25 and v1 lowers it to 23, because `reach` covers the whole subtree and a
grandchild inside the inner `let`'s binding vector carries a line the emitter
mis-attributed. `java/process$start$to_redirect__1` is the same with a
`^java.io.File`-tagged argument: `MetaReader` overwrites a form's read line with
its tag's, so a tagged child is not evidence about its parent either.

## What this leaves on the seam

`cuts()`, `settled`, `mono`, the two backward filters and `emit`'s cursor test
are the whole of the arbitration surface, and the population they can reach is
**507 lost cuts on the slice**, arbitrated 81.9% right with twelve
discriminators now scored and none beating "always prefer the earlier" as a
*preference*. The twelfth is not a preference -- it repairs one of the two lines
rather than choosing between them, which is why it is the one that moved -- and
it is worth one class. The 1180 that no cut blocks are the arity- and `def`-head
placement question, which is `arityLine`, `bodyLine` and `topLine` rather than
anything in `cuts()`, and it is the larger half of this tier by three to one.

## `settled` cannot return empty for a non-empty input

`settled` walks the distinct cut lines upward and returns the first suffix that
is `rising`. The highest floor keeps exactly the cuts whose line is the maximum,
which is a constant sequence and therefore rising, so with one cut or more it
always returns something. Over the slice it returns a kept suffix in 29 blocks
and nothing in 9, and **all 9 had zero cuts coming in**. A head recorded as
"`settled` returns nothing" -- `core$fn__82$fn__1`, the `with-open` thunk of the
`*cloiure-version*` form -- is a `cuts()` that produced nothing, and the cause
is upstream of `settled`: `lim > at` false, `places` empty, or no position
cuttable. What `settled` does discard is a low-line prefix, 12 cuts over the
slice.

## `cuttable` refuses 370 positions and 348 of them are offset 0

| preceded by | positions |
| --- | ---: |
| start of body (offset 0) | 348 |
| `^` | 14 |
| a space inside a string | 3 |
| `%` | 3 |
| other | 2 |

The 348 are the whole-body head that the `head`-context disjunct of 2026-09-07
already covers, and refusing the 14 is right: a cut between a `^tag` and its form
places the form on the previous line, which is exactly what `beforeTags` exists
to prevent. There is no reachable family here.
