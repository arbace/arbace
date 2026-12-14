# The binding-scope question inside the 82 `OTHER` classes (2026-09-06)

Population: `/root/alliin/.tmp/p290/other.list`, 82 classes, measured at
master `f6f67821` (`320a73dd` plus one doc commit), `class=2718 differing=290`.
Every class named below was re-confirmed still differing against
`p290/part.txt` before it was read.

`cdelta.py build/modules/alliin.cloiure build/rounds/1/build/modules/alliin.cloiure`
at master: **32 classes, extra 91, missing 17, net +74**, of which
`RECURDUP` is 16 classes and extra 69 -- the arm-continuation seam, another
agent's population. What is left for the binding-scope question is `OTHER`
7 classes (extra 8, missing 1), `DISCARD` 3 (extra 7), `PRIM` 1 (extra 7) and
`RECURSHARE` 4 (missing 8).

## The instrument that made this affordable

**One namespace decompiles in four seconds and reproduces the round's file
bytewise.** Copy `build/modules/alliin.cloiure/cloiure/pprint*` into a
directory, pass the whole module as `-e=` and that directory as `-s`, the way
`shape.sh` does for one Java class:

```sh
java -Xmx8g -p build/modules -m alliin.decompiler/...ConsoleDecompiler \
    -g -e=build/modules/alliin.cloiure -s <dir-with-cloiure/pprint> <out>
```

439 classes, 4 seconds, and `cmp` against
`build/rounds/1/src/alliin.cloiure/share/classes/cloiure/pprint/cl_format.clj`
says `IDENTICAL`. That is the loop an emitter experiment on this front wants:
edit, `javac -m alliin.decompiler` into `.tmp/cmods` (one minute),
decompile the namespace (four seconds), `diff` the emitted `.clj`. A full round
is forty minutes and `cljhalf.sh` on a swapped file is three.

## Per-cause table over the 82

| cause | classes | probe behind the verdict |
| --- | ---: | --- |
| reader `{:line :column}` on a quoted literal in `def` metadata -- the `META` write-off | 7 | every `*__init` in the list: `process__init` 70, `pretty_writer__init` 20, `reflect/java__init` 18, `instant__init` 18, `core_deftype__init` 8, `gvec__init` 4, `core_print__init` 0. `maxslot` 0 on both sides and no clearing-store or `aconst_null; pop` difference at all |
| the arm continuation: a discarded `nil` the reference has and we share | 9 | `aconst_null; pop` count, reference against round: `instant$validated$fn__1` 9/0, `core$derive` 7/5, `interop$invoke_tool` 4/2, `core$defn__1` 1/0, `repl$source_fn` 1/0, `iterate_sublist` 1/0, `iterate_main_list` 1/0, `core$destmap_STAR_` 1/3, `pprint$base_str` 1/2. `core$cond` is the same fact seen from the text: the emitted `core.clj:582` writes `(if (next clauses) (if (next clauses) (list ...) (throw ...)) (throw ...))` where the source has one `(if (next clauses) (second clauses) (throw ...))` in argument position, so the `throw` is duplicated. **Another agent's seam** (`armRest`, `fallInto`, `armTail`); recorded, not touched |
| a `let` opened after the statements that precede it, so Clojure reuses the inner slot | 4 | `pprint$pprint_condp$fn__1` reference `astore_2` where the round writes `astore_1` at the same offset 71, `pprint$pprint_defn$fn__1` the same at 61, `core$destmap_STAR_` a whole-method shift of one from offset 181 (`astore 10` against `astore 9`), `pprint$exponential_float` one slot the other way. **CLOSED for `pprint_condp$fn__1`** -- see `CloiureBody.opened` in `doc/RULES.md`; the other three are declined by the guard or are a different sub-shape |
| `letfn` is not reconstructed | 1 | `core$emit_defrecord`: the reference has six consecutive `aconst_null; astore 14..19` at offset 223 before the first `new`, which is `Compiler.LetFnExpr.emit`'s prelude and nothing else in the compiler emits a run of bare nulls. `core_deftype.clj:181` is `(letfn [(eqhash ...) (iobj ...) (ilookup ...) (imap ...) (ijavamap ...)] ...)`. Three files use `letfn`: `core.clj` 5, `core_deftype.clj` 1, `pprint/pprint_base.clj` 1 |
| a primitive width or coercion | 3 | `core/Vec` reference `invokestatic #131; istore_3` (an `int`) where the round writes `lstore_3` (a `long`) and every comparison below it widens; `pprint$iterate_sublist` and `iterate_main_list` are `Numbers.num(J)` against `RT.box(J)` with the thunk renumbering behind it (already priced in the big-36 table) |
| an extra clearing store the round writes and the reference does not | 8 | `aconst_null; astore` count, reference against round: `exponential_float` 38/45, `core$derive` 17/21, `interop$invoke_tool` 37/40, `core/Vec` 77/78, `core$fn__82` 10/11, `server$start_server` 20/21, `java/process$fn__3` 2/3, `repl$source_fn` 14/13. Every one of these is a scope end, not a store: the round's `let` covers more or less of the body than the source's |
| the rest, one or two hunks each | 50 | mass 0 to 5 in `p290/massall.txt`; not read individually |

## `pprint$exponential_float` emits an infinite loop, and every count calls it clean

The largest member of the population (mass 106, `d=248`) is not a clearing-store
question at all. The source is

```clojure
(loop [[mantissa exp] (float-parts (if (neg? arg) (- arg) arg))]
  ...
  (recur [rounded-mantissa (inc exp)]))
```

and the emitted `cl_format.clj:716` has no `loop` in it. The loop head comes
back as `(let [G__1 (float-parts ...) [_ _] G__1 G__1 G__1] (let [[mantissa exp] G__1] ...))`
-- the `loop` macro's own discarded test-`destructure` written out literally --
and the `recur` comes back as `(let [G__1 [rounded_mantissa (inc exp)]] (recur params navigator offsets))`,
which binds `G__1`, throws it away, and recurs to the **function head** with its
arguments unchanged.

The evidence that this is not a rendering nicety: `grep -c 'goto  *0$'` over the
two `javap` dumps is **1 on the round and 0 on the reference**. The round's
class jumps back to offset 0, re-runs `(next-arg navigator)` on the same
navigator, and never terminates.

`behave.sh` reads `differ=0 ph=0 meta=0 val=0`, `cljsubst.sh` reads 45 of 45 and
the placeholder census reads 1. None of them reaches the `incr-exp` branch of
`~E` formatting. This is the shape CLAUDE.md warns about -- a wrong emission
that compiles -- and it is the first thing to fix in this class, ahead of the
argument-order difference below it.

## The argument-order difference in the same class

Under the loop question there is a second one worth recording, because it is the
whole of the 248-instruction delta once the slots are aligned. The source binds

```clojure
w-mantissa (if w (- w exp-width))
[rounded-mantissa _ incr-exp] (round-str scaled-mantissa 0 (cond ...) (if w-mantissa ...))
```

and the reference computes `w-mantissa` into slot 26 at offset 716, *before* the
`cond`; the round computes it at 774, after. From offset 801 the two are
instruction for instruction the same. The emitted text is
`(let [w_mantissa (if w (- w exp_width) nil)] (if w_mantissa ...))` sunk into the
fourth argument of `round-str`.

**It is not `CloiureBody.sunk`.** Instrumented at the decision point,
`sunk` prints `start=0` for `w_mantissa` at every one of its eight renderings --
`covering()` finds no proper child, so the method returns null -- and over the
whole `cloiure/pprint` namespace `sunk` fires **six times, all of them
`iter__1__auto__`** (the `for` macro). The `let` is built by
`oneExprentAt`'s ordinary let path from a statement tree that already has the
binding inside the argument.
