# The front at 124, and the drop census repaired (2026-09-08)

Branch `census-front-aed29a` off master `bafe77bd`. **Base re-derived: `class=2718
differing=124 caused=0`.** One whole-module decompile of this worktree's own
build, the `cljhalf.sh` AOT of it, and two instrumented 45-unit censuses.

## The census the `folded` hook could not take

`doc/tables/2026-09-08-orphaning-rewrites-16317.md` counted dropped spans by
hooking `CloiureSugar.folded`, and `folded` is reached only from `rewrite`'s
nineteen matchers. Hooking every **stage boundary** of `arity` and `top`
instead -- span set before, span set after, difference printed -- is complete:

| stage | spans lost | distinct |
| --- | ---: | ---: |
| `rewrite` | 13043 | 6457 |
| **`quotes`** | **5113** | 3256 |
| **`merged`** | **1847** | 1697 |
| `onceOrMulti` | 612 | 249 |
| `lift` | 68 | 16 |
| `sunkScope` | 11 | 11 |
| `pushTags` | 7 | 7 |
| `conditions` | 2 | 2 |
| | **20703** | |

**Seven stages besides `rewrite` drop spans and not one of them goes through
`folded`** -- 7660 spans, **37% of the total**, invisible to the old
instrument. `quotes` alone is 5113, and `quotes` is exactly where the rule that
landed this week lives, which is why the old census attributed its orphans to
`destructure` and `assertArgs` -- matchers that merely ran later on trees that
already held the backquote forms.

**And `rewrite`'s own share is 13043 net, not 16317.** The `folded` hook counts
per fold *event*, so a span dropped at a nested fold and again at its parent is
counted twice. The per-matcher table in the earlier file is still the right
ranking *within* `rewrite` -- `destructure` 5561, `doseq` 2459, `andOr` 2438,
`ifLet` 1051 -- but it is a count of events, not of spans, and it omits 37% of
the population. The three consumptions written off from it stand on the code
rather than on those counts, which is why they are safe.

This census is taken **after** the `shape` carry landed, so 5113 is what
`quotes` still drops.

## The four-way partition at 124

| family | at 134 | at 128 | at 127 | **at 124** |
| --- | ---: | ---: | ---: | ---: |
| `CODE` | 38 | 35 | 34 | **34** |
| `LINESONLY` | 90 | 87 | 87 | **84** |
| `POOLIDX` | 6 | 6 | 6 | **6** |
| `POOLONLY` | 0 | 0 | 0 | **0** |

`LINESONLY` is 407 rows wrong (814 counting both sides). Netting the 30
`defdirectives`, `genclass__init` and `main$repl_opt$fn__1` leaves **52 classes
and 316 rows**, from 55 and 330 at 128.

| file | classes | rows (both sides) |
| --- | ---: | ---: |
| `cloiure/core` | 24 | 137 |
| `cloiure/pprint` | 16 | 92 |
| `cloiure/main` | 3 | 50 |
| `cloiure/repl` | 2 | 10 |
| five singletons | 7 | 27 |

Head: `core$generate_class$emit_forwarding_method__1` **42**, `main$ex_triage`
**38**, `pprint$format_ordinal_english` 14, `pprint$pll_mod_body$inner__1` 12,
`pprint$collect_clauses$fn__1` 12, `core$fn__82$fn__1` 12,
`core$generate_class$emit_get_var__1` 10.

## The per-cause split at 124

Over the 92 distinct reference lines the 52 classes get wrong:

| cause | at 128 | **at 124** |
| --- | ---: | ---: |
| a cut was computed and `emit` declined it | 52 | **52** |
| the key's occurrence count did not match its recorded lines | 22 | **22** |
| a cut fired and the row still landed elsewhere | 9 | **7** |
| the key vanished from the text | 5 | **3** |
| the key was dropped as ambiguous | 3 | **3** |
| a placement exists and no cut was computed | 3 | **3** |
| never placed | 2 | **2** |

**Only the last five rows have moved and only by the two syntax-quote classes**
this week's rule closed. The 52 `CUTSKIP` are the arbitration ceiling and the 22
`MISMATCH` plus 16 of the `PLACED` are the deficit key, both closed with their
measurements. What is left reachable is **15 lines in 11 classes**:

| class | wants | cause |
| --- | --- | --- |
| `core$asm_type` | 664 | a neighbouring key's cut (`(str c)` placed at 665, written on `genclass.clj:663`) |
| `repl$pst` | 255 | the same |
| `core$expand_method_impl_cache$fn__2` | 533 | no row at that pc at all |
| `core/VecSeq` | 90, 99, 126 | two are pcs with no row at all; 99 is an off-by-one opening |
| `pprint$pretty_character` | 498 | `cond` consuming the inner `if` -- a consumption, written off |
| `core$fn__82$fn__1` | 7249, 7253 | `withOpen` consuming the `((^{:once true} fn* [] …))` wrapper; 7253 ambiguous |
| `core$print_throwable` | 535 | `ifLet` consuming the inner `if` |
| `core/reducers$cat` | 269 | the **arity head** is a line late; the `cond`'s line follows |
| `core$some_fn$sp1__1` | 7681 | ambiguous short key |
| `pprint$capitalize_word_writer$fn__3` | 1149 | ambiguous short key |
| `pprint$format_logical_block` | 1278, 1282 | nothing placed at either |

Two of the fifteen are the neighbouring-cut shape, which is `record`'s question
and the only one of the four mechanisms with no measurement against it yet.
