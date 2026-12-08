# `RECURDUP`, `SLOTS` and `RECURSHARE` at 288: 40 classes, a partition each (2026-09-06)

Measured on a worktree decompile of `320a73dd` plus the `letBind` rule, against
`build/modules/alliin.cloiure`. `delta now` uses `mass.py`'s normalisation --
pool indices folded, branch targets dropped, slot operands kept -- so it is
comparable with the `mass at 290` column the population was ranked by, and the
four partition columns sum to it. `peel refusals` counts `CloiureBody.peeled`
calls by outcome over a whole-module instrumented decompile and is per
*attempt*, not per site: the renderer re-runs a body many times under
`attempt()`, so read the proportions and not the numbers.

The population carried 2539 of the front's 6428 instruction mass at 290 and
carries **2513** at 288: `->` and `->>` closed and nothing else moved.

| mass at 290 | class | family | delta now | loads/stores | nop+athrow | aconst_null | other | peel refusals (attempts) |
| ---: | --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| 902 | `cloiure/core$generate_class.class` | RECURDUP | 902 | 862 | 12 | 13 | 15 | notdo0:13168 outside-last:2368 ok:1568 |
| 452 | `cloiure/core$generate_proxy.class` | SLOTS | 452 | 452 | 0 | 0 | 0 | notdo0:110 outside-last:36 atlast:32 |
| 158 | `cloiure/core$destvec_STAR_.class` | RECURDUP | 158 | 90 | 3 | 5 | 60 | atlast:16 notdo0:8 |
| 151 | `cloiure/core$refer.class` | RECURDUP | 151 | 124 | 12 | 5 | 10 | notdo0:40 atlast:18 ok:2 |
| 95 | `cloiure/core$add_annotations.class` | RECURDUP | 95 | 50 | 18 | 6 | 21 | notdo0:24 strands-last:4 atlast:2 |
| 81 | `cloiure/core$destmap_STAR_$fn__4$fn__1.class` | RECURDUP | 81 | 36 | 3 | 8 | 34 | notdo0:48 |
| 68 | `cloiure/pprint$pprint_ns_reference$fn__1.class` | RECURDUP | 68 | 53 | 9 | 0 | 6 | notdo0:58 strands-last:16 shorter-last:8 |
| 47 | `cloiure/pprint$write_initial_lines$fn__1.class` | RECURDUP | 47 | 32 | 6 | 2 | 7 | notdo0:14 strands-last:8 outside-last:6 |
| 42 | `cloiure/core$destmap_STAR_$fn__4.class` | RECURDUP | 42 | 25 | 3 | 8 | 6 | notdo0:1536 |
| 34 | `cloiure/pprint$pprint_ns$fn__1.class` | SLOTS | 34 | 34 | 0 | 0 | 0 | notdo0:240 outside-last:96 ok:72 |
| 33 | `cloiure/test$test_vars$fn__2.class` | RECURDUP | 33 | 18 | 6 | 2 | 7 | notdo0:8 atlast:2 |
| 33 | `cloiure/test$test_vars$fn__1.class` | RECURDUP | 33 | 18 | 6 | 2 | 7 | notdo0:8 atlast:2 |
| 33 | `cloiure/core$load_libs.class` | RECURDUP | 33 | 18 | 6 | 4 | 5 | notdo0:52 outside-last:16 atlast:8 |
| 33 | `cloiure/core$assert_same_protocol.class` | RECURDUP | 33 | 18 | 6 | 2 | 7 | notdo0:36 atlast:2 |
| 31 | `cloiure/repl$find_doc.class` | RECURSHARE | 31 | 16 | 6 | 2 | 7 | notdo0:16 atlast:6 |
| 28 | `cloiure/core$vector_of.class` | SLOTS | 28 | 28 | 0 | 0 | 0 | atlast:18 notdo0:10 |
| 26 | `cloiure/core/server$accept_connection.class` | SLOTS | 26 | 26 | 0 | 0 | 0 | ok:4 notdo0:2 |
| 22 | `cloiure/pprint$write.class` | SLOTS | 22 | 22 | 0 | 0 | 0 | notdo0:50 readsfree-last:4 atlast:2 |
| 22 | `cloiure/core$min_key.class` | RECURSHARE | 22 | 11 | 4 | 2 | 5 | atlast:10 notdo0:4 |
| 22 | `cloiure/core$max_key.class` | RECURSHARE | 22 | 11 | 4 | 2 | 5 | atlast:10 notdo0:4 |
| 21 | `cloiure/core/VecSeq.class` | RECURSHARE | 21 | 6 | 4 | 2 | 9 | notdo0:11 |
| 20 | `cloiure/main$ex_triage.class` | SLOTS | 20 | 20 | 0 | 0 | 0 | notdo0:13216 atlast:320 outside-last:64 |
| 18 | `cloiure/pprint$pprint_ns_reference$fn__1$fn__3.class` | SLOTS | 18 | 18 | 0 | 0 | 0 | notdo0:240 outside-last:72 shorter-last:32 |
| 18 | `cloiure/pprint$pprint_let$fn__1.class` | SLOTS | 18 | 18 | 0 | 0 | 0 | outside-last:12 notdo0:10 ok:4 |
| 18 | `cloiure/pprint$pprint_defn$fn__1.class` | SLOTS | 18 | 18 | 0 | 0 | 0 | notdo0:136 outside-last:56 ok:24 |
| 15 | `cloiure/pprint$add_english_scales.class` | RECURDUP | 15 | 8 | 3 | 1 | 3 | notdo0:4 atlast:2 |
| 14 | `cloiure/pprint$justify_clauses.class` | RECURDUP | 14 | 7 | 3 | 1 | 3 | atlast:196 notdo0:112 ok:8 |
| 13 | `cloiure/core$__GT__GT_.class` | RECURDUP | 0 | 0 | 0 | 0 | 0 | notdo0:6 |
| 13 | `cloiure/core$__GT_.class` | RECURDUP | 0 | 0 | 0 | 0 | 0 | notdo0:6 |
| 10 | `cloiure/string$escape.class` | RECURDUP | 10 | 5 | 3 | 1 | 1 | strands-last:2 notdo0:2 atlast:2 |
| 9 | `cloiure/core$filter$fn__2.class` | RECURDUP | 9 | 2 | 3 | 1 | 3 | notdo0:12 ok:2 outside-last:2 |
| 8 | `cloiure/test$run_test.class` | SLOTS | 8 | 8 | 0 | 0 | 0 | atlast:2 |
| 8 | `cloiure/pprint$pprint.class` | SLOTS | 8 | 8 | 0 | 0 | 0 | atlast:4 |
| 8 | `cloiure/main$report_error.class` | SLOTS | 8 | 8 | 0 | 0 | 0 | atlast:40 outside-last:4 |
| 6 | `cloiure/pprint$fn__5.class` | SLOTS | 6 | 6 | 0 | 0 | 0 | outside-last:2 ok:2 notdo0:1 |
| 6 | `cloiure/main$repl$read_eval_print__1$fn__1.class` | SLOTS | 6 | 6 | 0 | 0 | 0 |  |
| 6 | `cloiure/main$renumbering_read.class` | SLOTS | 6 | 6 | 0 | 0 | 0 | atlast:52 notdo0:16 ok:4 |
| 6 | `cloiure/java/browse$browse_url.class` | SLOTS | 6 | 6 | 0 | 0 | 0 | notdo0:4 atlast:4 outside-last:2 |
| 5 | `cloiure/main$repl.class` | RECURDUP | 5 | 0 | 3 | 1 | 1 | atlast:84 ok:4 |
| 4 | `cloiure/pprint$compile_directive.class` | SLOTS | 4 | 4 | 0 | 0 | 0 | atlast:56 notdo0:28 |

## The peel census, whole module, by outcome

A `getenv`-gated print at `CloiureBody.peeled` recording which of its own
predicates refused, over a decompile of `alliin.cloiure` whose output is
`diff -rq`-identical to the uninstrumented one. **60086 calls, 3766 distinct
(class, binding, scope-end) sites**:

| outcome | calls | distinct sites |
| --- | ---: | ---: |
| `notdo0` -- the continuation is not a `(do A B)` at all | 37241 | 1531 |
| `atlast` -- the binding's scope runs to the method's end | 15384 | 1958 |
| `outside` -- the last candidate tail starts before the scope ends | 3489 | 177 |
| peeled | 2398 | 109 |
| `strands` -- the tail strands a `recur` | 982 | 33 |
| `shorter` -- the tail mentions a local closing no later | 559 | 6 |
| `readsfree` -- the tail mentions the name | 33 | 13 |

`atlast` is a correct refusal by construction and `notdo0` is the documented
wall. Within the 40 classes of this population the same census is 366 `notdo0`,
207 `atlast`, 47 `outside`, 31 peeled, 23 `strands`, 7 `readsfree`, 5 `shorter`,
and the `notdo0` continuations are the two shapes the 2026-09-05 census named --
`(let [` and `(if ` -- in the same proportion.

## The static-initialiser `let` in `generate_class` is a pass-ordering fact

`doc/FRONT.md`'s "`core$generate_class`'s 992, taken apart" prices closing
`(let [gen ...])` after `(.endMethod gen)` at 138 and does not say why the peel
refuses it. It is not `notdo` and it is not `atlast`; the log line is

```
PEEL cloiure/core$generate_class gen outside-last end=2140 steps=1
     head=(loop~[chunk_7~(seq~var_fields)~chunk_6~nil~i_7~0~i_6~0]~(if
```

`gen`'s `LocalVariableTable` row is `1605+535`, so its scope ends at 2140 and
`lv.getEnd() < last` passes. The walk takes one step past `(.visitCode gen)` and
the whole rest of the method is *inside* the `doseq`'s raw `loop`, whose own
start offset is below 2140, so `outside` refuses -- and the chain then stops
because a `loop` is not a `(do A B)`. The `(do (doseq ...) REST)` shape the peel
wants is built later, by `CloiureSugar.doseq`, which lifts the loop's exit
continuation out and is among the last things that run. **The peel is asked
before its evidence exists.** Reaching it means peeling after sugaring -- a
post-pass over the sugared form tree carrying each binding's
`LocalVariableTable` scope -- which is a different architecture from the
render-time peel, and the census prices its whole reach at the 128 attempt rows
whose rejected tail is a `(loop [`: **two sites**.

## What the duplicated continuation is, scanned rather than argued

The emitted tree was scanned for every `(if c A B)` whose two arms share a
trailing sub-form, in three shapes. **PAIR** -- both arms `(let [N A] TAIL)`
with the same `N` and identical TAIL -- is **3 sites**, all in
`cloiure/core.clj`, of which the rule this table's measurement landed takes 2;
the third is declined at `ifCore`'s guard. **CHAIN**
-- both arms a `let` or `loop` chain of any length with identical binding names
and identical tail -- is **0**. **DOTAIL** -- both arms `(do ... T)` with
identical `T` -- is **0**, because `splitRecur` has already taken every one where
`T` is a `recur` and there are none where it is not.

So the remaining 38 classes do **not** duplicate a continuation the emitter can
see as duplicated text. `doc/RULES.md`'s "A `recur` both arms end in belongs
after the `if`" already recorded the reason for the largest member:
`generate_class` reaches that decision at 2304 sites and **every one has the two
arms recurring with different arguments**, so there is no shared text at all.
What those want is the statement `if` with the continuation left after it, which
is `doc/OPEN-THREADS.md`'s guard-cut generalisation and needs a second
discriminator. **`RECURDUP`'s remainder, `SLOTS`' remainder and the saturated
guard cut are one wall, measured here from a third side.**
