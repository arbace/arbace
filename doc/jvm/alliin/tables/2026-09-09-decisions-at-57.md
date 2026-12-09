# The front at 57, partitioned by how many decisions each class is from closing (2026-09-09)

Base `2fcb530f`, `class=2718 differing=57`, 97.90%. Build, decompile and AOT all
made in this worktree; the baseline `cljhalf.sh` reproduces `differing=57`
exactly. The partition below is `javap -p -v` of both builds, compared **per
method** and per attribute, with `#N` and `const__N` normalised away for the
instruction column.

## The measurement that had not been taken: is a class's defect inside its own form?

For each of the 57 the class's `SourceFile` and its lowest `LineNumberTable` row
locate the top-level form it belongs to. The emitted `.clj` is line-aligned with
the source for every file that matters here, so a form's text can be replaced by
the source's own text over the same line range with nothing below it shifting.
Doing that for **all** of them at once -- 30 disjoint regions in 16 files -- and
re-running stage two:

```
base    class=2718 differing=57
spliced class=2718 differing=6
```

**51 of the 57 close when their own top-level form's text is replaced and
nothing else moves.** The six that do not are `cloiure/core/Vec`, which has no
`LineNumberTable` row above 0 and so was never spliced, and five `__init`
classes, which have no form of their own: `core__init`, `core_deftype__init`,
`genclass__init`, `gvec__init` and `pprint/cl_format__init`. Nothing broke: the
spliced list is a subset of the base list, 0 lost.

So **no class on this front has a cause outside its own top-level form**, and
`core/server__init` and `main$repl_opt$fn__1` are the proof that an `__init` can
close from a form splice -- both did.

## The tiers at 57

`code` is the two-way multiset delta of normalised instructions per method;
`ord` counts methods whose instructions are the same multiset in a different
order; `lines` is the two-way multiset delta of `LineNumberTable` line values
per method; `lvent` the same over `LocalVariableTable` `(start,len,slot,name)`
rows; `maps` the number of distinct (reference-lines -> our-lines) groups among
the wrong rows, which is the natural lower bound on the number of independent
placement decisions.

| tier | classes | what differs |
| --- | ---: | --- |
| `POOL` | 7 | instructions, rows and scopes all identical; only the `const__N` index |
| `ORDER` | 2 | instruction or constant-pool order |
| `LVT` | 3 | scope extents only, no wrong row |
| `LINES` | 31 | line rows only |
| `CODE` | 14 | instructions differ |

## The table

| class | code | ord | lines | lvent | maps | D | the decisions, and what refuses them |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| `core$_SLASH_` | 0 | 0 | 0 | 0 | 0 | 1 | `const__0` against `const__2`; the form writes `(/ 1 x)` and `(/ x y)` where we emit `cloiure.lang.Numbers/divide`. Inline recovery -- the bytecode is identical, so the only evidence is the index itself |
| `core$load_one` | 0 | 0 | 0 | 0 | 0 | 1 | `const__0` against `const__1`; `(when require …)` emitted `(if require … nil)`, `(load …)` sunk into `throw-if`'s first argument |
| `core$condp$emit__1` | 0 | 0 | 0 | 0 | 0 | 1 | `const__13/14/15` against `14/15/16`; `(= 0 n)` emitted `(== 0 n)`. The comparison resugar, **refused at 1822 byte-identical against 11 differing** (CLAUDE.md, "The constant-ordering question is closed") |
| `core$emit_defrecord$imap__1$fn__3` | 0 | 0 | 0 | 0 | 0 | 1 | `const__5` against `const__7` |
| `core/server$remote_prepl` | 0 | 0 | 0 | 0 | 0 | 1 | `const__12` against `const__11`. **This row was wrong**: it read the count as the source's `#{:ret :tap}` against our `#{:tap :ret}` swapping two keyword registrations, and a swap cannot change a count. The cause is `(char-array 1024)` emitted as `cloiure.lang.Numbers/char_array` -- `isInline` registers the var it resolves. Closed 2026-09-09 |
| `pprint$convert_ratio` | 0 | 0 | 0 | 0 | 0 | 1 | `const__5` against `const__4`; `(double x)` emitted `cloiure.lang.RT/doubleCast` |
| `pprint$translate_param` | 0 | 0 | 0 | 0 | 0 | 1 | `const__7/8/9` each one high |
| `core$emit_defrecord` | 0 | 1 | 0 | 0 | 0 | 1 | two instructions swapped at 284: `aload 10; aload_0` against `aload_0; aload 10`, an evaluation order |
| `test/junit$message_el` | 0 | 1 | 0 | 0 | 0 | 1 | constant-pool order alone, 16 `javap` lines, first-mention order of `junit$indent` against `Boolean.FALSE` |
| `main$repl_opt$fn__1` | 0 | 0 | 0 | 2 | 0 | -- | write-off: `p1__N_SHARP_` minted inside a `#_`-discarded form |
| `pprint$fixed_float` | 0 | 0 | 0 | 4 | 0 | -- | refused: the `let`-merge, three rounds and three correct refinements (`doc/DEAD-ENDS.md`) |
| `pprint$pprint_ns_reference$fn__1$fn__3` | 0 | 0 | 0 | 4 | 0 | -- | refused: needs its third `formatter-out` site, operator position, priced at 0 |
| `core$Throwable__GT_map$base__1` | 0 | 0 | 1 | 0 | 1 | 1 | reference has a row at `core_print.clj:491` and we have none: `(aget st 0)` emitted `cloiure.lang.RT/aget`. The row is the inline's own nested `(int 0)`, not the static-against-fn-call reading. Closed 2026-09-09 |
| `core$expand_method_impl_cache$fn__2` | 0 | 0 | 2 | 0 | 1 | 1 | the same, twice: `(aset t i c)` and `(aset t (inc i) e)` at `core_deftype.clj:533-534` emitted `cloiure.lang.RT/aset`. Closed 2026-09-09 |
| `core$array_map` | 0 | 0 | 1 | 0 | 1 | -- | write-off: the doubled pc at `core.clj:4391` |
| `core$seq_to_map_for_destructuring` | 0 | 0 | 1 | 0 | 1 | -- | write-off: `{}` for `PersistentArrayMap/EMPTY`, the `preferred-line-length` family |
| `core$_cache_protocol_fn` | 0 | 0 | 2 | 0 | 1 | -- | refused: the `set!` `lineAt` reading, 1 to gain against 44 at risk |
| `core$asm_type` | 0 | 0 | 2 | 0 | 1 | >=2 | `genclass.clj:664` against 665. **Hand patch refused**: putting `(let [strx (str c)]` back on 663 and `(Type/getObjectType` on 664 does not close it |
| `core$derive` | 0 | 0 | 2 | 0 | 1 | 1 | `core.clj:5784` against 5792 -- the `or` resugar's `let`: we bind `or__1__auto__` at 5783 and put the `(if or__1__auto__ …)` at 5792 |
| `core$generate_class$emit_unsupported__1` | 0 | 0 | 2 | 0 | 1 | >=2 | `genclass.clj:201` against 202. **Hand patch refused**: pulling the `^String (str …)` argument up onto 201 does not close it |
| `java/io$escaped_utf8_urlstring__GT_str` | 0 | 0 | 2 | 0 | 1 | -- | write-off: the `->` inverse, priced at 3.1% precision with no class-file trace |
| `pprint$capitalize_word_writer$fn__3` | 0 | 0 | 2 | 0 | 1 | -- | refused: `record()` fires twice with both carrying 1149, `MERGES`/`SPLITS` disjoint over all 719 pairs |
| `pprint$pprint` | 0 | 0 | 2 | 0 | 1 | -- | `with-pretty-writer`'s expansion, the `pprint$write` write-off's sibling |
| `pprint$pprint_cond$fn__1` | 0 | 0 | 2 | 0 | 1 | -- | refused: `CUTX emitskip line=333 at=335`, one of the 2130 genuinely lost cuts |
| `zip$up` | 0 | 0 | 2 | 0 | 1 | -- | no placement at all: only `dup` atom keys at `zip.clj:130` |
| `core$build_positional_factory` | 0 | 0 | 4 | 0 | 1 | >=2 | `core_deftype.clj:298,299` against 303 twice; the whole syntax-quoted `defn` template is one line |
| `core$generate_interface` | 0 | 0 | 4 | 4 | 1 | -- | write-off: the bare lift loses 3 classes; the target is the `dotimes` resugar |
| `core$slurp` | 0 | 0 | 4 | 0 | 1 | 1 | `core.clj:7145` against 7146, two rows |
| `core$with_open` | 0 | 1 | 4 | 0 | 1 | -- | write-off: `const__N` declaration order, closed at 1822 to 11 |
| `instant$validated$fn__1` | 0 | 0 | 4 | 0 | 1 | 1 | `instant.clj:152` against 151; the key carries 151 in its own body's `places` |
| `pprint$format_integer` | 0 | 0 | 4 | 0 | 1 | >=2 | `cl_format.clj:279` against 280. **Hand patch refused**: pulling the `{:mincol …}` map up onto 279 does not close it |
| `pprint$pprint_let$fn__1` | 0 | 0 | 4 | 0 | 1 | >=2 | `dispatch.clj:314,315` against 320 twice |
| `pprint$single_defn` | 0 | 0 | 4 | 0 | 1 | 1 | `dispatch.clj:262` against 261 at two pcs |
| `main$ex_str` | 0 | 0 | 6 | 0 | 1 | 3 | 301->308, 315->338, 326->338: three separate clause placements in one `case` |
| `main$repl$fn__2` | 0 | 0 | 6 | 0 | 1 | -- | refused without a build: the free-no-op carve-out wants a cut **suppressed**, not fired |
| `core/VecSeq` | 0 | 0 | 7 | 0 | 5 | 5 | five methods, five separate rows; `chunkedMore`, `empty`, `more` lose a row outright (the `EMPTY` write-off), `equiv` and `count` are one line high |
| `core$filter$fn__2` | 0 | 0 | 8 | 0 | 1 | **1** | `core.clj:2817` against 2815 at four pcs. **Hand patch closes it**: move `(dotimes [i size]` off the `let`'s line onto its own |
| `pprint$format_logical_block` | 0 | 0 | 8 | 0 | 1 | -- | write-off: the doubled pc, four rows |
| `pprint$write` | 0 | 0 | 8 | 4 | 1 | -- | write-off: the hand patch loses 20 classes |
| `repl$doc` | 0 | 0 | 8 | 0 | 1 | **1** | `repl.clj:138` against 139 at four pcs. **Hand patch closes it**: the `(cond` head on 138 with the clauses on 139 |
| `core$fn__82$fn__1` | 0 | 0 | 12 | 0 | 2 | -- | refused: `settled()`'s suffix, 1 gained against 12 lost |
| `genclass__init` | 0 | 0 | 16 | 0 | 1 | -- | write-off: the hash-ordered `prim->class` map |
| `main$ex_triage` | 0 | 0 | 38 | 0 | 1 | -- | refused: the `cond->` inverse destroys the gensym disambiguating its keys, 0 gained and rows 38 -> 74 |
| `gvec__init` | 4 | 0 | 0 | 0 | 0 | -- | write-off: the reader `:column` |
| `core$fn__82` | 4 | 0 | 24 | 0 | 1 | -- | refused: the atom lift on a firm host is inert; `settled()` is load bearing |
| `core_deftype__init` | 8 | 0 | 0 | 0 | 0 | 1 | 8 opcodes, no wrong row and no wrong scope |
| `pprint$exponential_float` | 8 | 0 | 6 | 70 | 1 | -- | write-off: five builds and six probe decompiles found no hook, hand patch worth 0 |
| `main$repl` | 17 | 0 | 2 | 44 | 1 | -- | write-off: 22 one-byte `default__N` rows and the dead `nop; nop; athrow` tail |
| `reflect/AsmReflector$fn__6` | 38 | 0 | 0 | 10 | 0 | -- | refused: downstream of the `let` `sunk` correctly refuses to move into a closure, 31 byte-identical against 1 |
| `core$emit_defrecord$ilookup__1` | 50 | 1 | 0 | 2 | 0 | -- | the same refusal, the head of that cascade of five |
| `core/server__init` | 60 | 0 | 0 | 0 | 0 | -- | **write-off**: with `remote_prepl` closed its whole delta is the reader `:line`/`:column` on the `#(read %1 false %2)` inside `:arglists`, `sipush 313 … bipush 73` against `sipush 301 … sipush 613`. The `preferred-line-length` family; the splice fixes it only by restoring line breaks |
| `pprint$pprint_ns_reference$fn__1` | 62 | 0 | 10 | 28 | 1 | -- | refused: 231 lines of `RECURDUP` instruction delta, 1 gained against 3 lost |
| `core/Vec` | 66 | 0 | 80 | 14 | 19 | >=19 | write-off: a clearing store **and** an evaluation order **and** method order |
| `repl$find_doc` | 77 | 0 | 5 | 28 | 1 | -- | write-off: `doseq`'s `:when`, one source site, 1 gained against 3 lost |
| `pprint/cl_format__init` | 228 | 0 | 0 | 0 | 0 | 1 | the whole delta is instructions moved between `__init0`/`__init1`: a constant count crossing the 100-constant chunk boundary |
| `core$generate_class` | 604 | 0 | 32 | 286 | 1 | -- | write-off (mass) |
| `core__init` | 1620 | 0 | 60 | 0 | 1 | -- | write-off (mass, `META`) |

## The ranking that falls out

**Proven at one decision, by hand patch, 0 lost:** `core$filter$fn__2` and
`repl$doc`. Both close on a single line move of a resugared form off the line it
is sharing:

```
class=2718 differing=55  caused=0     (base 57, gained 2, lost 0)
```

The patch tree carried five moves; the other three -- `asm_type`,
`generate_class$emit_unsupported__1`, `format_integer` -- changed the emitted
text and closed nothing, which is what puts them at `D >= 2`.

**Refused by an entry already in `doc/DEAD-ENDS.md` or by a named write-off:**
28 classes. Every one is cited in the table rather than re-derived.

**Live and cheap, in order:** `core$derive` (1, the `or` resugar's `let`),
`core$Throwable__GT_map$base__1` and `core$expand_method_impl_cache$fn__2` (1
each, the `aget`/`aset` row -- one mechanism reaching two classes),
`core$slurp`, `pprint$single_defn`, `instant$validated$fn__1` (1 each),
`core/server$remote_prepl` and `core/server__init` (1, the set literal's element
order -- one mechanism reaching two classes), `core_deftype__init` (1, 8
opcodes), `pprint/cl_format__init` (1, a constant crossing a chunk boundary).

**Two mechanisms reach two classes each and nothing reaches three.** That is the
shape of the rest of this front: after seven rounds of one to five classes each,
the largest live population is a pair.

## What the two proven singles are, and why neither is a rule yet

`repl$doc` was traced rather than inferred. `CloiureSugar.cond` computes the
right answer -- a gated print reads `CONDY low=138 testLines=[139]`, so the
`cond` form's `line` is 138 and the first clause's own line 139 is recorded by
the `putIfAbsent` at the end of `cond()`. The `cond`'s line is then **lost
before `rekey` runs**: a print over `places` inside `CloiureWriter.Fn.cuts`
shows **no key beginning `(cond (cloiure.repl/special-doc-map`** at all, while
the two keys that do reach it are

```
HITZ at=138 line=139 key=(cloiure.repl/special-doc-map name)
HITZ at=139 line=138 key=cloiure.repl/special-doc-map
```

-- the clause test at text position 138 wanting line 139, and the bare symbol
one character later wanting 138. The forward-only cursor takes the first, and
the whole `cond` lands on 139.

**`CloiureSugar.carry` not copying `line` is not the loss.** Copying `line`,
`column` and `cond` whenever `was.line > 0 && now.line <= 0` fires **once** in
the whole `cloiure.repl` unit -- on the `if-let`, not on the `cond` -- and the
emitted `repl.clj` is byte-identical with and without it. So the `cond` node is
not rebuilt through `carry`; something between `rewrite` and `rekey` drops its
`line` by another path, and the next print goes at `rekey`'s own entry for that
form rather than at `carry`.
