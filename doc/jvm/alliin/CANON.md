# Canonicalisation: the working process

`doc/DIALECT.md` says why. This is how, and how far along.

## The property that makes it tractable

**A canonicalisation is bytecode-preserving by construction.** That is precisely
why the 19 forms in the inventory are ambiguous: they compile to the same
instructions, which is what destroyed the distinction in the first place. So
there is an exact guard rather than a judgement call:

```bash
./test/canon.py <before-modules> <after-modules>
```

Every method's `javap -p -c -constants` must be unchanged; only
`LineNumberTable` and `LocalVariableTable` may move, and they will, because the
source text changes length and declarations shift. **A class whose code differs
means the change was not a canonicalisation** -- it altered semantics, and
nothing else here would necessarily say so, since the corpus round-trip compares
javac's output against a reference build rather than this project's own modules,
and `iterate.sh` reports a fixpoint whether or not the fixpoint is the right one.

The guard was wrong the first time it ran and it is worth knowing why: under
parallel load javap intermittently returns nothing, and it flagged a class whose
two files were byte identical. A false positive is the harmless direction. The
other one is not -- a javap failing on both sides yields two empty strings,
which compare equal, and would report a real semantic change as clean. It
retries three times and reports a failure rather than a verdict.

## The boundary of phase one

**Every canonical form chosen here stays legal Java.** While that holds:

- `alliin.recompiler` needs no change at all; canonicalisation is decompiler-only
  work.
- `sweep.sh` keeps its meaning, because the output still compiles.
- `roundtrip.sh` keeps its meaning, because its reference build comes from the
  JDK's original Java sources.
- `mkcorpus.sh` is untouched; the corpus stays javac's own output.

The first canonical form that is *not* legal Java ends phase one and requires
the dialect front end. Do not cross that line by accident -- it costs the
measures, and the measures are what make any of this checkable.

## What canonicalisation may and may not collapse

**Only the 19.** Where the class file records which form was written -- the nine
`code differs` rows of `./test/ambiguity.py` -- both forms must stay in the
dialect. Collapsing them would break the round-trip: if the dialect always said
`f = f + 1` and the original class held the `dup` form of `f += 1`, recompiling
would produce different bytecode and `roundtrip.sh` would fall off 100%.

So the rule is: **canonicalise where the evidence is absent, reconstruct where
it is present.** The inventory is the boundary, and `ambiguity.py` is what keeps
it honest as the corpus and the compiler move.

## The loop, per canonicalisation

1. **Write the chosen form in the tracker below before writing any code**, so the
   decision is recorded rather than implied by a diff.
2. Change the rendering to always emit it. **Do not delete the heuristic yet.**
3. `./make/make.sh`, then `cp -r build/modules build/before`. **The baseline is
   the build made *after* the patch, not before it.** Comparing the decompiler's
   own build across a patch to the decompiler trivially differs -- it was
   patched. What the guard asks is whether the *re-rendered sources* compile to
   the same code, so both sides must be built by the same decompiler.
4. `./test/iterate.sh 0 1`, then
   `./test/canon.py build/before build/rounds/1/build/modules` -- must be
   `code DIFFERS 0`. If not, stop: the change is not semantics-preserving.
5. Adopt round 1 into `src/`, rebuild, `./test/iterate.sh 0 1` again. Must reach
   `0, 0`.
6. **Now delete the heuristic** and repeat 3-5. The deletion is the acceptance
   test: if the pass cannot go, the form is not yet canonical.
7. `make corpus` once per wave, not per step.
8. One commit per canonicalisation, carrying the rule change and the re-rendered
   sources together -- they cannot be separated or the tree does not round-trip.
   The message states the chosen form, the pass deleted with its line count, the
   radius, and one before/after hunk.

## Red flags

- **`canon.py` reports changed code.** Not a canonicalisation. Revert.
- **`iterate.sh` needs more than one adopt round to settle.** The choice was
  moved, not removed. This is the exact shape of the three self-hosting defects
  closed on 2026-08-31, and it is the sharpest diagnostic here: a canonical form
  is a fixpoint on the first try.
- **`roundtrip.sh` moves at all.** Semantics changed.
- **A sweep regresses.** The output stopped compiling, which under phase one
  means the chosen form is not legal Java.
- **The radius is far larger than the construct's frequency.** A loop rule going
  wide is how inverting `scopeCoversUpdate` announced itself: 211 classes where
  the right change touched 41.
- **`canon.py` clean and the corpus red.** The guard only sees this project's own
  two modules. `final` on a local passed it and broke 73 corpus classes, because
  our own sources happened not to contain the construct that matters. The guard
  is necessary and not sufficient; the corpus is what has the variety.

## Wave two is blocked, and the reason is worth reading before retrying it

Naming a folded constant splits three ways, and only one of the three is free.

| form | owner interned | verdict |
| --- | --- | --- |
| `g(Q.QN)` in an expression | yes, 444 against 437 bytes | recoverable, keep |
| `case QN:` via `import static pk.Q.QN` | **yes, 439 against 429** | recoverable |
| `case Q.QN:` qualified, or a same-class constant | no, 429 against 429 | ambiguous |

The middle row is the one that matters, because a static import is what real code
uses -- `ConstFold` had `import static recompiler.javac.jvm.ByteCodes.ineg` and a
single `case ineg:`, and that one case label was the class's only reference to
`ByteCodes`, which sat at constant-pool `#1`.

Clearing case-label names unconditionally was built, measured and **reverted**.
Every gating measure stayed green -- 2040 0 0, both sweeps flat, 9862 of 9862
inverted, 0 newly differing -- and the only movement was byte identity, **371 to
381 classes differing bytewise**. Those ten are the price of discarding an owner
reference the original class file carried.

So the pool entry is *weak* evidence: it says the owner was named somewhere in
the class, not which literal was the name. Which gives the rule that shipped.

**Keep the name only where the owner is interned by name alone.**
`SecondaryFunctionsHelper.ownerInternedByNameOnly` asks whether the owner's
`Class` entry exists and no instruction references it. If nothing does, the entry
can only have come from a folded constant, so the naming is what put it there and
it is evidence. If an instruction does, the entry says nothing about this label
and the name is invented.

The two ends of the corpus show it working. `ConstFold` has
`import static ByteCodes.ineg` and a single `case ineg:`, its only reference to
`ByteCodes`, so the name stays. `Gen.zero(int)` reads `Flags` and `CRTFlags`
through instructions all over the class, so `case PRIVATE:` and
`case CRT_ASSIGNMENT:` -- both wrong against javac's own source, which says
`FLOATcode` and nothing -- became `case 2:` and `case 4:`.

**Ten case-label namings exist across both modules and all ten are cross-class;
there are no same-class ones.** Byte identity went from 371 to **376**, so the
rule cost five of the ten that clearing all of them cost, and I predicted zero.
The prediction was wrong: `firstInstructionUse` keys on an instruction's own
operand, so a class reached only through a `Fieldref` or `Methodref` does not
appear in it, and the test is not the exact question. It is conservative in the
direction of keeping names, which is the safe direction, but it is not exact and
the five say so.

## A probe can be too weak, and that is how the first refusal happened

`final` on a local was in the inventory because `ambiguity.py` rated it
`IDENTICAL`. The probe was `final int i = h(); g(i);` -- a computed initializer.
With a **constant** initializer the local is a *constant variable* (JLS 4.12.4),
its uses are compile-time constants, javac folds them, and removing `final`
un-folds them. `SecondaryFunctionsHelper.useConstantLocal` exists to emit exactly
that shape, spelling a folded read as the local it came from.

Removing the keyword cost **73 corpus classes**, 99.26% inverted against 100.00%,
and `canon.py` had reported the change clean because this project's own sources
do not contain the case. Reverted. The probe is now split in two and the two
halves land in different classes: computed initializer `IDENTICAL`, constant
initializer `code differs`.

The rule that follows: **a probe must exercise the constant-folding path.** Any
construct whose meaning can depend on whether an operand is a compile-time
constant needs both variants in `ambiguity.py`, or the inventory will over-report
what is free to canonicalise.

## The waves

Ordered by prize per unit of risk, and by independence.

**Wave 1 -- seven trivial ones, to establish the loop.** Radius small, no
interaction, each a few lines of rendering. The point is the process, not the
prize.

**Wave 2 -- the named constant.** One item, the largest single prize:
`SecondaryFunctionsHelper`, 4195 lines, is almost entirely the family that
guesses whether a literal was written as a name. It scored 285 right against 19
wrong on this module in the 2026-08-31 measurement, which is the honest way to
put the cost of deleting it: 285 names become numbers, and 19 wrong answers stop
being produced.

**Wave 3 -- names and references.** Fully qualified type names with no imports,
always `this.`, always `Owner.m(...)`. Touches `ClassWriter` and the import
collector. The most visible change to how the source reads. **Confirmed**, and
it follows from the decision that the representation is explicit and readability
is a separate optional pass -- there is no longer a case for choosing the shorter
form.

**Wave 4 -- types and conversions.** The riskiest. Touches `InvocationExprent`,
3162 lines. **Take the `rt` verdict for every one of these**: a rule that changes
a declaration or a type can be neutral with debug information and wrong without
it, which is what cost a revert on `arrayInitLoop`. `make corpus` runs both
sweeps, so the cover is there if it is read.

**Wave 5 -- control flow.** `while` against `for`, de Morgan, compound
assignment on a static field. Partial deletions in `MergeHelper` and `IfHelper`.

**Wave 6, and it is phase two, not phase one.** Mechanical identity for locals --
slot and version, with the `LocalVariableTable` name kept as metadata rather than
used as identity. It is the largest single prize in the whole list,
`VarDefinitionHelper` at 8800 lines, and it is listed last here only because it
changes what a name *is* rather than which of two legal forms to print. It stays
legal Java, so it could run in phase one; the reason to hold it is that it
rewrites every local in both modules at once and is best done when the smaller
canonicalisations have settled.

## The tracker

Proposed forms, to be confirmed or vetoed before each wave starts. Status is
`todo` until the heuristic is gone.

| # | ambiguity | canonical form | pass | wave | status |
| --- | --- | --- | --- | --- | --- |
| 1 | redundant parentheses | minimal | -- | 1 | **already canonical** |
| 2 | integer literal radix | decimal always | `util/IntHelper` | 1 | **done** |
| 3 | char against int literal | render by static type | `ConstExprent` | 1 | **already type-driven**, residual deferred |
| 4 | widening integer literal | render by static type | -- | 1 | **already canonical** |
| 5 | array declarator position | `int[] b` | -- | 1 | **already canonical** |
| 6 | `final` on a local, computed initializer | omit | `VarExprent` | 1 | todo |
| 6b | `final` on a local, constant initializer | **keep -- not an ambiguity** | -- | -- | **refused** |
| 7 | empty `else` | omit | -- | 1 | **already canonical** |
| 8 | redundant block | omit unless it scopes a declaration | -- | 1 | **already canonical** |
| 9 | named constant in an expression | **keep -- the owner is interned** | -- | 2 | **refused** |
| 9b | named constant in a case label | the literal, unless the owner is interned by name only | `SwitchStatement` | 2 | **done** |
| 10 | qualified against simple type name | fully qualified, no imports | import collector | **2 (phase two)** | **deferred, not canonicalisation** |
| 11 | explicit `this` | always `this.` | -- | 3 | **already canonical** |
| 12 | qualified static call | always `Owner.m(...)` | -- | 3 | **already canonical** |
| 13 | autoboxing | explicit `valueOf` | `InvocationExprent` | 4 | **done** |
| 14 | varargs spread | **keep -- the spread carries inference** | -- | 4 | **refused** |
| 15 | widening reference cast | omit | `InvocationExprent` | 4 | todo |
| 16 | `while` against `for(;c;)` | `while (c)` | -- | 5 | **already canonical** |
| 17 | de Morgan | fewest negations | -- | 5 | **already canonical** |
| 18 | compound assignment on a static field | -- | -- | 5 | **already canonical** |
| -- | constant string concatenation | already forced: only the folded string is in the pool | -- | -- | done |

Eighteen to do, not nineteen: constant concatenation is folded by javac before
the class file exists, so the decompiler never had a choice to make.

## Wave one is done, and it was mostly already true

One real change, one refusal, five already canonical, one residual deferred.

- **Radix**: the only real work. A four-entry table, deleted.
- **`final` on a local**: refused where the initializer is constant, see below.
  The narrower half is still open and needs the renderer to see the initializer.
- **Parentheses**: already minimal. `FunctionExprent.wrapOperandString` puts them
  in only when `exprprec > myprec`, or for the right operand of a
  same-precedence operator that is not associative. That is the standard minimal
  algorithm, not a heuristic.
- **Widening integer literal**: already canonical. A long constant always renders
  with the `L` suffix, from the type, not from a guess.
- **Array declarators, empty `else`, redundant blocks**: already canonical, zero
  occurrences in the decompiler's own output.
- **`char` against `int` literal**: already type-driven --
  `ConstExprent.adjustConstType` promotes a constant to `char` only when the
  expected type is char. The residual is the extra `isPrintableAscii` condition,
  which renders a char-typed constant outside printable ASCII as a number
  instead. **Deferred rather than done**, because both directions are unsafe
  without their own probes: rendering a char as a number changes overload
  resolution between `f(char)` and `f(int)` and changes `"" + 'a'` into
  `"" + 97`, and rendering non-printables as char literals runs into `\u`
  escapes being processed by the lexer before the parser sees them.

The headline: **the decompiler was already far more canonical than the inventory
suggested.** That is the strongest form of the next section.

## The inventory is an upper bound, not the work list

`ambiguity.py` measures what **javac** destroys. Whether the **decompiler**
exploits that freedom is a separate question, and the answer is often no. Three
of wave one's eight were already canonical before any work started, established
by grepping the decompiler's own 641 sources, which are its own output:

- C-style array declarators: **0 occurrences**. It always writes `int[] b`.
- Empty `else`: **0 occurrences**.
- Redundant blocks: **0**. Six bare blocks exist and all six are instance
  initializer blocks in anonymous classes, matching javac's real source
  character for character -- a construct, not a redundancy. The blocks that
  scope a declaration are recoverable from the `LocalVariableTable` and must
  stay.

So the first step of each item is to grep for the form before building anything.
It is minutes of work and it removed three eighths of the wave.

## Wave three: two already true, one is not canonicalisation

`FieldExprent` always writes the qualifier -- `this.` for an instance field, the
owner for a static one -- and static calls are written `Owner.m(...)`, 2764 of
them in the decompiler's own output. Both were already canonical.

Fully qualified type names with no imports is different in kind, and it does not
belong in this file. The import collector is not guessing: it always shortens
when it can, deterministically. Choosing the fully qualified form instead swaps
one canonical choice for another, removes no ambiguity, and deletes no
inference. It is a **dialect style decision**, confirmed and wanted, and it
belongs with the s-expression rendering in phase two, where the representation is
being redesigned anyway rather than rewritten twice. It also has a trap worth
carrying forward: a local or anonymous class has no fully qualified name usable
in source, so any such change has to exempt them.

## Where the four waves ended

Nineteen items, and the shape of the answer was not the one the plan expected.

| outcome | count | items |
| --- | --- | --- |
| **already canonical** | 10 | parentheses, `L` suffix, array declarators, empty `else`, redundant blocks, `this.`, static-call qualification, `while` against `for(;c;)`, static-field compound, de Morgan |
| **done** | 3 | radix, case-label naming by attribution, autoboxing |
| **refused, evidenced** | 3 | `final` on a local, named constant in an expression, varargs spread |
| **deferred** | 3 | char printable-ASCII cutoff, `final` with computed initializer, fully qualified names |

**Ten of nineteen were already canonical.** The decompiler had picked one form
and stuck to it long before this file existed. **Three of the remainder were not
ambiguities at all** -- the class file records which form was written, or the
form carries information the compiler needs, and each was built, measured and
reverted. Only three were real, and one of those cost five classes of byte
identity.

The three refusals share a shape worth stating once: **what looks like sugar is
load-bearing.** `final` on a local changes constant folding when the initializer
is constant. A case-label name can be the thing that interned its owner. The
varargs spread carries type inference that the explicit array destroys. In each
case `canon.py` was clean and the corpus was not, which is the standing argument
for running both.

## Cost

Per step, about ten minutes of machine time: a build, `canon.py` at 35 seconds
over 2041 classes, two `iterate` rounds either side of the adopt. `make corpus`
is twelve minutes and runs once per wave. Eighteen steps and five waves is
roughly four hours of machine time in total, and the wall clock is dominated by
deciding the forms, not by running the checks.
