# The `pprint` line front re-derived at 174: 29 `DEFDIRECTIVES`, 19 reachable (2026-09-07)

Branch `pprint-lines-49` off master `f961f667`, worktree `agent-aa239da8874f175cd`.
One whole-module decompile of this worktree's own build and the `cljhalf.sh` AOT
of it -- the emitted tree and the class files compared are the same run.

**The base is 174**, `cljhalf.sh class=2718 differing=174 caused=0`, the number
the brief carried and re-derived here rather than trusted. Of the 67 differing
`cloiure/pprint` classes `part.py` calls **15 `CODE`, 48 `LINESONLY`, 4
`POOLIDX`**.

## The `DEFDIRECTIVES` write-off is still exactly 29

Re-checked mechanically at 174 with the criterion the 189-era table set --
**every line row the class gets wrong reads `our=1327`**, `cl_format.clj`'s
`(defdirectives ...)` call, whose expansion the writer emits on one line. All
29 names of `2026-09-07-pprint-lines-49-netted.md` still satisfy it and no
other class does. `doc/OPEN-THREADS.md`, "`defdirectives` is not invertible",
prices every route to them at unreachable.

## The reachable population is 19, and two of them closed

`ROWLESS` did move under the older table, as the brief said it would: the rowless
call rule of `8822b3d2` had already closed `pprint$format_simple_number`, and
`cdf5a5ea` closed `table_ize$fn__1`. Both are gone from the list. Two classes
are new to it -- `write_initial_lines$fn__1`, which the older table did not
carry, and `iterate_main_list`, which it did.

`rows` is the count of `LineNumberTable` entries that differ, counted by pc.

| class | file | reference wants | we write | rows | cause |
| --- | --- | --- | --- | ---: | --- |
| `pprint_ns` | dispatch | 223 | 222 | 4 | DESTRUCTURE-LINE -- **closed** |
| `pprint_defn` | dispatch | 274 | 273 | 4 | DESTRUCTURE-LINE -- **closed** |
| `iterate_main_list` | cl_format | 929 | 931 | 2 | PEELED-DESTRUCTURE |
| `check_flags` | cl_format | 1668, 1671, 1675 | +1 each | 6 | ROWLESS |
| `format_ordinal_english` | cl_format | 411, 412, 426 | +1 each | 9 | ROWLESS |
| `format_integer` | cl_format | 269, 279 | 271, 280 | 3 | ROWLESS |
| `inc_s` | cl_format | 575 | 576 | 2 | ROWLESS |
| `fixed_float` | cl_format | 707, 708 | 710 | 2 | ROWLESS |
| `collect_clauses$fn__1` | cl_format | 1787, 1809 | 1795, 1813 | 3 | ROWLESS |
| `compile_format$fn__1` | cl_format | 1851 | 1853 | 1 | ROWLESS |
| `rtrim` | utilities | 72 | 74 | 2 | ROWLESS (the `cond`'s own line) |
| `format_logical_block` | cl_format | 1278, 1282 | 1279/1280, 1283/1284 | 4 | PCTIE -- measured and refused |
| `pretty_character` | cl_format | 497, 498 | 495, 497 | 2 | PCTIE, other direction |
| `pprint_cond$fn__1` | dispatch | 333 | 332 | 1 | ARMPOP |
| `write_initial_lines$fn__1` | pretty_writer | 351 | 350 | 2 | ARMPOP |
| `single_defn` | dispatch | 262 | 261 | 2 | ARMPOP, through a sunk constant binding |
| `capitalize_word_writer$fn__3` | cl_format | 1149 | 1146 | 1 | a `condp` arm placed at its case key's line |
| `justify_clauses` | cl_format | 1046 | 1045 | 1 | a `loop` binding placed at the previous binding's line |
| `pprint_let$fn__1` | dispatch | 314, 315 | 320, absent | 3 | mixed |

## DESTRUCTURE-LINE, 2 classes, closed

Clojure's `destructure` generates its `nth`/`first`/`next` calls with no
metadata, so they are analysed under the enclosing `let` form's own `LINE` and
**a destructure-generated `RT.nth` row names the source `let`'s line exactly**.
`pprint_ns`'s reference table is `222:0 224:74 223:130 223:145 227:150 223:206
223:221 230:226` -- the four `RT.nth` rows read 223, `(let [[ns-sym ns-name &
stuff] alis`, while the two binding inits between them read their own 224 and
227.

The decompiler already keys the folded `let` on the consumed `nth`'s text.
`destructure` sets `out.src/start/end` from `init(inner.kids.get(2))`, and for a
`[a b & rest]` seq-destructure that init is `(seq vec__1)` -- a direct-linked
call with no row of its own, so its place is the enclosing `(if (next alis)`'s
222. The `[doc-str stuff]` fold one level in keys on `(nth vec__2 0 nil)` and
carries 223, and `merged`'s `span = known(f, places) || !known(body, places) ? f
: body` gives the outer form the tie. Marking the `nth`-derived span and letting
it win is the rule; it fires in **one emitted file** across the whole library and
gains `pprint_ns` and `pprint_defn`, `174 -> 172`, nothing lost.

## ARMPOP, 3 classes, and the cause is instrumented rather than guessed

An `if` arm's first exprent carries the truthy test's discarding `pop` in its
own bytecode set, and that `pop` sits under the *test's* row, so `lineAt` hands
the arm the line above its own. `single_defn` is the worked case. Its reference
table is `258:0 260:14 261:30 261:47 261:53 261:76 261:79 262:92 262:109 262:115
262:138 262:141 263:150`; the else arm starts at pc 88 (`pop`), 89 is
`ldc " ~@_"` and the first row of the arm's own code is 262 at 92. An
instrumented `expr()` says the decompiler gets the arm's application right --
`EXPR line=262 exact=true bc=141 InvocationExprent |((fn [& args__2__auto__] ...`
-- and loses it at the sunk binding, `EXPR line=261 exact=false bc=89
ConstExprent |" ~@_"`, whose 261 then wins the merged `let`'s span and puts the
whole `formatter-out` expansion on 261. `pprint_cond$fn__1` and
`write_initial_lines$fn__1` are the same fact without the sunk binding: the
`when` body's first statement, `(.write ^java.io.Writer *out* " ")` at 333 and
`(write-to-base prefix)` at 351, each land on their test's line.

`doc/DEAD-ENDS.md`, "Three ways to place a rowless form better", prices the
obvious readings of this at **+2 / -18** and **+2 / -5**; what is new here is
that the offset doing the damage is identifiable -- it is the arm's leading
`pop`, not the form's own first instruction -- so a rule could skip it rather
than search the range for a better row.

## ROWLESS is 8 of the 19 and is the family that has failed six times

`Compiler.StaticInvokeExpr` writes no `visitLineNumber`, so a direct-linked call
contributes no row and `lineOf` returns its last argument's line.
`check_flags`'s `(format-error (str …) (nth (:at flags) 1))` is placed at 1669
where the source wrote it at 1668, and `(str …)`'s own placement at 1668 is then
skipped at the monotone cursor. `doc/DEAD-ENDS.md` has six attempts on it and
`doc/tables/2026-09-07-rowless-forms.md` the census that says 87% of var-call
sites write no row.

## PCTIE is 2 of the 19 and is refused

`IfExpr.doEmit` writes its row before the test and an intrinsic test writes its
own at the same mark, so `format_logical_block`'s reference table carries two
rows at one pc and `lineAt` takes the last. Preferring the first is measured in
`doc/DEAD-ENDS.md` at 28 classes lost for 0 gained, and the class it was built
for does not close under it anyway.
