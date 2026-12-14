# The nine `SLOTS` classes last night's round did not reach, one verdict each (2026-09-07)

Master `fefc55fd`, `class=2718 differing=238`. The population is what
`doc/tables/2026-09-07-slots-18.md` left open. Every row below carries the probe
behind it; four closed, one is half closed, and the other four are priced.

| mass | class | verdict |
| ---: | --- | --- |
| 28 | `cloiure/core$vector_of` | **closed** -- `armSunk`, `doc/RULES.md` |
| 6 | `cloiure/pprint$fn__5` | **closed** -- `shorterInTail` asked with `count`, `doc/RULES.md` |
| 18 | `cloiure/pprint$write_initial_lines$fn__1` | open: the blocking peel gate is `contAt`, not `strandsRecur` |
| 8 | `cloiure/pprint$pprint` | open: wants `hoistedOut` from a **later** argument; `sunk` is not what placed it |
| 20 | `cloiure/main$ex_triage` | open: the `:or` destructuring is emitted expanded, so every later `map__N` is one low |
| 26 | `cloiure/core/server$accept_connection` | **closed** -- `binding` is `(let [] ...)`, `doc/RULES.md` |
| 4 | `cloiure/pprint$compile_directive` | open, not measured further |
| 6 | `cloiure/main$repl$read_eval_print__1$fn__1` | **closed** -- the same rule |
| 8 | `cloiure/test$run_test` | **slot half closed** by the same rule; two `LineNumberTable` rows left |

## `pprint$write_initial_lines$fn__1`: the gate is `contAt`

Three sequential `(write-to-base ...)` calls in the `doseq` body, which the
reference gives three scopes at slot 10 -- `(552,19,10,w__1__auto__3)` -- and we
nest at 10, 11, 12. Instrumented at `peeled`'s walk, the six candidate steps in
this class read:

| local | end | contAt | outside | readsfree | strands | shorter |
| --- | ---: | ---: | --- | --- | --- | --- |
| `w__1__auto__6` | 931 | 981 | true | false | **true** | false |
| `w__1__auto__7` | 1011 | **null** | **false** | false | true | false |
| `w__1__auto__8` | 1089 | 1100 | true | false | **true** | false |
| `w__1__auto__5` | 729 | 738 | true | false | **true** | false |
| `w__1__auto__4` | 651 | **null** | **false** | false | true | false |

Relaxing `strandsRecur` peels `w6` and `w5` and leaves `w7` and `w4` nested,
because their tail is the `(if prefix ...)` the loop's `recur` has been merged
into and `contAt` never recorded it -- `exprsTail` calls `noted` only when the
continuation crosses to the next `Statement`. It also loses a class:
`doc/DEAD-ENDS.md`, "Narrowing `peeled`'s `strandsRecur`".

## `pprint$pprint`: the binding is in an argument because its value is

`with-pretty-writer`'s `base-writer#` spans the method in the reference,
`(4,208,2,base_writer__1__auto__1)` against `(16,46,2,...)`. Instrumented, `out`
for it is `(let [new_writer__1__auto__ (not (pretty-writer? ...))] (if
new_writer__1__auto__ ...))` -- the sub-expression continuation, which lands in
the `hash-map` call's **second** argument. `hoistedOut` lifts a `let` only out of
`parts.get(1)`. `spansMethod` as a `sunk` gate is inert over the whole module:
`doc/DEAD-ENDS.md`.

## `main$ex_triage`: an expanded `:or` destructuring costs one gensym

The first binding, `{:keys [via trace phase] :or {phase :execution}}
datafied-throwable`, is emitted expanded -- `default__1`, `map__1`, `map__1 (if
(seq? map__1) ...)` -- rather than resugared, so the reference's `destructure`
mints a `map__` gensym there and ours does not. Every later destructuring is
then one low: `(126,3074,7,map__2)` in the reference against
`(126,3074,7,map__1)` in the round, same start, same length, same slot, a name
one off. `{:cloiure.error/keys [line column]}` is the second half: `line` and
`column` are bound and never read, and we emit them as `(get map__5 ...)`
statements in a `do` rather than as bindings, so the slots they occupy in the
reference are missing in ours. Neither is a scope question; both are the
destructuring resugarer.

## `test$run_test`: `binding` is `(let [] ...)` and we dropped the `let`

`cloiure.core/binding` expands to `` `(let [] (push-thread-bindings (hash-map
...)) (try ~@body (finally (pop-thread-bindings)))) `` and the empty binding
vector is load bearing: `Compiler.LetExpr.parse` saves and restores
`NEXT_LOCAL_NUM` whether or not it binds anything, so the second `binding` in a
body reuses the first's `try`/`finally` temps. `run-test`'s two `cond` arms are
each a `binding`; the reference stores both pairs into slots 4 and 5 and we run
the second pair to 6 and 7. That is the whole of "a pure slot shift with no
`LocalVariableTable` difference" -- the temps are compiler-generated and no
table row records them.

Emitting `(let [] ...)` around the `(do (push-thread-bindings (hash-map ...))
...)` takes the class's `javap -p -c -l` delta from four slot lines plus two
line rows to **two line rows** (`line 801` against our `line 797` at pc 92 and
100), measured by swapping the emitted `cloiure/test.clj`, `test/junit.clj` and
`test/tap.clj` into an otherwise unchanged tree: `class=2718 differing=236`,
**0 gained and 0 lost**, so the rule costs nothing on that namespace.

The `(hash-map ...)` in the gate is what separates `binding` from the two other
callers: `with-bindings*` passes a symbol and `pprint_base.clj`'s
`pprint-logical-block` passes a map literal, and neither is wrapped in a `let`
by its own source. Over the 45 emitted `.clj` the gate matches **64 sites in 13
files**, against 18 map-literal and 2 symbol calls it declines.

## What the `binding` rule reached, and what it cost

`cloiure/core/server$accept_connection` -- "ours is a slot lower, so it is not a
sink at all" -- and `cloiure/main$repl$read_eval_print__1$fn__1` -- "`e` at slot
1 against slot 4, three slots more live at the `catch`" -- are both the same
fact as `test$run_test`: a `binding` whose `(let [])` we dropped, so
`NEXT_LOCAL_NUM` was never restored and everything after it moved. Both are
byte identical now. `cljhalf.sh` `236 -> 235`, mass `3601 -> 3569`, one class
lost -- `cloiure/pprint$render_clauses`, a `LocalVariableTable` row *order* with
slots, instructions and lines all identical.
