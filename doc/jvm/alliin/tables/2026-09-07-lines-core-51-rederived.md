# The `core` half of `LINESONLY` re-derived at `class=2718 differing=174` (2026-09-07)

Branch `lines-core-51` off master `f961f667`, worktree `agent-a0d47ffec120e9518`.
One whole-module decompile of this worktree's own build with the placement
pipeline instrumented, and the `cljhalf.sh` AOT of that same tree, so the
emitted text, the dump and the class files compared all come from one run.
Toolkit: `agent-a2469ae0c5d6bbdcf`'s `lr/` copied and repathed.

**The base is 174, which is what the brief carried, and the population is not
what the 179-era table said it was.** Two scorer bugs are corrected below and
both change which surface a head belongs to.

## The partition at 174

| family | classes |
| --- | ---: |
| `CODE` | 60 |
| `LINESONLY` | 102 |
| `POOLIDX` | 12 |
| `POOLONLY` | **0** |

`LINESONLY` splits `pprint` 48, non-`pprint` 54. Of the 54, `genclass__init` is
the confirmed hash-order write-off and **2** -- `core$print_throwable` and
`main$repl_opt$fn__1` -- carry only a `LocalVariableTable` difference, leaving
**51 classes carrying 174 wrong `LineNumberTable` rows**.

## Two scorer corrections, and why the row count moved 144 -> 174

**`score.py` closed a fn body's block at its first `E-end`.**
`CloiureWriter.Fn.write` calls `emit` once per arity and the scorer set
`S['block'] = None` on the first one, so every record a later arity produced was
dropped and every row it carried fell outside `find_block`'s interval and landed
in `NOBLOCK`. `NOBLOCK` was 11 rows in 5 classes and is **1** once the block
stays open until the next `CTX`. `core$add_annotations` alone moves 6 rows to
`FIRED-WRONG` 4 and `ABSENT` 2.

**`rows.py` keys a method's table by pc through a `dict`, and Clojure emits two
rows at one pc.** Where the reference and our build disagree on the *first* of a
pair and agree on the second, the later row wins on both sides and the
difference vanishes. It also skips `<clinit>` entirely -- its javap header is
`public static {};`, which has no `(` -- and appends those rows to the previous
method. Comparing the two tables as ordered multisets instead gives **182 rows in
52 classes**, against the 135 the `dict` reported. The classes that move most are
the ones whose tables differ in *length*: `core$Throwable__GT_map$base__1` 1 ->
11, `core$expand_method_impl_cache$fn__2` 2 -> 10, `core/VecSeq` 2 -> 10,
`core$seq_to_map_for_destructuring` 1 -> 5. Three classes the 179-era table
called `LocalVariableTable`-only -- `core$assert_valid_fdecl$fn__1`,
`test$test_vars$fn__1` and `test$test_vars$fn__2` -- have line rows after all.

## Per-stage, over the 51

| stage | rows |
| --- | ---: |
| `NOHIT-SECONDS` | 33 |
| `FIRED-WRONG` | 33 |
| `SKIPPED` | 33 |
| `NOEMIT` | 13 |
| `ROWCOUNT` | 6 |
| `FILTERED` | 6 |
| `ABSENT` | 4 |
| `MERGED` | 4 |
| `NOKEY` | 2 |
| `NOBLOCK` | 1 |

(the stage tally is the `dict`-based scorer's, so it is over its own 135 rows and
under-counts the `ROWCOUNT` classes; the multiset count above is the population.)

## Reachability

`mono`'s test -- the reference table of the row's own method already carries a
higher line at an earlier pc -- puts **101 rows reachable** and **28 in 14
classes backward-unreachable**, of which `genclass__init`'s 6 are the write-off.
The 13 that remain are `core$add_annotations` (3), `repl$doc` (3),
`core$deref_as_map` (2), `core$fn__82$fn__1` (2),
`core$generate_class$emit_forwarding_method__1` (2), `core$slurp` (2),
`main$ex_str` (2), and one each in `core$derive`,
`core$generate_proxy$gen_method__1`, `core$load_libs`, `core$some_fn$sp1__1`,
`core/reducers$cat` and `reflect$typesym`.

## The head, with the probe behind each

| rows | class | file | cause | surface |
| ---: | --- | --- | --- | --- |
| 24 | `core$generate_class$emit_forwarding_method__1` | genclass.clj | `generate_class`'s own text emits `(.pop gen)` ten times against eight recorded lines, so `hits()` never pairs the bracketed keys | **CODE tier** |
| 11 | `core$Throwable__GT_map$base__1` | core_print.clj | the tables differ in *length*, not in placement | **CODE tier** |
| 10 | `core$expand_method_impl_cache$fn__2` | core_deftype.clj | the same | **CODE tier** |
| 10 | `core/VecSeq` | gvec.clj | the same, in `chunkedMore` and `more` | **CODE tier** |
| 8 | `genclass__init` | genclass.clj | hash-order write-off, `NOEMIT`, deltas 2 4 6 8 11 13 15 17 | write-off |
| 6 | `core$add_annotations` | core.clj | `FIRED-WRONG` 4 and `ABSENT` 2 after the block fix; 3 rows backward | cuts, but 3 of 6 unreachable |
| 6 | `core$fn__82$fn__1` | core.clj | the `with-open` thunk of the `*cloiure-version*` top-level form, whole form on one line, `settled` returns nothing | `settled` |
| 6 | `repl/deps$sync_deps` | deps.clj | the body's own `(let ...)` at text offset 0, refused by `cuttable` | **closed by this round** |
| 5 | `core$fn__88$fn__1$fn__1$fn__1` / `$fn__2` | core.clj | the `doseq` expansion's second `recur` took `core.clj:8137` from the `try` thunk | sugar |
| 5 | `core$generate_class$emit_get_var__1` | genclass.clj | the `emit_forwarding_method__1` duplication one level down | **CODE tier** |
| 5 | `core$generate_proxy$gen_method__1` | core_proxy.clj | `FIRED-WRONG` 3, 1 row backward | cuts |
| 5 | `core$seq_to_map_for_destructuring` | core.clj | table length | **CODE tier** |
| 4 | `core$destmap_STAR_$bk__1` | core.clj | whole class shifted -5, its `<init>` row wrong | class-entry line |
| 4 | `core/reducers$cat` | reducers.clj | one row each way, -1 and +1 | cuts |
| 4 | `main$ex_str` | main.clj | `SKIPPED`, deltas -2 -7 -12 -23, 2 backward | arbitration |
| 4 | `repl$doc` | repl.clj | the emitter merged the `if-let`'s else `cond` into one `cond`, so `repl.clj:138` has no form | sugar |

The tail is 35 classes of 1 to 3 rows with no two sharing a cause.

## The whole-class-shift sub-family, six classes

Six classes have their **own `<init>` row** wrong as well as their body's, which
means the host form was written on the wrong line rather than anything inside it:
`core$destmap_STAR_$bk__1` (-5), `core$fn__82$fn__1` (+1),
`core$fn__88$fn__1$fn__1$fn__1` and `$fn__2` (+1),
`core$load_all$fn__1$fn__1` (-1) and `main$repl$fn__2` (-1). The last two are the
`#()` reader-metadata write-off priced in `doc/NOTES.md` at one class against a
radius of 74 `(fn [] ` occurrences.

## What closed here, and what the census says about the rest of `cuts()`

`repl/deps$sync_deps` closed: offset 0 is now cuttable in a `head` context when
a placement's key spans the whole body text. `doc/RULES.md` has the rule.
The instrumented census says the new disjunct is reachable at **26 sites in 24
arities, 21 of them in classes that are already byte-identical**, and it costs
none of them -- 25 of the 26 cuts are dropped again by the monotone floor filter
or skipped by `emit`. The radius on the emitted tree is **one file**.

## The `for` comprehension is monotone-unreachable and `FILTERED` proves it

`core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1` and its `$fn__1` child
each want two rows at `core_proxy.clj:231` and get 230. Three positions in the
body text carry line 231 and all three are `cuttable`, and no cut survives:
`hard` cuts at 230 sit *after* them in text order -- the `for` expansion's
chunked and unchunked arms both return to the `for` head's line -- so the
monotone floor filter drops every 231. `core$for$emit_bind__1`'s two rows are the
same shape through a syntax-quoted `(cloiure.core/fn ~giter [~gxs] ...)`. A
monotone cursor cannot produce a table that goes 230, 231, 230, 231, so these 6
rows are a write-off of the same kind as `pprint`'s `DEFDIRECTIVES`.

## `core$array_map` is an emission and not a placement

Its one differing row is the reference's `line 4391: 0` from
`(. cloiure.lang.PersistentArrayMap EMPTY)`, a `StaticFieldExpr` that writes a
row where our `{}` is a `ConstantExpr` that writes none. No cut reaches it and
the reverse emission is priced in CLAUDE.md at ten classes of `cljround.sh`.

## What this half is not

`cuts()`, `emit()`, `cuttable()`, `settled`/`rising`, `bodyLine`, `arityLine` and
`lineOf` are the blocker for **one** of the sixteen heads above, and that one is
closed. Four heads are the `CODE` tier and are another agent's surface -- and the
multiset re-count moved three of them there, which the 179-era table had as
one- and two-row line defects. Two are sugar, one is the class-entry `#()`
question, one is `settled` on a bootstrap top-level form, and the rest are
backward-unreachable or arbitration losses the 81.9% figure in CLAUDE.md already
prices.
