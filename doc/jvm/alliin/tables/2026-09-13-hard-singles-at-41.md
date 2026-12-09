# The front re-derived at 41, the hand patch that prices it, and the three hard singles

Base `cc66dbec`, `class=2718 differing=41`, 98.49%. Build, per-namespace
decompiles and the AOT all made in this worktree.

## 1. All 41, per class

Instructions compared through `javap -p -c -constants` with `#N` and
`const__N` normalised away; line rows as an **ordered multiset per method**,
never through a map keyed on pc. `ln=` is the two-way multiset difference.

| class | file | code | ln | mechanism |
| --- | --- | ---: | ---: | --- |
| `core$_SLASH_` | core.clj | . | 0 | pool order only |
| `core$condp$emit__1` | core.clj | . | 0 | pool order only |
| `core$emit_defrecord$imap__1$fn__3` | core_deftype.clj | . | 0 | pool order only |
| `pprint$convert_ratio` | cl_format.clj | . | 0 | pool order only |
| `pprint$translate_param` | cl_format.clj | . | 0 | `const__7` against `const__8`, one byte longer |
| `pprint$fixed_float` | cl_format.clj | . | 0 | `LocalVariableTable` order (`fixed_repr`, `prepend_zero`) |
| `main$repl_opt$fn__1` | main.clj | . | 0 | `p1__6_SHARP_` against `p1__4_SHARP_`, the `#_`-discarded form, unreachable |
| `pprint$pprint_ns_reference$fn__1$fn__3` | dispatch.clj | . | 0 | two pool entries reference-only -- arm continuation |
| `core$array_map` | core.clj | . | 1 | `{}` for `PersistentArrayMap/EMPTY`: a literal has no row |
| `core$seq_to_map_for_destructuring` | core.clj | . | 1 | the same `EMPTY` write-off |
| `core$asm_type` | genclass.clj | . | 2 | **closed this round** |
| `core$derive` | core.clj | . | 2 | the `or` inverse does not fire: `or__1__auto__` is emitted |
| `core$generate_class$emit_unsupported__1` | genclass.clj | . | 2 | **line move, priced: closes** |
| `java/io$escaped_utf8_urlstring__GT_str` | io.clj | . | 2 | the `->` write-off |
| `pprint$capitalize_word_writer$fn__3` | cl_format.clj | . | 2 | the `let` split/merge, priced 2026-09-09 |
| `pprint$pprint` | pprint_base.clj | . | 2 | `with-pretty-writer`'s expansion |
| `core$build_positional_factory` | core_deftype.clj | . | 4 | 298/299 against 303 |
| `core$slurp` | core.clj | . | 4 | **line move, priced: closes** |
| `main$repl$fn__2` | main.clj | . | 4 | the fn's own opening line, free-no-op carve-out |
| `pprint$format_integer` | cl_format.clj | . | 4 | **line move, priced: closes** |
| `pprint$pprint_let$fn__1` | dispatch.clj | . | 5 | 314/315 against 320 |
| `core/VecSeq` | gvec.clj | . | 8 | gvec |
| `pprint$write` | pprint_base.clj | . | 8 | 217/218 against 232 |
| `core$fn__82$fn__1` | core.clj | . | 10 | see section 4 |
| `genclass__init` | -- | . | 16 | `prim->class`'s hash order, write-off |
| `main$ex_str` | main.clj | . | 6 | 301/326/315 against 308/338/338 |
| `main$ex_triage` | main.clj | . | 38 | `cond->` gensym collapse, write-off |
| `core/server__init` | -- | X | 0 | code |
| `core_deftype__init` | -- | X | 0 | code |
| `gvec__init` | -- | X | 0 | code |
| `pprint/cl_format__init` | -- | X | 0 | code |
| `core$with_open` | core.clj | X | 4 | `const__N` declaration order, closed at 1822 to 11 |
| `main$repl` | main.clj | X | 2 | `if` row before its head exprent's range; `code` delta 17 |
| `pprint$exponential_float` | cl_format.clj | X | 8 | see section 3 |
| `reflect/AsmReflector$fn__6` | java.clj | X | 14 | same lines at shifted pcs |
| `core$fn__82` | core.clj | X | 23 | see section 4 |
| `repl$find_doc` | repl.clj | X | 57 | `doseq`'s `:when`, arm continuation |
| `pprint$pprint_ns_reference$fn__1` | dispatch.clj | X | 78 | arm continuation |
| `core/Vec` | gvec.clj | X | 78 | gvec |
| `core$generate_class` | genclass.clj | X | 34 | write-off |
| `core__init` | -- | X | 568 | `META` write-off |

Eight classes carry **no** instruction and **no** line difference: five are
constant-pool or `const__N` order, one is `LocalVariableTable` order, one is
the unreachable `p1__N#` gensym and one is the arm continuation seen from a
nested class.

## 2. The hand patch: five of the 41 close on a small edit

One AOT (`test/cljhalf.sh`) over an emitted tree with six edits by hand, all
but one of them pure line moves verified by stripping whitespace from both
sides and comparing (`core.clj` and `genclass.clj` are byte-equal modulo
whitespace; line counts preserved so nothing else in those files moves).

**`class=2718 differing=36`, 5 gained, 0 lost.**

| class | edit | closes |
| --- | --- | --- |
| `core$asm_type` | `(let [strx (str c)]` on 663, `(Type/getObjectType` on 664, `^String (.replace` on 665 | yes |
| `pprint$exponential_float` | `(do (loop ...) navigator)` **and** `(cond` on 748 | yes |
| `core$slurp` | `(with-open ...` moved up to 7145 | yes |
| `core$generate_class$emit_unsupported__1` | `^String (str (.getName m) " ("` moved up to 201 | yes |
| `pprint$format_integer` | the `{:mincol ...}` literal moved up to 279 | yes |
| `core$fn__82`, `$fn__1` | the whole top-level `let` broken over 7248-7267 as the source writes it | **no** -- section 4 |

So four of the remaining classes want a line decision and nothing else, and
the fifth wants a line decision on top of a shape decision.

## 3. `pprint$exponential_float`: two decisions, one of them traced to its guard

The class needs both halves; neither alone moves `differing=`.

**The shape.** The source writes the `loop` in statement position with
`navigator` after it; we fold `navigator` into the exiting arm. Recorded as
unreachable after five compile cycles and six probe decompiles
(`doc/DEAD-ENDS.md`); not reopened here.

**The line.** `cl_format.clj:748` is `(cond`, 749 its first clause. The
reference carries `748` at pcs 751, 769 and 783 -- the three `if`s the `cond`
expands to -- and we emit 749 at all three. Printed at the guard,
`CONDX raw=-1 line=749 low=749 rose=true tests=[749, 750, 751]`: `headOf`
returns 749 because no head line was ever recorded.

The evidence for 748 is in the instruction sequence and it is **not** a
doubled pc, so the sixth pin cannot see it:

```
748: getstatic const__2      line 745
751: aload 16                line 748     <- the if's own row
754: invokestatic Util.equiv line 749     <- the test's own row
757: ifeq 769
```

The `if`'s own row sits at the **first instruction of its condition** and the
test's row at its invoke. `CloiureBody.expr` computes `line = own ?
lineSpanning(e) : lineOf(e)`, and `ownLine` is
`rowless(stripped(operand 0))` -- true only when the test has **no** row of
its own. Here the test has one, so `lineOf(e)` reads the exprent's own
`bytecode` set (the branch, 757) and answers 749, while `lineSpanning(e)`
reads the **range**'s first offset (751) and answers 748.

A candidate was built: `noteHead(text, lineSpanning(e))` for a ternary whose
test has a row, when the spanning line is strictly below it. It gives
`CONDX raw=748 line=748 low=748 rose=false` and the emitted text becomes
exactly `(cond ` on 748 and `(= k 0) (dec d)` on 749, with **no other form in
`cloiure.pprint` changed** and no file in `cloiure.core` changed. It is
correct and it gains **0** on its own, because the class also needs the loop
shape. Not landed; recorded here with its measurement so the next round can
land the pair together.

## 4. `core$fn__82` and `$fn__1`: the source's own line layout is not enough

`core.clj:7248-7266` broken over its own nineteen lines by hand -- the exact
layout the reference source has -- leaves `core$fn__82` differing in **two**
things and closes nothing:

```
line 7250: 0   against our 7249: 0
118: iconst_3  against our  iconst_1
```

`iconst_3` is the reader's `:column`. Our emitter writes the column back into
the `def`'s metadata map (`^{:dynamic true :line 7263 :column 3 :file ...}`)
and **the reader's own reading wins**: physically putting the `def` at
column 1 of 7263 makes it `:column 1`. That is the column tax from inside, and
it prices at two spaces of indent.

`line 7250: 0` is the `MetaReader` rule from the other side: our
`^java.lang.ClassLoader` sits at the end of 7249 and the form it decorates,
`(cloiure.lang.RT/baseLoader)`, opens on 7250, so the reader records 7249.

So `core$fn__82` is **three** decisions, not one: `settled()`'s suffix (which
is load bearing -- the maximal alternative gates at 89), the `def`'s column,
and the tag's line. `settled()` is not the last of it, which is what the round
before this one assumed.

## 5. Dead ends

- **`condPlace` and the `iff`/`stmt` sites of `ifCore` are not where the
  `cond` chain of `exponential_float` is placed.** Instrumented at both, then
  at `condPlace`: 30 sites in all of `cloiure.pprint` and none of them this
  one. One `new Throwable().printStackTrace()` inside `place` named
  `expr <- oneExprentAt <- ifHead` in one run. Cost: three per-namespace
  decompiles, which is fifteen seconds each.
- **`(cloiure.asm.Type/getObjectType ...)` is never placed at all.** Two
  placements of that text exist in `cloiure.core` and both are
  `the-array-class`'s. The call's line reaches `places` only through the
  `let` that `hoistedOut` wraps around it.
- **Dropping every non-`firm` cut inside a `let` binding vector whose line is
  below the `let`'s own** is not a rule: our emitter routinely opens a line
  with a binding init, so the predicate has to be restricted to a
  **single-pair** vector and the **first** init. Measured over the whole
  module: 629 + 511 = 1140 cuts sit inside a binding vector, 90 + n of them
  are `pairs=1 firstinit firm=false`, and exactly **4** satisfy the line test.

## 6. The fast loop is faithful on `cloiure.core` too

The brief records the per-namespace loop as failing silently on
`genclass.clj` and `gvec.clj`. It does not, provided the group carries every
sub-file `__init` and the `cloiure/core/` directory: staging
`core__init`, `core_print__init`, `core_proxy__init`, `core_deftype__init`,
`genclass__init`, `gvec__init`, `cloiure/core/**` and `cloiure/core$*` gives
1520 classes, decompiles in **32 seconds**, and all six emitted files --
`core.clj`, `genclass.clj`, `gvec.clj`, `core_print.clj`, `core_proxy.clj`,
`core_deftype.clj` -- are `cmp`-identical to the module decompile. The pprint
group is 439 classes and **9 seconds**, also identical on all seven files.
What does fail is a group with the `__init`s left out: `Throwable->map`
demunges to `Throwable_>map` and three files read as changed for no reason.

## 7. The rule and its gate

`CloiureWriter.Fn.soleInit` plus the soft carry in `CloiureBody.lifted`;
`doc/RULES.md` has both. The module decompile differs from master's in **one
file**, `genclass.clj`, two lines.

```
RESULT round 1 alliin.cloiure java half: class=812 differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj half: class=2718 differing=40  source=45 differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
class names  reference-only=16 round-only=0
reflection   reference=37 round=37
cljround     117 of 117 instruction identical, 117 byte identical, 100.00% inverted,
             byte baseline 41: 41 now match, 0 newly differ
             instruction baseline 6: 6 now match, 0 newly differ
cljsubst     45 of 45 namespaces
behave       626 calls + 1518 var shapes, differ=0 ph=0 meta=0 val=0
sweeps       rt, rtg, cljaot, alliin-all: 0 errors across 0 files, 0 regressed
placeholders 0
mass         classes=40 total-delta=1264, unchanged from 41's 1264
cdelta       4 classes, extra 2, missing 4, net -2, unchanged
== all clean
```

gained `cloiure/core$asm_type`; lost none.
