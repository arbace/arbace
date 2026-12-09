# The `LINESONLY` tail at `class=2718 differing=156`: 51 classes, 87 rows (2026-09-08)

Branch `linestail-adb261` off master `d8608ffe`, worktree
`agent-adb261af2489a0771`. One whole-module decompile of this worktree's own
build and the `cljhalf.sh` AOT of that same tree, so the emitted text and the
class files compared come from one run: `class=2718 differing=156 caused=0`,
which is the banner exactly.

## Deriving the population

`javap -p -c -constants` against `javap -p -c -l -constants`, pool indices and
`const__N` normalised away, over all 156:

| family | classes |
| --- | ---: |
| `CODE` | 43 |
| `LINESONLY` | 109 |
| `POOLIDX` | 4 |
| `POOLONLY` | **0** |

Of the 109 `LINESONLY`, **30 are `defdirectives`** by the criterion the 189-era
table set -- every wrong row of the class reads `our=1327` -- carrying 241 rows,
and `genclass__init` is the hash-order write-off with 8. That leaves **73
classes and 325 rows**; the head is `main$ex_triage` 84, `pprint$fn__50$fn__1`
34, `core$generate_proxy` 31 and `core$generate_class$emit_forwarding_method__1`
24. **The tail -- one, two or three wrong rows -- is 51 classes and 87 rows**,
and it is the population below.

Rows are compared as an **ordered multiset** per method, never through a dict
keyed by pc, and `<clinit>` is matched by a header regex that ends at `;`.

## The partition, and what each cause is

| cause | classes | rows | what it is |
| --- | ---: | ---: | --- |
| `BACKROW` | 11 | 22 | the reference table returns to a **lower** line after a higher one; a forward-only cursor cannot produce it |
| forward-reachable, unassigned | 27 | 47 | a cut that never fired at a line ahead of the cursor |
| `HEADCUT` -- **closed this round** | 5 | 8 | the cut landed after the `(if `, orphaning the `if` on the previous line |
| `ROWCOUNT` | 3 | 4 | a row the reference has and we never write at all |
| `#()` class entry | 2 | 6 | the reader-metadata write-off, radius 74 `(fn [] ` occurrences |
| `DO-SPLIT` | 2 | 2 | two statements of one `do` on one line |
| `ROWPC` | 1 | 1 | the right line at the wrong bytecode offset |
| | **51** | **87** | |

## `BACKROW`, and the `cond` half of it priced

**Four of the eleven are one fact.** Clojure's `cond` expands to nested `if`s
inside a syntax quote, `syntaxQuote` strips `:line` and `:column`, so **every
generated `IfExpr` writes the `cond` form's own line** while each arm test
writes its own. The reference table therefore alternates. `pprint$rtrim`,
whose source is `(cond` on `utilities.clj:72` with arms on 73, 74 and 75:

```
REF  ... 71@44 72@49 73@49 72@62 74@68 74@72 74@106 72@119 75@134
OUR  ... 71@44 73@49 73@49 74@62 74@68 74@72 74@106 74@119 75@134
```

`72@62` and `72@119` sit after `73@49` and `74@106`. No monotone emitter
reaches that, and the arms cannot be joined to the head either: **a hand patch
that puts the whole chain on the `cond`'s own line gains 0 and loses 0**
(`.tmp/lr2/patchA.py`, four sites in three files, `cljhalf.sh` 156 ->
156, the differing list identical both ways). It is a write-off of the
`defdirectives` kind.

| class | file | rows | the backward pair |
| --- | --- | ---: | --- |
| `pprint$rtrim` | utilities | 3 | `74@106 72@119` |
| `pprint$inc_s` | cl_format | 3 | `577@75 575@86` |
| `pprint$compile_format$fn__1` | cl_format | 3 | `1852@98 1851@111` |
| `core$deref_as_map` | core_print | 3 | `447@151 445@197` |
| `pprint$pretty_character` | cl_format | 2 | `495@131 497@131`, the same fact at one pc |
| `core$asm_type` | genclass | 1 | `665@182 664@188` |
| `core$slurp` | core | 2 | `7147@56 7145@69` |
| `pprint$pprint` | pprint_base | 1 | `245@165 240@186` |
| `reflect$typesym` | java | 1 | `41@32 40@59` |
| `core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1` | core_proxy | 2 | `231@185 230@230`, the `for` write-off |
| `core$generate_proxy$…$fn__1$fn__1` | core_proxy | 2 | the same one level down |

## `HEADCUT`: what closed

**A cut keyed on an `if`'s test lands after the `(if `, so the `if` stays on the
line above and the class records that line.** `core.clj:6103` came out
`(doseq [arg args] (if ` with `(libspec? arg) …` on 6104, and `IfExpr.doEmit`
writes the row at the `if`'s own line -- 6103 for us, 6104 for the reference.
The whole radius is visible in the emitted text as **ten lines ending in `(if `**
across the module, in five files.

The rule is in `doc/RULES.md`. It backs the **cut offset** up over a preceding
`(if ` (and over the `#` of a `#(if `), keyed on the original position for
`hard`, `fixed`, `reach` and `cols`, under two guards: no other `found` entry
already sits at the backed-up offset, and no key in `places` begins there.

| variant | `cljhalf.sh` | gained | lost |
| --- | ---: | ---: | ---: |
| base, master `d8608ffe` re-derived here | 156 | -- | -- |
| hand patch, the three sites of the tail plus the `do` split | **151** | 5 | 0 |
| hand patch, all ten `(if ` sites | 152 | 5 | 1 |
| rule applied to the **hit** position, before `raw` is built | 154 | 4 | 2 |
| rule applied to the **cut** offset, `found` guard only | 152 | 5 | 1 |
| rule applied to the cut offset, both guards | **151** | **5** | **0** |

The five are `core$load_libs`, `core$assert_valid_fdecl$fn__1`,
`pprint$justify_clauses`, `test$test_vars$fn__1` and `test$test_vars$fn__2`.

**The one site that must not move is the one the source wrote that way.**
`cloiure/java/process.clj:86` is literally `(if` alone on its line with the test
on 87, so the reference wants the `if` at 86 and our unpatched emission is
already right; backing the cut up loses `java/process$start`. The guard that
separates it is that `places` carries the `(if (= err :stdout) …)` key **at that
very offset**, recorded at 86, where in every gaining case the `(if …)` key does
not occur in the text at all (`P … at=-1` in the instrumented dump). Both the
hand patch over all ten sites and the two ungarded rule shapes lose that class;
the `owned` guard is what takes the rule to 5/0.

**Applying the backup to the hit position rather than to the cut offset is two
losses and one lost gain.** Moving `at` before `raw` is built moves `ends`,
`atoms`, `firm` and `lift` with it, so cuts elsewhere in the same body move:
`cloiure/java/io.clj` came back with a line ending in a bare `(` and
`cloiure.java.io/make-input-stream` on the line below, and `core$loop` and
`java/io$fn__34` -- both byte-identical before -- were lost, while
`core$assert_valid_fdecl$fn__1` stopped gaining. `doc/DEAD-ENDS.md` has it.

## `DO-SPLIT`, priced and not built

`core$generate_class$fn__5` and `$fn__6` are one row each, `418@11` against the
reference's `420@11`: `genclass.clj` writes `(. gen (loadThis))` on 418 and
`(. gen (loadArgs))` on 420 with a comment line between, and we emit
`(do (.loadThis … gen) (do (.loadArgs … gen)` on 418. Splitting the second
statement onto 420 by hand closes both -- it is 2 of patch B's 5 -- and no rule
was written for it: the cut for the second `do` statement exists and the
question is why it does not fire, which is the same seam as the rest of the
forward-reachable tail.

## `ROWCOUNT` and `ROWPC`

| class | rows | what |
| --- | ---: | --- |
| `core$array_map` | 1 | `REF 4386@0 4391@0`, `OUR 4386@0` -- `(. cloiure.lang.PersistentArrayMap EMPTY)` is a `StaticFieldExpr` and writes a row; our `{}` is a `ConstantExpr` and writes none. The reverse emission is priced in CLAUDE.md at ten `cljround.sh` classes |
| `core$seq_to_map_for_destructuring` | 1 | the same fact, `4440@54` missing |
| `core$Throwable__GT_map$base__1` | 2 | `491@175` missing beside the `491@178` we do write |
| `core$drop_while$fn__1$fn__1` | 1 | `2973@8` against our `2973@0` -- the same line at a different pc, so not a placement question at all |

## The 27 forward-reachable, with the sub-family where one is visible

| class | file | rows | ref -> our | sub-family |
| --- | --- | ---: | --- | --- |
| `core/server$start_server` | server | 2 | 106 -> 122 | `thread` |
| `core/server$start_server$fn__2$fn__1` | server | 2 | 116 -> 118 | `thread` |
| `core/server$remote_prepl` | server | 2 | 321 -> 335 | `thread` |
| `pprint$pprint_cond$fn__1` | dispatch | 1 | 333 -> 332 | `ARMPOP` |
| `pprint$single_defn` | dispatch | 2 | 262 -> 261 | `ARMPOP` |
| `pprint$write_initial_lines$fn__1` | pretty_writer | 2 | 351 -> 350 | `ARMPOP` |
| `core$to_array_2d` | core | 1 | 4020 -> 4018 | `ROWLESS` |
| `core$seque` | core | 1 | 5543 -> 5541 | `ROWLESS` |
| `core$some_fn$sp1__1` | core | 2 | 7681 -> 7679 | `ROWLESS` |
| `core/reducers$fn__6` | reducers | 2 | 318 -> 314 | `ROWLESS` |
| `java/io$escaped_utf8_urlstring__GT_str` | io | 1 | 44 -> 45 | `ROWLESS` |
| `repl$pst` | repl | 1 | 255 -> 256 | `ROWLESS` |
| `zip$up` | zip | 1 | 130 -> 132 | `ROWLESS` |
| `core$load_data_reader_file$fn__1` | core | 2 | 8100 -> 8101 | `ROWLESS` |
| `core$_cache_protocol_fn` | core_deftype | 1 | 599 -> 598 | -- |
| `core$build_positional_factory` | core_deftype | 2 | 298, 299 -> 303 | syntax quote |
| `core$destmap_STAR_$push1__1` | core | 3 | 4533, 4535 -> 4531, 4533 | -- |
| `core$derive` | core | 1 | 5784 -> 5792 | -- |
| `core$doseq$step__1` | core | 1 | 3273 -> 3265 | syntax quote |
| `core$for$emit_bind__1` | core | 2 | 4851 -> 4844 | syntax quote |
| `core$generate_class$emit_unsupported__1` | genclass | 1 | 201 -> 202 | -- |
| `core$generate_interface` | genclass | 2 | 694 -> 695 | `dotimes` |
| `core$print_throwable` | core_print | 1 | 535 -> 534 | -- |
| `core/Vec$reify__1` | gvec | 1 | 477 -> 474 | -- |
| `instant$validated$fn__1` | instant | 2 | 152 -> 151 | -- |
| `main$ex_str` | main | 3 | 301, 315, 326 -> 308, 338 | duplicate text |
| `pprint$capitalize_word_writer$fn__3` | cl_format | 1 | 1149 -> 1146 | `condp` arm |

The three `thread` classes are one cause and the largest unclosed sub-family
here: `cloiure.core.server`'s `(thread name daemon body)` macro is written out
as its expansion and the row lands at the innermost source line the expansion
mentions, where the reference records the `thread` form's own line -- 106, 116
and 321 against 122, 118 and 335. Nothing was built for it.

## Method

```sh
./make/make.sh
flock /root/alliin/.tmp/gate.lock java -Xmx24g -p build/modules \
    -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler -g \
    -s build/modules/alliin.cloiure <dec>
./test/cljhalf.sh <dec> <half>
```

then `javap -p -c -constants` and `javap -p -c -l -constants` per differing
class for the tier, `rows.py` for the ordered-multiset row diff, `pair.py` for
the two row sequences side by side, and a hand patch to the emitted `.clj` with
`cljhalf.sh` again for the price. The toolkit is `.tmp/lr2/`.

**`-thread-count=1` after `-g` is ignored, and the whole-module dump is
interleaved without it.** `ConsoleDecompiler` sets `isOption = false` at the
first argument it does not parse, and `-g` is two characters, so everything
after it is treated as a path -- the run prints `warn: missing
'-thread-count=1', ignored` on stdout and decompiles with one thread per core.
The option is `--thread-count=1` **before** `-g`. A whole-module dump taken
without it has 45 `UNIT` records interleaved across writers and cannot be split
per unit; a **per-file** decompile has one writer and its dump is sequential,
which is what the scoring here used.

**A per-file decompile is not a substitute for the module decompile, and it
fails in two different ways.** Staged with only the classes whose `SourceFile`
is that file, `core_print.clj` loses the `(proxy [Writer] …)` class -- generated
proxies carry no `SourceFile` -- and the AOT stops at `core_print.clj:571`
with `ClassNotFoundException: cloiure.core.proxy$java.io.Writer$ff19274a`;
staged with every `__init` as well, `genclass.clj` comes back with
`(method_sig meth)` undemunged and the AOT stops at `genclass.clj:32`. Ten of
the 45 files differ from the module decompile, all but two of them by a
demunged name only, and 35 are byte-identical.
