# The alliin dialect

The pitch, as stated on 2026-08-31. **alliin never takes standard `.java` as
input.** It reads `.class`, and it should understand everything a `.class` can
encapsulate. The decompiler produces a dialect that need not be JLS compatible;
agents transform, augment and optimise source in that dialect; the recompiler
emits `.class` for a standard JVM. The dialect is to be agent-friendly: prune
the syntax that exists only for human readers, remove ambiguity, and move
towards an AST-level formalism, with Clojure's EDN and s-expressions as the
model.

This file is the working note for that. It is a seed to be iterated on, not a
specification, and it records what has been measured rather than what has been
decided.

## Why this is worth doing, in the terms this project already measures

**Today, bytecode equality is necessary but not sufficient for correct output.**
CLAUDE.md carries the warning as a standing rule: a change that is wrong costs
nothing on any measure and is still wrong output, and twice a change passed
`cmp`, javap and both sweeps while inventing a construct the source never had.

That hole exists because Java maps many source forms onto one bytecode. If the
dialect has **exactly one form per bytecode shape**, then round-trip equality
*is* correctness and the whole class of silent wrongness disappears. That is a
stronger reason to build it than agent ergonomics, and it is the one to keep at
the top: it converts the project's headline measure from a proxy into a proof.

## What the dialect must not break

Two invariants, both green today and both dialect-agnostic by construction:

- `iterate.sh`: decompile both modules, compile with the previous round's own
  recompiler, and get the same class files and the same sources. **2041, 0, 0.**
  This holds for whatever source the two agree on, which is exactly the licence
  the dialect needs.
- `roundtrip.sh`: decompile a corpus of javac's output, recompile, and get the
  same code as a reference build of the originals. **9862 of 9862, 100.00%.**
  This is the coverage measure, and it stays meaningful only while the corpus
  jar is javac's own output -- `mkcorpus.sh` must keep compiling with the
  platform `javac`, or the round-trip becomes a statement about our own output.

## The ambiguity inventory

`./test/ambiguity.py` compiles each pair of source forms twice and sorts the
pair by what survives into the class file. As of 2026-08-31, 29 probes:

| verdict | count | what it means |
| --- | --- | --- |
| `IDENTICAL` | **19** | no information reaches the class file; the decompiler must invent an answer |
| `code same, debug differs` | 1 | recoverable only from a `-g` build, inert on `-g:none` by construction |
| `code differs` | 9 | the class file records which form was written; no guessing needed |

**The 19 with no evidence at all.** Each is a question the decompiler answers by
heuristic today and that a canonical dialect answers by not having two forms:

compound assignment on a static field; `while (c)` against `for (; c;)`;
de Morgan; a redundant block; `final` on a local; a widening reference cast; a
named constant against its value; redundant parentheses; integer literal radix;
`char` against `int` literal; array declarator position; qualified against
simple type name; autoboxing against explicit `valueOf`; varargs spread against
an explicit array; constant string concatenation; a widened integer literal;
explicit `this.`; a qualified static call; an empty `else`.

**The 9 that are recoverable** are worth knowing too, because they are what the
decompiler is entitled to reconstruct and a dialect need not flatten: `iinc`
against the long form on a local, compound assignment on a local, on a field
(the `dup`) and on an array (the `dup2`), branch orientation, ternary against
`if`/`else`, the enhanced `for`, `do`/`while`, and chained assignment.

**The 1 in between is the whole hazard in miniature.** A `for` step against the
same update written in the body differs only in `LocalVariableTable` scope, and
mis-reading that bound is what made `comp/Attr` and `comp/Check` oscillate for
four rounds this week. Evidence that lives only in a debug table is evidence
that our own output writes back, which is why it was the last self-hosting
defect to fall.

## What guessing costs today

| pass | lines | the question it answers |
| --- | --- | --- |
| `vars/VarDefinitionHelper` | 8800 | where was this declared, and what was it called |
| `IfHelper` | 5555 | which way round was the branch written |
| `MergeHelper` | 4784 | which loop form was written |
| `SecondaryFunctionsHelper` | 4195 | was this literal written as a named constant |
| `exps/InvocationExprent` | 3162 | which overload, which casts, which conversions |

26k of the decompiler's 92388 lines, and `doc/RULES.md` is 13933 lines recording
40 rules.

**That paragraph used to end by claiming a canonical dialect deletes the
questions those passes exist to answer. Working wave one and wave two showed
that is largely wrong, and it is the most important correction in this file.**

Those passes are mostly *reconstruction from real evidence*, not guessing.
`ambiguity.py` puts branch orientation, ternary against `if`/`else`, every
compound assignment, the enhanced `for`, `do`/`while` and chained assignment in
the `code differs` class -- the class file records which form was written, so
`IfHelper` and `MergeHelper` are reading evidence, not inventing an answer.
Deleting them would not canonicalise anything; it would lose information and
break the round-trip.

What the first two waves actually found, across ten of the items:

- **Five were already canonical.** Parentheses are already minimal, a long
  constant always takes its `L` from the type, and array declarators, empty
  `else` and redundant blocks have zero occurrences in the decompiler's own
  output. `this.` and the owner of a static access are always written. The
  decompiler had already picked one form and stuck to it.
- **Two turned out to be evidenced, not ambiguous**, and were refused after being
  built and measured. `final` on a local changes constant folding when the
  initializer is constant, and cost 73 corpus classes. A named constant interns
  its owner in the constant pool both in an expression and, via a static import,
  in a case label; removing it cost ten classes of byte identity.
- **One was real**: the radix table, four entries, deleted.

So the honest prize from canonicalisation is small, and the case for the dialect
does not rest on it. It rests on the two things that survive: **bytecode equality
becoming sufficient for correctness**, which still holds wherever a genuine
many-to-one remains, and the asm tier, which is the only thing that can close
byte identity at all. The 26k lines are mostly earning their keep.

## Design rules the inventory implies

1. **One form per bytecode shape.** The 19 collapse to 19 choices made once.
2. **Resolved, not resolvable.** Every call site carries its owner and exact
   descriptor, every field access its owner, every cast explicit, no overload
   resolution, no inference, no implicit widening or boxing. The bytecode
   already states all of it; Java source throws it away and both halves then
   reconstruct it -- `InvocationExprent` exists to reproduce `comp/Resolve` and
   `comp/Attr`. This is the single highest-value property, for the decompiler,
   the recompiler and the agent alike.

   **And there is now direct evidence for it, from a canonicalisation that
   failed.** Deleting the varargs spread -- always writing the array the
   bytecode actually passes, `f(new Object[]{a, b})` instead of `f(a, b)` --
   broke 3 corpus files with 11 errors, `java/util/Set.java` among them.
   `Set.of(E... elements)` erases to `of(Object[])`, so the array *is* what the
   class file holds, but writing it explicitly pins `E` to `Object` where the
   spread form lets javac infer it from the elements. **In Java, the explicit
   form is not always the safe form**: being more explicit at the surface can
   destroy information the compiler was deriving. Which is exactly the argument
   for a dialect that carries the *type arguments* rather than relying on
   inference -- Java's surface cannot say "this erased array, with `E` bound to
   `String`", and the dialect must be able to.
3. **Typed, so `Attr` is mostly unnecessary.** A dialect that annotates every
   expression with its type lets the recompiler go almost straight to `Gen`.
4. **No name that has to be guessed.** Where a name is genuinely destroyed --
   the named constant, the synthesized temporary -- the dialect says the literal
   or the canonical name and never invents a plausible one.
5. **Canonicalise before re-syntaxing.** Java's grammar is essentially
   unambiguous; the ambiguity that costs is semantic, not syntactic. Every one
   of the 19 is killed by canonicalisation regardless of surface syntax, and
   none is killed by parentheses alone. Doing canonicalisation first makes the
   eventual s-expression rendering a mechanical re-print of an already-canonical
   tree.

## Coverage, and the measurement gap

"Everything a `.class` can encapsulate" is strictly more than javac's `Gen` can
emit. A checklist to specify against: methods differing only in return type;
duplicate field names differing in descriptor; `<init>`, `<clinit>` and names
that are not Java identifiers; irreducible control flow; exception ranges that
do not nest; `invokespecial` off the super chain; arbitrary `invokedynamic`
bootstraps; attribute combinations with no source form.

**None of that is measured today.** The corpus is 100% javac output, so the
decompiler's zero `$AL:` give-ups is a statement about javac and nothing else.
Before the dialect commits to a coverage claim, a second corpus -- Kotlin,
Scala, an obfuscator, hand-assembled classes -- would say where it actually
breaks, and that decides the biggest structural question in the design: whether
the dialect needs a lower tier that expresses raw bytecode and explicit control
flow, or whether a JLS-shaped core is enough. Right now that would be answered
by guesswork.

## A constraint that must hold

**`alliin.recompiler` keeps its Java front end.** `roundtrip.sh` builds its
reference from the JDK's *original Java sources*, with `javar`, so a `javar`
that cannot parse Java destroys the coverage measure. The dialect is therefore
an **additional front end producing `JCTree`**, with `Enter`, `Attr`, `Flow`,
`Lower` and `Gen` inherited unchanged -- which also means JLS-conformant code
generation is inherited rather than rewritten.

## The increment plan

1. A rendering preference beside `indent-string`, defaulting to today's Java, so
   the dialect can be developed without moving the measures.
2. One canonicalisation per commit, each deleting a heuristic, each verified by
   `make test` at 2041/0/0 and `make corpus` flat. The 19 are the work list.
3. A second corpus, to turn the coverage claim into a measurement.
4. A dialect parser producing `JCTree`, alongside the Java one.
5. A typed and resolved dialect, so most of `Attr` is bypassed rather than
   reproduced.

## Decisions

Answered 2026-08-31. Four decisions, and three of them move work between phases.

**Canonicalisation first, s-expressions later.** The motivation for the second
step is that code becomes data and precedence becomes explicit. Nothing in the
canonicalisation work is wasted by it: every one of the 19 dies to
canonicalisation regardless of surface syntax, and a canonical tree is what makes
the s-expression rendering a re-print rather than a rewrite.

**A lower asm tier, where equal representations mean equal class files.** This is
the strongest of the four, and it settles the coverage question by construction:
anything the upper tier cannot express falls to asm rather than failing, so the
`$AL:` give-up marker stops being a failure mode and becomes a tier boundary.

Two consequences worth stating before it is built.

*It subsumes the byte-identity front.* A faithful asm tier has to pin what javac
otherwise chooses: constant-pool order and `StackMapTable`. That is exactly the
open front -- `roundtrip.sh` reports 9862 of 9862 inverted and **371 differing
bytewise**, and `doc/FRONT.md` attributes nearly all of it to pool ordering and
frames. The Java tier can never close that, because javac owns the pool order.
The asm tier closes it by definition, for whatever is rendered there.

*It needs a second number, or the headline measure stops meaning anything.*
Today "9862 of 9862 inverted" says the decompiler recovered structured source.
With an asm tier a class can round-trip perfectly while being entirely asm --
100% correct and 0% useful. **Measure lift**: what fraction of the corpus is
expressed above the asm tier, per class and per method. Without it the asm tier
is a way to make every number green by giving up.

**A module is a single document**, the way a Clojure namespace is one file whose
defined functions each become a class.

*This ends phase one.* Java requires a public class to live in a file of its own
name, so one document per module is not legal Java and needs the dialect front
end. It is a phase-two item and cannot be batched with the canonicalisations.

*It coarsens `iterate.sh`.* `differing_java` is a count of files, and two files
per round is not a diff. The dialect wants per-form addressing -- a stable
identity for each top-level definition -- so the round-trip can still say *which*
definition drifted. Worth designing in from the start rather than retrofitting.

*It has a latent dependency in the corpus scripts.* `roundtrip.sh` substitutes
individual files that fail to compile, and `sweep.sh` stages file by file. Both
are inert today (`substituted 0 of 4156 files`), but both assume file
granularity, and only for our own modules does that assumption break -- the
corpus stays Java, file per class.

**Identity by slot and version; readability is a separate optional pass.** A name
Java destroyed gets a mechanical name, and any renaming for a human reader is a
presentation transform layered on top, never part of the representation.

*This is the largest single simplification available.* `VarDefinitionHelper` is
8800 lines, the biggest file in the decompiler, and much of it decides what to
call things and where to declare them. It also deletes the feedback path that
caused the last self-hosting defect: the decompiler read a `var12` out of the
`LocalVariableTable` that a previous round had put there, and renamed to avoid
its own name. Mechanical identity has no such path.

*It converges `rt` and `rtg` on the naming axis.* Today the two corpora differ
partly because one has `LocalVariableTable` names and the other does not. Under
mechanical identity both produce the same names, and the pair stops being a
controlled experiment about naming and stays one only about types.

*But the original names must be kept as metadata, not discarded.* The asm tier's
promise -- equal representations, equal class files -- includes the
`LocalVariableTable`. A `-g` class whose locals were called `app` and `attributeEnum`
must recompile with those names, so the dialect carries them as annotation on
the definition while identity stays slot and version. That also gives the
presentation pass exactly what it needs, rather than making it guess.

*It answers two questions in `doc/CANON.md` that were still open.* Fully
qualified type names with no imports, and always `this.`, follow directly from
"the representation is explicit and readability is a separate pass". Both are
confirmed rather than open.

## The diamond is not recorded (2026-09-01)

**`new Foo<>(...)` and `new Foo<Bar>(...)` compile to the same instructions**, so
which one the source wrote is an `IDENTICAL` probe in the sense this document
uses: the decompiler has to invent an answer. Two measurements make it concrete
rather than theoretical.

Two firings of a candidate rule carried **byte-identical evidence** -- no
constructor arguments, one formal type parameter, a wildcard target, an empty
`genericsMap` -- and the JDK spells them oppositely:
`jdk.javadoc/DocFinder:125` is `private static final Result<?> SKIP = new
Skipped<>();` while `jdk.internal.opt/OptionParser:262` is `recognize(new
NonOptionArgumentSpec<String>())`. And within a single file,
`com/sun/tools/javac/parser/JavacParser` writes `new ListBuffer<>()` **38 times**
and `new ListBuffer<JCTree>()` **6 times**, in the same argument position.

A rule that emits the diamond wherever inference succeeded therefore scores
**33 right against 23 wrong** over `rtg`'s 4156 files -- a coin, not a rule. The
canonical dialect answers this by not having two forms; until then the only
honest rules here are narrow ones keyed on evidence that is really present. The
one that landed, `wildcardPinOnly`, fires 4 times in 10423 classes, because it
requires every pin on the constructor's formals to have arrived through a
*wildcard* over a formal rather than a bare one.

## A type witness and an explicit lambda parameter type are the same program (2026-09-02)

**Measured, not assumed.** Rewriting `jdk.jpackage`'s originals to drop the
explicit lambda parameter type and add a witness instead compiles to
**byte-identical class files**:

    ApplicationBuilder.<LauncherShortcutStartupDirectory, LinuxLauncher>normalizeLauncherProperty(...)
    buildApplicationBuilder().<LinuxLauncher>create(options, ...)

against the originals' `(LinuxLauncher launcher) -> ...`. So this is an
`IDENTICAL` pair in the sense used here, and the decompiler may choose either
spelling. That is what makes the lambda-parameter-type ambiguity *survivable*
rather than fatal: which lambda carried the type is unrecoverable, but the fact
it pinned -- the type variable's value -- is in the metafactory's
`instantiatedMethodType` and can be spelled at the call instead.

The JLS fact underneath, and the reason the witness is *needed* at exactly these
sites: an implicitly-typed lambda's body constraints are deferred until the
inference variables in its own parameter types are resolved, so **a variable in
a lambda's parameter position is never pinned by that lambda's body** and javac
falls back to the declared bound. `Predicate<U>`, `Function<U, ...>` and
`BiFunction<U, T, U>` all do that to `U`.

**The unnamed lambda parameter `_` (JEP 456) is not reproduced**, and it costs
byte identity: `pkg.ifPresent(_ -> ...)` comes back as a named variable, which
adds a `LocalVariableTable` entry and two constant-pool entries. Isolated by
substitution -- putting `_` back makes the literal `cmp` identical.

## Byte identity is not reachable for Clojure, and javap-normalised is (2026-09-02)

`cljround.sh`'s control establishes the floor: the `.clj` shipped in
`clojure.jar` recompiles to **117 of 117 byte-identical** classes over the four
namespaces under test. Decompiled output cannot reach that, and the reason is
structural rather than a quality gap: **`LineNumberTable` is a function of the
source's line and column layout**, so byte identity would require reproducing
comments, docstrings and whitespace — none of which is in the class file. The
measure that means something for this language is the javap-normalised one,
which is what the harness reports as "% inverted".

Two further Clojure ambiguities, both measured rather than assumed:

- **`defmacro` against `defn`** compile to the identical shape, an
  `AFunction`/`RestFn` subclass with `invokeStatic` arities. The `:macro` flag
  is in the Var's metadata, written by `__init`, not in the fn class. The
  emitter recovers 126 extras over 25 namespaces — 98 `defmacro`, 8 `definline`,
  8 nested `defn` — and cannot tell them from functions.
- **`-` against `_` in an identifier.** `munge` maps `-` to `_` and nothing
  distinguishes them; Clojure's own `demunge` has the same ambiguity and maps
  back unconditionally, which would rewrite `(fn [_] ...)` into `(fn [-] ...)`.
  Local names are therefore left munged deliberately — a local's spelling
  reaches no class file. Top-level names are disambiguated against `__init`'s
  constant pool, which does carry them.

Neither is a limit of the class file in the way the Java IDENTICAL probes are:
**the metadata is recoverable, it is simply in `__init` rather than in the code
class**, and reading it means decoding a Clojure map out of `<clinit>`.
