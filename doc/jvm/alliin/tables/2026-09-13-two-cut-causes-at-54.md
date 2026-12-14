# The two cut causes at 54, traced to their sites (2026-09-13)

Base `5f29283e`, `class=2718 differing=54`. Build, module decompile and AOT all
made in this worktree; `test/cljhalf.sh` on a module decompile of master's own
build reproduces `class=2718 differing=54` exactly.

The census at 54 named two causes behind "an earlier cut carrying a higher line
fires and the forward-only cursor loses a later cut carrying a lower one", and
both are now traced to the line of code that produces them. One is a rule and
landed; the other is three rules, one of which landed, one refused by a census
of 24016 decisions, and one refused at 1 for 1.

## 1. `repl$doc`: the split tail of a flattened `cond` chain has no line

`CloiureSugar.cond` computes `out.line = low` and the census read that as thrown
away. It is not: `rekey`'s first branch registers any form with `line > 0`. The
form that reaches `rekey` is **a different object**, and one gated print at each
end says so:

```
CONDX id=1354651758 low=138 line=139 head=(cond (cloiure.repl/special-doc-map name) (seq (concat (list
CONDX id=1817321926 low=136 line=136 head=(cond temp__1__auto__ (let [special_name temp__1__auto__] (s
RKX   id=1112830253 line=0 src=false head=(cond (cloiure.repl/special-doc-map name) `(#'cloiure.repl/p
```

`cond` absorbs a nested made `cond` by flattening its clauses
(`kids.addAll(rest.kids.subList(1, …))`), so `doc`'s `if-let` and the four
`cond` clauses become one five-clause chain at `low = 136`. `ifLet` then splits
that chain back apart --

```java
rest.add(test.kids.get(0));
rest.addAll(test.kids.subList(3, test.kids.size()));
otherwise = built('(', rest);
```

-- and `built` mints a fresh form with `line = 0` and no `src` span, so the tail
`cond` has no key in `places` at all. `cuts()`'s `while (firm.contains(…))` walk
then carries the first clause's cut from the clause's own paren at 138 up onto
the `(cond` paren at 132, because `raw.get(132)` is null, and the cut for the
clause's head atom at 139 (line 138) is lost behind it.

**The fix carries the per-clause low through the flattening.** `cond` records
`lows[k]`, the low of the sub-chain beginning at clause `k`, and `ifLet`'s split
gives the tail `lows[1]`. `rekey` then registers the tail at 138 and the walk
stops at a position that already has a line.

| | |
| --- | --- |
| radius | **1** emitted file, 2 lines (`cloiure/repl.clj` 138-139) |
| gained | `cloiure/repl$doc` |
| lost | none |
| `differing` | 54 -> **53** |

The emitted text is the source's own shape: `(cond ` on 138 and the first clause
on 139, which is the hand edit the census priced.

## 2. `core$slurp`: `lineAt`'s fallback, refused by a census of 24016 decisions

`core$slurp`'s reference rows are `7137:0 7146:38 7146:44 7147:56 7145:69
7145:85` and `(normalize-slurp-opts opts)` is the `invokestatic` at **pc 3**, in
the first row's region. `lineAt` scans `for (int i = 2; …)`, skipping the first
table entry, so nothing covers pc 3, and the answer falls through to
`firstLine` -- the line of the *second* row, **7146**. That is nine lines below
where the source writes the call and three above where the class wants the
`with-open`, and it is the cut that fires at 7146 and loses the one at 7145.

```
EXPRX from=3 last=5 own=false line=7146 exact=false rows=0:7137 38:7146 44:7146 56:7147 69:7145 85:7145
```

Returning the first row's line instead was built twice -- `lines[0] <= offset`
and `lines[0] < offset`, the second to spare offset 0 -- and both measure
**identically**:

| variant | radius | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| base + rule 1 | -- | 53 | -- | -- |
| fallback -> `lines[1]`, `lines[0] <= offset` | 12 files | 57 | 2 | 6 |
| fallback -> `lines[1]`, `lines[0] < offset` | 10 files | 57 | 2 | 6 |

gaining `core$slurp` and `instant$validated$fn__1` and losing
`core$drop_while$fn__1$fn__1`, `core$filter$fn__1$fn__1`,
`core$fn__88$fn__1$fn__1`, `core$fn__88$fn__1`,
`core$take_while$fn__1$fn__1` and `pprint$execute_format$fn__2` -- all six a
nested `(fn ([] (rf)) ([result] (rf result)) …)` collapsing onto its parent's
line, because for a closure creation the second row's line *is* the right guess.

**The census says the same thing and sizes it.** A gated print at every `expr()`
whose first offset precedes every row from index 2, over a whole-module
decompile:

| | sites | classes | in byte-identical classes | in differing classes |
| --- | ---: | ---: | --- | --- |
| all such sites | 29557 | 1537 | 1512 cls / 28608 | 25 cls / 949 |
| where the answer would change | 24016 | 1365 | **1344 cls / 23098** | 21 cls / 918 |
| ... and a placement already exists | 8851 | 651 | **631 cls / 8007** | 20 cls / 844 |
| ... and there is none today | 15165 | 744 | 741 cls / 15091 | 3 cls / 74 |

Even the narrowest subset -- only moving a placement that already exists, never
adding one -- is **90.5% at risk**, against the `insideArm` census's 594 of 677
for a rule that was worth two classes. This is the **sixth** reading of `lineAt`
refused and the first that is not about `insideArm`: the arm clause has been
bounded, disabled and offset three ways, and the fallback had never been named.

## 3. `zip$up`: the hoisted-argument `let` takes the wrapped call's line

`cloiure/zip$up`'s reference rows are `128:160 130:182 132:229` and we emit
`128 132 132`. The placement that costs it is

```
RECX line=132 key=(let [pnode (peek pnodes)] (with-meta (if changed? @ place <- expr <- oneExprentAt
EX2  cls=InvocationExprent held=false from=287 line=132
```

-- an **InvocationExprent**, not the var read a first reading of the trace
assumed. `CloiureBody.hoistedOut` wraps a call whose argument was hoisted in
`(let [binds] call)`, and `expr()` then places that whole wrapper at the
*call's* own line. pc 287 is `cloiure/core$meta__1.invokeStatic`, the last row
before it is `229:132`, so the `let` opens at 132 while the source writes it at
129 and the class records nothing there.

Two readings were built.

| variant | radius | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| base + rule 1 | -- | 53 | -- | -- |
| wrapper unplaced | 2 files | 53 | `zip$up` | `core$the_class` |
| wrapper takes its first binding's value's line | 3 files | 53 | `zip$up` | `core$the_class` |
| ... only when that line exists, else the call's | 3 files | 53 | `zip$up` | `core$the_class` |
| **... and only when the call has no exact row of its own** | **2 files** | **52** | **`zip$up`** | **none** |

The first three are one measurement. `(str x)` in `genclass.clj`'s `the-class`
has no placement of its own, so "its binding's line" degenerates to "unplaced",
and there the call's line **119** is right: the source writes
`(let [strx (str x)]` at 118, the class records nothing at 118, and the
reference's `120:116 119:161` come out correctly from the base layout. All three
readings collapse `(let [strx (str x)] (cloiure.lang.RT/classForName` from 119
onto 116.

**The discriminator is in the class file and it is one bit.** `the-class`'s
`RT.classForName` invoke is at pc **161** and the table carries `119:161` --
the call has a row of its own, so its line is evidence rather than a guess.
`zip$up`'s `with-meta` invoke is at pc **290** and the table stops at 229 --
the line is inherited. So the wrapper takes its binding's line only when the
call it wraps has **no exact row**, and that is `53 -> 52`, 1 gained and 0 lost,
radius two emitted files (`zip.clj` and `pprint/pprint_base.clj`).

## 4. Where that leaves 52

| | classes |
| --- | ---: |
| base | 54 |
| the `cond` tail's own low | 53 |
| the hoisted `let`'s binding line | **52** |

Both classes are from the census's list of eleven proven reachable by one line
break each; nine of the eleven remain, and the two refused readings above are
the reason the other cut causes are not a rule.
