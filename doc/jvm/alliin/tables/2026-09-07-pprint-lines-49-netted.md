# The `pprint` half of `LINESONLY` netted: 29 `DEFDIRECTIVES`, 20 reachable (2026-09-07)

Branch `pprint-lines-189` off master `40517064`, worktree `agent-a1d27951d19ff2a17`.
One whole-module decompile of this worktree's own build and the `cljhalf.sh` AOT
of it -- the emitted tree and the class files compared are the same run.

**The base is 179 and not the 189 the brief carried, nor the 290 the banner
carries.** `cljhalf.sh class=2718 differing=179 caused=0`. Partitioned with
`part.py` it is **63 `CODE`, 104 `LINESONLY`, 12 `POOLIDX`, 0 `POOLONLY`** --
the same 63/104/12 the 189 partition reported, with its 10 `POOLONLY` closed
since. The `LINESONLY` file split is unchanged too: `pprint` 49, `core` 37,
`main` 3, `test` 2, `core/reducers` 2 and one each in nine more.

## The `DEFDIRECTIVES` write-off is 29 classes, by measurement

The criterion is mechanical and needs both builds: **every line row the class
gets wrong reads `our=1327`**. `cl_format.clj:1327` is the `(defdirectives ...)`
call, whose expansion is one `(def directive-table (hash-map ...))` that the
writer emits on a single line, so every class generated inside it -- the
`:generator-fn` closures and the closures inside those -- takes 1327 for every
row. The reference gives them 1327 for the macro-generated frame and their own
1330..1593 for the argument bodies. Earlier counts ran from 25 to 29; the count
is 29 and these are their names:

```
pprint$fn__26  pprint$fn__26$fn__1  pprint$fn__26$fn__2  pprint$fn__26$fn__3
pprint$fn__26$fn__4  pprint$fn__26$fn__5  pprint$fn__27$fn__1  pprint$fn__28
pprint$fn__33$fn__1  pprint$fn__34$fn__1  pprint$fn__35$fn__1  pprint$fn__36$fn__1
pprint$fn__37$fn__1  pprint$fn__38  pprint$fn__38$fn__1  pprint$fn__38$fn__2
pprint$fn__39  pprint$fn__39$fn__1  pprint$fn__39$fn__2  pprint$fn__40
pprint$fn__40$fn__1  pprint$fn__40$fn__2  pprint$fn__41  pprint$fn__41$fn__1
pprint$fn__43  pprint$fn__46  pprint$fn__51  pprint$fn__51$fn__1  pprint$fn__51$fn__2
```

Nine of them are the directives' own `(fn [params offset] ...)` closures, whose
class line is 1327 in the reference as well; twenty are the closures inside those
bodies, whose reference lines run 1367..1593. `doc/OPEN-THREADS.md`,
"`defdirectives` is not invertible", prices every route to them at unreachable
and `doc/DEAD-ENDS.md` has four separate attempts on the plain-`def` branch,
each of which paid `pprint$fn__52` and `$fn__53`.

## The reachable population is 20, and it is four causes

`tie` below is the count of wrong rows whose reference row shares a bytecode
offset with another row and is the **first** of that group; `other` is the rest.
`.tmp/pctie.py <ref> <our> <list>` is the classifier.

| class | reference wants | we write | tie/other | cause |
| --- | --- | --- | ---: | --- |
| `format_logical_block` | 1278, 1282 | 1279/1280, 1283/1284 | 4/0 | PCTIE |
| `collect_clauses$fn__1` | 1787, 1809 | 1788, 1791, 1795, 1813 | 3/3 | PCTIE + ROWLESS |
| `compile_format$fn__1` | 1851 | 1852, 1853 | 2/1 | PCTIE + ROWLESS |
| `format_integer` | 269, 279 | 271, 280 | 1/3 | PCTIE + ROWLESS |
| `inc_s` | 575 | 576 | 1/2 | PCTIE + ROWLESS |
| `rtrim` | 72 | 73, 74 | 1/2 | PCTIE + ROWLESS |
| `check_flags` | 1668, 1671, 1675 | 1669, 1672, 1676 | 0/6 | ROWLESS |
| `format_ordinal_english` | 411, 412, 426 | 412, 413, 427 | 0/9 | ROWLESS |
| `format_simple_number` | 172 | 173 | 0/3 | ROWLESS |
| `fixed_float` | 707, 708 | 710 | 0/2 | ROWLESS |
| `capitalize_word_writer$fn__3` | 1149 | 1146 | 0/1 | ROWLESS |
| `pprint_cond$fn__1` | 333 | 332 | 0/1 | ROWLESS (interop) |
| `single_defn` | 262 | 261 | 0/2 | ROWLESS (`formatter-out`) |
| `pprint_ns` | 223 | 222 | 0/4 | DESTRUCTURE-LINE |
| `pprint_defn` | 274 | 273 | 0/4 | DESTRUCTURE-LINE |
| `iterate_main_list` | 929 | 931 | 0/2 | DESTRUCTURE-NOT-RESUGARED |
| `table_ize$fn__1` | 143 | 142 | 0/1 | HASH-FN-CUT |
| `justify_clauses` | 1046 | 1045 | 0/1 | CUT-INSIDE |
| `pretty_character` | 497, 498 | 495, 497 | 0/2 | PCTIE, other direction |
| `pprint_let$fn__1` | 314, 315 | 314, 320 | 0/3 | mixed |

**PCTIE, 13 rows in 6 classes and 1 class pure.** `IfExpr.doEmit` writes
`visitLineNumber(this.line, gen.mark())` before it emits the test, and an
intrinsic test -- `StaticMethodExpr.emitIntrinsicPredicate` -- writes its own
row at the same mark. `format_logical_block`'s reference table is
`line 1278: 48  line 1279: 48` and `line 1278: 147  line 1280: 147`, the `cond`'s
line first and the arm test's second. `CloiureBody.lineAt` takes the entry with
the greatest `pc <= offset` and, among equals, the **last**, so the `if` is
placed at the test's line. Making it take the first at a tie is measured in
`doc/DEAD-ENDS.md` and costs 28 classes for 0.

**ROWLESS is the dominant cause and it is the family that has failed six
times.** `Compiler.StaticInvokeExpr` -- what direct linking turns every
`cloiure.core` and same-namespace call into -- has **no `visitLineNumber` at
all**, so a direct-linked call contributes no row and `lineOf(e)`, which reads
the row in force at the exprent's own first offset (the `invokestatic`, after
the arguments), returns the last argument's line. `check_flags`'s
`(format-error (str …) (nth (:at flags) 1))` is placed at 1669 where the source
wrote it at 1668; `doc/DEAD-ENDS.md`, "A rowless call taking the least line of
its invocation children", is the fourth of six attempts and this class is its
named example.

**DESTRUCTURE-LINE, 2 classes.** Clojure's `destructure` generates its
`nth`/`first`/`next` calls with no metadata, so they are analysed under the
enclosing `let*` form's own `LINE` -- `pprint_ns`'s four `RT.nth` rows read 223,
the `(let [[ns-sym ns-name & stuff] alis …]` line, while the two inits between
them read their own 224 and 227. After `CloiureSugar` folds the chain back into
`[doc_str stuff]` the only witness of 223 is gone: the `let`'s hit in the
instrumented dump is `HIT 222 16 true`, the enclosing `(if (next alis)`'s line.
Placing the folded `let` at the line its consumed `nth` calls carried is the
rule this wants.

**DESTRUCTURE-NOT-RESUGARED, 1 class.** `iterate_main_list` still emits
`vec__1` and `(nth vec__1 0 nil)` where the source wrote `[clause navigator]`,
so those two rows read 931, the line the explicit `nth` text sits on, against
the reference's 929.

**HASH-FN-CUT, 1 class, closed at `179 -> 178`.** `table_ize$fn__1`'s
wanted cut is at the `#(` of
`#(when-let [v (get t (key %))] …)`, offset 24 of the body text. The `firm` walk
starts at `(get t (key %))`'s offset 38, steps to the `[v` at 35 and stops:
`up(text, 35)` returns 25, the `(` of `#(`, and `cuttable` rejects a `(` whose
predecessor is `#`. The `landed < 0 && text.charAt(p - 1) == '#'` adjustment
exists for the initial position only and not inside the walk. With the cut at 24
the `#()`'s body opens on 143 and both wrong rows are right, and the `#(`'s own
class line stays 142 because `FnExpr.parse` reads `LINE`, which the enclosing
`(mapcat` form holds.
