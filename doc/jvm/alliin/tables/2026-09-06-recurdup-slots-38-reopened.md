# `RECURDUP`, `SLOTS` and `RECURSHARE` at 262: reopened by a hand patch (2026-09-06)

`doc/tables/2026-09-06-recurdup-slots-40.md` closed this population from the
*continuation* side: for 38 of the 40 the emitted text does not contain the
continuation twice, `core$generate_class` reaches `ifCore`'s shared-tail
decision at 2304 sites with different arguments at every one, and a `peeled`
census over the whole module gives 3766 distinct sites of which 109 peel. All
of that stands. **What it does not establish is that the classes are
unreachable**, and the specimen it names is reachable: `cloiure/core$refer`
goes from `delta 151` to **`delta 0`** on `cljone.sh` under a hand patch, with
only `LineNumberTable` rows left, which the line front owns.

**Both halves landed on 2026-09-06 and `cloiure/core$refer` is instruction
identical.** `CloiureBody.guardSunk` is the sink and `CloiureBody.rawNils`/
`nilAtArm` is the fourth disjunct of the guard cut; `doc/RULES.md` has both and
`doc/NOTES.md` the derivation. The numbers below are pre-`doseq`-resugarer: the
reproduction after it reads 114 -> 8 -> 0 rather than 151 -> 49 -> 0. The other
37 rows stand.

## The hand patch, in two halves

Measured with `./test/cljone.sh` against `build/modules/alliin.cloiure`, one
emitted `cloiure/core.clj` substituted into an otherwise-original tree.

| state | delta | plus | minus |
| --- | ---: | ---: | ---: |
| the round's own emission | 151 | 95 | 56 |
| the `or` sunk into `ns`'s initialiser | **49** | 43 | 6 |
| plus the two `when-not` guards | **0** | 0 | 0 |

**Half one is the recorded sink and it is worth 102 of the 151.** The source is
`(let [ns (or (find-ns ns-sym) (throw …)) fs …] …)`; we emit

```clojure
(let [or__1__auto__ (find-ns ns-sym)]
  (do (if or__1__auto__ nil (throw …))
      (let [ns or__1__auto__ fs …] …)))
```

so `or__1__auto__` never gives its slot back and every binding after it sits one
higher — the reference stores `ns` into slot 2, we store it into slot 3, and 73
loads and stores follow. The patch is the shape the source has:

```clojure
(let [ns (let [or__1__auto__ (find-ns ns-sym)]
           (if or__1__auto__ or__1__auto__ (throw …)))
      fs …] …)
```

**The shape is one site in the whole emitted tree.** A scanner over the 45
emitted `.clj` for `(let [N INIT] (do (if N …) …))` finds **3**, of which only
`refer`'s has the `nil` then-arm that marks a hoisted value; `(if X nil (throw`
occurs **once**.

**Half two is the `when-not` guard and it is worth the other 49.** The `doseq`
body is `(when-not (exclude sym) (let [v …] (when-not v (throw …)) (. *ns* …)))`
followed by the loop's `recur`. We fold the continuation into the arm that does
not throw and duplicate the `recur` into both:

```clojure
(if (exclude sym) (recur …) (let [v (nspublics sym)] (if v (do (.refer …) (recur …)) (throw …))))
```

against the reference's

```clojure
(do (if (exclude sym) nil (let [v (nspublics sym)] (do (if v nil (throw …)) (.refer …))))
    (recur …))
```

**The evidence for it is in the class file and it is countable.** Clojure emits
`aconst_null; pop` for a statement-context `nil` arm: `javap -p -c` over the two
builds of `cloiure/core$refer` gives **5 such pairs in the reference against 2 in
ours**, so three `when-not` arms are missing by exactly the count the shape
predicts.

## The rule that would build it already exists and is not reached

`CloiureBody.ifCore`'s guard cut at the `cut.equals(thenFalls ? a : b)` block
emits `(do (if c nil KEPT) TAIL)` from exactly this material, gated on
`nilGuard` -- `nilAtJoin(fallTo) || nilPop(then) + nilPop(els) > 0 &&
!nilBetween(is, fallTo)`. A `getenv`-gated print at that condition over a
decompile of the 1513 classes of the `cloiure.core` group, whose output is
identical to the round's:

| the gate | attempts |
| --- | ---: |
| `nilg=false` kept arm not a throw | 3173 |
| `nilg=false` **kept arm a bare throw** | **287** |
| `nilg=true join=true` | 267 |
| `nilg=false pop=2 btw=true` | 128 |
| `nilg=true join=true` kept a throw | 55 |
| `nilg=true join=false pop=1` | 44 |
| the rest | 33 |

The 287 are 13 classes: `core$generate_class` 128, `core$destmap_STAR_` 128,
`core$case$assoc_test__1` 8, `core/server$validate_opts` 4,
`core$destvec_STAR_` 4, `core$assert_valid_fdecl` 3, and seven more at 1 or 2.
Two of the thirteen are in this population -- `generate_class`, the largest
member at 902, and `destvec_STAR_` at 158.

**`cloiure/core$refer` is not among them**: its guard never reaches that
condition at all, so the material the cut needs is not `stats[i+1]` there.

## `armRest` is not the channel, and `doc/FRONT.md` says it is

`doc/FRONT.md`'s "`RECURDUP` and `SLOTS` are one question seen twice" explains
the folded continuation as `breakDest` requiring an empty arm, `armRest` handing
the continuation to it through `fallInto`, and `thenFalls` therefore being
false. Instrumented, `armRest` returns non-null at **4 call sites in 2 classes**
over the whole `cloiure.core` group -- `core/server$resolve_fn` twice and
`core$cond` twice -- and at **0** in any member of this population. Whatever
folds the continuation into the arm, it is not that.

## What was built and did not move

**A probe that suppresses `armRest` for one `if` so the guard cut can see the
arm fall.** A `noArm` field read and cleared at the top of `ifCore`, an
`attempt` re-entry taken when either arm has an `armRest` and `nilGuard` holds,
and an `IfStatement cutIs` field so the re-entry is accepted only when this
level's guard cut is what produced it. `shape ok`, compiles, and **completely
inert**: the emitted tree is `diff -rq`-identical to the round's over all 229
files and `cljhalf.sh` reports `class=2718 differing=262` unchanged. It was
written against `doc/FRONT.md`'s explanation, and the explanation is wrong.

## Widening `nilGuard` to accept a bare-throw kept arm: measured, and it is a wash

The one-line change `nilGuard(is, then, els, fallTo) || bareThrow(thenFalls ? b : a)`
is what the 287 attempts license. It fires: over the `cloiure.core` group it
moves 18 lines of `core.clj`, 8 of `genclass.clj` and 4 of `core_deftype.clj`.
Priced with `cljone.sh` on the two members of this population it reaches:

| class | mass before | mass after |
| --- | ---: | ---: |
| `cloiure/core$generate_class` | 902 | **898** |
| `cloiure/core$destvec_STAR_` | 158 | **160** |

Four instructions gained on the largest class in the front and two lost on the
third largest, and the emission is longer at every site it fires -- one extra
`(do ` and one extra `nil`, which is the column tax. Not landed, and the
whole-tree `cljhalf.sh` number was **not** taken: the gate was held for the rest
of the session, so nothing is known here about the eleven classes it reaches
outside this population.

## The 38, per class

`mass` is `test/classify/mass.py`'s normalised two-way opcode delta at 262.
`first LVT difference` is the earliest `(start, length, slot, name)` row on
which the two `LocalVariableTable`s disagree, sorted by start; it is what says
whether the class is a scope difference (same start and slot, different length),
a slot shift, or a different binding altogether. `cut` says whether the class
reaches `ifCore`'s guard cut with a bare-throw kept arm, from the census above;
it is `-` for the 23 classes outside the `cloiure.core` group, which was not
censused.

| mass | class | family | first LVT difference | cut |
| ---: | --- | --- | --- | --- |
| 902 | `core$generate_class` | RECURDUP | `(1110,40,55,temp__2__auto__1)` / `(1064,92,55,…)` | 128 |
| 452 | `core$generate_proxy` | SLOTS | `(1472,99,18,m)` / `(1988,45,57,meth)` | 0 |
| 158 | `core$destvec_STAR_` | RECURDUP | `(53,62,8,ret)` / `(152,532,14,firstb)` | 4 |
| 151 | `core$refer` | RECURDUP | `(5,50,2,or__1__auto__1)` / `(122,24,6,…)` | 0 |
| 95 | `core$add_annotations` | RECURDUP | `(206,23,14,av)` / `(206,47,14,av)` | 0 |
| 81 | `core$destmap_STAR_$fn__4$fn__1` | RECURDUP | `(289,37,9,or__1__auto__1)` / `(285,337,7,bk)` | 0 |
| 68 | `pprint$pprint_ns_reference$fn__1` | RECURDUP | `(40,46,1,format_in__2__auto__1)` / `(223,141,7,vec__3)` | - |
| 47 | `pprint$write_initial_lines$fn__1` | RECURDUP | `(552,19,10,w__1__auto__3)` / `(714,39,12,…)` | - |
| 42 | `core$destmap_STAR_$fn__4` | RECURDUP | `(380,511,10,subsel_QMARK_)` / `(813,69,16,b__GT_k)` | 0 |
| 34 | `pprint$pprint_ns$fn__1` | SLOTS | `(26,46,1,format_in__2__auto__1)` / `(26,35,1,…)` | - |
| 33 | `test$test_vars$fn__2` | RECURDUP | `(38,105,7,v)` / `(38,122,7,v)` | - |
| 33 | `test$test_vars$fn__1` | RECURDUP | `(38,105,7,v)` / `(38,122,7,v)` | - |
| 33 | `core$load_libs` | RECURDUP | `(330,48,23,arg)` / `(357,48,23,arg)` | 0 |
| 33 | `core$assert_same_protocol` | RECURDUP | `(49,188,9,v)` / `(49,228,9,v)` | 0 |
| 31 | `repl$find_doc` | RECURSHARE | `(115,260,9,m)` / `(115,238,9,m)` | - |
| 28 | `core$vector_of` | SLOTS | `(17,53,5,am__1__auto__1)` / `(36,140,6,am)` | 0 |
| 26 | `core/server$accept_connection` | SLOTS | `(207,35,9,lockee__1__auto__2)` / `(207,35,8,…)` | 0 |
| 22 | `pprint$write` | SLOTS | `(222,81,5,pred__1)` / `(337,54,8,base_writer__1__auto__1)` | - |
| 22 | `core$min_key` | RECURSHARE | `(127,81,12,w)` / `(127,42,12,w)` | 0 |
| 22 | `core$max_key` | RECURSHARE | `(127,81,12,w)` / `(127,42,12,w)` | 0 |
| 21 | `core/VecSeq` | RECURSHARE | `(24,68,4,v)` / `(24,32,4,v)` | 0 |
| 20 | `main$ex_triage` | SLOTS | `(1637,282,29,G__5)` / `(1840,79,32,G__5)` | - |
| 18 | `pprint$pprint_ns_reference$fn__1$fn__3` | SLOTS | `(142,54,5,format_in__2__auto__1)` / `(251,54,7,…2)` | - |
| 18 | `pprint$pprint_let$fn__1` | SLOTS | `(72,46,1,format_in__2__auto__1)` / `(187,12,4,cf__2__auto__1)` | - |
| 18 | `pprint$pprint_defn$fn__1` | SLOTS | `(26,46,1,format_in__2__auto__1)` / `(26,35,1,…)` | - |
| 15 | `pprint$add_english_scales` | RECURDUP | `(9,333,3,acc)` / `(9,361,3,acc)` | - |
| 14 | `pprint$justify_clauses` | RECURDUP | `(1229,459,31,slots)` / `(1229,486,31,slots)` | - |
| 10 | `string$escape` | RECURDUP | `(104,14,7,replacement)` / `(104,29,7,replacement)` | - |
| 9 | `core$filter$fn__2` | RECURDUP | `(95,41,10,v)` / `(95,57,10,v)` | 0 |
| 8 | `test$run_test` | SLOTS | no `LocalVariableTable` difference at all | - |
| 8 | `pprint$pprint` | SLOTS | `(4,208,2,base_writer__1__auto__1)` / `(16,46,2,…)` | - |
| 8 | `main$report_error` | SLOTS | `(204,50,10,s__1__auto__1)` / `(256,197,11,report_str)` | - |
| 6 | `pprint$fn__5` | SLOTS | `(48,36,2,temp__2__auto__1)` / `(128,19,3,lb)` | - |
| 6 | `main$repl$read_eval_print__1$fn__1` | SLOTS | `(106,16,1,e)` / `(106,19,4,e)` | - |
| 6 | `main$renumbering_read` | SLOTS | `(193,103,11,G__1)` / `(298,11,12,re_reader)` | - |
| 6 | `java/browse$browse_url` | SLOTS | `(121,36,5,G__1)` / `(159,15,6,pb)` | - |
| 5 | `main$repl` | RECURDUP | `(43,829,1,default__1)` / `(43,830,1,default__1)` | - |
| 4 | `pprint$compile_directive` | SLOTS | `(462,71,17,and__1__auto__1)` / `(371,68,17,…)` | - |

**14 of the 38 are a scope difference with the start and the slot agreeing** --
`add_annotations`, both `test$test_vars$fn__`, `load_libs`,
`assert_same_protocol`, `find_doc`, `accept_connection` (slot only),
`min_key`, `max_key`, `VecSeq`, `add_english_scales`, `justify_clauses`,
`string$escape` and `filter$fn__2` -- which is the same fact `core$refer`'s
`or__1__auto__` is: a binding whose emitted `let` closes at a different point
from the source's. **10 of the 38 are a different binding entirely at the first
row**, which means the two orderings have already diverged before any scope
question, and those are the ones a text-level rule cannot be scored against
without the hand patch first.

## What this changes about the population

It is not a wall. One member is at `delta 0` under a patch of two local
rewrites, both of which the class file has the evidence for -- the missing
`aconst_null; pop` count and the slot the reference hands back. What is missing
is a rule, and the two rules that look closest -- the guard cut and the peel --
are each refused for a reason that has now been measured rather than argued.
