# `CloiureBody.flatten` accepts a branch at exactly 3 sites, and all 3 are wrong output (2026-09-06)

`flatten(st, out, all)` concatenates a statement's children's exprents and is
the input to `recurTail`. Its contract is `recurForm`'s own failure message,
"recur that is not a sequence of stores", and it does not enforce it: an
`IfStatement` has no exprents of its own and a non-empty `getStats()`, so the
recursive case walks **both arms**, discards the condition, and hands
`recurTail` one flat list in which the later arm's stores win.

**The census is exact.** Refusing anything but a `SequenceStatement` in the
recursive case and decompiling the whole of `build/modules/alliin.cloiure`
turns every such site into a placeholder, and there are **three**:

| class | method | mass at 246 | family | what is lost |
| --- | --- | ---: | --- | --- |
| `cloiure/core$min_key` | `invokeStatic(Object,Object,Object,ISeq)` | 22 | RECURSHARE | `(if (<= kw kv) (recur w kw …) (recur v kv …))` |
| `cloiure/core$max_key` | `invokeStatic(Object,Object,Object,ISeq)` | 22 | RECURSHARE | the same with `>=` |
| `cloiure/core/VecSeq` | `hashCode()` | 21 | RECURSHARE | `(if (nil? v) (recur (unchecked-multiply-int 31 hash) …) (recur (unchecked-add-int …) …))` |

65 of the 170 instructions the 13 remaining scope-difference classes carry, and
three of the four `RECURSHARE` members. The fourth, `cloiure/repl$find_doc` at
31, is not this: it survives the strict `flatten` unchanged.

## Two of the three are observably wrong

Compiled from the emitted `.clj` and run against the reference build:

| call | reference | ours |
| --- | --- | --- |
| `(min-key count "bbb" "cc" "a")` | `"a"` | **`"cc"`** |
| `(max-key count "a" "cc" "bbb")` | `"bbb"` | **`"cc"`** |

Two arguments can never see it -- the two-argument arity is a separate and
correct body -- and neither name appears in `test/battery/`, so `behave.sh`
reads `val=0`. Both classes were already differing, so the one-bit round-trip
verdict absorbs it too.

**The third is wrong and unobservable.** `VecSeq.hashCode`'s lost arm is the
`nil` element case, and a `Vec` holds primitives, so `(nil? v)` is never true
for any `VecSeq` that can be constructed. `(.hashCode (seq (vector-of :int 1 2
3 4 5 6 7 8 9 10)))` agrees with the reference exactly.

## What a fix has to do

Not refuse -- render. `value()`'s `recurBreak` path and `recurForm` both take a
continue destination and build one `recur`; given an `IfStatement` destination
they should build `(if COND (recur …) (recur …))`, which is the reference's own
shape and is why all three classes are `RECURSHARE`: the reference carries the
extra `nop; nop; athrow` dead block that a second `recur` costs.

Refusing alone is one line and is in `doc/DEAD-ENDS.md`: it replaces wrong
output with a placeholder, and the placeholder census is a gate at 0.

## The rest of the population at 246

`doc/tables/2026-09-06-recurdup-slots-38-reopened.md` named 14 classes as "a
scope difference with the start and the slot agreeing". At 246, one has closed
(`core$assert_same_protocol`) and four carry no instruction mass at all --
`core$add_annotations`, `test$test_vars$fn__1`, `test$test_vars$fn__2` and
`core$load_libs` are now `LocalVariableTable`, pool or line rows only and belong
to the line front. The nine that remain carry 170 instructions:

| mass | class | family |
| ---: | --- | --- |
| 31 | `cloiure/repl$find_doc` | RECURSHARE |
| 26 | `cloiure/core/server$accept_connection` | SLOTS |
| 22 | `cloiure/core$min_key` | RECURSHARE |
| 22 | `cloiure/core$max_key` | RECURSHARE |
| 21 | `cloiure/core/VecSeq` | RECURSHARE |
| 15 | `cloiure/pprint$add_english_scales` | RECURDUP |
| 14 | `cloiure/pprint$justify_clauses` | RECURDUP |
| 10 | `cloiure/string$escape` | RECURDUP |
| 9 | `cloiure/core$filter$fn__2` | RECURDUP |

The specimen the table opened with, `cloiure/core$refer`, is byte identical as
of `9529cae1`.

## Closed 2026-09-07

`CloiureBody.recurBranch`/`recurPrefix` render the branch rather than refusing
it: `(if COND (recur …) (recur …))`, the reference's own shape. `cljhalf.sh`
over a whole-module decompile of the worktree's own build reports `class=2718
differing=243 -> 241`, 2 gained -- `core$min_key` and `core$max_key` -- and 0
lost, with instruction mass 4010 -> 3945, a fall of exactly the 22 + 22 + 21
this table's three rows carry. `core/VecSeq` is instruction-identical now and
still byte-differing: its remaining 20 javap lines are the `deftype`'s
interface *order* and the pool indices that follow, which is a different cause.
`doc/RULES.md` has the rule and `doc/NOTES.md` the evidence, including the two
instrumented decompiles it took to find that the `IfStatement`'s head basic
block is the `let` and not junk.
