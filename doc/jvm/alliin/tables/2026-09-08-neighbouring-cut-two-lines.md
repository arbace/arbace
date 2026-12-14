# The neighbouring cut is `lineAt`'s arm promotion, and it moves rather than closes (2026-09-08)

Branch `neighbour-cut-aed29a` off master `c91ff169`. **Base re-derived:
`class=2718 differing=124 caused=0`**, reachable `LINESONLY` 52 classes and 316
rows. No decompiler change: the mechanism is identified and two rules against it
are measured losses.

## It is not the duplicate-text channel

The question to settle first was whether `(str c)` is a short key
`hits()` cannot disambiguate -- the channel with seven measurements against it --
or a placement that is simply wrong where it is recorded.

| | |
| --- | ---: |
| `(str c)` in `genclass.clj` | **1** occurrence, at line 663 |
| `PLACE` records for it | **2**, both at **665** |

One site, no ambiguity, and the recorded line is not the written one. **New
ground.**

## The mechanism, with the probe

`cloiure/core$asm_type`'s reference `LineNumberTable` is
`654:0 660:5 660:20 660:31 661:53 661:58 661:85 661:89 662:113 665:127 665:182
664:188` -- and **there is no row at 663 at all**: `cloiure.core/str` is
direct-linked so `StaticInvokeExpr` writes none, and `LetExpr` writes none
either.

`(str c)` sits at pc 120-126, inside the range the row `662:113` governs, so
`lineAt` should return 662. It returns 665, and a print at the promotion says
why:

```
ARM off=120 at=113 line=662 nextAt=127 next=665
```

`lineAt`'s `insideArm` branch -- "a row in force at an `if` arm's discarding
`pop` belongs to the test, not to the arm" -- promotes the offset to the *next*
row's line because 120 falls inside the `if`'s else-arm span while the row in
force at 113 belongs to the then-arm. The promotion is right in kind and
overshoots here, because the arm's own first row is 665 and the written 663 is
not recorded anywhere.

## Two suppressions, both measured losses

| candidate | rule | result |
| --- | --- | ---: |
| **N** | no arm promotion when the exprent is a `rowlessCall` | `124 -> 126`, 0 gained **2 lost**, radius 8 files |
| **N2** | no arm promotion when the exprent **ends before the next row begins** (`last < nextAt`) | `124 -> 126`, 0 gained **2 lost**, radius 10 files |

The same two classes are lost by both: `cloiure/core$get_proxy_class` and
`cloiure/core$sequence`.

## And the fix moves the error rather than removing it

Both candidates produce the layout `(let [strx (str c)]
(cloiure.asm.Type/getObjectType ^java.lang.String (.replace` on 664, which is
what the reference's `664:188` wants. The class still differs, and the row that
is wrong has simply changed:

| | our row | reference |
| --- | --- | --- |
| base, pc 188 | 665 | 664 |
| N2, pc 182 | 664 | **665** |

`pc 182` is `(.replace …)`, an `InstanceMethodExpr` that **does** write a row,
at 665. For it to land there the cut at 665 must come before `(.replace`, and
our placement for that form is keyed on `(let [strx (str c)] (.replace …))` -- a
**continuation rendering that includes the `let` head** and does not occur in
the emitted text at all, so it is orphaned before `cuts()` sees it.

So the two neighbouring-cut lines are blocked by the continuation-keyed
placement rather than by `record`, which is `ifCore`'s seam and not this one.
`cloiure/repl$pst` is unmoved by both candidates: 256 against 255 before and
after.

## What this leaves

Of the 15 reachable lines at 124, the two neighbouring-cut ones are now
characterised and written off at this seam, and the mechanism behind them --
`lineAt`'s arm promotion overshooting where the written line is unrecorded --
is named with its probe for whoever reaches the continuation seam next.
