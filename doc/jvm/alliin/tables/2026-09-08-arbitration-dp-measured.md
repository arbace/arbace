# The arbitration DP, run as the emitter and gated (2026-09-08)

Branch `dp-aed29a` off master `cd96e63e`. **Base re-derived: `class=2718
differing=123 caused=0`**, reachable `LINESONLY` 52 classes and 316 rows.

`Lines` is a forward-only cursor and within an `emit` call moves only through
`to()`, so an `emit` call **is** "choose an increasing subsequence of the block's
cuts above the entry line". The oracle that priced the arbitration ceiling
honoured **15780 cuts against greedy's 15284, +496 of 2156 lost**, with 247 of
that in `gvec.clj`'s `deftype Vec`. That is the optimum of *cuts honoured*, and
it is the longest strictly-increasing subsequence of the block's wanted lines.

`CloiureWriter.chosen` computes it -- O(n^2) LIS with the earliest predecessor,
so ties prefer the earlier cut exactly as greedy does -- and `emit` walks the
result. The greedy loop is the only thing it replaces; every other invariant is
untouched, and a cut wanting the line the cursor already holds is excluded from
`live` on both schemes, so the 10308 free no-ops stay free.

## The measurement

| | greedy (master) | **DP** |
| --- | ---: | ---: |
| `class=2718 differing=` | **123** | **126** |
| reachable `LINESONLY` classes | **52** | 55 |
| reachable `LINESONLY` rows (both sides) | **316** | 384 |
| non-blank lines over the six radius files | 1003 | **1122** |

Gained: `cloiure/zip$up`. Lost: `cloiure/core$build_positional_factory$iter__1__1`
with its `$fn__1` and `$fn__1$fn__1`, and `cloiure/core/Vec$reify__2`.

Radius six emitted files: `core_deftype.clj`, `genclass.clj`, `gvec.clj`,
`main.clj`, `repl.clj`, `zip.clj`. The +119 non-blank lines are the extra cuts
honoured, **106 of them in `gvec.clj`**, which is the block the oracle said held
247 of its 496.

## The DP's text is *better* and its rows are worse

`gvec.clj:222-232` under greedy has the whole `deftype` on one line and nothing
at all on 223 through 232. Under the DP:

```
223 (if (< (- cnt (.tailoff ^cloiure.core.IVecImpl this)) (int 32))
224 (let [new_tail (.array ^cloiure.core.ArrayManager am (inc (.alength …
225 (java.lang.System/arraycopy tail 0 new_tail 0 (.alength …
226 (do (.aset ^cloiure.core.ArrayManager am new_tail …
227 (Vec. am (inc cnt) shift root new_tail (meta this))))) (let [tail_node
229 (if (> (bit-shift-right cnt (int 5)) (bit-shift-left (int 1) shift)) (let [new_root
```

against the source's own

```
223       (if (< (- cnt (.tailoff this)) (int 32))
224        (let [new-tail (.array am (inc (.alength am tail)))]
225          (System/arraycopy tail 0 new-tail 0 (.alength am tail))
226          (.aset am new-tail (.alength am tail) val)
227          (new Vec am (inc cnt) shift root new-tail (meta this)))
229          (if (> (bit-shift-right cnt (int 5)) (bit-shift-left (int 1) shift))
```

Line for line. **The DP's emitted text is much closer to the shipped source and
its class files are further from the reference.**

## What that settles

**Cuts honoured and rows right are different objectives, and the oracle measured
the wrong one.** Honouring more cuts is not the goal; honouring the *right* cuts
is, and a longer increasing subsequence can be made of wrong lines that crowd
out the right ones. Nor is "the emitted form sits on its source line" the goal:
the reference's rows are what Clojure's compiler emits, and a form placed on its
own source line does not necessarily produce a row there -- 87% of var-call
sites write no row at all.

So the arbitration ceiling, **taken rather than priced**, is `123 -> 126`: three
classes lost, 68 reachable rows lost, one class gained. The block that owns 52
of the 92 distinct wanted lines is shut, and it is shut by having been run
rather than by a thirteenth discriminator.

**And one write-off is overturned.** `zip$up` was recorded as "unreachable by
any arrangement of our text -- laying line 132 out as the source's own 129/130/132
leaves `130@229` exactly where it was, 0/0". The DP closes it. The class is
reachable by an arrangement; it is only unreachable by an arrangement that does
not cost more elsewhere.
