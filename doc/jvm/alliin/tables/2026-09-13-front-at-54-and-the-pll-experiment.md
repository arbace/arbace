# The front at 54, and `preferred-line-length` measured rather than argued (2026-09-13)

Base `d6497c27`, `class=2718 differing=54`, 98.01%. Build, decompile and AOT all
made in this worktree; `test/cljhalf.sh` on the module decompile reproduces
`class=2718 differing=54` exactly.

## 1. The wrapping engine is not reachable from the Cloiure writer

`util/TextBuffer.reformatGroup` inserts a newline **only** where
`appendPossibleNewline` registered a `NewlineGroup.Replacement`. `main/cloiure/`
calls `pushNewlineGroup`, `popNewlineGroup` and `appendPossibleNewline`
**0 times** -- the eleven callers are all in `main/ClassWriter.java` and the
Java expression and statement classes. So `preferred-line-length` has no
threshold to cross in a `.clj`: the engine has nothing registered to unfold.

Measured as well as read: `cloiure.set`'s 24 classes decompiled with the default
and with `-pll=60` are **byte-identical output**, `diff -rq` clean. The
CLAUDE.md sentence "Passing `-pll=160` restores the old wrapped output" is true
of `.java` and false of `.clj`.

## 2. The emitter already breaks lines -- 96.8% of the source's breaks

"One top-level form is one line" is not what the Cloiure writer emits. Over the
45 files:

| | source | emitted |
| --- | ---: | ---: |
| top-level forms | 1809 | 1854 |
| of them multi-line | 1604 | **1537** |
| lines occupied by forms | 19251 | **18746** |
| intra-form line breaks | 17442 | **16892 (96.8%)** |

Every one of those breaks is a placement cut firing. `preferred-line-length`
governs only the **width-driven** break, which has no evidence behind it in the
class file at all. The 550 breaks we do not emit are the whole of the gap, and
section 3 prices them.

## 3. The oracle layout: 2 gained, 127 lost

Three trees, one AOT each, all from the same module decompile.

**`lay47`** takes the 41 top-level forms that host the 54 differing classes and
re-lays **our own tokens on the source's own line structure**: token sequences
are aligned with `difflib` on token *kind*, and wherever two of our tokens are
aligned to two consecutive source tokens the source's gap is used -- a newline
plus the source's indent, or a space. Tokens are never changed, except that a
string literal we write with `\n` escapes is replaced by the source's literal
multi-line spelling of the same value, so the form's extent is comparable. 1040
line breaks inserted.

**`spl47`** replaces the same 41 forms with the **source's own text**, the
2026-09-09 experiment re-run at 54.

**`layinit`** and **`splinit`** do the same over **every** form of `gvec.clj`
and `cloiure/core/server.clj`, because an `__init` has no form of its own and
accumulates over its whole file.

```
base       class=2718 differing=54
lay47      class=2718 differing=179     gained  2   lost 127
spl47      class=2718 differing=7       gained 47   lost   0
layinit    class=2718 differing=106     gained  0   lost  52
splinit    class=2718 differing=51      gained  3   lost   0
```

**The layout is worth 2 classes and costs 127.** The two it closes are
`core$_cache_protocol_fn` and `core$slurp`. The 127 it loses are **all** line
rows and `SourceDebugExtension` extents -- classified by `javap -p -v` section,
`LINE+SMAP` 78, `SMAP` 49, `CODE` 0, `POOL` 0 -- so nothing about the
instructions moved and the whole cost is placement. Attributed to the form the
lost class belongs to: **71** are in one of the 23 forms whose transplant had to
collapse our own newlines to fit inside the source's line span, **15** are in a
cleanly transplanted form, and **41** are in no transplanted form at all --
neighbours whose `SourceDebugExtension` start line moved because the form above
them now ends somewhere else. Even the most generous reading, counting only the
15, is 2 against 15.

**The text is worth 47 and costs nothing.** `spl47` leaves exactly the seven
classes that have no top-level form: `core/Vec`, whose lowest `LineNumberTable`
row is 0, and the six `__init`s. `splinit` then closes two of those `__init`s
and `core/VecSeq` from the source text of two whole files, where `layinit` --
the same two files, the source's line structure, our tokens -- closes **none**
and loses 52.

## 4. The four families attributed to `preferred-line-length` are misattributed

Each was written off by argument. Under the oracle layout every one of them is
still differing, and under the source text every one of them closes.

| family | classes on the front at 54 | oracle layout | source text |
| --- | --- | --- | --- |
| `{}` for `PersistentArrayMap/EMPTY` | `core$seq_to_map_for_destructuring`, `core/VecSeq` | still differ | both close |
| the doubled pc | `core$array_map`, `pprint$format_logical_block` | still differ | both close |
| the reader `:column` | `gvec__init`, `core/server__init` | still differ (0 of 52) | both close |
| `unzip_map`'s two `for`s | none -- `pprint$unzip_map` is byte-identical | -- | -- |

So `preferred-line-length` is **not** the cause behind any of them. The column
of a quoted collection differs because our *tokens* are a different width, and
putting those tokens on the source's lines does not recover it. The doubled pc
is not "the class file asking for two lines where one form is one line" either:
the source's two lines were supplied and the pc stayed single.

**`preferred-line-length` should be dropped as a cause.** What these six classes
share with the other 45 is that our emitted text is not the source's text.

## 5. Not one of the 54 has a form whose token shape matches the source's

For each differing class, its `SourceFile` and lowest `LineNumberTable` row
locate its top-level form; the form's token *kind* sequence is compared with the
source's. **47 of 47 form-bearing classes are SHAPE-DIFF, 0 are SHAPE-OK.**
Across the whole library only **239 of 1760** matched forms have the source's
token shape, and none of them hosts a differing class. "Insert the source's line
breaks and change nothing else" is therefore not even definable for any class on
this front.

## 6. The front at 54

`code` is the two-way multiset delta of normalised instructions per method
(`#N` and `const__N` folded away); `ord` counts methods with the same multiset
in a different order; `lines` the two-way multiset delta of `LineNumberTable`
line values per method; `maps` the number of distinct (reference line -> our
line) pairs, the lower bound on independent placement decisions; `pool` is 1
when the pool differs only in order and 2 when it differs in content. `verdict`
is which of the two experiments closes the class.

| class | tier | code | ord | lines | maps | pool | form | verdict |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- | --- |
| `core$_SLASH_` | POOL | 0 | 0 | 0 | 0 | 1 | core.clj:1015 | text |
| `core$condp$emit__1` | POOL | 0 | 0 | 0 | 0 | 1 | core.clj:6489 | text |
| `core$emit_defrecord$imap__1$fn__3` | POOL | 0 | 0 | 0 | 0 | 1 | core_deftype.clj:163 | text |
| `core$emit_defrecord` | ORDER | 0 | 1 | 0 | 0 | 0 | core_deftype.clj:163 | text |
| `core$load_one` | POOL | 0 | 0 | 0 | 0 | 1 | core.clj:6016 | text |
| `main$repl_opt$fn__1` | POOL | 0 | 0 | 0 | 0 | 2 | main.clj:519 | text |
| `pprint$convert_ratio` | POOL | 0 | 0 | 0 | 0 | 1 | cl_format.clj:652 | text |
| `pprint$fixed_float` | POOL | 0 | 0 | 0 | 0 | 1 | cl_format.clj:669 | text |
| `pprint$pprint_ns_reference$fn__1$fn__3` | POOL | 0 | 0 | 0 | 0 | 2 | dispatch.clj:185 | text |
| `pprint$translate_param` | POOL | 0 | 0 | 0 | 0 | 1 | cl_format.clj:1635 | text |
| `test/junit$message_el` | ORDER | 0 | 1 | 0 | 0 | 1 | junit.clj:113 | text |
| `core$array_map` | LINES | 0 | 0 | 1 | 1 | 0 | core.clj:4386 | text |
| `core$seq_to_map_for_destructuring` | LINES | 0 | 0 | 1 | 1 | 0 | core.clj:4433 | text |
| `core$generate_class$emit_unsupported__1` | LINES | 0 | 0 | 2 | 0 | 0 | genclass.clj:135 | text |
| `java/io$escaped_utf8_urlstring__GT_str` | LINES | 0 | 0 | 2 | 1 | 0 | io.clj:43 | text |
| `zip$up` | LINES | 0 | 0 | 2 | 1 | 0 | zip.clj:122 | text |
| `core$_cache_protocol_fn` | LINES | 0 | 0 | 2 | 2 | 0 | core_deftype.clj:590 | layout |
| `core$asm_type` | LINES | 0 | 0 | 2 | 2 | 0 | genclass.clj:654 | text |
| `core$derive` | LINES | 0 | 0 | 2 | 2 | 1 | core.clj:5759 | text |
| `pprint$capitalize_word_writer$fn__3` | LINES | 0 | 0 | 2 | 2 | 1 | cl_format.clj:1126 | text |
| `pprint$pprint` | LINES | 0 | 0 | 2 | 2 | 0 | pprint_base.clj:234 | text |
| `pprint$pprint_cond$fn__1` | LINES | 0 | 0 | 2 | 2 | 0 | dispatch.clj:328 | text |
| `pprint$format_integer` | LINES | 0 | 0 | 4 | 1 | 0 | cl_format.clj:258 | text |
| `core$build_positional_factory` | LINES | 0 | 0 | 4 | 2 | 0 | core_deftype.clj:281 | text |
| `core$generate_interface` | LINES | 0 | 0 | 4 | 2 | 1 | genclass.clj:670 | text |
| `core$slurp` | LINES | 0 | 0 | 4 | 2 | 0 | core.clj:7137 | layout |
| `core$with_open` | LINES | 0 | 1 | 4 | 2 | 1 | core.clj:3840 | text |
| `instant$validated$fn__1` | LINES | 0 | 0 | 4 | 2 | 0 | instant.clj:135 | text |
| `pprint$pprint_let$fn__1` | LINES | 0 | 0 | 4 | 2 | 0 | dispatch.clj:312 | text |
| `pprint$single_defn` | LINES | 0 | 0 | 4 | 2 | 0 | dispatch.clj:257 | text |
| `main$repl$fn__2` | LINES | 0 | 0 | 6 | 2 | 0 | main.clj:368 | text |
| `main$ex_str` | LINES | 0 | 0 | 6 | 5 | 0 | main.clj:268 | text |
| `core/VecSeq` | LINES | 0 | 0 | 7 | 6 | 0 | gvec.clj:59 | text |
| `core$filter$fn__2` | LINES | 0 | 0 | 8 | 2 | 0 | core.clj:2795 | text |
| `pprint$format_logical_block` | LINES | 0 | 0 | 8 | 2 | 0 | cl_format.clj:1275 | text |
| `repl$doc` | LINES | 0 | 0 | 8 | 2 | 0 | repl.clj:131 | text |
| `pprint$write` | LINES | 0 | 0 | 8 | 3 | 1 | pprint_base.clj:191 | text |
| `core$fn__82$fn__1` | LINES | 0 | 0 | 12 | 3 | 0 | core.clj:7248 | text |
| `genclass__init` | LINES | 0 | 0 | 16 | 9 | 0 | -- | neither |
| `main$ex_triage` | LINES | 0 | 0 | 38 | 6 | 1 | main.clj:207 | text |
| `gvec__init` | CODE | 4 | 0 | 0 | 0 | 1 | -- | neither |
| `core$fn__82` | CODE | 4 | 0 | 26 | 10 | 0 | core.clj:7248 | text |
| `core_deftype__init` | CODE | 8 | 0 | 0 | 0 | 0 | -- | neither |
| `pprint$exponential_float` | CODE | 8 | 0 | 206 | 97 | 0 | cl_format.clj:716 | text |
| `main$repl` | CODE | 17 | 0 | 72 | 27 | 0 | main.clj:368 | text |
| `reflect/AsmReflector$fn__6` | CODE | 38 | 0 | 26 | 10 | 2 | java.clj:208 | text |
| `core$emit_defrecord$ilookup__1` | CODE | 50 | 1 | 2 | 2 | 2 | core_deftype.clj:163 | text |
| `core/server__init` | CODE | 60 | 0 | 0 | 0 | 0 | -- | neither |
| `pprint$pprint_ns_reference$fn__1` | CODE | 62 | 0 | 76 | 22 | 1 | dispatch.clj:185 | text |
| `core/Vec` | CODE | 66 | 0 | 140 | 54 | 1 | -- | neither |
| `repl$find_doc` | CODE | 77 | 0 | 57 | 10 | 0 | repl.clj:115 | text |
| `pprint/cl_format__init` | CODE | 228 | 0 | 0 | 0 | 1 | -- | neither |
| `core$generate_class` | CODE | 604 | 0 | 1102 | 368 | 2 | genclass.clj:135 | text |
| `core__init` | CODE | 1620 | 0 | 568 | 295 | 2 | -- | neither |

### The tiers

| tier | classes |
| --- | ---: |
| `CODE` -- instructions differ | 14 |
| `LINES` -- line rows only | 29 |
| `ORDER` -- same instructions, different order | 2 |
| `POOL` -- `const__N` index alone | 9 |

### Ranked by decisions to close

`maps` is the count the ranking uses, with the `POOL` tier read as one decision
each because the bytecode is identical and only the registration order moves.

| decisions | classes |
| --- | ---: |
| 1 (pool index alone, or one instruction pair) | 11 |
| 1 placement | 5 |
| 2 placements | 18 |
| 3 to 6 | 10 |
| 7 to 9 | 1 |
| 10 or more | 9 |

### How many of the 54 sit under each write-off

Citations are the entries in `doc/DEAD-ENDS.md` and the named write-offs in
`CLAUDE.md`; only the `preferred-line-length` row changes in this round.

| write-off or refusal | classes | still stands |
| --- | ---: | --- |
| `preferred-line-length` (`EMPTY`, doubled pc, reader `:column`) | 6 | **misattributed** -- section 4 |
| mass (`core__init`, `core$generate_class`) | 2 | yes |
| the `sunk`-into-a-closure refusal | 2 | yes |
| `settled()`'s suffix | 2 | yes |
| `RECURDUP` / `doseq`'s `:when` | 2 | yes |
| `core/Vec`, `main$repl`, `pprint$exponential_float`, `pprint$write` | 4 | yes |
| `genclass__init`'s hash-ordered map | 1 | yes |
| `main$ex_triage`'s `cond->` | 1 | yes |
| `main$repl_opt$fn__1`'s `#_`-discarded gensym | 1 | yes |
| the `->` inverse | 1 | yes |
| `core$_cache_protocol_fn`'s `set!` `lineAt` reading | 1 | yes -- and it is one of the two the oracle layout closes |
| `core$generate_interface`, `core$with_open`, `pprint$fixed_float`, `pprint$pprint`, `pprint$pprint_cond$fn__1`, `pprint$capitalize_word_writer$fn__3`, `pprint$pprint_ns_reference$fn__1$fn__3`, `zip$up`, `main$repl$fn__2` | 9 | yes |
| no entry -- live | 22 | -- |

Thirty-two of the 54 are cited by an existing entry, six of them by an
attribution this round retires. **Half the remaining front cannot come out of
`preferred-line-length`**: the six it named close on text like the other 45, and
the route from 54 to 27 is 45 text-level decisions rather than a line-breaking
emitter.

## What this cost, and what it rules out

Five AOT runs and one module decompile. Two wrong turns, both cheap and both
recorded in `doc/DEAD-ENDS.md`: a whole-tree `difflib` transplant over all 1545
alignable forms read `differing=2426`, because a form whose token shape does not
match the source's gets the source's newlines on the wrong tokens and its
`SourceDebugExtension` extent then moves every neighbour's; and a strict
shape-equal transplant over 131 forms read `differing=299` with **0 gained**,
because a docstring we write with `\n` escapes occupies one line where the
source's occupies four, so the form's extent is short even when every token
aligns.
