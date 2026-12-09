# The seven that `hits()` accepts and `cuts()` loses: it is none of the three drop categories (2026-09-09)

The print went at `cuts()`'s three drop categories -- not cuttable, the monotone
floor, the reach filter -- joined on the seven wanted lines, plus the `raw`
collapse, the `found.merge`, `settled()` and `emit`'s own skip, so that whatever
happened would be named. **None of them fires.** The cut is not dropped at all:
its **line is lowered**, by a fourth transformation that neither the census nor
the arbitration study had looked at.

## What the print says

`pprint$pll_mod_body$inner__1`, `pprint_base.clj:376`:

```
CUTX low from=376 to=374 ctx=(condp = (first form) 'loop* form
CUTX emitskip line=374 at=374 pos=69 ctx=(condp = (first form) 'loop* form
CUTX emitfire line=376 at=374 pos=91 ctx='loop* form 'recur (concat `(recur
```

The cut whose position is the head of the `condp` form arrives at `emit`
carrying **374**, so it is a no-op at a cursor already on 374; the cut that
fires for 376 is the one at `'loop*`, four characters later, which is why the
form's head stays at the end of 374 and its clauses open 376 with 375 blank.

`core$generate_proxy$…$iter__2__1$fn__1`, `core_proxy.clj:231`:

```
CUTX low from=231 to=230 ctx=(if (not (considered msig)) (cons
```

`instant$validated$fn__1` arrives at `emit` carrying 151 for a key `hits()`
accepted at 152, in the same shape.

## The transformation

`CloiureWriter.Fn.cuts`, the loop that runs after the cuts are sorted:

```java
if (outer[2] != 1 && outer[3] != 1 && opens(text, outer[0])) {
    int low = outer[1];
    ...
    if (hosts[j] == outer[0] && opens(text, kid[0]) && kid[1] < low && kid[0] > over) {
        low = kid[1];
    }
    if (low < outer[1]) {
        outer[1] = low;
    }
}
```

**An outer cut takes the lowest line of the cuts nested inside it.** That is the
`cond` rule of `d3673f37` generalised into `cuts()` -- "a `cond` takes the lowest
line of the `if`s it absorbs", worth `94 -> 91` -- and it is right exactly when
the outer form has **no line of its own**, which is the case a macro expansion
presents. It is wrong when the outer form does have one, and `(condp = (first
form) …)`, `(if (not (considered msig)) …)` and `(new-instance years months …)`
all do.

**The guard it already carries is `outer[2] != 1 && outer[3] != 1`** -- not
`hard` (an exact placement) and not `fixed` (nailed). So the loop is meant to
skip a cut whose line is trustworthy, and these three are not marked exact:
`rekey` adds a rewritten form to `EXACT` only under `f.cond`, and a `condp` the
resugarer built is not `f.cond`.

## Sized module-wide

An instrumented whole-module decompile: the loop lowers **97 cuts** in the whole
of `alliin.cloiure`, and the distance is small -- 29 by one line, 20 by two, 27
by three to five, and a tail of 21 running to 43. So the population a narrowing
would touch is **97 decisions**, of which at least three are the defect here.
That is small enough to score by gating a candidate directly rather than by
another dump.

## The two candidates, and what each needs

**Mark a resugared form's own line exact.** `rekey`'s
`if (f.cond && exact != null) exact.add(now)` would widen to any `made` form
carrying `f.line > 0`. That makes these cuts `hard`, so `outer[2] != 1` skips
them. Risk: `hard` is read in three other places -- the `firm` walk in `cuts()`,
the `live`/floor pass, and `hard` in the arbitration study, where it is a real
signal at 93.2% against 66.0%. Widening `EXACT` moves all three.

**Or require the kid to be strictly inside the outer's own form and not itself
placed.** The loop already tests `kid[0] > over` (past the binding vector) and
`hosts[j] == outer[0]`; what it does not test is whether the outer's line came
from its own placement rather than being inherited. `cuts()` does not carry that
distinction today, so this candidate needs a bit added at the `hits()` boundary.

**Neither should be built without the gate**, and the gate is the score here:
97 decisions module-wide is a radius the round can read directly, the way the
`doseq` fix was read.

## The correction this forces

**No rule about recording, keying or arbitrating placements can reach these
seven** -- and that had been the whole of the work on this front for five
rounds. The placement is recorded, keyed, accepted, and then overwritten by a
rule about *nesting*. The three kinds group 3 splits into are three different
subsystems: `hits()`'s uniqueness test (3 classes), the macro inverses (4), and
this loop (7).
