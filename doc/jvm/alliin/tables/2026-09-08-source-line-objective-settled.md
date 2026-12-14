# `gvec.clj:222-232` settled: the placement objective is right, the arbitration objective is not (2026-09-08)

Branch `rowsource-aed29a` off master `f17a4bfe`. **Base re-derived: `class=2718
differing=123 caused=0`**; the DP rebuilt and re-run for the comparison, at 126.

The question was why reproducing the source's own layout made the class file
*further* from the reference, with three candidate answers: columns, a
difference elsewhere in the form, or the forms' source lines not being where the
rows go.

## Answer (3) is false: the reference records a row at every one of those lines

`cloiure/core/Vec.cons`'s reference `LineNumberTable`:

```
pc   0 line 223   pc  47 line 224   pc  89 line 225   pc 116 line 226
pc 143 line 227   pc 179 line 228   pc 193 line 229   pc 231 line 230
pc 248 line 231   pc 262 line 232   pc 279 line 233   pc 325 line 234
pc 421 line 235   pc 468 line 236
```

Every source line from 223 to 236 carries at least one row. "Place each form on
its source line" is exactly the right objective for this method.

## And the DP proves it, five-fold

Row differences as a multiset of `(pc, line)` pairs against the reference:

| class | greedy | **DP** |
| --- | ---: | ---: |
| `cloiure/core/Vec` | **586** (286 extra, 300 missing) | **114** (50 extra, 64 missing) |
| `cloiure/core/Vec$reify__2` | **0** (byte-identical) | **20** (10 extra, 10 missing) |

Under greedy **every one of our rows in `Vec` reads 428** -- the whole `deftype`
is on one line. Under the DP they read 258, 172, 194, 240, 435, 458, 464 …
against the reference's 259, 173, 200, 241, 436, 457, 463: within one nearly
everywhere. **The DP recovers 472 of `Vec`'s 586 wrong rows** and the class is
still differing only because it is off by one in what is left.

So the answer is **(2)**, and the "elsewhere in the same form" is a sibling
class rather than a sibling line.

## The mechanism: the cursor is global and the DP's objective is local

`cloiure/core/Vec$reify__2` goes from byte-identical to 20 wrong rows, and every
one of ours reads **217** where the reference has **425 to 428**. The `reify`
sits far below the `cons` block in `gvec.clj`, and the DP never climbed to it:
the longest strictly-increasing subsequence maximises the **count of cuts in
one `emit` call**, so a long run of low lines beats a short run that climbs, and
the cursor -- which `Lines` advances monotonically and shares across every later
block -- is spent.

That is "a longer increasing subsequence built of wrong lines that crowd out the
right ones" with the crowding located: **it is across blocks, not within one.**
Greedy takes every cut above the cursor and therefore always drives the cursor
as high as it can, which is a poor approximation of the per-block optimum and a
good approximation of the global one.

## What this decides

**The remaining line work has a target and it is not arbitration.** The
placement objective is correct -- laying `Vec`'s forms on their source lines is
worth 472 rows on that class alone -- and the arbitration objective is what was
wrong, at the level of "cuts in this block" against "lines later blocks still
need". A thirteenth discriminator over the same per-block objective cannot help;
what the measurement licenses instead is a *global* statement of the problem, in
which the cursor's monotonicity is the shared resource.

And the off-by-one that `Vec` is left with under the DP -- 258 against 259, 172
against 173, 240 against 241 -- is a separate, local, and now visible defect
that greedy's single-line layout hid completely.
