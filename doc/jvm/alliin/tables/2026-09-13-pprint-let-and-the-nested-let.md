# The sunk `start-block`, and the `LocalVariableTable` order that records a nested `let`: 28 -> 26 (2026-09-13)

Base `828dd624`, re-derived in this worktree: `class=2718 differing=28`, **98.97%**.
The brief said 31. Final: `class=2718 differing=26`, **99.04%**, 2 gained, 0 lost,
radius **2 emitted files** (`cloiure/pprint/cl_format.clj` and
`cloiure/pprint/dispatch.clj`). Instruction mass is **1233 before and 1233
after**, which certifies both gains as line rows and table order only, and
`cdelta.py` is `3 classes, extra 2, missing 1, net +1` on both sides.

## 1. `pprint-logical-block`'s eighteenth site, refused because `start-block`
was sunk into the following `if`'s test

`CloiureSugar.logicalBlock` demands `body.get(0)` be a
`#'cloiure.pprint/start-block` call. At `dispatch.clj:314` the emitted text read

```
(try (do (if (do (#'cloiure.pprint/start-block *out* "(" nil ")")
                 (and (next alis) (vector? (second alis)))) …) (#'cloiure.pprint/end-block *out*)) (finally …))
```

so `body.get(0)` is the `if` and the matcher refused. `(do S T)` in test
position is the same instructions as `S` then `T`, which is why the class was
line-only.

`CloiureSugar.unsunkBlock` undoes it inside `logicalBlock` and nowhere else: if
`body.get(0)` is a call whose first argument is a two-statement `do` whose first
statement is a `start-block`, the statement is lifted out and the host rebuilt
through `kept`. **Population one site module-wide, one class, 0 byte-identical
at risk** -- every other `pprint-logical-block` already inverts, and the guard
cannot fire on a body that already starts with `start-block`.

Measured alone, with the emitted tree built by swapping the fast loop's
`cloiure.pprint` output into the base decompile (`cmp`-identical on all seven
pprint files): **28 -> 27, 1 gained (`pprint$pprint_let$fn__1`), 0 lost**,
radius 1 file.

## 2. `logicalBlock` carries the consumed `if`'s span, and it is inert

The brief named `logicalBlock` as carrying `forComp`'s missing-`carry` defect:
a form built with `built('(', kids)` is `made` with `src == null`, so `rekey`
has no `was` text and the form gets no key in `places`.

It is the same hole and it is worth nothing. A print at `logicalBlock`'s return
says the span is available at **all 18 firings** (`src=true`, spans 481 to 3868
characters); a print at `rekey`'s lookup after the carry says **all 18 lookups
succeed** -- lines 77, 93, 111, 112, 128, 191, 199, 230, 281, 298, 299, 314,
329, 335, 350, 353, 393, 1286. And the emitted tree is `diff -rq`-identical
either way.

So this is not `forComp`'s case. There the placement belonged to the **call**
the rewrite wrapped and the `let` it consumed had no key at all; here the
consumed `if` has a key, the renamed form lands on the line the `if` already
carried, and the cut that line wants was already being made by something else.
The carry is kept because it is correct bookkeeping -- without it a key for text
that no longer occurs stays in `places`, which is 31.1% of the placement census
-- and it is recorded as **inert**, not as a gain.

## 3. `pprint$capitalize_word_writer$fn__3`: two source `let`s, and the
`LocalVariableTable` order is what records that they were nested

`cl_format.clj:1149-1152` writes

```clojure
(let [c (char x)]
  (let [mod-c (if @last-was-whitespace? (Character/toUpperCase (char x)) c)]
    (.write writer (int mod-c))
    (dosync (ref-set last-was-whitespace? (Character/isWhitespace (char x))))))
```

and we wrote `(let [c (char x) mod_c (if …)] …)`. **The flattening is not the
sugar's.** CLAUDE.md recorded it as "the sugar's own `let`-folding"; a print at
`CloiureSugar.arity`'s entry says the body **arrives flat**, and a print at
`CloiureBody.bind` names the flattener in one run:

```
BINDX name=mod_c init=(let [c (char x)] (if (deref last_was_whitespace?) (java.lang.Character/toUpperCase (char x)) c)) out=(do (.write …
BINDR name=mod_c above=[c (char x) ] r=(let [c (char x) mod_c (if …)] (do (.w
```

`CloiureBody.hoisted` pulls a `let` out of a binding's **init** into `above` and
the caller emits one binding vector. `mark`/`merged` never see two `let`s, which
is why the `SPLITS` machinery -- which is keyed on a nested pair -- reads as
disjoint from the merge.

**The discriminator is already computed and was being thrown away.**
`recordSplits` walks the `LocalVariableTable` in table order and adds
`outer + " " + inner` whenever one entry strictly encloses another, with a skip
clause for the flat case (`order[i-1]` same end, smaller start). Clojure's
`LetExpr.doEmit` calls `visitLocalVariable` when the `let` body ends, so a
nested pair is emitted **inner first** and a flat pair **in binding order**:

| | table order | SPLITS |
| --- | --- | --- |
| `(let [a A b B] …)` | `a, b` | -- (skip clause) |
| `(let [a A] (let [b B] …))` | `b, a` | `a b` |

The reference's table is `s[42,116] mod_c[184,221] c[152,221] pred__1 expr__1`
and `SPLITS` therefore holds **`c mod_c`**; ours read `s, c, mod_c`.

`CloiureBody.splitAbove` emits the two bindings as nested `let`s instead of one
vector when `above` holds exactly one pair and `SPLITS` contains
`aboveName + " " + name`.

**Both joins, over a whole-module instrumented decompile.** `hoisted` produces a
non-empty `above` at **1770 sites**; **232** have the pair in `SPLITS`; of those
the one-pair guard leaves **2 classes** -- `main$ex_triage` (224 of the 232
rows, one decision rendered repeatedly) and `pprint$capitalize_word_writer$fn__3`.
The other two, `core$derive` and `repl/deps$sync_deps`, carry two pairs and are
refused. **Classes byte-identical and at risk: 0** -- `main$ex_triage` already
differs, and the module-wide emitted radius is two files, neither of them
`main.clj`.

## 4. The nested `let` needed a placement of its own, and `lineOf` not
`lineSpanning` is the reading

With the nesting alone the class's `LocalVariableTable` matched the reference
**exactly** and one row was left: the reference wants `line 1149: 147` where pc
147 is `RT.charCast` -- `(char x)` -- and we emitted `1146`, the end of the line
the whole `condp` arm sat on. A hand patch moving the form to emitted line 1149
priced it at **27 -> 26, 1 gained, 0 lost** before the rule was written.

The form `splitAbove` builds is new text with no key in `places`, so
`CloiureBody.letRows` records the init's line as each binding is made and
`splitAbove` calls `place(row, text)` with the **outer** binding's row.

**The first reading was wrong and cost one build.** `lineSpanning(as.getRight())`
takes the first offset of the exprent's whole bytecode **range** -- pc 146, the
`aload_2` -- whose row is `1137`, a line above the cursor, so the cut could never
fire and the change measured inert. `lineOf` takes the exprent's own bytecode
set, pc 147, and reads **1149**:

```
ROWX name=c span=1137 of=1149 after=1149
```

`(char x)` occurs three times in that body, at 1149, 1150 and 1152, so the atom's
own key is refused by `hits()`'s uniqueness test -- which is the channel the
2026-09-09 reading of this class stopped at. The **whole nested form** is a
unique key, and it is the one that places.

## The table

| step | differing | gained | lost | radius |
| --- | ---: | --- | --- | ---: |
| base `828dd624` | 28 | | | |
| + `unsunkBlock` | 27 | `pprint$pprint_let$fn__1` | -- | 1 file |
| + `logicalBlock` carries the `if`'s span | 27 | -- | -- | 0 files |
| + `splitAbove` (nesting only) | 27 | -- | -- | 2 files |
| + `letRows` / `place` on the nested form | **26** | `pprint$capitalize_word_writer$fn__3` | -- | 2 files |

## The population after the round, 26 classes

```
core$array_map                     core$condp$emit__1
core$derive                        core$fn__82
core$fn__82$fn__1                  core$generate_class
core$seq_to_map_for_destructuring  core$with_open
core/Vec                           core/VecSeq
core/server__init                  core__init
core_deftype__init                 genclass__init
gvec__init                         java/io$escaped_utf8_urlstring__GT_str
main$ex_triage                     main$repl
main$repl$fn__2                    main$repl_opt$fn__1
pprint$exponential_float           pprint$fixed_float
pprint$pprint_ns_reference$fn__1   pprint$translate_param
pprint/cl_format__init             reflect/AsmReflector$fn__6
```
