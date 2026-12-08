# The arm continuation decided in `CloiureBody`: `doseq`'s `:when`, 2026-09-13

`doc/DEAD-ENDS.md` wrote this off three times -- 2026-09-07 ("the record cannot
be read off the emitted text"), 2026-09-08 ("no discriminator exists in
`CloiureSugar` as it stands, and the one that exists is a layer down") and
2026-09-09 ("deciding it belongs in `CloiureBody`, where the instruction
sequence is still visible ... do not retry this in the sugar"). This is the
recorded route taken, and it lands at **42 -> 41, 1 gained, 0 lost**.

## The two shapes, and the bytes that separate them

`repl.clj:126` writes a `:when` **modifier**; `test.clj:711` writes a `when` in
the **body**. Both arrive at `CloiureSugar.doseq` as
`(if T (do B (recur …)) (recur …))` and `derecur` collapses both to
`(if T B nil)`. The instruction sequence does not confuse them:

| class | source | ref back-edges | walk-body `if` | then | else |
| --- | --- | --- | --- | --- | --- |
| `cloiure/repl$find_doc` | `(doseq [m ms :when (and …)] …)` | **5** | `305..351` | `314..344`, ends `344: goto 90` | `350..351` |
| `cloiure/test$test_vars$fn__2` | `(doseq [v vars] (when … ))` | **3** | `84..122` | `93..118`, ends `118: goto 124` | `121..122` |
| `cloiure/pprint$pprint_ns_reference$fn__1` | `(loop [args args] (when …))` | **1** | -- | -- | not a `doseq` |

A `:when` modifier compiles to a `recur` in each arm, so a back-edge lands
**inside** the union of the two arm ranges (344 in 314..351). A `when` in the
body merges and recurs once after the join, so the union 93..122 carries none --
the only back-edge is at 140, past the whole `if`. The else statement is two
bytes in both cases (`pop; aload_3` / `pop; aconst_null`); the `:when`'s second
recur completes at `372: goto 90`, outside its own arm, which is why an
arm-by-arm test fails and the union test does not.

That is one clause different from the `armsRecur` the file already had:
`armsRecur` answers **true** when either arm is absent, `whenArms` answers
**false**, because an arm that is not there is not an arm that recurs.

## Carrying it to the sugar without a marker

A marker in the emitted text is forbidden -- delimiting a continuation with two
control characters cost 14 classes in `LineNumberTable` only. The channel used
instead is the one `SPANS` already uses: a thread-local map keyed on **the text
`CloiureBody` emitted**, read in the sugar through
`Form.src.substring(Form.start, Form.end)` -- the form's *original* text, which
survives every rewrite the sugar has made to its children. At `find_doc` the
printed text at the `doseq` site is the post-sugar
`(if (and (:doc m) …) …)` and the raw key is the pre-sugar
`(if (let [and__1__auto__2 (:doc m)] …) …)`; the lookup hits.

`ifCore` is wrapped: every returned `(if …)` text is noted with the `whenArms`
answer under `note()` semantics, so a text that two different `if`s render to is
stored `null` and refused rather than guessed. `ARMED` is cleared with `SPANS`
in `clearSplits()`.

## The census, and the population that was at risk

Printed at the `doseq` site over a whole-module decompile
(`DSWX armed=<lookup> hit=<key resolved>`):

| | sites |
| --- | --- |
| `doseq` bodies reaching the matcher | 49 |
| key resolves in `ARMED` (walk body is an `if` with a `nil` else) | 6 |
| `armed=true` -- the rule fires | **1** |

The five that resolve and answer `false` are the population the 2026-09-09
attempt lost three classes to, plus two the sugar rule never reached:

| class / site | shape | answer |
| --- | --- | --- |
| `test$test_vars$fn__1`, `$fn__2` | `(doseq [v vars] (when … ))` | false |
| `core$refer` | `(if (exclude sym) (recur …) (let [v …] …))` | false |
| `core$load_libs` | `(if (libspec? arg) (do … (recur …)) …)` | false |
| `genclass$add_annotations` | `(if (symbol? k) (when-let [c (resolve k)] …) …)` | false |

Two of those four are refused twice over: after `derecur` their else arm is not
`nil`, so `armedIf` declines on shape before it looks the key up.

## What it moved

| | base | with the rule |
| --- | --- | --- |
| `cljhalf.sh` | `class=2718 differing=42` | `class=2718 differing=41` |
| `mass.py` over the differing list | `classes=42 total-delta=1264` | `classes=41 total-delta=1233` |
| `cdelta.py` | `4 classes, extra 2, missing 4, net -2` | `3 classes, extra 2, missing 1, net +1` |

The mass falls by exactly 31, which is the `delta 31` the 2026-09-07 hand patch
measured for this class, and the `RECURSHARE -3` row disappears: the three
clearing stores the reference writes on the skip path are recovered. The
`RECURDUP +1` row for `pprint$pprint_ns_reference$fn__1` is untouched, which is
right -- it carries **1** back-edge on both sides and is a plain `loop`, not the
mirror of this at all.

Radius: **one emitted file**, `cloiure/repl.clj`.

## The mirror is real, CLAUDE.md's correction of it is not, and the obvious widening is inert

`cloiure/pprint$pprint_ns_reference$fn__1` carries **1** back-edge in the
reference and **2** in both the base round and this one:

```
REF     534: goto 114
OURS    436: goto 114        538: goto 114
```

So CLAUDE.md's "carries 2 back-edges on both sides and its `+1` is a clearing
store" is wrong -- it is the `RECURDUP` mirror the brief said it was, and
`cdelta.py` still reports `+1 RECURDUP` for it. It is **not** a `doseq`:
`dispatch.clj:193` is `(loop [args args] (when (seq args) … (recur (next
args))))` whose body ends with two `(when (next args) …)` arms inside an
`(if (sequential? arg) …)` and then one shared `(recur (next args))`. We render
that recur into both arms of the `if`.

The fold that would share it is `ifCore`'s `splitRecur` pair, guarded by
`!this.armsRecur(then, els)`. Replacing `armsRecur` with the new `whenArms` at
both guards -- which is the same inversion that paid for `doseq` -- is
**completely inert**: `class=2718 differing=41`, 0 gained, 0 lost, and the two
emitted trees are `diff -rq` identical, 0 files. So the refusal is not the null
arm.

The reading to take to the next probe: the reference's single back-edge at 534
is inside the *union* of the two arm ranges if the else arm's `StartEndPair.end`
runs to the recur's own stores, which would make `armsRecur` true for the right
reason and refuse the fold for the wrong one -- `StartEndPair.end` is the last
byte for some statement kinds and one past it for others. Print the two ranges
at that site before deriving anything; a per-namespace decompile is not safe
here, `pprint` being one of the six files the fast loop is known to diverge on.
