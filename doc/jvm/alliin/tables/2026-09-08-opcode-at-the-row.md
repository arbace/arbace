# The opcode at a row's pc, censused over the line tier at 97 (2026-09-08)

Clojure emits a `LineNumberTable` row from ten `Expr` types and each calls
`visitLineNumber` at a fixed point in its own emission, so **the instruction at a
row's pc says which kind of form wrote it** -- evidence none of the three refused
offsets could supply. Censused over the 58 `LINESONLY` classes: 167 rows sit at a
pc both sides carry a row for and disagree on the line, **142 within three
lines**.

## By opcode, and by direction

| opcode at the row's pc | rows | classes | ours low | ours high |
| --- | --- | --- | --- | --- |
| `invokevirtual` | 26 | 7 | 22 | 4 |
| `getstatic` | **18** | **12** | **0** | **18** |
| `aload` | 16 | 6 | 3 | 13 |
| `checkcast` | 14 | 8 | 14 | 0 |
| `invokestatic` | 12 | 7 | 6 | 6 |
| `invokeinterface` | 9 | 5 | 9 | 0 |
| `lload` | 7 | 4 | 6 | 1 |
| `aload_0` | 6 | 6 | 1 | 5 |
| `aload_2` | 6 | 4 | 3 | 3 |
| `iload` | 4 | 2 | 0 | 4 |
| `aconst_null` | 4 | 4 | 4 | 0 |

Grouped: **a call's row (47) is 37 ours-low against 10 high**, consistent with
`StaticMethodExpr` writing after `emitTypedArgs`; **a field access (19) is 1 low
against 18 high**; a `checkcast` is 14-0 low.

**But the one-directional buckets are mostly one class.** Of the 14 `checkcast`
rows 5 are `main$ex_triage` and of the 9 `invokeinterface` 5 are the same class;
`invokevirtual`'s 26 are 14 in `core$generate_class$emit_forwarding_method__1`.
Two classes carry 19 near rows each and the other 42 carry the remaining 104.
`getstatic` is the only bucket that is both one-directional and spread: **18
rows over 12 classes, 18 of 18 ours-too-high**.

## What `getstatic` is, and the rule it suggested

`InvokeExpr.emit` calls `visitLineNumber` **before** it emits the callee, so a
Clojure fn call's row sits on the `getstatic const__N` that loads the Var or
keyword -- not on the `invokeinterface`. `lineOf` reads the exprent's own
`bytecode`, which for an `InvocationExprent` is the invoke, so it returns a row
*later* in the method: ours too high, 18 times out of 18.

The predicate that follows is not a fourth offset but a kind: **for an
`IFn.invoke` invocation, take the row at the range start rather than at the
exprent's own offset.** Scored over a whole-module decompile:

| gate | sites | classes | at risk | reachable |
| --- | --- | --- | --- | --- |
| `IFn.invoke`, `lineSpanning != lineOf` | 8497 | 125 | 98 classes | 27 classes |
| ... and a row sits **exactly** at the range start | **18** | **6** | **1 class, 2 sites** | **5 classes, 16 sites** |

**5 to 1** -- the best ratio any candidate on this front has scored, against a
bound that declined at 21-to-5, 113-to-15, 1822-to-11 and 56-to-6 and accepted
at 1.5-to-1. Built as `CloiureBody.calleeLine`, gated on
`IFn.invoke && exactSpanning && lineSpanning != lineOf`, `shape ok`.

## And it measured 0 gained, 1 lost

`class=2718 differing=97 -> 98`, radius three emitted files. The one loss is
`cloiure/core$every_QMARK_`, which is exactly the single at-risk class the score
named. **None of the five reachable classes closed.**

The reason is the shape of the residue rather than the predicate: the five --
`main$repl`, `core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1` and its
`$fn__1`, `core$with_open`, `repl$doc` -- carry two to four wrong rows each from
*different* causes, so moving the one row this predicate reaches leaves the class
differing. The opcode names the symptom correctly and the class verdict is one
bit.

**So the opcode classification is a diagnostic, not a lever.** It says the near
block is two known families -- calls whose row is at the invoke and `if`s whose
row is before the test -- and it says which direction each row is wrong in with
100% accuracy on 41 of the 142 rows. It does not close classes, because at 97
almost every class carries rows from more than one cause.
