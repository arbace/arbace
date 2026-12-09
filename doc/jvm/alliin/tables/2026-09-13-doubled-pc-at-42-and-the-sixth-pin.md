# The doubled pc re-derived at 42, and the sixth pin: the `if` that carries two rows

Base `4a5aa0aa`, `class=2718 differing=42`, 98.45%. Build, module decompile and
AOT all made in this worktree; `test/cljhalf.sh` reproduces `class=2718
differing=42` exactly.

## 1. The population

`javap -p -c -l` over all 2734 AOT classes of `build/modules/alliin.cloiure`,
the `LineNumberTable` read as an **ordered multiset per method** and split on the
class declaration rather than on `Compiled from `. A doubled pc is one offset
carrying two rows at two different lines.

| | count |
| --- | ---: |
| doubled pcs in the reference | **497** |
| classes carrying one | **417** of 2718 |
| reproduced by the round | **483** |
| wrong | **14**, in **5** classes |

At base 73 the same census read 432 in 393 and 33 wrong in 13. The right side
grew with the AOT; the wrong side fell from 33 to 14.

## 2. What supplies the second line

The lower of the two lines located in the emitted `.clj`, bucketed by what that
line's text is.

| supply | right | wrong |
| --- | ---: | ---: |
| an arity -- a `defn`/`fn` head or its metadata ends the line | 319 | 2 |
| a fn body or a `#()` host | 108 | 0 |
| a choice clause -- the line ends with a bare `(cond` | 29 | 2 |
| other -- spec methods, docstrings, `assert-args` | 27 | 10 |
| **total** | **483** | **14** |

The reading of 2026-09-09 holds at the larger population: **the second line is
read out of the class file by a pin, not competed for at a position**, and every
pin that exists is reproduced.

## 3. The 14 wrong, per site

| class | m | pc | reference | ours | cause |
| --- | ---: | ---: | --- | --- | --- |
| `core$array_map` | 3 | 0 | 4386, 4391 | 4386 | `{}` for `PersistentArrayMap/EMPTY`: a literal has no row |
| `core$fn__82` | 1 | 0 | 7248, 7250 | 7248 | `settled()`'s suffix |
| `core/Vec` | 4 | 226 | 280, 288 | 280, 287 | gvec |
| `core/Vec` | 17 | 6 | 457, 458 | -- | gvec |
| `core/Vec` | 23 | 176 | 372, 380 | 372, 379 | gvec |
| `core/Vec` | 27 | 0 | 169, 258, 259 | 169, 258 | gvec |
| `core/Vec` | 33 | 45 | 244, 245 | -- | gvec |
| `core/Vec` | 51 | 60 | 177, 178 | -- | gvec |
| `pprint$format_logical_block` | 1 | 48 | 1278, 1279 | 1278 | **closed, section 5** |
| `pprint$format_logical_block` | 1 | 147 | 1278, 1280 | 1278 | **closed** |
| `pprint$format_logical_block` | 1 | 230 | 1282, 1283 | 1282 | **closed** |
| `pprint$format_logical_block` | 1 | 339 | 1282, 1284 | 1282 | **closed** |
| `repl$find_doc` | 1 | 115 | 125, 126 | 126 | `doseq`'s `:when` |
| `repl$find_doc` | 1 | 476 | 125, 126 | 126 | `doseq`'s `:when` |

**Four of the fourteen were reachable and they were one class.** The other ten
are four write-offs already priced.

## 4. The wider family: two reference rows on one of our lines

The doubled pc is the degenerate case of a larger question -- two rows at two
lines that our text puts on one line. Taken pc-aligned over all 42 differing
classes, `collapse` counts pairs of offsets whose reference lines differ and
whose emitted lines agree, `shift` a row simply at the wrong line, `other` a pc
present on one side only.

Only **two of the 42** are collapse and nothing else:

| class | collapse | shift | other |
| --- | ---: | ---: | ---: |
| `core$array_map` | 1 | 0 | 0 |
| `pprint$format_logical_block` | 8 | 0 | 0 |

Twenty more carry a collapse beside a shift or an instruction difference, so a
break alone cannot close any of them. `core$array_map`'s collapse is the `EMPTY`
write-off rather than a line question: the source writes
`(. cloiure.lang.PersistentArrayMap EMPTY)`, a `StaticFieldExpr` with its own
`:line`, and we write `{}`, a constant, which emits no row at all. **So the
line-break ceiling, measured at 42, is one class.**

## 5. The sixth pin: the lower row at an `if`'s own offset

`pprint$format_logical_block` is `cl_format.clj:1278`'s
`prefix (cond (> clause-count 1) ... (:colon params) "(")`, a two-clause `cond`,
and we emitted the nested `if`s it expands to. `CloiureSugar.cond` refuses at
`rose && kids.size() < 7`: it read the outer `if` at **1279** and the inner at
**1280**, so the chain rose and was too short to be trusted.

Both `if`s are at **1278** in the class file. The table reads
`... 48 1278, 48 1279, ... 147 1278, 147 1280 ...` and `lineAt` keeps the
**later** row at an offset, which is the test's line and not the form's. That
reading is right in general -- the 2026-09-08 census priced the alternatives at
95 against 97 -- and wrong for this question.

`CloiureBody.lowSpanning` takes the **lowest** row at the exprent's own first
offset, and only when two rows there disagree; `noteHead` records it beside the
`if`'s placement and `CloiureSugar.headLow` reads it back. A doubled pc at an
`if`'s own offset means the `if` form's line is not its test's line, which is
what a macro expansion produces and what a hand-written `(if test ...)` on one
line cannot. So the chain-shape decision -- `line`, `low`, `rose` and the
short-chain refusal -- uses that reading, and everything else keeps `lineAt`'s.

**Sized module-wide before the AOT: the refusal is bypassed at exactly 2 sites,
both in `format_logical_block`.** Nothing in a byte-identical class is touched;
the emitted tree differs in two files and `gvec.clj` only in whitespace.

## 6. The clause pin needed a unique key

With the `cond` built, three of the four doubled pcs came back and pc 48 did
not: our text read `(cond (> clause_count 1)` on 1278 where the source puts the
clause on 1279. The fifth pin (`d2d938de`) offers the clause's test text to
`places`, and `(> clause_count 1)` occurs **twice** in the method -- the second
at `cl_format.clj:1281`'s `(nth clauses (if (> clause-count 1) 1 0))` -- so
`hits()`'s `at == text.lastIndexOf(key)` refuses it. That is the same channel
that leaves `pprint$capitalize_word_writer$fn__3` open.

The pin now offers the **clause pair** as well, `test value`, which is
contiguous in the input text and adjacent in the printed `cond`. It is unique
where the bare test is not. Module-wide the pair key is offered at **68** clause
sites and changes the emitted text in **two** files.

Built: **42 -> 41, 1 gained, 0 lost.**

## 7. The two other named targets are not line-break questions

**`java/io$escaped_utf8_urlstring->str`** wants `15: 44` and `29: 45`; we write
`45` and `45`. `io.clj:44-45` is
`(-> (cloiure.string/replace s ...) (URLDecoder/decode "UTF-8"))`, and `->`
gives the rewritten call the meta of the *inner* form, so the outer call is
recorded at **45** and its argument at **44**. Our nesting is
`(decode (replace ...) "UTF-8")`, where the outer opens before the inner. The
three layouts available are enumerable and none of them works:

| our layout | decode | replace | wanted |
| --- | ---: | ---: | --- |
| both on 45 (today) | 45 | 45 | 45 / 44 |
| `(decode ^String` on 44, argument on 45 | 44 | 44 -- the `^` tag moves it | 45 / 44 |
| `(decode` on 44, `^String (replace ...)` on 45 | 44 | 44 | 45 / 44 |

**No assignment of line breaks can put the inner form above the outer one.**
Only the `->` inverse can, and `->` leaves no trace in the class file -- the
write-off stands, and this class is now measured as a consequence of it rather
than of `preferred-line-length`.

**`main$repl`** wants `745: 458` and `758,761: 459`; we write `459` three times.
That one **is** a break the emitter could make -- putting `(if ` at the end of
458 and the test on 459 satisfies both rows -- but the row is missed for a
different reason: pc 745 is the `((^{:once true} fn* [] ...))` construction and
`is.getHeadexprent()`'s bytecode range starts at 758, so `lineSpanning` never
sees 745. The class also carries a `code` delta of 17, so it cannot close on
rows. Recorded for the next round as **an `if` whose row sits before its head
exprent's range**; it is the same shape as the inner `if` of
`format_logical_block`, whose row at 147 is the keyword-lookup inline cache and
whose head exprent starts at 189.

## 8. Dead ends

- **`lowSpanning` anchored anywhere but the head exprent's own first offset.**
  The inner `if` of a two-clause chain has its row at the start of its
  condition's *setup* code, which the exprent range excludes:
  `headfirst=189 statstart=189` against a row at 147. Both `getBytecodeRange` on
  the `IfExprent` and on `getCondition()` give the same first offset at all 1967
  `if` sites of `pprint`. Cost: three per-namespace decompiles. It did not
  matter in the end -- once the `cond` is emitted the compiler supplies the
  inner row itself.
- **`places.putIfAbsent` and `CloiureBody.note` on the bare test text.** Both
  are inert for a test whose text occurs twice; `note` fired at 11 sites in
  `pprint` and changed no byte of output. Cost: one per-namespace decompile.
- **A `heads` field on `CloiureNs.Top`/`Def`.** Not needed: `noteHead` writes
  into `PLACED` under a one-character-prefixed key, so every existing snapshot
  of `places` carries it and `clearPlacements` clears it. The key can never
  occur in emitted text, so `hits()` skips it. Reading a live
  `CloiureBody.heads()` from the sugar was tried first and is the documented
  live-read defect: the map is cleared between the body and the sugar, and
  `headOf` read `null` for a key that had been written correctly.
- **The stack trace, again.** The `if` of `format_logical_block` is placed at
  `ifCore`'s general `iff` site and not at its `stmt` site; `noteHead` was put
  on the wrong one first and read `low=-1` at all 244 sites of `pprint`, which
  looks exactly like a rule that does not fire. One
  `new Throwable().printStackTrace()` inside `place` named the line.

## 9. The gate

```
RESULT round 1 alliin.cloiure java half: class=812 differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj half: class=2718 differing=41  source=45 differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
class names  reference-only=16 round-only=0
reflection   reference=37 round=37
cljround     117 of 117 instruction identical, 117 byte identical, 100.00% inverted,
             byte baseline 41: 41 now match, 0 newly differ
cljsubst     45 of 45 namespaces
behave       626 calls + 1518 var shapes, differ=0 ph=0 meta=0 val=0
sweeps       rt, rtg, cljaot, alliin-all: 0 errors across 0 files, 0 regressed
placeholders 0
mass         classes=41 total-delta=1264, unchanged from 42's 1264
cdelta       4 classes, extra 2, missing 4, net -2, unchanged
```

Mass unchanged certifies the change was line rows only.
