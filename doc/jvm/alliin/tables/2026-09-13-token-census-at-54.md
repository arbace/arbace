# The token census at 54, and the mirror that refutes the token route (2026-09-13)

Base `a6ca93e7`, `class=2718 differing=54`, 98.01%. Every number below comes
from the module decompile made for the `preferred-line-length` round
(`.tmp/worktrees/pll-exp/.tmp/dec`, `cmp`-identical to this base's own
round) and from eighteen `test/cljhalf.sh` AOT runs over trees built from it.
`cljhalf.sh` on that decompile reproduces `class=2718 differing=54` exactly.

## 1. The census

The 54 differing classes sit in 41 distinct top-level forms; 47 of the 54 have a
form at all. Each emitted form is aligned against the source form with `difflib`
over token *text* -- not token kind, which is what the previous round compared --
and every non-equal opcode is one **block**. 1495 blocks over the 41 forms;
12403 over the 1760 matched forms of the whole library, of which **121 forms have
no token difference at all**.

| mechanism | blocks in the 41 forms | of the 47 classes | blocks library-wide | forms library-wide |
| --- | ---: | ---: | ---: | ---: |
| `OTHER` (unnamed) | 645 | 43 | 3492 | 955 |
| `MUNGE` (`pos_arg` for `pos-arg`) | 236 | 21 | 885 | 143 |
| `QUALIFY-VAR` (`cloiure.repl/print-doc` for `print-doc`) | 168 | 29 | 1514 | 606 |
| `HINT-EXTRA` (a `^java.lang.String` the source does not write) | 111 | 15 | 1244 | 314 |
| `DO-NIL-WRAP` (`(do …)` / trailing `nil`) | 98 | 29 | 679 | 292 |
| `PAREN-CLOSE` | 51 | 41 | 1358 | 1174 |
| `QUALIFY-IMPORT` (`java.lang.String` for `String`) | 41 | 17 | 465 | 211 |
| `PAREN-OPEN` (the single-arity `(defn f ([x] …))` wrapper) | 25 | 29 | 983 | 983 |
| `IF-WHEN` | 20 | 13 | 203 | 134 |
| `DEFN-PRIVATE` (`defn ^{:private true}` for `defn-`) | 19 | 23 | 337 | 337 |
| `QUALIFY-CLASS` (`cloiure.asm.Type/getType` for `Type/getType`) | 18 | 15 | 209 | 121 |
| `DOCSTRING` (`\n` escapes for a literal multi-line string) | 15 | 15 | 515 | 503 |
| `HINT-MISSING` | 15 | 5 | 222 | 140 |
| `PAREN-MISSING` | 12 | 4 | 94 | 67 |
| `QUALIFY-*+HINT` | 11 | 7 | 131 | 105 |
| `ZERO-EQ` (`(zero? x)` for `(= x 0)`) | 4 | 2 | 7 | 4 |
| `QUALIFY-ALIAS` (`cloiure.java.io/reader` for `jio/reader`) | 3 | 2 | 36 | 26 |
| `EQEQ` (`==` for `=`) | 3 | 1 | 31 | 20 |

The 645 `OTHER` blocks of the 41 forms, named by the macro whose expansion they
are: **residue 443 (38 classes)**, `do`-wrap variants 126 (21), `formatter-out`
26 (4), `binding` 15 (5), `(Foo. x)` for `(new Foo x)` 12 (5), `->` 7 (7),
`__auto__` gensym shapes 6 (5), `dosync` 3 (2), `@` for `(deref …)` 3 (3), `{}`
for `EMPTY` 2 (2), `lazy-seq` 1 (1), `doseq`'s `:when` 1 (1). **No named macro
inverse in `OTHER` reaches more than seven of the 47**, and the one that does is
`->`, a standing write-off.

## 2. The join that matters: which mechanism is *necessary*

`spl47` -- the 41 forms replaced by the source's own text -- reads
`class=2718 differing=7`, the seven classes with no form. From that tree, revert
**one mechanism's tokens back to ours** and re-run the AOT. Whatever re-opens
needs that mechanism. This is a per-mechanism join with no decompiler change in
it, and it is the measurement the previous two rounds did not have.

| mechanism | blocks reverted | `differing` | classes it is necessary for |
| --- | ---: | ---: | --- |
| none (`spl47`) | 0 | 7 | -- |
| `DOCSTRING` | 15 | **7** | none |
| `DEFN-PRIVATE` | 19 | **7** | none |
| `HINT-EXTRA` + `HINT-MISSING` | 46 | **10 of 10** | none |
| `QUALIFY-VAR` | 170 | 8 | `instant$validated$fn__1` |
| `QUALIFY-IMPORT`/`CLASS`/`ALIAS` | 71 | 8 | `core$asm_type` |
| `EQEQ` + `ZERO-EQ` | 7 | **10** | `core$condp$emit__1`, `core$with_open`, `pprint$translate_param` |

(The `HINT` row is measured over 39 forms, excluding `genclass.clj:135` and
`gvec.clj:59` where a partial revert does not compile; its own baseline is 10.)

`MUNGE`, `PAREN-*`, `DO-NIL-WRAP`, `IF-WHEN` and `OTHER` cannot be reverted in
isolation -- the revert unbalances the form or strands a binding -- and five
attempts to group them safely all failed the AOT. By subtraction they carry the
other **42 of the 47**.

**So the token census is inverted with respect to its own mass.** The two
largest mechanisms, `QUALIFY-VAR` at 1514 blocks and `HINT-EXTRA` at 1244, are
necessary for one class and none. The whole spelling half -- everything a namer,
a demunger or a hint rule could reach -- is worth **5 of the 47**.

## 3. Priced additively, the largest decidable spelling mechanism is negative

Necessity is not sufficiency, so each mechanism was also applied **to our own
tree** and measured against the base's 54.

| mechanism applied to our tree | `differing` | gained | lost |
| --- | ---: | ---: | ---: |
| `DEFN-PRIVATE` (337 forms) | 54 | 0 | 0 |
| `QUALIFY-IMPORT`/`CLASS`/`ALIAS` (837 blocks) | **69** | **0** | **15** |
| `DOCSTRING` (517 blocks) | 2163 | -- | -- |

`QUALIFY-IMPORT` is the only spelling mechanism on this front with a hard
discriminator -- the namespace's own `ns` form records its `:import`s in the
`__init`, and `java.lang` is implicit, so "write `Type/getType` where the
namespace imports `cloiure.asm.Type`" is decidable from the class file. It does
not close the one class it is necessary for, and it breaks **15** byte-identical
classes through the column shift: the `{}`-for-`EMPTY` tax again, at 12
characters instead of 36. `DEFN-PRIVATE` is free and worth nothing.

## 4. Discriminators, per mechanism

- **`MUNGE` is provably inert.** Clojure munges `-` to `_` on the way into the
  `LocalVariableTable`: `cloiure.pprint$format_integer`'s reference reads
  `8 pos_arg` where `cl_format.clj:258` writes `pos-arg`, so our `pos_arg` and
  the source's `pos-arg` produce the same bytes. The substitution is
  width-preserving in **884 of 885** blocks, so it cannot move a column either.
  885 blocks, 143 forms, 0 classes. It is a demunge-quality defect, not a
  byte-identity one.
- **`EQEQ` has no discriminator at all.** `cloiure/lang/Intrinsics` maps
  `Numbers.equiv(long,long)` and `Util.equiv(long,long)` to the *same* op pair,
  `[148 LCMP, 154 IFNE]`, so the call is not in the class file to be read. `==`
  against `=` on primitives is undecidable by construction.
- **`ZERO-EQ` leaves only an ordering trace.** `Numbers.isZero(long)` is
  `[9 LCONST_0, 148, 154]` and `Util.equiv(x, 0L)` is `push(0L)` then `[148,
  154]` -- identical. What differs is that `NumberExpr` registers the literal:
  `core$with_open`'s reference and our emission each carry **two**
  `Long.valueOf` in `<clinit>`, at `const__9`/`const__17` against
  `const__14`/… -- the registration *order*, not the presence. The evidence is a
  whole-class ordering fact and there is no per-site reading of it.
- **`QUALIFY-VAR` has none.** A plain call interns the same Var either way, and
  inside a syntax quote the reader qualifies the symbol, so the constant is
  identical. 1514 blocks, 1 class.
- **`DOCSTRING` and `DEFN-PRIVATE` have none** -- `defn-` expands to exactly
  `defn ^{:private true}` -- and both measure inert in both directions.
- **`QUALIFY-IMPORT`/`CLASS` has one** (section 3) and it prices at 0 for 15.

## 5. The mirror: the source's own tokens on our lines close **one** of the 47

The previous round read `lay47` -- our tokens on the source's line structure, 2
gained and 127 lost -- as "45 of the 47 need the tokens rather than the lines".
The mirror was not run. It is:

**`ourl`** takes the source form's own tokens and lays them on **our** line
structure: every source token aligned to one of ours by `difflib` takes the
whitespace that precedes our token, every unaligned one keeps the source's gap,
and the form is padded with blank lines so the next form keeps its line. 32 of
the 39 forms relaid; 7 skipped because our structure needs more lines than the
form spans.

```
base       class=2718 differing=54
lay47      class=2718 differing=179    gained  2   lost 127   (our tokens, source lines)
ourl       class=2718 differing=158    gained  1   lost 105   (source tokens, our lines)
spl47      class=2718 differing=7      gained 47   lost   0   (source tokens and lines)
```

**1 gained, 105 lost.** The one is
`java/io$escaped_utf8_urlstring__GT_str`. So neither half of the source's text
is worth anything on its own, and the previous round's "45 need the tokens" is
refuted: it was an inference from `lay47`'s failure, not a measurement of the
other direction. Both experiments say the same thing from opposite sides --
**any perturbation of the emitted text costs about 115 byte-identical classes**,
and the 47 close only on the source's tokens *and* its lines together.

## 6. Verdict

The route from 54 to 27 is **not token-level**. Scored:

- The spelling half of the census -- `MUNGE`, `DOCSTRING`, `DEFN-PRIVATE`,
  `HINT-*`, `QUALIFY-*`, `EQEQ`, `ZERO-EQ`, 5231 of the 12403 library-wide
  blocks -- is **necessary for 5 of the 47** and, applied, **gains 0 and loses
  15**.
- Of those, three mechanisms are undecidable with the reason recorded above
  (`EQEQ`, `QUALIFY-VAR`, `DEFN-PRIVATE`/`DOCSTRING`), one is provably inert
  (`MUNGE`), one leaves only a whole-class ordering trace (`ZERO-EQ`), and the
  one that *is* decidable prices at 0 for 15.
- The structural half is not separable by token substitution at all -- five
  groupings were tried and every one failed to compile -- and its largest named
  member inside `OTHER` reaches seven classes and is `->`.

This is the tail verdict the brief asked for, with the scoring behind it: **43
of the 47 have no token mechanism above size seven, and the four that do are
each priced at zero or negative.**

## What this cost

Eighteen AOT runs and no decompiler change. Three wrong turns, all cheap:
a blanket forward transplant of one mechanism onto our tree is not
semantics-preserving and seven of ten failed the AOT (`(when …)` needs its `do`
and its `nil`, an unqualified symbol needs the `refer`); the reverse splice has
the same problem in the other direction for anything that changes paren balance;
and the first `ourl` run read `differing=1064` because the relaid form was padded
to the *source* form's line span rather than to the emitted form's, which shrank
every file below it.
