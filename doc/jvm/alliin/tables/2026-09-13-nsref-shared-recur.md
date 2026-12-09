# The shared recur of a plain `loop`: `pprint$pprint_ns_reference$fn__1`, 2026-09-13

`32 -> 30`, 2 gained, 0 lost, radius three emitted files. The class the brief
handed over closes, and `cloiure/pprint$fixed_float` comes with it.

## The record was wrong twice and the bytes settle it

CLAUDE.md called this the `RECURDUP` mirror, then corrected that to "2
back-edges on both sides and its `+1` is a clearing store", and the correction
was itself wrong. Printed from both builds:

```
REF     534: goto 114
OURS    436: goto 114        538: goto 114
```

One back-edge against two. `dispatch.clj:193` is a plain `loop`, not a `doseq`:
`(loop [args args] (when (seq args) ... (let [arg (first args)] (if (sequential?
arg) A B)) (recur (next args))))`, one shared `recur` that we render into both
arms.

## The refusal is not the arm test, and the print says so

The obvious widening -- the new `whenArms` at `ifArms`'s two `splitRecur`
guards -- was measured inert. The two `StartEndPair`s at the site say why:

```
NSREF cond=(sequential? arg) then=205..433 els=438..439 fall=439..525
      tf=false ef=true ctm=null ctr=false cem=null cer=true
      armsRecur=false whenArms=false back=[534] skip=0
```

**`armsRecur` and `whenArms` both answer `false`**, so replacing one with the
other could not change anything. The `els` range is two bytes because the test
is a *truthy* test -- `195: dup; 196: ifnull 438; 199: getstatic FALSE; 202:
if_acmpeq 439` -- so the `IfStatement`'s `elsestat` is the bare `438: pop` and
the real else body, 439..525, is the **fall-through statement**. The back-edge
at 534 is outside the union either way.

What refuses the fold is `splitRecur`:

```
NSREF2 ctm=null ctr=false cem=null cer=false ta=null tb=null
       alen=2283 blen=421 cut=421 own=nil
```

Both arms are `(do X (do Y (recur ...)))`. `splitRecur`'s `(do ...)` branch
demands the **last top form** be the `recur`; here it is one `do` deeper.

## Three decisions, and the class needs all three

| | where | what it reads |
| --- | --- | --- |
| `deepRecur` | `ifArms`'s `splitRecur` block | descends a trailing `(do ...)` and peels the `recur` from inside it |
| `outlives` | `CloiureBody.nested` | prefers `chain` when a `let` bound inside the sub-sequence has a `LocalVariableTable` end past the sub-sequence's own range |
| `recurOut` | `CloiureBody.bind` | hoists a trailing `recur` out of the `let` when the binding's LVT scope closes at or before it |

Each was priced by what was left after it:

- With `deepRecur` alone the `recur` is shared and the **whole remaining delta
  is six bytes of slot width**: the reference puts the `(when (next args) ...)`
  arm's two locals at slots **6 and 7**, we put them at **3 and 4**, because the
  `let [[start end] (brackets arg)]` has closed. Nine `astore 6`/`aload 6`/
  `astore 7` at two bytes against six one-byte `astore_3` forms and three
  two-byte slot-4 forms is exactly the 6-byte shortfall (`119: ifnull 540`
  against our `534`). The LVT is explicit: `vec__3` 210..435, `start` 221..435,
  `end` 234..435, and the `when` is 348..435.
- With `outlives` added the instructions are **identical** -- `javap -p -c
  -constants` with `#N` normalised differs in **0 lines** -- and the class still
  differs in **one `LocalVariableTable` row**: `arg` is `191 336` (191..527) in
  the reference and `191 346` (191..537) in ours, because our `(let [arg (first
  args)] ...)` swallows the `(recur (next args))` the source writes after it.
- `recurOut` is that row.

`bind`'s `out` for `end` was printed before any of this: `BINDOUT name=end
outlen=1789 out=(if (#'cloiure.pprint/level-exceeded) ...` -- the `when` is not
in it at all, which is what ruled `peeled` out (`PEELX` never names `vec__3`,
`start` or `end`) and pointed at `nested`'s `boundJoin`/`chain` choice instead.

## The `recurOut` census, and the guard that makes it free

Ungated, `recurOut` is **2 gained and 9 lost**: `core$generate_class$emit_forwarding_method__1`,
`$emit_unsupported__1`, `$fn__5`, `$fn__6`, `core$generate_proxy`, `$fn__5`,
`$fn__6`, `core$load_libs`, `core$print_throwable`. Dumped module-wide it is
**93 distinct sites in 16 classes**, and the population sorts itself by the
shape of the `recur`:

| tail | sites | classes |
| --- | --- | --- |
| `(recur seq_N chunk_N count_N (unchecked-inc i_N))` / `(recur (next seq_N) nil 0 0)` / `(recur (next seq_N) chunk_N 0 0)` | 86 | 12, **all nine losses among them** |
| `(recur (next args))` | 7 | `pprint$pprint_ns_reference$fn__1` |
| `(recur (unchecked-inc i))` | 3 | `core$filter$fn__2`, `core$keep$fn__2`, `core$keep_indexed$keepi__1$fn__1` |
| `(recur (inc index) buffer)` | 2 | `cloiure/string$escape` |

**Every loss is a four-argument chunked-seq recur**, and that is the whole
mechanism: `doseq` renders its body twice, the hoist fires in one copy and not
the other, and `CloiureSugar.doseq`'s `alike` then refuses the pair -- the raw
`(loop [seq_1 (seq args) chunk_1 nil count_1 0 i_1 0] ...)` is written out
instead. `chunkedRecur` refuses a `recur` of four or more arguments, which is
the arity a chunked-seq loop always has. With it: **2 gained, 0 lost**.

## Two dead ends, both measured

**`deepRecur` descending `(let ...)`/`(loop ...)` as well** reproduces
`doc/DEAD-ENDS.md`'s 2026-09-07 entry exactly at today's base: `+1
pprint$fixed_float`, `-1 core$load_libs`, `core.clj` in the radius, and
`load-libs`'s `doseq` written out as its chunked loop. It is not needed --
`recurOut` reaches the same shape from the `bind` side, and does it without
touching the walking copy.

**`recurOut` gated on `lv.getEnd()` being an exact member of
`contAt.get(tail)`** is **inert, 0 sites**, including at the class it was
written for -- and the census taken with the rule *active* says the condition
holds there. Refusing the inner `let`'s hoist changes what `contAt` records for
the outer one, so the gate reads offsets its own refusal has moved. That is the
identity-predicating flag of `CloiureSugar.carry` in another costume: **a gate
whose evidence its own decision perturbs cannot be scored from a run in which it
was disabled.**

## What moved

| | base | with the three |
| --- | --- | --- |
| `cljhalf.sh` | `class=2718 differing=32` | `class=2718 differing=30` |
| `mass.py` over the differing list | `classes=32 total-delta=1233` | `classes=30 total-delta=1202` |
| `cdelta.py` | `3 classes, extra 2, missing 1, net +1` | `2 classes, extra 1, missing 1, net +0` |

The mass falls by 31 and the `+1 RECURDUP` row for
`pprint$pprint_ns_reference$fn__1` disappears. Radius: `cloiure/main.clj`,
`cloiure/pprint/cl_format.clj`, `cloiure/pprint/dispatch.clj`.

`main.clj` is `deepRecur` alone and it is a correction the metric could not see:
`(if (need-prompt) (do (prompt) (do (flush) (recur))) (recur))` becomes `(do (if
(need-prompt) (do (prompt) (flush)) nil) (recur))`, which is what
`main.clj:464` writes -- `(when (need-prompt) (prompt) (flush))` and then
`(recur)`. Measured alone, `deepRecur` is `32 -> 32`, **0 gained 0 lost**, two
files changed and both toward the source.
