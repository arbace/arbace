# The structural census at 54, and eleven classes closed by one line break each (2026-09-13)

Base `957db244`, `class=2718 differing=54`, 98.01%. Build, module decompile and
AOT all made in this worktree; `test/cljhalf.sh` on the module decompile
reproduces `class=2718 differing=54` exactly, and the decompile is `diff -rq`
identical to the one the two previous rounds measured.

## 1. The census is not token-structural, and the measurement says so twice

The brief's surface was "paren wrappers, `do`/`nil`, `if` against `when`, and
macro expansions we emit where the source wrote the call". Normalising the
spelling half away -- munging, `ns`/package qualification, `^hints`, docstrings,
`defn-` -- and diffing every differing class's top-level form against the
source's leaves **`core$slurp` with zero structural token blocks and eight
classes with no form at all**, and for the largest single group (the arity
wrapper `(defn f ([x] …))`) the blocks sit at the head of the form, nowhere near
the rows the class gets wrong.

What the class files actually record is placement. Comparing the *ordered*
`line N: pc` sequence of each differing class against the reference:

| | classes |
| --- | ---: |
| no wrong line row at all | **16** |
| 1 wrong row | 10 |
| 2 | 8 |
| 3 to 8 | 12 |
| 12 or more | 8 |

and comparing the *set* of line values each side records:

| | classes |
| --- | ---: |
| the reference records a line our text never reaches (`refonly` non-empty, `ouronly` empty) | **22** |
| a line displaced (both non-empty) | 5 |
| identical line sets, rows assigned differently | 11 |
| no wrong rows | 16 |

**Twenty-two of the 54 are one and the same symptom: a source line the reference
records has no placement in our text at all, and the row that belongs to it
falls onto the neighbour.** Fifteen of the 22 need exactly one such line.

## 2. Eleven of the 54 close on one line break in our own tokens

Sixteen hand edits in eight emitted `.clj` files -- each one moving a prefix or a
suffix of a single emitted line onto the neighbouring line, changing **no token**
-- and one AOT:

```
base    class=2718 differing=54
p3      class=2718 differing=43     gained 11   lost 0
```

| class | the one edit |
| --- | --- |
| `repl$doc` | `repl.clj` 139: `(cond ` moved up to the blank 138 |
| `core$slurp` | `core.clj` 7146: the `let` bindings and `(with-open [...]` moved up to 7145 |
| `core$asm_type` | `genclass.clj` 665: `(str c)] (Type/getObjectType ` moved up to 664 |
| `core$filter$fn__2` | `core.clj` 2815: `(do (dotimes [i size] ` moved down to the blank 2817 |
| `core$_cache_protocol_fn` | `core_deftype.clj` 598: `(do (set! …` moved down to the blank 599 |
| `instant$validated$fn__1` | `instant.clj` 151: `(new-instance …` moved down to the blank 152 |
| `pprint$format_integer` | `cl_format.clj` 280: the `{:mincol …` map head moved up to 279 |
| `pprint$pprint_cond$fn__1` | `dispatch.clj` 332: `(.write *out* " ") ` moved down to 333 |
| `pprint$single_defn` | `dispatch.clj` 261: the second `formatter-out` expansion's head moved down to 262 |
| `zip$up` | `zip.clj` 132: `(let [pnode …] (with-meta (if changed? [(make-node …) ` moved up to 130 |
| `core$generate_class$emit_unsupported__1` | `genclass.clj` 202: `^String (str (.getName m) " (" ` moved up to 201 |

Five more edits were made in the same tree and did **not** close their class:
`core$with_open` (`core.clj` 3853), `pprint$capitalize_word_writer$fn__3`
(`cl_format.clj` 1146) and `core/VecSeq` (three edits in `gvec.clj`).

**This refutes the inference the previous round drew from `lay47`.** That round
laid our tokens on the source's line structure over 41 whole forms, read
`2 gained 127 lost`, and concluded "45 of the 47 need the source's tokens rather
than its lines". They do not: a *whole-form* relayout misplaces every token it
aligns wrongly and moves every neighbour's `SourceDebugExtension` extent, while
**one correct break closes the class**. The route from 54 to 27 is line
placement with our own tokens, and at least 11 of the 16 needed are already
proven reachable.

## 3. What kills the eleven: a cut fired at a line above one still wanted

Instrumented with a gated dump of `hits()`'s `places`, the cut list `cuts()`
builds and `emit()`'s fire/skip decision, over a whole-module decompile
(`--thread-count=1`, output `diff -rq`-identical to the uninstrumented tree,
2035 `CUTDUMP` and 18374 `EMITX` lines). Three worked cases, all the same shape:

```
core$slurp   cut at=   11 line=7146 flags=00 fire   '(normalize-slurp-opts opts) sw (ja'
             cut at=   67 line=7145 flags=00 skip   '(with-open [^java.io.Reader r (app'

zip$up       cut at=   74 line=132  flags=00 fire   '(let [pnode (peek pnodes)] (with-m'
             cut at=  112 line=130  flags=00 skip   '(if changed? [(cloiure.zip/make-no'

repl$doc     cut at=  132 line=139  flags=10 fire   '(cond (cloiure.repl/special-do'
             cut at=  139 line=138  flags=10 skip   'cloiure.repl/special-doc-map n'
```

`out.to()` is forward-only, so the earlier cut's higher line destroys the later
cut's lower one. In `slurp` and `zip$up` the guilty placement is for a form whose
source line the class file **does not record at all** -- `core$slurp`'s reference
rows are `7137 7145 7146 7147` and the source writes
`(normalize-slurp-opts opts)` at 7143 -- so the placement is an inheritance guess
and it is three lines too high. In `repl$doc` it is `beforeHead` moving the cut
for `(cloiure.repl/special-doc-map name)` (line 139) back onto the `(cond`'s own
opening paren at 132, while the resugared `cond` -- which computes
`out.line = low = 138` in `CloiureSugar.cond` and throws it away rather than
writing it into `places` -- has no key of its own, so `owned()` does not refuse
the move.

## 4. The overshoot rule, measured and refused

The obvious repair is to make the cursor look ahead: do not fire a cut to line
`L` when a later cut within the same emission wants a line between the cursor and
`L`. Both readings were built and measured on a whole-module decompile and an
AOT each.

| variant | radius | `differing` | gained | lost |
| --- | ---: | ---: | ---: | ---: |
| base | -- | 54 | -- | -- |
| strict (`next[1] > out.line`) | 6 files | 56 | 1 (`zip$up`) | 3 |
| inclusive (`next[1] >= out.line`) | 38 files | **607** | 2 | 553 |

The inclusive reading is the **10308 free no-ops** from the other side: a nested
sub-form sharing its parent's line contributes a cut whose line equals the
cursor, so every subsequent cut in the body is suppressed and whole forms
collapse onto one line. The strict reading collapses smaller regions and still
loses more than it gains -- `core$filter$fn__2`'s `dotimes` body is pulled up
onto 2815 and `core$derive`'s whole `or` onto 5783. **Preferring the later,
lower cut is refused at 1 for 3 and 2 for 553**, which is the same verdict the
2026-09-07 arbitration study reached from the other direction ("none beats
always preferring the earlier") and the first time it has been paid for in
built-and-measured form.

## 5. The per-class table

`rows` is the count of positions where the reference and our build disagree on
the `LineNumberTable` value; `refonly` is the set of line values the reference
records and we never reach.

### No wrong line row -- 16 classes

| class | mechanism | evidence |
| --- | --- | --- |
| `core$_SLASH_` | `const__N` renumbering, 2 off | ref `const__0`, ours `const__2`; normalised instructions identical |
| `core$load_one` | `const__N` renumbering, 1 off | ref `const__0`, ours `const__1` |
| `core$emit_defrecord$imap__1$fn__3` | `const__N` renumbering, 2 off | ref `const__5`, ours `const__7` |
| `core$condp$emit__1` | `const__N` renumbering, 4 off | ref `13/17/18`, ours `17/18/19`; the `(= x 0)`/`(zero? x)` registration |
| `pprint$translate_param` | `const__N` renumbering | the same `ZERO-EQ` registration, closed 2026-09-13 |
| `pprint$convert_ratio` | `const__N` renumbering | |
| `pprint$fixed_float` | `const__N` renumbering | |
| `pprint$pprint_ns_reference$fn__1$fn__3` | pool content | |
| `main$repl_opt$fn__1` | pool content | `p1__N#` minted inside a `#_`-discarded form -- standing write-off |
| `pprint/cl_format__init` | instructions + pool | |
| `core$emit_defrecord$ilookup__1` | instructions (50) + pool | |
| `core$emit_defrecord` | instruction **order** | `284: aload 10; aload_0` against `aload_0; aload 10` |
| `test/junit$message_el` | instruction **order** | |
| `core/server__init` | reader `:column` on a quoted collection | `sipush 313` against `301` |
| `core_deftype__init` | reader `:column` | `sipush 398` against `327` |
| `gvec__init` | reader `:column` + `const__N` | `sipush 530` against `522` |

The three `__init` `:column` classes are the tax our token widths pay; the
2026-09-13 `pll` round proved they are **not** `preferred-line-length` (the
oracle layout leaves all three differing and the source's text closes them).

### Closed by one line break -- 11 classes

Section 2's table. Each is a single placement decision and each is proven
reachable with our own tokens.

### Wrong rows, not closed by the edit tried -- 27 classes

| class | rows | refonly | mechanism |
| --- | ---: | --- | --- |
| `core$derive` | 1 | 5784 | the `or` inverse does not fire; `or__1__auto__` is written out |
| `java/io$escaped_utf8_urlstring__GT_str` | 1 | 44 | the `->` inverse -- no discriminator in the class file, standing write-off |
| `main$repl` | 1 | 458 | `when-not` over a `(fn* [] (try …))`; `CODE` tier as well (17 opcodes) |
| `pprint$capitalize_word_writer$fn__3` | 1 | 1149 (`ouronly` 1146) | two source `let`s flattened into one binding vector by the sugar's own `let`-folding |
| `pprint$pprint` | 1 | -- | `with-pretty-writer` expansion |
| `core$array_map` | 2 | 4391 | `{}` emitted for `PersistentArrayMap/EMPTY`: a constant carries no row where the field read does. Needs the token, priced negative 2026-09-05 |
| `core$seq_to_map_for_destructuring` | 3 | -- | the same `{}`-for-`EMPTY` |
| `core$build_positional_factory` | 2 | 298, 299 | a syntax-quoted template emitted as one line |
| `core$generate_interface` | 2 | -- | `dotimes` not recovered (`n__2__auto__` counter), `loop` written out |
| `core$with_open` | 2 | 3857 | `(. ~(bindings 0) ~'close)` inside a syntax quote; the edit tried did not close it |
| `main$repl$fn__2` | 3 | 416 (`ouronly` 417) | a `fn`'s own `pc 0` row: the enclosing cut reaches 416 first and the fn's own cut is a no-op |
| `main$ex_str` | 3 | 301, 315, 326 | `#_`-discarded forms occupy source lines no class file records |
| `pprint$exponential_float` | 4 | 748 | `CODE` tier (8 opcodes) as well as the `cond` head |
| `pprint$format_logical_block` | 4 | 1278, 1282 | the two-clause `cond` gate, refused separately |
| `pprint$write` | 4 | -- | nested `binding-map`/`with-pretty-writer` expansions |
| `pprint$pprint_let$fn__1` | 5 | -- | `pprint-logical-block` expansion |
| `core$fn__82$fn__1` | 6 | 7249, 7253 | `doto` not recovered; `settled()`'s suffix keeps one cut of thirty-one |
| `reflect/AsmReflector$fn__6` | 7 | -- | `const__N` declaration order, closed at 1822 to 11 |
| `genclass__init` | 8 | 87…102 | the `prim->class` map comes out in hash order, so its interior cuts arrive out of order |
| `core$fn__82` | 12 | 7249…7264 | as `fn__82$fn__1` |
| `pprint$pprint_ns_reference$fn__1` | 14 | 210 (`ouronly` 209) | `RECURDUP` -- a shared recur the reference duplicates |
| `main$ex_triage` | 19 | 235, 242, 252 | the `cond->` inverse, priced at 0 gained and reverted 2026-09-09 |
| `repl$find_doc` | 19 | -- | `doseq`'s `:when`, destroyed before the sugar runs |
| `core$generate_class` | 22 | -- | mass write-off |
| `core/Vec` | 43 | 21 lines | clearing store, evaluation order, method order |
| `core/VecSeq` | 74 | 99, 104, 125 | three placements; the three edits tried did not close it |
| `core__init` | 274 | 15 lines | mass write-off (`META`) |

## 6. Verdict

**The front at 54 is a tail by mechanism and not by reachability.** Twenty-two
of the 54 share one symptom -- a line the reference records that our text never
reaches -- and eleven of them are closed by a single line break with our own
tokens, measured at 0 lost. But the cut that goes wrong has a different cause in
each: a placement inherited three lines too high, `beforeHead` carrying a
sub-form's line onto its container's paren, a resugared `cond` that computes its
own line and discards it. The one rule that covers the symptom rather than the
cause -- look ahead before raising the cursor -- is refused at 1 for 3.

The two causes worth a round next, both named by the instrument rather than by
reading the source:

1. **`CloiureSugar.cond` computes `low` and writes it only to `out.line`.**
   Registering the resugared text in `places` at that line would make `owned()`
   refuse `beforeHead`'s move and put `repl$doc`'s `(cond` on 138 and its first
   clause on 139 -- the source's own shape. `repl$doc` is one of the eleven, so
   the target is already priced.
2. **A placement for a form the class file records no row for.** `core$slurp`'s
   `(normalize-slurp-opts opts)` is placed at 7146 where the source writes it at
   7143 and the class has no 7143 row at all. The `insideArm` census of
   2026-09-08 decided 677 such sites and was worth two classes; this is the same
   family read from the loss side rather than the decision side, and it is what
   kills `slurp` and `zip$up`.

## What this cost

One instrumented module decompile, two rule builds with a decompile and an AOT
each, and three hand-patch AOTs. Two wrong turns, both recorded in
`doc/DEAD-ENDS.md`: a crude line *merge* over the nine classes whose every wrong
row is `want = got - 1` read **0 gained, 0 lost**, because merging fixes one row
and breaks the two above it -- `core$asm_type`'s reference is `665:127 665:182
664:188` and the merge took all three to 664; and the first patch script wrote
`cloiure/cl_format.clj` where the tree has `cloiure/pprint/cl_format.clj`, so
the run measured three patched files out of nine and read as an inert change.
