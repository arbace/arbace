# Two of the three at 49 closed, and the third is priced (2026-09-13)

Base `765ae31d`, `class=2718 differing=49`, 98.20%. Build, module decompile and
AOT all made in this worktree; `test/cljhalf.sh` on the module decompile
reproduces `class=2718 differing=49` exactly. The round is
`class=2718 differing=47`, **2 gained, 0 lost**, radius **2 emitted files**
(`core_deftype.clj`, `pprint/dispatch.clj`), instruction mass unchanged at
`classes=47 total-delta=1264` and `cdelta.py` unchanged at
`4 classes, extra 2, missing 4, net -2`.

| | classes |
| --- | ---: |
| base | 49 |
| a `set!` on an instance field takes the row before the `dup_x1` | 48 |
| + a repeated operator key is ranked by its bound local's LVT start | **47** |

## 1. `core$_cache_protocol_fn`: the row is the one `emitAssign` writes last

`Compiler.InstanceFieldExpr.emitAssign` emits the target, then the value, **then**
`gen.visitLineNumber(this.line, gen.mark())`, and only then `dupX1`/`putField`.
So the row a field `set!` records is the **last** row inside the assignment's
bytecode range, and it names the `(. target field)` form's own line:

```
       174: invokevirtual  Class.getName        line 598: 174
       194: aload_0                             <- the set! statement starts here
       213: invokestatic   expand_method_impl_cache.invokeStatic
       216: dup_x1                              line 599: 216
       220: putfield       AFunction.__methodImplCache
```

The emitted `(set! (. ^cloiure.lang.AFunction pf __methodImplCache) …)` had **no
placement at all** -- `oneExprentAt`'s field-assign branch built the text and
never called `place` -- so the whole `(do (set! …) f)` stayed at the end of 598.

**Two offsets were tried before the bytes were printed, and both were inert.**
The brief recorded the previous round's attempt at "both ends of the
`AssignmentExprent`"; the first shape built here took the next row *strictly
after the value's* range and read `row=-1` at every site, because a gated print
of the ranges says the value's own range already covers the `dup_x1`:
`SETX cls=cloiure/core$_cache_protocol_fn vlast=219 alast=222 row=-1`. The row
at 216 is **inside** `as.getRight()`'s range and inside `as`'s. Taking the last
row strictly inside `as`'s range and strictly after its first offset is the
reading that works, and it is a theorem rather than a heuristic: nothing after
the `visitLineNumber` in `emitAssign` emits a row.

**Exposure, measured over the reference build rather than over the decompiler.**
`javap -p -c -l` over all 2734 AOT classes finds **19** `dup_x1`-then-`putfield`
sites; **18 of them carry a row at the `dup_x1` equal to the row before it**, so
the rule changes exactly **one** decision module-wide. Of the 19, only **3**
reach the decompiler's field-assign branch at all
(`core$_cache_protocol_fn`, `core$set_agent_send_executor_BANG_`,
`core$set_agent_send_off_executor_BANG_`); the other two are static and the rule
is inert on them. Radius one emitted file, one line.

## 2. `pprint$single_defn`: `repin` copies the minimum of a repeated key's lines

`dispatch.clj:261-263` writes three `((formatter-out …))` calls. All three
macroexpand to the **same** text before the operator is sunk --
`((fn [& args__2__auto__] (let [navigator__2__auto__ …] …)))` -- recorded at 261
and 262 (the third differs). `repin` copied `PLACED[old]`, which `record()` keeps
as `SECOND[old].first()`, so **both** rewrites took 261 and the second expansion
opened at the end of 261.

**The obvious fix is wrong and the dump says so in four lines.** A per-`old` call
counter assigning the k-th recorded line to the k-th rewrite assumes the rewrite
order is the text order. It is not:

```
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__2 " ~@_" …   <- the ELSE arm first
RPX all=[261, 262] line=262 | neu=((let [format_in__2__auto__1 " ~_"  …
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__1 " ~_"  …   <- and the second pass
RPX all=[261, 262] line=261 | neu=((let [format_in__2__auto__2 " ~@_" …      runs in the other order
```

Four calls per clear-cycle, two distinct rewrites, and the two passes disagree on
the order. Built and measured: **radius 0, `differing` 49 to 49.**

**What decides it is a bytecode offset, and `TALLY` already holds one.**
`expr()` fills `TALLY[text]` with `line -> {first offsets}`; for this key it is
`{261=[66], 262=[128]}`. `sunkOperator` knows the locals it binds, and the
**latest-opening** of them is the closest to the occurrence being rewritten:
take the recorded line whose offset is the smallest one at or after that LVT
start.

**The first `off` was the wrong local and it was silently degenerate.**
`sunkOperator`'s `name` argument is the *last* pair of the binding vector,
`cf__2__auto__`, which both rewrites share -- so `opensAt(name)` read **66 for
both** and the rule picked 261 twice, inert again. Maximising `opensAt` over
`name` **and every pair name in `above`** brings in `format_in__2__auto__1` and
`format_in__2__auto__2`, whose LVT starts differ: `off=66` and `off=92`, giving
261 and 262.

**Exposure.** The guard is `all.size() > 1 && seen.size() == all.size()`, and
over `cloiure.pprint` it fires on exactly **two** operator texts: this one
(4 calls, 2 sites) and `dispatch.clj`'s `[195, 211, 215]` group
(14 calls, `seen={195=[167], 211=[408], 215=[500]}`). The second is
`pprint$pprint_defn`'s region and was byte-identical before and after -- the
round moved `dispatch.clj:197-215` and lost nothing.

## 3. `core$asm_type` is refused, and the hand edit says why

One wrong row, `188:664` against our `665`. pc 188 is the
`cloiure.asm.Type/getObjectType` invoke; pc 182, the `.replace` invoke, is 665 on
both sides. `genclass.clj:663-665`:

```
663      (let [strx (str c)]
664        (Type/getObjectType
665         (.replace (if (some #{\. \[} strx) strx (str "java.lang." strx)) "." "/"))))
```

A gated `expr()` dump names all three decisions:

```
EXX InvocationExprent from=123 last=125 fixed=false line=665 exact=false  txt=(str c)
EXX InvocationExprent from=169 last=184 fixed=true  line=665 exact=true   txt=(let [strx (str c)] (.replace …))
LFX at=2 placed=665 strip=(let [strx (str c)] (.replace …) | keep=(.replace …)
EXX InvocationExprent from=169 last=190 fixed=true  line=664 exact=true   txt=(let [strx (str c)] (cloiure.asm.Type/getObjectType …))
```

The outer `lifted` strips the inner `(let [strx (str c)] …)` wrapper, and its
placement of **665 exact** is orphaned, so the bare `(.replace …)` carries no
key. `(str c)` carries **665 non-exact**, from `insideArm`: `lineAt(123)` sees
`662:113` and `665:127` and returns the next row, where the source line is 663 and
the class file has no 663 row at all -- the documented 43-of-65 case.

**Carrying the orphaned key was built and is inert.** `move(PLACED, first,
inner.get(2))` in `lifted` gives `(.replace …)` its 665 back and the emitted tree
does not change, because `cuts()`'s `firm` walk then walks that cut up to the
`(cloiure.asm.Type/getObjectType` open paren -- still 665 -- and `(str c)`'s cut,
earlier in the text and also 665, fires first. Reverted.

**The corrected hand edit prices it and turns up a second fact.** The census at 54
recorded "`(str c)] (Type/getObjectType ` moved up to 664"; applying that to the
emitted text at 49 moves the `^java.lang.String ` tag up with it and
`MetaReader` then gives `(.replace …)` line **664**, so pc 182 breaks while pc
188 closes and the class still differs by one row:

```
before   182:665 ok   188:664 -> 665 wrong
after    182:665 -> 664 wrong   188:664 ok
```

The edit has to stop before the tag. So `core$asm_type` wants **two** decisions
after all -- `(str c)` not to hold 665, and the orphaned 665 to reach
`^java.lang.String (.replace …)` -- and the first of them is `insideArm`, whose
narrowing to the exprent's own range is recorded at **0 gained, 2 lost**.

## 4. The front re-derived at 49

`rows` is the number of `LineNumberTable` positions where the reference and our
build disagree; `LINESONLY` means `javap -p -c -constants` is identical once
`#N` and `const__N` are normalised, so the class closes if its rows are right.
17 of the 49 have no wrong row at all and are pool or instruction differences;
5 have a different *number* of rows.

**32 `LINESONLY`, 17 `CODE`. Of the 32, 9 have no wrong row (pool only) and 3
have a different row count, leaving 20 classes that close on line rows alone** --
against a goal of 27, i.e. 22 to close.

| class | rows | tier | refonly | ouronly |
| --- | ---: | --- | --- | --- |
| `cloiure/core$_SLASH_` | 0 | LINESONLY | [] | [] |
| `cloiure/core$condp$emit__1` | 0 | LINESONLY | [] | [] |
| `cloiure/core$emit_defrecord` | 0 | CODE | [] | [] |
| `cloiure/core$emit_defrecord$ilookup__1` | 0 | CODE | [] | [] |
| `cloiure/core$emit_defrecord$imap__1$fn__3` | 0 | LINESONLY | [] | [] |
| `cloiure/core$load_one` | 0 | LINESONLY | [] | [] |
| `cloiure/core/server__init` | 0 | CODE | [] | [] |
| `cloiure/core_deftype__init` | 0 | CODE | [] | [] |
| `cloiure/gvec__init` | 0 | CODE | [] | [] |
| `cloiure/main$repl_opt$fn__1` | 0 | LINESONLY | [] | [] |
| `cloiure/pprint$convert_ratio` | 0 | LINESONLY | [] | [] |
| `cloiure/pprint$fixed_float` | 0 | LINESONLY | [] | [] |
| `cloiure/pprint$pprint_ns_reference$fn__1$fn__3` | 0 | LINESONLY | [] | [] |
| `cloiure/pprint$translate_param` | 0 | LINESONLY | [] | [] |
| `cloiure/pprint/cl_format__init` | 0 | CODE | [] | [] |
| `cloiure/reflect/AsmReflector$fn__6` | 0 | CODE | [] | [] |
| `cloiure/test/junit$message_el` | 0 | CODE | [] | [] |
| `cloiure/core$_cache_protocol_fn` | 1 | LINESONLY | [599] | [598] |
| `cloiure/core$asm_type` | 1 | LINESONLY | [664] | [665] |
| `cloiure/core$derive` | 1 | LINESONLY | [5784] | [5792] |
| `cloiure/core$generate_class$emit_unsupported__1` | 1 | LINESONLY | [201] | [202] |
| `cloiure/java/io$escaped_utf8_urlstring__GT_str` | 1 | LINESONLY | [44] | [45] |
| `cloiure/main$repl` | 1 | CODE | [458] | [459] |
| `cloiure/pprint$capitalize_word_writer$fn__3` | 1 | LINESONLY | [1149] | [1146] |
| `cloiure/pprint$pprint` | 1 | LINESONLY | [240] | [245] |
| `cloiure/core$build_positional_factory` | 2 | LINESONLY | [298, 299] | [303] |
| `cloiure/core$generate_interface` | 2 | LINESONLY | [694] | [695] |
| `cloiure/core$slurp` | 2 | LINESONLY | [7145] | [7146] |
| `cloiure/core$with_open` | 2 | CODE | [3857] | [3853] |
| `cloiure/pprint$format_integer` | 2 | LINESONLY | [279] | [280] |
| `cloiure/pprint$single_defn` | 2 | LINESONLY | [262] | [261] |
| `cloiure/main$ex_str` | 3 | LINESONLY | [301, 315, 326] | [308, 338] |
| `cloiure/main$repl$fn__2` | 3 | LINESONLY | [416] | [417] |
| `cloiure/pprint$exponential_float` | 3 | CODE | [748] | [749] |
| `cloiure/pprint$pprint_let$fn__1` | 3 | LINESONLY | [315] | [320] |
| `cloiure/pprint$format_logical_block` | 4 | LINESONLY | [1278, 1282] | [1279, 1280, 1283, 1284] |
| `cloiure/pprint$write` | 4 | LINESONLY | [217, 218] | [232] |
| `cloiure/pprint$pprint_ns_reference$fn__1` | 5 | CODE | [210, 211, 215] | [209, 214] |
| `cloiure/core$fn__82$fn__1` | 6 | LINESONLY | [7249, 7253] | [7248] |
| `cloiure/genclass__init` | 8 | LINESONLY | [87, 89, 91, 93, 96, 98, 100, 102] | [85] |
| `cloiure/core$fn__82` | 12 | CODE | [7249, 7250, 7254, 7259, 7260, 7261, 7262, 7264] | [7248] |
| `cloiure/core$generate_class` | 16 | CODE | [338, 385] | [336, 383] |
| `cloiure/main$ex_triage` | 19 | LINESONLY | [235, 242, 248, 252, 260] | [232, 239, 249, 263] |
| `cloiure/core/Vec` | 35 | CODE | [173, 174, 177, 178, 181, 193, 194, 200, 236, 241, 244, 245, 248, 259, 288, 315, 326, 352, 380, 456, 458, 462] | [172, 176, 179, 195, 234, 240, 243, 246, 258, 287, 314, 325, 353, 379, 457, 463] |
| `cloiure/core$array_map` | len | LINESONLY | rows 10 vs 9 |  |
| `cloiure/core$seq_to_map_for_destructuring` | len | LINESONLY | rows 8 vs 7 |  |
| `cloiure/core/VecSeq` | len | LINESONLY | rows 85 vs 82 |  |
| `cloiure/core__init` | len | CODE | rows 283 vs 285 |  |
| `cloiure/repl$find_doc` | len | CODE | rows 32 vs 31 |  |

## 5. The hand-edit proof re-run at 49: 3 gained, 11 lost, and three edits that
teach more than they close

Sixteen edits at 54 closed eleven classes. Ten edits at 49 -- same method, one
prefix or suffix of an emitted line moved onto its neighbour, no token changed --
close **three** and lose **eleven**:

| edit | file | result |
| --- | --- | --- |
| `(do (set! …` down to 599 | `core_deftype.clj` | **closes** `core$_cache_protocol_fn` (now a rule) |
| second `formatter-out` head down to 262 | `pprint/dispatch.clj` | **closes** `pprint$single_defn` (now a rule) |
| `^String (str (.getName m) " (" ` up to 201 | `genclass.clj` | **closes** `core$generate_class$emit_unsupported__1` |
| `(str c)] (Type/getObjectType ^String ` up to 664 | `genclass.clj` | 1 row to 1 row -- the tag moves the `.replace` (§3) |
| let bindings up to 7145 | `core.clj` | no change: pcs 69/85 want 7145 *after* pcs 38/44 want 7146 |
| `{:mincol …}` map head up to 279 | `cl_format.clj` | swaps which of two `format-ascii` sites is wrong |
| `(add-annotations …)` up to 694 | `genclass.clj` | 2 rows to 4 |
| the two `cond` clauses up to 1278/1282 | `cl_format.clj` | 4 rows to **15** |
| line 45 merged into 44 | `java/io.clj` | **loses 10** `java/io$fn__N` |
| line 459 merged into 458 | `main.clj` | **loses** `main$repl$fn__4` |

**Three of the ten are not one-line-move classes at all, and the row sequences
say so without a build.**

- **`java/io$escaped_utf8_urlstring__GT_str`** wants `15:44` **and** `29:45` --
  two rows on two lines out of the one `(-> …)` form we emit on one line. Moving
  it up gives 44/44. The `->` write-off, confirmed from the row side.
- **`main$repl`** wants `745:458` and `758,761:459` -- same shape, the `when-not`
  head and the `try` inside it.
- **`pprint$format_logical_block`** is the **doubled pc** family: the reference
  records `48:1278` *and* `48:1279`, `147:1278` and `147:1280`, `230:1282` and
  `230:1283`, `339:1282` and `339:1284` -- a `cond` head and its clause beginning
  at one offset. Our emitter gives one line per pc. Already priced at 94% of
  doubled pcs reproduced and refused.

**And two of the ten name a live target.** `core$generate_interface` wants
`575:695` then `589:694` -- the `dotimes` loop increment carrying the macro
call's own line 694 while `(add-annotations mv (nth pmetas i) i)` is at 695.
No layout of our tokens can put the increment before the call it follows, so the
class closes exactly when the **`dotimes` inverse fires at `genclass.clj:694`**
-- the site CLAUDE.md already records as blocked on `peeled`'s extent, and the
one remaining `dotimes` deficit. `core$slurp` is the same shape from the other
side: `38,44:7146` then `69,85:7145`.

## What this cost

Four module decompiles (one instrumented for `expr()`/`lifted`, one for
`repin`/`rowAfter`, one per candidate rule), three per-namespace decompiles of
`cloiure.pprint` at fifteen seconds each, and three AOTs. Two inert builds, both
because an offset was derived without printing the bytes: `rowAfter` past the
value's range (`row=-1` at all three sites) and `opensAt` on the shared
`cf__2__auto__` (`off=66` at both sites). Both were named by one gated print
each.
