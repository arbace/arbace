# The 23 reachable lines, resolved into four causes (2026-09-08)

Branch `lines23-aed29a` off master `63a77807`. **Base re-derived: `class=2718
differing=127 caused=0`.** Partition at 127: `CODE` 34, `LINESONLY` 87,
`POOLIDX` 6, `POOLONLY` 0; reachable `LINESONLY` after the write-offs is **55
classes and 165 rows**. The pipeline census over 45 per-unit decompiles is
`PLACE` from `record`, `HORPH`/`HDROP`/`HMISS` from `hits()` and
`CUT fire|skip <want> <cur> <pos> <text>` from `emit`.

At 127 the priority-ordered join reads **52 `CUTSKIP`, 22 `MISMATCH`, 9
`CUTFIRE`, 5 `ORPHAN`, 3 `AMBIG`, 3 `PLACED`, 2 `NEVER-PLACED`**. The 19 in the
last four buckets were then read one at a time against the dump, the emitted
text and the shipped source, and **the join's own labels are wrong for six of
them** -- a `CUT` record only says that *some* cut wanted that line, not that it
belonged to this row's form, and the priority order puts `CUTFIRE` above
`ORPHAN`. By evidence rather than by label they are four causes:

| cause | lines | classes |
| --- | ---: | --- |
| a `CloiureSugar` resugar orphans the placements keyed on its pre-rewrite text | **10** | 9 |
| a neighbouring key's cut fires between the wanted position and the form | **2** | 2 |
| a short key occurring more than once, dropped as ambiguous | **3** | 3 |
| no row at that pc at all, or nothing placed anywhere near | **4** | 3 |

## The resugar orphans, 10 of the 19

| class | wants | the orphaned key, and the resugar that ate it |
| --- | ---: | --- |
| `core$add_annotations` | 5627 | `(if temp__2__auto__2 (let [c temp__2__auto__2] …))` -- `if-let` |
| `core$print_throwable` | 535 | `(if temp__2__auto__4 (let [ft temp__2__auto__4] …))` -- `if-let` |
| `core/reducers$cat` | 269 | `(if :else (cloiure.core.reducers.Cat. …) nil)` -- `cond` |
| `pprint$pretty_character` | 498 | `(if (== base_char 127) "Control-?" (if :else (char base_char) nil))` -- `cond` |
| `core/VecSeq` | 90, 99 | `(or s ())`, `or__1__auto__`, `(next s)`, `(recur (inc i) (next s))` -- `and`/`or` |
| `core$for$emit_bind__1` | 4851 | `(seq (concat (list 'cloiure.core/loop) …))` -- the syntax quote |
| `core$doseq$step__1` | 3273 | `(seq (concat (list 'if) …))` -- the syntax quote |
| `core$fn__82$fn__1` | 7249 | `((^{:once true} fn* [] (try …)))` -- the `with-open` shape |
| `pprint$write_initial_lines$fn__1` | 351 | `(if prefix (let [w__1__auto__8 …] …))` -- an `if`/`let` fold |

**`rekey` exists for exactly this and does not reach the folds that matter.**
Instrumented over `core.clj` alone, **318 forms reach `rekey` carrying
`folded`**, and the `(if-let [c (resolve k)] …)` produced for
`core$add_annotations` is **not one of them**: the only folded form whose text
contains `resolve k` is its *enclosing* `doseq`, printed as
`FOLD line=null shut=5625`. The node whose key was orphaned is not in the tree
`rekey` walks by the time it walks it.

**Its evidence is already recorded and unused.** `ifLet` sets `out.shut = test`
on the form it produces, and `rekey`'s `folded` arm consults `shut` -- but only
when the form's own text has no placement. A candidate that consults `shut`
in the other arm too was built, `shape.sh` clean, and is **inert**: over
`core.clj` every one of the 23 folded forms that has both reads `held == line`,
and its whole-module radius is **one emitted file** (`pprint/pprint_base.clj`),
which is not any of the nine. Reverted; the population it would need is the
folds `rekey` never sees, and finding those is the next step rather than
widening the arm.

Module-wide there are **25317 orphaned keys**, so this is the reachable tip of a
much larger population. Three orphaning rewrites have already been closed --
`hoisted`'s string surgery by `resite` (`p < at`, not `p <= at`), `armCall`'s by
`repin`, and the tagged-form case by `cuts` walking `beforeTags` -- and these
nine name four more: `and`/`or`, `cond`, `if-let`/`when-let` and the syntax
quote.

## The neighbouring cut, 2 of the 19

`core$asm_type` wants 664 and lands on 665. `genclass.clj:663` is
`(let [strx (str c)]` and `:664` is `(Type/getObjectType`. Our text puts
`(let [strx` on 664 -- correct to within one -- and then a **second cut places
`(str c)` on 665**, which pushes `getObjectType` onto 665 with it. `(str c)` is
written on 663 in the source; its placement at 665 is simply wrong, and the cut
that fires for it is what moves the row. `repl$pst` at 255 against our 256 is
the same shape. This is a `record` question, not a `cuts` one: the key is placed
at a line it does not occupy.

## The ambiguous key, 3 of the 19

`core$some_fn$sp1__1` wants 7681 and the dump reads `HDROP 7681 7710 (p x)`,
`HDROP 7681 7710 p`, `HDROP 7681 7710 x`; `pprint$capitalize_word_writer$fn__3`
wants 1149 and reads `HDROP 1149 1152 (char x)`; `core$fn__82$fn__1` wants 7253
and reads `HDROP 7253 7267 G__1`. All five keys are one to five characters long
and occur more than once in their form's text with no `seconds` entry, so
`hits()` drops them. **This is the duplicate-text channel**, which now carries
seven measurements and one rule firing on one key, and these are three more
lines of its cost.

## No row, or nothing placed, 4 of the 19

`core$expand_method_impl_cache$fn__2` wants 533 and **our class has no row at
that pc at all** -- `pc=62 ref=533 our=None`, `pc=83 ref=534 our=None` -- while
cuts fire at both 533 and 534. Our text puts two forms on lines that already
carry a row, so the compiler emits none; that is a row-count difference and no
placement rule reaches it. `pprint$format_logical_block` wants 1278 and 1282 and
lands on 1279/1280 and 1283/1284 with **no placement recorded at either line**.
`core/VecSeq` wants 126 with no record of any kind.

## What is not here

The 52 `CUTSKIP` are the arbitration ceiling -- +496 of 2156 build-wide with 247
in one block and twelve failed discriminators -- and the 22 `MISMATCH` plus 16
of the 21 `PLACED` are the deficit key, proved unalignable in both directions
(`128 -> 128` head, which also removed two correct cuts in `gvec.clj`, and
`128 -> 129` tail).
