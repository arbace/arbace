# The eleven are two causes, and the rule is priced at 1822 against 11 (2026-09-08)

Branch `order11-aed29a` off master `268bbe78`. **Base re-derived: `class=2718
differing=124 caused=0`.** No decompiler change: the smallest member is read to
the bottom, the family splits, and the population is counted.

## `core$with_open`, delta 20, read to the bottom

The class lifts eleven constants. The reference's `<clinit>` registers

`const__3` `#'*ns*`, **`const__9` `0L`**, `const__13` `'do`, `const__15`
`'cloiure.core/let`, `const__17` `2L`, `const__18` `'try`, …

and ours registers

`const__3` `#'*ns*`, **`const__12` `'do`**, **`const__14` `0L`**, `const__15`
`'cloiure.core/let`, `const__17` `2L`, `const__18` `'try`, …

Two constants swapped, everything from `const__15` on identical. **The
instructions are identical on both sides** -- the test compiles to
`RT.count; i2l; lconst_0; lcmp; ifne` in the reference and in ours, byte for
byte.

The cause is one form. `core.clj:3852` writes

```
(= (count bindings) 0) `(do ~@body)
```

and we emit

```
(zero? (count bindings)) `(do ~@body)
```

Both inline to the same comparison, but the analyser **registers the literal
`0`** while walking `(= … 0)` and has nothing to register in `(zero? …)`, so in
the reference `0L` is numbered before `'do` and in ours it is first registered
later, at `(bindings 0)`. `CloiureBody`'s comparison resugar at the `LCMP`
against zero is the site.

**The only surviving evidence of which form was written is the constant pool**,
which is the very thing that differs -- the same circularity the `hits()` lower
bound had.

## The eleven split two ways

Comparing the ordered list of lifted constants from `<clinit>` on both sides:

| class | verdict |
| --- | --- |
| `core$_SLASH_` | constants agree (1) |
| `core$condp$emit__1` | constants agree (11) |
| `core$emit_defrecord$imap__1$fn__3` | constants agree (2) |
| `core$load_one` | constants agree (1) |
| `core/server$remote_prepl` | constants agree (4) |
| `pprint$convert_ratio` | constants agree (1) |
| `pprint$pprint_condp$fn__1` | 13 / 13, index shift from position 5 |
| `pprint$translate_param` | 5 / 5, index shift from position 2 |
| `core$with_open` | ref lifts `0L` where we lift `'do` |
| `core$emit_defrecord$ilookup__1` | ref lifts `'valAt` where we lift `'gtarget` |
| `reflect/AsmReflector$fn__6` | ref lifts the Var `update` where we lift the Keyword `parameter-types` |

**Six of the eleven lift exactly the same constants in the same order** and
differ only in the `const__N` *numbering*, which counts every constant the
analyser registers whether it is lifted or not. For those six nothing is
mis-ordered: our text causes a different *number* of registrations somewhere
else in the class. **Five differ in the constants themselves.**

So "one cause seen twice" is really two: a **count** difference for six and an
**identity or order** difference for five.

## The rule is priced and it does not pay

The comparison resugar that produced `with_open`'s swap fires at **138 sites in
16 emitted files**, and its output already matches the source at the aggregate:

| form | source | emitted |
| --- | ---: | ---: |
| `(zero? ` | 34 | **34** |
| `(pos? ` | 62 | 64 |
| `(neg? ` | 37 | 40 |
| `(== ` | 11 | **45** |
| `(= ` | 254 | **207** |

**No wholesale flip is available**: `zero?` is already emitted exactly as often
as the source writes it, so the defect is a per-site swap and the discriminator
is the pool.

And the population behind those 138 sites is:

```
138 resugar sites in 16 files
1913 classes in those units, 91 differing, 1822 byte-identical and at risk
```

**1822 byte-identical classes at risk against eleven gains.** A byte-identical
class is a loss by construction the moment an ordering rule fires in it, and
that wall has been paid at 21, 54, 0/5, 0/7 and 0/2. At 1822 to 11 the tier
closes here.
