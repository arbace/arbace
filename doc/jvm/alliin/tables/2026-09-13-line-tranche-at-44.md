# The line-row tranche at 44, proved by hand edit and closed three ways (2026-09-13)

Base `7fa6fa70`, `class=2718 differing=44`, 98.38%. Build, module decompile and
AOT all made in this worktree; `test/cljhalf.sh` over the base decompile
reproduces `class=2718 differing=44` exactly.

## 1. The partition at 44, rows compared as an ordered multiset per method

`javap -p -c -constants -l` on both sides, `#N` and `const__N` normalised away
for the instruction comparison, and the `LineNumberTable` compared as an
**ordered list of `(pc, line)` per method** -- never through a map keyed on pc,
because Clojure emits two rows at one pc and a pc-keyed map manufactures
mismatches.

| tier | classes |
| --- | ---: |
| `LINESONLY` (instructions identical once normalised) | 28 |
| of those, **no wrong row at all** (pool or `LocalVariableTable` only) | 8 |
| of those, a different row *count* | 3 |
| **closing on `LineNumberTable` rows alone** | **20** |
| `CODE` | 16 |

The eight with no wrong row are `core$_SLASH_`, `core$condp$emit__1`,
`core$emit_defrecord$imap__1$fn__3`, `main$repl_opt$fn__1`,
`pprint$convert_ratio`, `pprint$fixed_float`,
`pprint$pprint_ns_reference$fn__1$fn__3` and `pprint$translate_param` -- the
pool tier, not this surface.

## 2. The hand-edit proof: six of the twenty close on line moves alone

Each differing class's form in the emitted `.clj` was relaid out to the
reference's own line structure, **changing no token**, and the whole tree
AOT-compiled once through stage two. Two batches, 0 lost in each.

| class | rows | hand edit | verdict |
| --- | ---: | --- | --- |
| `core$asm_type` | 1 | `(Type/getObjectType` up to 664, stopping before the `^tag` | **closes** |
| `core$build_positional_factory` | 2 | the syntax quote split over 296/298/299/303 | **closes** |
| `core$fn__82$fn__1` | 6 | `7248` split at `(with-open` and `(.load` | **closes** |
| `pprint$format_integer` | 2 | the map literal moved up onto the call's line 279 | **closes** |
| `core$generate_class$emit_unsupported__1` | 1 | `(str … " (" ` up to 201, the rest left on 202 | **closes** |
| `main$ex_str` | 3 | the `case` clauses split onto 298/299/301 and 312/313/315/322/325/326/336/338 | **closes** |
| `pprint$capitalize_word_writer$fn__3` | 1 | `(let [c (char x) mod_c` moved down to 1149 | **every row right, still differs** |

`capitalize_word_writer$fn__3` is the finding of the first batch: with the row
moved its `javap -p -c -constants` is identical **including pool indices** and
its `LineNumberTable` matches the reference exactly, and the class still
differs. What is left is the `LocalVariableTable`: the source writes
`(let [c (char x)] (let [mod-c …] …))` and we merge the two binding vectors, so
`c` and `mod_c` share one scope. **It is not a line-tier class** and the row it
loses is a symptom of the merge, not the cause.

## 3. The ceiling and the write-offs, each with what decides it

| class | rows | why no line move reaches it |
| --- | ---: | --- |
| `core$array_map` | 1 | `{}` for `PersistentArrayMap/EMPTY`: the reference's `getstatic` carries a row at pc 0 and a constant carries none -- the documented token write-off |
| `core$seq_to_map_for_destructuring` | 1 | the same, at `core.clj:4440` |
| `core/VecSeq` | 5 | `()` for `PersistentList/EMPTY` in `more` and `chunkedMore`, plus two real line moves; the `EMPTY` half cannot be reached, so the class cannot close |
| `core$derive` | 1 | the `or` resugar: pc 755 is the `if` of `(or …)`, which the reference records at the `or`'s own line 5784 while the value it tests spans 5785-5792. No layout of the written-out `(let [or__1__auto__ V] (if …))` can put the `if` above `V` |
| `genclass__init` | 8 | the `prim->class` map comes out in hash order and the lines it wants in text order are `91, 102, 89, 93, 98, 96, 100, 87` -- non-monotone, and the cursor is forward-only |
| `pprint$pprint` | 1 | `with-pretty-writer`'s expansion: the row at pc 186 is the macro's own line 240 carried by code we write out at the end of the form |
| `pprint$write` | 4 | `binding-map`'s expansions, twice, the same shape |
| `pprint$pprint_let$fn__1` | 3 | `pprint-logical-block`'s `end-block`, the same shape |
| `main$ex_triage` | 19 | the `cond->` write-off (inverse built, measured `0 gained, 0 lost`, reverted -- `doc/DEAD-ENDS.md`) |
| `main$repl$fn__2` | 3 | `#(identity true)` against our `(fn [] (identity true))`: a `#()` form carries no reader `:line`, so its class records the **enclosing** form's line 416 where a written `fn` records its own 417 |

**Three of those ten are one mechanism** -- a macro's expansion carries the
macro form's own line on code that is emitted *after* the body, so the line it
wants is above everything that must precede it in the text. `pprint`, `write`
and `pprint_let$fn__1` want `with-pretty-writer`, `binding-map` and
`pprint-logical-block` inverted, not placed.

## 4. Three rules landed, each a different position in one loop

The nesting loop in `CloiureWriter.Fn.cuts` gives an outer cut the lowest line
of the cuts nested inside it -- a form cannot open after the earliest line of
anything inside it. Its guard was `opens(text, outer[0])`, i.e. the cut's
position must be a literal `(`. Three of the six proven classes are that guard
being too narrow, and they are three different prefixes.

| variant | outer starts with | decisions module-wide | result |
| --- | --- | ---: | --- |
| A | `[` or `{` -- a collection literal | 26 | `pprint$format_integer`, **1 gained, 0 lost**, 44 -> 43 |
| B | `` ` ``, `~`, `'`, `#` -- a reader macro | 6 | **1 gained, 4 lost**; refused |
| C | `^tag ` -- a type hint | 9 | `core$generate_class$emit_unsupported__1`, A+C **2 gained, 0 lost**, 44 -> 42 |

**B is refused and the reason is worth keeping.** `core_deftype.clj:296`'s
syntax quote lowers from 303 to 298, which is right, and the `~@(for …)` inside
it then has no cut of its own -- the only cut in that region is on
`(range 0 (count over))`, *inside* the `for`'s binding vector. Firing it splits
`~@(for [i ` from its init and the `for`'s own line becomes 299, so
`core$build_positional_factory$iter__1__1` and its two nested classes break
while `build_positional_factory` itself does not close. 1 gained against 4 lost,
and `core$for$emit_bind__1$do_cmod__1` is the fourth by the same shape at
`core.clj:4821`. **The syntax quote needs a head hoist before it can take the
lowering**, which is the "form's head left at the end of the previous line"
family.

**A and C are measured at 26 and 9 decisions and neither loses a class.** The
kid test differs between them: a `(`-headed outer keeps `hosts[j] == open`,
which is the nearest enclosing paren and therefore skips `[`/`{`, so a
collection-literal outer would have no kids at all under it; for a collection
literal the kids are every parenthesised cut strictly inside the outer's reach.

## 5. `main$ex_str`: a `case` test keyword carries a junk line and eats its clause

The clause cuts are all correct -- `(format "Unexpected error%s macroexpanding …`
at 301, `(if symbol …)` at 301, `(if spec nil` at **326**, `(format "Execution
error…` at 338 -- and three keyword cuts fire first and carry the cursor past
them: `:macroexpansion` at **308**, `:compilation` at **338**, `:execution` at
301. A `case` test constant lives in the `lookupswitch` table and has no
bytecode in the arm, so its `lineAt` reading is a next-row artefact by
construction.

**Lowering a keyword cut to its successor's line when the successor opens a
parenthesised form and sits below it is 7 decisions module-wide**, in 6 bodies,
and two of the seven are these.

**Lowering only the keyword is metric-neutral and wrong to stop at.** Built at 7
decisions, it gives `differing` 42 -> 42 with the tree changed in one more file:
the keyword moves to 301 and the clause's arguments still land on 308, because
the cut immediately after it is the **string literal**
`"Unexpected error%s macroexpanding %sat (%s).%n%s%n"` carrying 308 from the
same artefact. A keyword and a string literal are both compile-time constants
with no bytecode of their own in the arm, so both readings are junk by the same
mechanism; taking the two together is **19 decisions module-wide** and closes
`main$ex_str`, **1 gained, 0 lost**, 42 -> **41**.

## 6. The round

| | classes | |
| --- | ---: | --- |
| base `7fa6fa70` | 44 | 98.38% |
| + the nesting lowering accepts a collection literal | 43 | |
| + and a `^tag`-prefixed form | 42 | |
| + a constant's cut is lowered to the form it introduces | **41** | **98.49%** |

**3 gained, 0 lost**, radius **9 emitted files**.

## 7. What the tranche is after the round

Seventeen of the twenty close on rows alone; three of those are landed here.
Of the fourteen left, **six are named write-offs** (`array_map`,
`seq_to_map_for_destructuring`, `VecSeq`, `ex_triage`, `genclass__init`, and
`java/io$escaped_utf8_urlstring__GT_str`), **three are one unbuilt macro
inverse** (`pprint`, `write`, `pprint_let$fn__1`), **one is the `or` resugar**
(`derive`), **one is `#()` at zero arity** (`repl$fn__2`), and **three are the
hand-edit-proved targets this round did not reach**: `core$asm_type` (two
decisions, both recorded on 2026-09-13), `core$build_positional_factory` (needs
the syntax quote's head hoisted before variant B can be taken) and
`core$fn__82$fn__1` (the `settled()` suffix, measured at `89` for the maximal
alternative). `capitalize_word_writer$fn__3` leaves the tranche: its rows are
reachable and its `LocalVariableTable` is not.
