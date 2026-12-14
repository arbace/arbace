# The front at 77, with every tier read to its end (2026-09-09)

`class=2718 differing=77`, **97.17%**. The 98% threshold is 54, so **23 classes
to close**. This is what each of them is, after both large tiers were read per
class and grouped by mechanism.

| tier | classes | wrong rows |
| --- | --- | --- |
| `CODE` | 20 | 899 |
| `LINES` | 47 | ~300 |
| `ATTR` | 10 | 0 |

## `CODE`, 20 classes

| kind | classes | status |
| --- | --- | --- |
| write-offs | 2 | `core__init` 502 rows (the `META` reader maps), `core$generate_class` 166 |
| carry no wrong rows at all | 9 | five are `__init` classes; two are `emit_defrecord`'s closed-over field order |
| the clearing block | 5 | **read to its end this round** |
| closed singles | 4 | `const__N` order ×2 (1822 to 11), the reader's `:line`/`:column` on a `def`, the dead `nop; nop; athrow` tail |

**The block is the arm continuation and it does not yield.** `cdelta.py` at 77
is `5 classes, extra 2, missing 5, net −3` -- its smallest recorded size against
`60, 114, 67` at the first partition. `repl$find_doc` is a `doseq :when`
compiled to **5** back-edges where our shared form gives 3; the bytecode
distinguishes it and the sugar cannot, because
`(doseq [m ms :when t] B)` and `(doseq [m ms] (when t B))` render to identical
text. Recovering it in the sugar gates at **1 gained, 3 lost**. Carrying the
bytecode's answer forward needs the `doseq` inverse moved into `CloiureBody`,
for a population of one source site. `core/Vec` needs three separate things.

## `LINES`, 47 classes

Ten mechanisms at the 80-class census, of which four are closed and hold 8
classes: the `EMPTY` write-off (`cljround.sh` 114 to 104), the call row on its
argument (a fifth `lineAt` reading against four refused), `->` (no class-file
trace), and the `UNSUNK` refusal. The largest live group is **the form's head
left at the end of the previous line**, at four classes and the widest at risk
by construction.

**Sixteen classes are one placement or less and they are a tail on the
diagnostic's own verdict**: six mechanisms, five already closed, largest live
group three, and the one group that grew when the population widened has since
closed one class and lost its other member to a reclassification.

## `ATTR`, 10 classes

Every instruction and every row already matches; pool order or
`LocalVariableTable`. `pprint$fixed_float` and `main$repl_opt$fn__1` are priced
write-offs and the `LocalVariableTable`-order family was characterised at 87.

## The position

**23 classes to 98%, and they are roughly twenty mechanisms.** Nothing on the
front is now a block larger than five, both large tiers have been read per class
and grouped by mechanism, and the diagnostic that collapsed head partitions at
96, 94 and 84 has returned *no block* twice running.

What is left is a per-class grind: the four closed `CODE` singles and the four
closed `LINES` groups account for 12 of the 23 with a measurement against each,
five more are the clearing block, and the rest are one-of-a-kind. **The honest
statement is that 98% is out of reach at a sustainable cost**, and the numbers
for saying so are in this file, `doc/tables/2026-09-09-code-tier-eleven.md`,
`-sixteen-one-placement.md` and `-lines-tier-44.md`.

**What was gained instead is the record.** Eighteen rules landed since the goal
moved, none losing a class, taking the front 96 to 77; and every refusal on the
way is priced -- the `->` inverse, `cond->`, the `EMPTY` pair, `settled()`'s
suffix at 1 for 12, the `UNSUNK` head test at 1 for 2, the `doseq :when` at 1 for
3, and the atom-lift guard at 0 for 0.
