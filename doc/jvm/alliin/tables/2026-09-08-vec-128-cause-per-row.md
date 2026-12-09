# `cloiure/core/Vec`'s 128 wrong rows, a cause each (2026-09-08)

Master `8c65d4ae`, `class=2718 differing=123`. `cloiure/core/Vec` carries 414
reference `LineNumberTable` rows against our 400, and 128 differ as a multiset
of `(pc, line)` pairs -- extra 57, missing 71. Taken per method with the pcs
aligned, that is **76 differing `(method, pc)` positions**; the table below
assigns each to a mechanism. Two positions are a javap artifact -- the class has
two `cons` overloads and the parse keys on the printed signature -- and are not
defects.

| mechanism | positions | where |
| --- | --- | --- |
| the `IPersistentVector cons` body's instructions differ | 24 | `cons`, from pc 262 on |
| `aget`/`aset` written as `cloiure.lang.RT/aget` | 12 | 7 methods |
| `lineAt` off by -1 | 12 | 9 methods |
| `lineAt` off by +1 | 10 | 6 methods |
| a child cut lost under an enclosing one | 8 | `arrayFor` 5, `hashCode` 3 |
| `lineAt` off by -2 | 5 | `equals` 2, `equiv` 1, `pop` 1, `hashCode` 1 |
| no cut for the spec body at all | 3 | `hasheq`, `get`, `isEmpty` |
| javap signature collision (not a defect) | 2 | `cons`, `reversed` |

## `aget`/`aset` written as `cloiure.lang.RT/aget`

Twelve reference rows sit on an `invokestatic cloiure/lang/RT.intCast:(J)I`
that we emit at the same pc with no row. The pcs align exactly, so the
instructions are identical and only the row is missing. The cause is the
`aget`/`aset` inline: `(aget a i)` expands to `(. RT (aget a (int i)))`, and
that `(int i)` is a source-written `StaticMethodExpr` that emits its own row,
where our `(cloiure.lang.RT/aget a i)` gets the same cast from
`MethodExpr.emitTypedArgs`, which emits none. Every one of the twelve source
lines is an `(aget …)` or `(aset …)`:

```
273 274 352 362 366 374 378 382 389 401 442
```

**The module-wide reach is small.** Over the 123 differing classes there are 8
ref-only rows of this shape, 7 in `cloiure/core/Vec` and 1 in
`cloiure/core$Throwable__GT_map$base__1`; a further 17 ref-only rows sit on an
`intCast` that is not an `aget`/`aset`. We emit `cloiure.lang.RT/aget` 25 times
and `RT/aset` 19 across four files where the sources write `(aget …)` 14 times
and `(aset …)` 16 and `RT/aget` once, so a blanket rewrite would be wrong at
about eight sites and would shorten the emitted text, which is the column tax.

## A child cut lost under an enclosing one

Eight rows are a `(recur …)` whose placement is its **last** argument's line
while its earlier arguments want a lower one. `arrayFor` is the worked case:

```
352:             (recur (aget ^objects (.arr node) (bit-and (bit-shift-right i level) (int 0x1f)))
353:                    (- level (int 5))))))
```

The cut for `(recur …` wants 353 and fires; the five cuts inside it want 352 and
are lost. `hashCode`'s recur is the same shape at 193/194 against 195. The
reference emits **no** row for a `recur`, so the enclosing cut is spurious as
well as high.

Over a 755-block sample the pattern -- an enclosing cut above a child's, by
reach -- is **69 cuts with 184 children lost under them**, and it is not one
family: `list` 16 (backquote templates), a bare-symbol head 14, `.aset` 10,
`{:arglists`/`{:private` metadata maps 8, `recur` 3, `if` 3, `loop` 2. A blanket
clamp would move the metadata maps and the templates, which is where the risk is.

## No cut for the spec body

`hasheq` reads 195 against 200, `get` 442 against 454 and `isEmpty` 435 against
436. Between text positions 11203 and 12055 of the `deftype` form the cut list
has **no cut at all** -- that is the nine one-line `java.util.List` bodies
`isEmpty size add addAll clear remove removeAll retainAll get`, six of which are
the same `(throw (java.lang.UnsupportedOperationException.))` and so are
discarded as a duplicate key. `hasheq`'s own key
`(cloiure.lang.Murmur3/hashOrdered this)` is recorded at **160**, which is
`VecSeq`'s occurrence of the same text, and is lost at 195.

## The off-by-one family, and what it is

Twenty-seven rows are within two lines. They are two mirror-image readings of
`lineAt`, and the class file says why.

**Ours too low (-1, -2), 17 rows.** Clojure's `StaticMethodExpr.emit` calls
`gen.visitLineNumber` **after** `emitTypedArgs`, so a call's row sits on the
`invoke`, not on the first instruction of the expression. `equals` is the worked
case: the reference reads `172:0 173:2 172:15 174:20`, so `(identical? this o)`
owns the row at pc 2 and the `(or …)` the row at pc 20, while their bytecode
ranges start at 0 and 15. `lineOf`/`lineSpanning` ask `lineAt(range start)` and
therefore read the enclosing form's row -- 172 both times. `valAt` is the same
shape: `(let [i (int k)] …)` at 315 read as 314, `(.nth this i)` at 317 read as
316.

**Ours too high (+1), 10 rows.** Two rows share one offset -- `equals` has
`177:60` and `178:60`, the `cond`'s own line and its first test's -- and
`lineAt`'s `this.lines[i] >= at` keeps the **last** row at the winning offset.

**Taking the first row at that offset instead was measured and is wrong**:
`this.lines[i] > at` gives `class=2718 differing=123 -> 130`, 0 gained and 7
lost, radius 6 files -- `core$dotimes`, `core$if_let`, `core$if_some`,
`core$when_first`, `core$when_let`, `core$when_some` and `java/io$fn__34`.
Recorded in `doc/DEAD-ENDS.md`.

## The same distribution over the whole line tier

Over the 84 `LINESONLY` classes, 405 rows sit at a pc both sides have a row for
and disagree on the line, and 7 sit at a pc only the reference has a row for.
By our-minus-ref:

| delta | rows |
| --- | --- |
| +1 | 44 |
| -1 | 33 |
| -2 | 27 |
| -3 | 18 |
| +2 | 9 |
| +4 | 7 |
| everything else (a jump of 40 to 255) | 267 |

So **131 of 405, 32%, are within three lines** and belong to the two `lineAt`
readings above; the rest are a cut that never fired and a whole block landing
where the cursor happened to be.
