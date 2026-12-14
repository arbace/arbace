# alliin

**Three modules: a Java decompiler, the compiler that inverts it, and a
Cloiure compiler and runtime.** `alliin.decompiler` reads `.class` files and
reconstructs source -- `.java` for javac's output, `.clj` for Cloiure's;
`alliin.recompiler` compiles the Java back into `.class` files;
`alliin.cloiure` compiles and runs the Cloiure. The first is a reduced
derivative of Vineflower, 281 `.java` files under
`src/alliin.decompiler/share/classes/`; the second is the JDK's own
`jdk.compiler` with `java.compiler` vendored into it, copied from
`/root/jdk26slim` on 2026-08-31 and now 472 `.java` files; the third is
Clojure 1.13.0, adopted on 2026-09-02 and rebranded **Cloiure** on
2026-09-03, 183 `.java` and 45 `.clj` files.
No test suite in the usual sense. **The two Java modules carry no resources**
-- javac's `.properties` bundles come from the JDK's `gensrc` already compiled
into `ListResourceBundle` classes, so diagnostics localize with nothing but
`.class` files in the module. `alliin.cloiure` has one,
`cloiure/version.properties`, which is why its `module-info` says `opens
cloiure;` rather than only exporting it: `core.clj` reads that file through
`RT.baseLoader()`, and a resource in a named module's package needs `opens`.
Entry points are `decompiler.main.decompiler.ConsoleDecompiler`,
`recompiler.javac.Main` and `cloiure.main`.

**All three require `java.base` and nothing else**, as of 2026-09-02. What each
had to give up to get there is in "Runtime dependencies" below.

The project is **alliin** and so is every module's prefix. The runtime image's
launchers are `bin/javad`, `bin/javar` and `bin/cloiure`. Alliin is
the odorless precursor garlic keeps in its cells and alliinase cuts into the
smell -- a compound and the enzyme that inverts it, which is the shape of the
thing being built here. The upstream names were retired on 2026-08-31:
`Fernflower` is `Alliin`, `IFernflowerPreferences` and `IFernflowerLogger` are
`IAlliinPreferences` and `IAlliinLogger`, the `$AL:` output marker was `$VF:`,
and `ALLIIN_TRACE` was `VF_TRACE`. The module was `jdk.decompiler` and the
launcher `bin/alliin` until later the same day. **Clojure became Cloiure on
2026-09-03** -- j to i, everywhere: the module `alliin.cloiure`, the packages
`cloiure`, `cloiure.lang`, `cloiure.asm` and `cloiure.java.api`, the launcher
`bin/cloiure`, `make/conf/cloiure-build`, and the banner `Cloiure
1.13.0-alliin`. It is not a Clojure any more and it should not claim to be one:
`9d524ebf` broke `gensym`'s uniqueness contract deliberately, so two top-level
forms in one file can each mint `G__1`, and a module *exporting* `clojure.lang`
while being a different program is the collision the recompiler rename already
fixed once. The file extension stays `.clj` and the corpora stay `clj*`,
because those name upstream's artifacts. **The decompiler reads both prefixes**
-- `CloiureNames.canon` rewrites a leading `clojure/`, `clojure.` or
`Lclojure/` to `cloiure` for matching, and every site that *emits* a runtime
name carries the prefix its input used -- which is what keeps `cljround.sh` and
`sweep.sh cljaot` measuring upstream's `clojure.jar` unchanged. **The emit side
is the half a blanket rename gets wrong**: `:refer-clojure` is an `ns` clause
keyword, it has neither a `/` nor a `.` in it, and renaming it to
`:refer-cloiure` broke two of `cljround.sh`'s four namespaces while both
baselines still read `0 newly differ`, because a namespace that fails to compile
takes its classes out of the comparison. `CloiureNames.dialect` decides it from
the loading class's own name. `grep -on '"[^"]*cloiure[^"]*"'` over
`main/cloiure/` is the audit that finds all of them. `LICENSE` keeps the attribution
the rename does not touch, in the "Attribution and third-party licences" half
that used to be a separate `NOTICE`, and `doc/` keeps every "original Vineflower
behaviour" where it stands, because those name what upstream did.

**They are named modules and they are built and laid out the way the JDK builds
and lays out its own.** Sources live at `src/<module>/share/classes/`, one
`javac` over a `--module-source-path` produces **exploded modules** under
`build/modules/`, and `jlink` turns those into a runtime image with three
launchers. **There is no jar**, and nothing here needs one: `ConsoleDecompiler`
reads an exploded module directory as readily as it read the jar, which is what
lets the round-trip survive the change.

`alliin.decompiler` is javac's `jdk.compiler` in shape and not in prefix, and
**the prefix is the deliberate part**. The platform's own split is
`java.compiler` for the *specified* API -- `javax.tools` and `javax.lang.model`
-- against `jdk.compiler` for javac's implementation of it, and both namespaces
are the platform's: `java.*` for what the Java SE Platform Specification
defines, `jdk.*` for the JDK's own modules. This is neither, so it carries the
project's name rather than borrowing one. Nothing enforces that either way -- a
module named `java.decompiler` compiles and runs from the module path, tested --
so the constraint is design, not tooling, and the specification half of the pair
would be a second `alliin.*` module rather than a carve-out of this one. See
"Toward a specified API" below for what it would cost.

The decompiler's declaration is seven lines and requires nothing but
`java.base`. It used to carry two clauses that existed only for **external**
plugin loading:
`requires jdk.zipfs`, which resolved the `FileSystems.newFileSystem` provider
`JarPluginLoader` reached reflectively, and `uses decompiler.api.plugin.Plugin`
for `ServicePluginSource`'s `ServiceLoader`. **Loadable plugins were removed on
2026-09-02**: the project targets Java and Cloiure only, Cloiure is built in
rather than discovered, and nothing ever shipped a plugin. `FileSystems
.newFileSystem` appeared nowhere else -- jars are read through
`java.util.zip.ZipFile` and the runtime image through `jrt:/`, both in
`java.base` -- so the module dependency went with the 131 lines. Five packages
are exported, the API surface and the entry point; `main`, `struct`, `code`, `modules` and `util` are encapsulated, so
nothing outside can reach `ClassWriter` or `VarDefinitionHelper` any more.
Everything here runs the module directly -- `java -p build/modules -m
alliin.decompiler/...` -- and the classpath still works unchanged for anything that
wants it.

**This file is the working contract**: the invariants, how to measure, what
counts as evidence, and how to write it down. It is what a session should be
able to hold in context. Everything else lives under `doc/` and is read on
demand -- see "The rest of the record" below. Read the part that covers a
cluster before attacking it, and append as fixes land.

## The round-trip property

**The class files are the ground truth on both sides, and the source between
them is not.** A round decompiles the exploded modules with `alliin.decompiler`
and compiles the result with the previous round's `alliin.recompiler`, then
compares class files and sources bytewise. Round N's compiler builds round N+1,
so this is a fixpoint of the *pair*. That is what lets the language drift:
nothing here requires the source to be the platform's Java, only that the two
agree on it and that the class files come back unchanged.

**The two Java modules are at that fixpoint.** A round reports `total=2155
differing_class=0 differing_java=0` -- 2155 class files and 753 sources,
bytewise, both `module-info` among them, each module declaration coming back
character for character including its blank-line grouping. **The pair is
self-hosting**: `alliin.decompiler` reproduces its own 445 classes and 281
sources, `alliin.recompiler` its own 1710 and 472, and the compiler that builds
round N+1 is the one round N produced.

**`alliin.cloiure` is in the round and its two halves are in very different
places.** `iterate.sh` reports it on its own lines and keeps it out of `total=`,
because the halves fail differently and averaging them would hide both:

```
RESULT round 1 alliin.cloiure java half: class=812 differing=0  source=183 differing=0

RESULT round 1 alliin.cloiure clj half: class=2718 differing=0  source=45 differing=45
```

**The Java half converged on 2026-09-02, 396 -> 89 -> 1 -> 0.** The last class
was a period-2 oscillation in `Compiler.compile`'s for-update placement, whose
two states compiled to identical instructions; it is fixed, and the cause was a
bytecode misattribution behind a `finally` handler rather than the scope rule
itself. `cloiure/asm` converged in one adoption and stayed. **The clj half
started compiling on 2026-09-03 and the AOT ran to the end on 2026-09-04**, so
the round now reports the whole of it: `class=2718 differing=0`, from
`class=0` on the morning of 2026-09-03, `class=2648 differing=2344` on that
evening, 2142 on the morning of 2026-09-04, 1487 once `writeBootstrap`
placed `core.clj` and 1231 before the syntax quote landed.
2718 against the 2734 round 0 built is **16** classes the reference has under
a name the round does not and **0** the other way, from 90 and 78 before a
sub-file learned to open with `in-ns` rather than `ns`. All 16 are
`core$eval5NN`, which `definline` creates by calling `eval` while the macro
expands and which no class file records. The 2 round-only classes,
`core$assert_valid_fdecl$fn__3` and `$fn__4`, were the extra `#()` classes our
forward-declaration stub minted and went with the `defn` shape on 2026-09-06.

**The front is closed: `class=2718 differing=0` as of 2026-09-14.** How it
got there -- every tier partition, census and refusal from 404 down -- is in
`doc/CLJ-FRONT.md`, kept because the reasoning is worth more than the numbers
were, and any count of a "front" left below is history too. What closed the
last of it is in `doc/tables/2026-09-14-coreinit-closed.md`, and the frame that
made the final dozen reachable is stated once here, because it overturned eleven
write-offs in two days: **the round-trip compares class files, so it wants a
preimage -- any text that compiles to the reference bytes -- and never the text
the author wrote.** Every write-off on this front had been taken against the
harder question, "can we recover what the source said". Ask the easier one
instead, and a constant's spelling, a consumed gensym id, a column, even a
`#_`-discarded form become things the emitter may *choose* rather than recover.
The second rule beside it: **a refused rule shape is not a refused class** --
each of the last eight closures keyed on something the class file records at a
handful of sites, after a general version had been measured as costing classes.

**A defect documented with its mechanism is worth more than a defect fixed
speculatively, and the live-read family is the demonstration.** When the family
was found only `unbound` was fixed and the other four were recorded as *latent
defects with no known symptom rather than dead paths*, which kept that gate
attributable. `seconds` then produced a symptom -- `hits()`'s third branch pairs
each recorded line with a spot when a key occurs several times and **never ran,
because `rekey` writes `CloiureBody.seconds()` live while `hits()` reads the
`Top`/`Def` snapshot** -- and the diagnosis cost **one print**, the fix being a
known change rather than a designed one: `84 -> 81`, three classes sharing the
byte-identical text `(and (:at params) (:colon params))`. `spans()`, `rows()`
and `pinned()` stay documented and unfixed on the same terms.

**A map that a clearing call empties and that later code reads live is a defect
waiting for a symptom.** `CloiureBody.clearSplits()` empties `SPLITS`, `MERGES`,
`UNBOUND`, `SPANS` and `ROWS`; `splits` and `merges` are handed to
`CloiureSugar` **as arguments** and are safe by construction, while `unbound()`,
`spans()` and `rows()` are read **live** off the thread-local from inside the
sugar, one site each -- as are `seconds()` (4 sites) and `pinned()` (2) against
`clearPlacements()`. Only `unbound` has produced a symptom so far, and it cost a
destructuring name: `core.clj:7255`'s `snapshot` came back `_` because the map
was emptied between the `fold` that filled it and the sugar that read it. **A
map that outlives the body cannot substitute** -- `vec__1 5` is written by eight
bodies of `core.clj`, so a global copy collapses the key by its own conflict
rule and measures inert. `Top` and `Def` snapshot it now; the other four are
still live reads.

**When a trace does not name the decision, add the print that does -- do not
interpolate between the trace and the code.** Over this stretch the instrument
was *extended* five times and answered in one per-unit run each; it was
*interpolated from* three times and cost two full measurements each. The
sharpest instance is one class: a trace naming the statement list led to two
inert offset guesses, and a print at the same function's callers -- which
`ifCore` branch takes that list -- named the site immediately, taking
`core$destmap_STAR_` from **806 javap lines to 18**, none of them an
instruction. And `StartEndPair.end` is the last byte for some statement kinds
and one past it for others, so an offset rule that works on one shape can be
off by one on another for no reason visible in the source.

**Print the bytes before deriving an offset from them.** The stack trace finds
the caller; it does not find the shape. Three offsets were guessed for the value
an unread binding reads -- the arm's start, the byte before the `pop`, the
instruction ending at the `pop` -- and all three gave `slot < 0`, three builds
and three unit decompiles. One `javap` window ended it: `303: aload_2  304:
aconst_null  305: astore_2  306: pop`, the clearing triple `clearedRead` already
matches, read from the other end. That is the eight-anchor lesson in miniature
and it was paid twice.

**When four anchors have been guessed, stop guessing and print a stack trace.**
The popped-binding site had cost four full measurements, all inert at radius 0;
`new Throwable(…).printStackTrace()` inside `discarded(String)`, filtered to one
form, over a single per-unit decompile named it in two minutes:
`discarded <- bind <- bind <- ifCore`. **`bind`'s `(do value rest)` for a merge
variable nothing reads is the same construct `poppedBinds()` names** -- the
unread `let` binding `LetExpr.doEmit` compiles to a `pop` with a row and no
store -- so `bind` now emits `(let [name value] rest)` with the value
*undiscarded*, `91 -> 90`.

**The comparison is `cmp` and it stays `cmp`, which was reopened and settled on
2026-09-02.** Semantic equivalence is the weaker measure the *corpus* front uses
deliberately -- `roundtrip.sh` normalises pool indices away and reports 100.00%
where literal `cmp` reports 96.32% -- and keeping both numbers side by side is
the point. The round-trip gate is different for three reasons. It is at 0, so
relaxing it buys nothing and gives up the one property that makes it
trustworthy: `differing_class=0` is a one-bit verdict with no code in it, where
any normaliser is code that can be wrong, which is what `doc/INSTRUMENTS.md`
catalogues and why `equiv.py` needed `audit.py` written to check its clearances.
It is a *composition* rather than a single check -- round N's compiler builds
round N+1, so each step being merely equivalent lets the sequence wander while
every step stays legal. And pool order is evidence: it follows the order the
emitted source mentions each class, which is exactly why `nameFoldedConstants`
had to be sorted before it could be a fixpoint at all, so normalising it away
hides a live signal.

Consequences worth internalizing before editing:

- Hand edits get normalized on the next round-trip. Formatting, comments and
  naming that the decompiler does not reproduce will simply be rewritten.
- Comments do not survive at all. Don't add them to the sources; explain in
  the commit message instead.
- An edit is only really "done" once the round-trip drift is no worse than it
  was. If it moves, either the edit is unreproducible formatting, or it changed
  decompiler behavior — the diff tells you which.
- Both sides are yours now. A source shape the decompiler cannot reproduce can
  be fixed in the decompiler *or* accommodated in the recompiler, and the
  second is a real option for the first time.

## Idempotence

**A self-hosting pair needs every rendering rule to be a fixpoint, and that is a
stronger demand than accuracy.** These rules reconstruct source shape from debug
information. When the decompiler's own output is compiled and decompiled again,
that debug information encodes the *previous* rendering choice, so a rule whose
evidence its own output can perturb will oscillate no matter how often it is
right. Three such rules surfaced when javac was imported, and all three are
fixed. **Two of the three fixes also made the output more correct**, which is
the pattern to expect: a rule that cannot be a fixpoint is usually a rule that
is reading its evidence slightly wrong.

The instrument that made all three affordable is `-only=<pattern>`, or better, a
directory holding one class with the module passed as `-e=`: **one class
decompiles in 3 seconds against three minutes for the module**, and the whole
method was to reproduce the flip on one class, instrument the decision, and
compare the two states side by side.

**Fixed: the owner list was walked in constant-pool order.**
`nameFoldedConstants` names one folded constant per candidate owner class,
first come first served, and the fallback arm at the `base = -1L` call has no
positional evidence at all -- it names the first match anywhere in the class and
breaks. Whichever owner came first in the list therefore got first pick, and
the list followed pool order, which javac sets from the order the emitted source
mentions each class. `Gen.zero(int)` was the visible case: `Flags.PRIVATE` and
`CRTFlags.CRT_BLOCK` are both `2`, `PROTECTED` and `CRT_ASSIGNMENT` both `4`, and
the pair swapped every round as `#1` and `#5` in the pool traded places.
`Collections.sort(owners)` makes the walk a function of the class's content
rather than its pool layout. Measured before and after on the module against
javac's real sources: **304 namings, 285 right, 19 wrong, 93.8%, unchanged** --
the sort costs nothing and buys determinism. The fallback arm itself is 75 right
against 6 wrong, so removing it would have traded 75 correct namings for 6 wrong
ones; it is not the problem and should be left alone.

**Fixed: the for-update placement (`comp/Attr`, `comp/Check`).**
`MergeHelper.scopeCoversUpdate` rejects making the last body statement the
for-step when a variable declared in the loop is still in scope at the update,
which is right. Its last bound was `entry.getEnd() <= tail`, and that is one
bound too loose: javac ends a body-declared variable's scope *inside* the loop
when the update is the for-step (`app[49,84]`, `tail=86`) and runs it to the
very end of the loop when the update is an ordinary body statement
(`app[49,87]`). `== tail` is the body-form signature; `<= tail` caught both.
Now `for (int i = 0; i < arr.values.length; i++)` comes back, which is javac's
own `for (int i=0; i<arr.values.length; ++i)`, and it is a fixpoint from either
starting shape.

**Two dead ends here, and they cost the most of anything in this cluster.**
`scopeEndsAtUpdate` reads the same `LocalVariableTable` scope and looks like the
whole answer; instrumented it returns **false in both states** and is not the
deciding rule. Widening it to `> start` regressed `comp/Flow` and moved `Check`
not at all. And *inverting* `scopeCoversUpdate` to `entry.getEnd() > tail`
rather than tightening it blew the radius from 41 classes to 211 and was wrong
against ground truth: `IntHashTable.lookup` is
`for (int i = hash1 & mask;; i = (i + hash2) & mask)` in javac's own source and
became a `while (true)`, and `Types` line 513 is a genuine `while` with two
updates and became a `for`. **Check a loop change against javac's real source
before believing the round-trip number** -- the radius is the first signal that
a loop rule went wide.

**Fixed: a generated name colliding with its own previous self
(`jvm/ClassReader`, `comp/LambdaToMethod`).** The decompiler hoists a `return`
out of a `try`/`finally` and invents a variable javac has no counterpart for,
named `"var" + index` from its index. `VarProcessor.setDebugVarNames`
disambiguates repeated names by appending an occurrence counter -- that is where
the digit in `var12` -> `var121` and `var20` -> `var201` came from, not from
`getFreeName`, which appends `x`. The temp has no `LocalVariableTable` entry of
its own (`lvt=null`, and `mapOriginalVarIndices` has no key for it), so it
cannot recognise that the `var12` it is colliding with **is its own name from
the previous round**, read back out of the table. Skipping the counter when the
colliding name is one the debug table supplied settles it: the name a previous
round emitted is by construction a name that compiled, so keeping it is safe.

## Generated class names

**A generated Cloiure class is named from its position among its siblings, not
from a global counter, since 2026-09-02.** `cloiure/set$difference$fn__9494` is
`cloiure/set$difference$fn__1`. `Compiler.genName(basename, stem)` keeps a
`HashMap` of counters on the new dynamic `GEN_NAMES` var, keyed by the enclosing
class-name prefix and the munged stem, and hands out 1, 2, 3 within that scope;
the four sites that name a class -- `FnExpr.parse`'s three branches and
`ReifyParser`'s -- all go through it. The shape is unchanged, `stem + "__" +
digits`, which is why the decompiler needed no change to read it and still reads
upstream's `fn__9494` unaltered.

**The var is bound by `compile` and by `load`, inheriting the map when one is
already bound**, which is the part that has to be right: `cloiure.core` is six
files loaded `in-ns cloiure.core`, so a per-file map would give `core.clj` and
`core_print.clj` each a `cloiure/core$fn__1` and AOT would write one over the
other. Inherited, `cloiure/core$fn__` runs 1 to 88 with no gap. A form evaluated
with neither on the stack -- a repl form -- has no position to be a function of
and falls back to `RT.nextID()`, as does `Compiler.eval`'s `"eval" + nextID()`
wrapper, which AOT never reaches: `compile1` analyses the form directly, and the
2734 AOT classes contain no `$eval` class.

**What it buys, measured on one added top-level `defn` in `cloiure/set.clj`.**
Under the counter, 619 of 2734 AOT classes were renamed across 31 namespaces --
every namespace compiled after `cloiure.set`. Under `genName`, 42, and every one
of the 42 is renamed by an auto-gensym in its own *stem* (`G__9780`, `iter__8793`)
rather than by the scheme. Swapping two pairs of namespaces in `CLJ_NAMESPACES`
renames 0. Two from-scratch builds are byte-identical.

**Gensym is structural too, as of 2026-09-03, and the floor is gone.**
`cloiure.core/gensym` is named from **its position within the top-level form
being loaded or compiled**, the reader's `x#` and `p1__N#` from their position
within the **compilation unit** -- a syntax-quote name is baked into a macro
body and re-used at every later expansion, so form scope would break the
auto-gensym contract at 20 stems where the unit scope breaks it at 5, all five
read by hand and none reachable. The `__auto__` LVT suffix is a per-emitted-class
counter keyed on the local's name, which is what its uniqueness requirement
actually is. **A form with no source path behind it -- `load-string`, `eval`, a
repl form -- still gets `RT.nextID()`**, the same argument that leaves the
`"eval" + nextID()` wrapper alone: there is no form tree to be a position in.

One added top-level `defn` in `cloiure/set.clj` now renames **0** of 2734 AOT
classes and leaves **30** of 3546 byte-differing, all 30 inside `cloiure/set`,
29 of them pure `LineNumberTable`. The same form in `cloiure/core.clj` renames 0
and leaves 470, all inside `cloiure/core`. Swapping namespaces in
`CLJ_NAMESPACES` leaves all 5700 classes byte-identical.

**It costs one contract break, and it is worth knowing before writing Cloiure
here.** It is also why this is no longer a Clojure and no longer claims the
name. Within a file being loaded or compiled, two *different top-level forms*
can each mint `G__1`: `(def a (gensym))` and `(def b (gensym))` as two forms of
one file give `a = b`. Within one form they never collide, and at a repl or
through `load-string` the counter still applies. Per-unit scope would keep
uniqueness and re-create the disease exactly -- a form added at the top of
`set.clj` would renumber every `vec__` below it.

`constantsID` was deleted at both sites. It names nothing -- `constantsID()` has
no caller and `getConstants` is referenced by 0 emitted classes -- but it ticked
`RT.nextID()` once per `ObjExpr`, which made the counter a function of the whole
build and renamed all 16 `$eval` classes on a `core.clj` perturbation. Removing
it took that to 0, so **`c279736e`'s note that AOT never reaches the eval
wrapper was wrong**: there are 16 `$eval` classes in the 2734.

## Build

```bash
make                   # the three exploded modules in build/modules
make images            # and a jlink runtime image in build/image
make test              # the two round-trips, iterate.sh and cljround.sh
make corpus            # the same, plus the four corpus sweeps and roundtrip.sh
make clean
```

The root `Makefile` delegates into `make/make.sh`, the way the JDK's does.

**`make.sh` is two stages.** The first is one `javac` over all three modules:

```bash
javac -g --module-version 0.1 $ADD_EXPORTS --module-source-path 'src/*/share/classes' -d build/modules -m alliin.decompiler,alliin.recompiler,alliin.cloiure
```

The `--module-source-path` pattern is the JDK's own, so the second and third
modules cost that line only their names in `-m` -- which is the point of
adopting the layout rather than approximating it. `-d build/modules` is the
exploded-module root, so `module-info.class` lands at
`build/modules/<module>/module-info.class` with the packages beside it.

The second stage AOT-compiles Cloiure with `cloiure.lang.Compile` over
`CLJ_NAMESPACES` from `make/conf/cloiure-build`, direct-linking on and
`CLJ_HASHFLAGS` (`-XX:hashCode=2`) for a constant identity hash. **The
namespace order named every generated class until 2026-09-02**, because
`RT.nextID()` is a global counter; `Compiler.genName` names a generated class
from its position among its siblings instead, so the order is free -- see
"Generated class names" below. And **the class list stage one produced is
written to `build/alliin.cloiure.stage1`**, because it is the only thing that tells the
two halves of `alliin.cloiure` apart afterwards: `iterate.sh` needs a Cloiure
runtime with no AOT classes in it, or `RT.load` prefers the class it finds to
the `.clj` beside it, compiles nothing, and reports success.
`cloiure/version.properties` is copied in the same stage -- javac does not copy
resources, and `cloiure.core` reads it at load time for `*cloiure-version*`.

**`make.sh` is the bootstrap and it compiles with the `javac` on `PATH`, not
with `alliin.recompiler`.** It has to: the recompiler does not exist until it
has been built once. `iterate.sh` is where the loop closes, compiling round N+1
with round N's own recompiler. The two agree today -- `javar` reproduces
`javac` bytewise on all 435 classes of `alliin.decompiler`, which is what made
the substitution safe -- and they will stop agreeing the moment the dialect
moves, at which point `make.sh` is the thing that has to change.

**`$ADD_EXPORTS` is four `--add-exports` and it is not optional.** javac reaches
into `jdk.internal.javac`, `jdk.internal.misc`, `jdk.internal.module` and
`sun.reflect.annotation`, and `java.base` exports each of them to `jdk.compiler`
**by name**. It was five until `--release` went on 2026-09-02:
`jdk.internal.jmod` existed only for `JmodFile.checkMagic`, and removing it
produced byte-identical classes, which is what dropping an unused access grant
should cost. `jdk.internal.javac` now has two users rather than one -- the ten
`*Preview` visitors of the vendored `recompiler.lang.model` carry
`@PreviewFeature`. This module is not `jdk.compiler`, so the
grant has to be made on the command line: at compile time, at run time, and
baked into the image with `jlink --add-options`. The list lives in
`make/conf/module-exports` the way the version lives in
`make/conf/version-numbers`, and `make.sh` and `iterate.sh` both source it, so
there is one copy. **Never list the sources by hand**: `module-info.java`
sits above the package root, so a `find ... -name '*.java'` misses it, and a
build that omits it compiles, runs and silently produces an *unnamed* module
that only the file count would catch.

**`--module-version` is a second way to build the wrong `module-info.class`, and
it is quieter than the first.** The version lives in `make/conf/version-numbers`
the way the JDK keeps its own, and both `make.sh` and `iterate.sh` source that
file and pass it, because it is stamped into the module descriptor and Java has
no source syntax for it: a build made without the flag, or with a different
value, produces a `module-info.class` that differs bytewise from the
round-trip's and reports as drift with nothing in the sources to explain it.
`java -p build/modules --describe-module alliin.decompiler` prints
`alliin.decompiler@0.1` when it is right, and the other two the same.

That descriptor is where `ConsoleDecompiler.version()` reads the banner from,
falling back to `getImplementationVersion()` and then to `<UNK>`. So the module
path and the jlink image print `=== alliin 0.1 ===` and the **classpath prints
`<UNK>`** -- an unnamed module has no descriptor and there is no manifest to
carry one, which is the honest answer rather than a bug.

**`javar` names itself from its entry point, not from the descriptor, and the
two numbers mean different things.** `recompiler.javac.Main` constructs the
compiler with an `ownName` of `javar`, which is what `--version`, `--help`,
`Usage:` and the `javar: error:` prefix all print. The number beside it is
javac's own -- `javar 26.0.2.1-internal`, from
`recompiler/javac/resources/version` -- and it is kept deliberately, because it
records which javac this was forked from, which the module version `0.1` does
not. Revisit that once the dialect has actually diverged. The
`java.util.spi.ToolProvider` service name stays `javac`, because that is the
identity `ToolProvider.findFirst("javac")` looks up and it is a service contract
rather than a command name -- and `java.util.spi.ToolProvider` is in
`java.base`, so it still works. **`javax.tools.Tool` is a different matter since
`java.compiler` was vendored**: the module provides
`recompiler.tools.JavaCompiler`, not the platform's, so
`javax.tools.ToolProvider.getSystemJavaCompiler()` will never find it. It has
stopped being discoverable as a platform tool, deliberately.

`cloiure` prints `Cloiure 1.13.0-alliin`, from
`src/alliin.cloiure/share/classes/cloiure/version.properties`.

`--image` runs `jlink` over `build/modules` plus the JDK's `jmods`, producing a
self-contained runtime at `build/image` whose `bin/javad` is the decompiler,
`bin/javar` the Java compiler and `bin/cloiure` the Cloiure compiler and repl.
That is the deployment artifact.

**All three launchers are ELF binaries, not the sh scripts `jlink --launcher`
writes.** `make/launcher/launcher.c` is the Unix half of the JDK's own
`src/java.base/share/native/launcher/main.c`, written against the `JLI_*`
entry points `libjli.so` exports so it needs no JDK private headers -- only
`jni.h`, which the image ships -- and compiled once per tool with the tool's
`-m <module>/<class>` as `JAVA_ARGS`. That is exactly what `bin/javac` is: the
JDK's tool launchers are all the same 15 KB binary as `bin/java` with a
different embedded module and main class. `make.sh` keeps one `$LAUNCHERS`
list, consumed twice -- once as `jlink --launcher` options and once by the `CC`
loop that replaces what jlink wrote -- so adding a tool is one line.

**The three-line script jlink writes is broken in three ways, each verified
before it was replaced.** It cannot pass `-J` to the VM, so `javar -J-Xmx64m`
was `error: invalid flag`. It computes its own directory with
`` DIR=`dirname $0` ``, which follows a symlink rather than its target, so
symlinking it onto `PATH` gave `.../java: not found`. And `$DIR` is unquoted,
so any path containing a space gave `Permission denied`. The binary fixes all
three, adds `@argfile` support, and still honours `JDK_JAVA_OPTIONS`; the
`-Wl,-rpath,$ORIGIN/../lib` is what keeps it relocatable and symlink-safe. It
costs about **6 ms per invocation** less than the script, which is the shell
and its `dirname` subprocess, and is not the reason to do it.

`make.sh` still passes `--launcher` to `jlink`, so if there is no C compiler the
scripts are left exactly where they were and everything works minus those three
behaviours. The build says which it did.

Everything here runs the modules directly:

```bash
java -p build/modules -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler -g -s some.jar out
java $ADD_EXPORTS -p build/modules -m alliin.recompiler/recompiler.javac.Main -d out Some.java
java -p build/modules -m alliin.cloiure/cloiure.main
```

**`javad` takes `-g` and means by it what `javac` means.** With `-g` it
consults `LocalVariableTable`, `LocalVariableTypeTable`, `LineNumberTable` and
`SourceFile`; without it all four are discarded in
`StructMember.readAttributes`, at parse time, so every rule downstream sees
exactly what it would see for a class built `-g:none`. The drop has to be there
and not at the consulting sites: a per-site opt-out leaves some rule reading a
table it should not see. **The default is off**, the way javac emits none of
them without the flag, so the workflow is explicit on both sides -- `javac -g`
and `javad -g` -- and every script under `test/` passes it.

It does **not** make `rt.jar` redundant, and the reason is javac. `-g:vars` is
not attribute-only: `final int numLimbs = 5;` is folded away entirely at
`-g:none` and keeps its slot *and its store* at `-g:vars` -- `locals=5` against
`locals=6`, plus `iconst_5; istore 5`. That is in the `Code` attribute, which no
flag can ignore. `javad` without `-g` on `rtg.jar` reproduces the `rt.jar`
decompile on 4077 of 4156 files and not on 79. Both jars stay; what the flag
adds is a third mode neither gives, the *same* bytecode with no tables, which is
the right control for any rule keyed on the debug tables.

Warnings are expected and there are **7**: 3 removal warnings on
`SFormsConstructor` fields in `alliin.decompiler`, and 4 in `alliin.cloiure` --
`Keyword.throwArity` missing its `@Deprecated`, and `RuntimePermission`,
`SecurityManager` and `ThreadDeath` in `RT.java`. None at all from
`alliin.recompiler`. Errors are not expected.

Everything here uses the JDK on `PATH`, which is a custom **JDK 26** build:
`/usr/lib/jvm/default-jvm` is a symlink to
`/root/jdk26u/build/linux-x86_64-server-release/images/jdk`, so `java`,
`javac`, `jar` and `javap` all resolve to 26.0.2.1-internal and `mkcorpus.sh`
derives `src.zip` from javac's own location. Repointing that one symlink is
the whole of a toolchain change.

## Verify

```bash
make test                    # build, then iterate.sh and cljround.sh
make corpus                  # the same, plus the four sweeps and roundtrip.sh
./test/iterate.sh 0 1        # decompile the modules, rebuild, diff
./test/cljround.sh           # the Clojure emitter's own round-trip
```

**The corpus measures came out of `make test` on 2026-08-31, and it was a change
of goal rather than of cost.** Both of them compile decompiled output with the
`javac` on `PATH` and compare it against a build of the JDK's own sources, so
both ask whether this decompiler reproduces *the platform's* Java. That is no
longer the question. The source between the modules is free to drift into
whatever dialect the modules agree on, and the moment it does, a sweep
failure means
the dialect moved rather than that something broke. `iterate.sh` is the measure
that survives the drift, because it compares class files on both sides.

They are suppressed, not deleted: `make corpus` runs them, the baselines are
still recorded, and they are still the right check for a fix meant to hold for
ordinary Java.

**`sweep.sh` compiles with `alliin.recompiler`**, so what it asks is whether the
decompiled corpus compiles under *this pair's* compiler -- the question that
survives the source drifting into a dialect. `SWEEP_JAVAC=javac` asks the old
question deliberately. Both forms report 0 errors across 0 files today, which
they must, since `equiv.sh` says the two compilers are the same program.

**The corpus jars stay platform-built and `mkcorpus.sh` must keep using the
`javac` on `PATH`**: they are the real-world input being inverted, not something
this project produced. Pointing *them* at `javar` would make the round-trip a
statement about our own output rather than about javac's.

**`roundtrip.sh` compiles with `alliin.recompiler` on `both` sides** -- the
reference build from the original sources and the probe build from the
decompiled ones. Moving only the probe would have made every divergence between
`javar` and the platform's `javac` read as decompiler drift, which is the one
thing this script must not confuse. With both moved it measures
decompile-then-recompile inside the pair, and the corpus jar it starts from is
still platform-built, so what is being inverted is javac's output and not our
own. `SWEEP_JAVAC` overrides both together.

**That put a new staleness hazard in the cache key, and it is the interesting
part.** The reference build is cached, and its key used to carry
`javac -version` -- fine for a compiler that changes about never, worthless for
one this project rebuilds constantly and which always reports the same two
words. So the key now carries a **content hash of `build/modules/alliin.recompiler`**
instead: 1710 class files in under 50 ms, stable across a rebuild that produces
identical classes, and different the moment the compiler really changes.
Without it, a `javar` change would silently leave the previous compiler's
reference build in place and every class would be compared against the wrong
ground truth -- exactly the shape of the measurement traps in
`doc/INSTRUMENTS.md`.

The switch was verified to change nothing it should not: the `javar`-built
`refflat` is **byte-identical** to the `javac`-built one it replaced, same
digest over all 9863 classes.

Expect `differing_class=0 differing_java=0` out of 2155, and the two
`alliin.cloiure` lines described under "The round-trip property".
**And count the reflective call sites on both sides.** `verify.sh` does it
after `iterate.sh`, and it is the one check in the gate that does not depend on
a class being identical to begin with:

```sh
grep -rac 'invokeStaticMethod\|invokeInstanceMethod' --include='*.class' \
    build/modules/alliin.cloiure          # the reference build: 37
grep -rac 'invokeStaticMethod\|invokeInstanceMethod' --include='*.class' \
    build/rounds/1/build/modules/alliin.cloiure   # the round: 37
```

**That total is a sum and two defects cancelled inside it for days.** It read
`37` against `36` while `core$Throwable__GT_map` was *inventing* a reflective
call from a lost `^Throwable` hint and
`core$generate_proxy$abstract_QMARK___1` was *losing* one by writing `(.m x)`
where the source wrote `(. x (m))`; the grep counts `invokeStaticMethod` and
`invokeInstanceMethod` and not `invokeNoArgInstanceMember`, so the first was
invisible to it and the second cost exactly one. **Take it per class.** 31
classes of `build/modules/alliin.cloiure` carry a `Reflector.invoke*` site;
`javap -p -c` each of them, count the three entry points separately, and `diff`
the two lists. On 2026-09-06 that was two lines and both closed, and the total
is `37` on both sides now.

**The generated-class-name count is not a formality, and on 2026-09-05 it was
the only measure that moved.** A loop-hoist guard without its tail clause let
`distinct?` return `true` for a duplicate; `maybe-min-hash` then accepted the
first mask, `case*`'s table came out wrong, and **9 `reify__N` lookup-thunk
classes were never generated**. The AOT was clean, the census 0, the emitted
source complete at 45 files, and `differing=` *fell*. Reference-only class names
going 17 -> 26 is the whole of what saw it. Read that line every round, in both
directions: round-only rising means classes invented, reference-only rising means
classes lost.

**And do not put anything in the emitted text meant to be invisible.**
Delimiting a continuation with two control characters and stripping them before
output cost 14 classes newly differing in `LineNumberTable` only, at sites where
the rule had been *refused* -- the placement machinery reads the rendered text,
so a marker that never reaches the file still moves every line below it.

**A class that already differs absorbs a regression invisibly**, the verdict per
class being one bit, so every count that compares differing against identical is
blind to a defect inside a class that was already differing. On 2026-09-04 a rule
that dropped a box hint sent 7 classes reflective -- `(.write ^java.io.Writer w
c)` on a receiver with `write(int)`, `(String)` and `(char[])` -- while
`differing=` fell by exactly the 12 the rule was expected to close, `cljsubst.sh`
held at 45 of 45 and `behave.sh` held at `val=0`, because all 7 were already
differing. Counting the call sites themselves sees it. The number rising is a
lost type hint; it falling below the reference means a hint was *invented*, which
is the other half of the same defect.

**Read the AOT stop position with them**: `grep -n 'Caused by'
build/rounds/1/build/aot.log | tail -2` names where the clj half stopped, and
since 2026-09-04 it names nothing -- the AOT runs to the end of all 32
namespaces. It is still the first line to read, because it is the only measure
that compiles `cloiure/core.clj` at all: on 2026-09-03 a coercion rewritten into
the name of the var being defined left `unchecked-long` calling itself while the
census, `cljround.sh`, `cljsubst.sh`, `behave.sh` and all four sweeps read
clean. With the AOT closed, `cljsubst.sh` and `behave.sh` reach that file too.
`iterate.sh` decompiles
into `build/rounds/<N>/src/<module>/share/classes`, so a round is a copy of the repository's own
layout and the comparison stays a plain `cmp`. It **appends**
to `.tmp/cdiff.N` and `.tmp/jdiff.N`, so delete them before
trusting the file lists it prints. And build with the
documented `make.sh`. `iterate.sh N M`
chains further rounds (`./test/iterate.sh 1 2`, …), which is only useful when
drift exists and you want to see whether it converges or oscillates. Rounds
write under `build/rounds/`; they are gitignored and safe to delete.

When diffing rounds by hand, note that class files differ for two very
different reasons. Compare `javap -p -c -constants` output to tell them apart:
identical there means only `LineNumberTable` moved (a formatting change),
differing means real bytecode changed. Label names like `label256` are derived
from bytecode offsets and appear in sources only — they never affect class files.

## The corpora

The round-trip only ever feeds the decompiler code it already emits, so it
cannot find a bug in a construct this project does not contain. The corpora are
the counterweight. There are two, and they ask different questions.

**The primary corpus is nine JDK modules, 9862 classes from 4194 sources**,
named in `test/corpus/modules` and built from the `src.zip` beside the JDK on
`PATH`. Those nine are exactly the module set `/root/jdk26slim` builds, and that
is the point rather than a coincidence: the corpus and the source tree this
project was carved from are the same body of code. `alliin.recompiler` came out
of that tree. Keep the two lists equal.

**The Clojure corpus is `/root/clojure`, and it is a classpath corpus rather
than a module one.** Two jars are left of it, and they are the only
Clojure-compiler bytecode in the project that this project did not produce
itself:

| jar | classes | what it is |
| --- | --- | --- |
| `cljaot.jar` | 3362 | the AOT half, lifted verbatim out of `clojure.jar` -- **not javac output**, so there is no Java source to compare against and no `-g` pair to build |
| `cljlib.jar` | 807 | the javac-built `clojure.lang`/`clojure.asm` runtime, never measured: it is the compile classpath and decompile context the AOT half needs |

807 + 3362 is the jar's 4169 classes, a partition with nothing counted twice and
nothing dropped silently.

**`clj.jar`, `cljg.jar` and `cljact.jar` were retired on 2026-09-02, and not at
0.** They were Clojure's own `src/jvm/**.java` plus four `javax.*` API source
jars compiled here as a `-g:none`/`-g:vars` pair -- **ordinary javac output**,
which is the question `rt`/`rtg` already ask on ten times the code. Both
baselines stood at **7 errors**, six files and nine sites between them, and
`doc/CORPUS.md` characterises every one and keeps how the pair was built.
Seven of the nine sites are one fact: the source erased a generic call
deliberately -- a cast to a raw type, a raw `new` -- and the decompiler renders
the erasure away. **None is a two-line fix**, and none was probed far enough to
price one.

**And there is a fourth corpus, `alliin-all`: the three modules this project
builds.**
It is a classpath corpus too, **5690 classes** flat from `build/modules` with
`module-info.class` excluded, and it exists for the half `iterate.sh` cannot
see -- `alliin.cloiure`'s 2733 AOT classes are absent from `iterate.sh`'s count
rather than differing, because the `.clj` half does not compile. It is also the
corpus that survives the dialect drifting, being our own dialect by
construction. What it compiles is **930 `.java` from 2957 classes**; the AOT
half comes out as 46 `.clj` and leaves no Java residue at all, so its number is
not comparable with `rt`/`rtg`'s. It reports **0 errors across 0 files**, which
is the closed front the Java half had to report on day one.

```bash
./test/mkcorpus.sh            # build test/corpus/rt.jar and rtg.jar
./test/sweep.sh rt            # decompile, recompile, compare against the baseline
./test/sweep.sh rtg --save    # record current counts as the new baseline
./test/mkcorpus.sh --clojure  # build cljaot.jar and cljlib.jar
./test/sweep.sh cljaot        # the proxy$ residue only -- not the AOT half's measure
./test/cljround.sh            # the AOT half's real measure
./test/mkcorpus.sh --alliin   # build test/corpus/alliin-all.jar
./test/sweep.sh alliin-all    # our own three modules
```

**`sweep.sh cljaot` is not the AOT half's measure and will mislead you if you
read it as one.** Since the Clojure emitter landed the decompiler emits `.clj`
for those classes rather than Java, so what `sweep.sh cljaot` still compiles is
the **15-class residue the plugin's namer declines** -- the generated `proxy$`
classes, and the one `definterface` interface a proxy implements -- **at 0
errors**, from 183. `./test/cljround.sh` is the measure that sees the
other 3347: it AOT-compiles the emitted `.clj` with `alliin.cloiure` and
compares the class files against a reference build of the shipped sources.

**The residue exists only because the corpus is decompiled group by group, and
that is what put the interface in it.** `isProxy` asks whether the proxy's
owning namespace has an `__init` among the *own* classes, and
`test/corpus/cljaot.groups` puts every `__init` in a group of its own, so in the
`fn` group the namer declines all 14 proxies and hands them to the Java writer.
A proxy over a `definterface` type then names an interface the Clojure writer
emits nothing for. **The Java half is now closed under the types it names**:
`CloiureNames.findJavaTypes` seeds from the classes the Java writer will emit,
collects the Clojure-generated named types their supertypes, descriptors and
pool mention, and closes transitively. It routes exactly one class on this
corpus -- `clojure.pprint.PrettyFlush` -- and **none at all on
`alliin-all`**, where the `__init` classes are in the same group and the proxies
stay Clojure. Routing every such interface unconditionally was measured first
and rejected: it emits 19 more `.java` and 5 fewer `.clj`, leaves
`IVecImpl` naming the swallowed `deftype` `VecNode`, and would put 20 files in
`alliin.cloiure`'s Java half that the repository has no source for. Routing the
`deftype` classes too costs **264 errors across 10 files**.

**The complement corpus was retired on 2026-09-02 with its error front at 0**,
and so was `rtg.full` as a `make` target. It was every other module in
`/root/jdk26u`'s `src.zip` -- 68 modules, 27590 classes -- and it went from 474
errors across 104 files to 0 in two days. `doc/CORPUS.md` keeps how it was
built, the memory and timeout mechanics that made it awkward, and everything it
found; `mkcorpus.sh --full` is gone. **The know-how is kept deliberately.** If a
change ever needs a population this project has not seen, that file is how to
rebuild one.

**Three things were declared finished before they were, and every one was
reopened by measurement rather than by argument** -- at 13 errors, at 7 and at
2. The failure was the same shape each time: answering a harder question than
the one that mattered. "Which lambda carried the explicit parameter type" is
unrecoverable and irrelevant, where "what value did it pin" is in the
metafactory's `instantiatedMethodType`. The `checkcast` before `List.add` looks
like a usage observation and is javac's **erasure bridge**, naming the declared
type argument exactly -- `List<CharSequence>` given a `String` emits `checkcast
CharSequence`. And "the lambda has no `LocalVariableTypeTable`" is true while
the enclosing *method's* frame carries one the decompiler already reads.

**So: do not call anything here unreachable without the probe that establishes
it.** `doc/DEAD-ENDS.md` records seven such write-offs overturned in two days,
and not one of them was overturned by reasoning.

**A new helper in the decompiler has to be written in the shape the decompiler
emits, and the round is the only thing that says which that is.** On 2026-09-04 a
helper written `if (...) { return null; } return x;` came back from its own round
as an `else` arm, so `CloiureWriter.java` did not reproduce and `iterate.sh`
reported `differing_class=1 differing_java=1` on the file the change was in; a
`had.intValue() > 0` coming back as `had > 0` cost another the same day.

**`./test/shape.sh <path>` is that check in three seconds.** It compiles the
module, decompiles the one class with the module as `-e` context, and diffs the
result against the source, normalising away what an isolated decompile always
changes -- a nested type comes back package-qualified and the import list
follows. A difference that survives is a real shape difference.
`./test/shape.sh decompiler/main/cloiure/CloiureBody` prints `shape ok` or the
diff, takes several names at once and exits non-zero if any differs. A
statically imported constant needs the same treatment as a nested type --
`MonitorExprent.Type.ENTER` for a bare `ENTER` -- and is normalised with it. All
five files of `main/cloiure/` are `shape ok` as of 2026-09-05. Run it
after editing any decompiler source and before starting a round: the tax above
was paid four times in one night across three agents, each time for a full
build and round, and every one of them would have been this instead.

**`sweep.sh rt` needs the 24g default and enough free memory to use it, and
there is no heap setting that substitutes for the second.** Under contention the
24g run is what the OOM killer takes first -- `Out of memory: Killed process
(java) anon-rss:25850616kB` -- and the sweep reports `decompile failed, no
output at all`, an absent decompile that reads like a broken one. Lowering it
does not help: `ALLIIN_HEAP=12g` on `rt.jar` throws
`OutOfMemoryError: Java heap space` outright, measured on 2026-09-05 after that
same day's note claimed 12g was the answer. It was not; the machine being busy
was the whole problem. Run `rt` when the other agents are not decompiling, and
read `decompile.log` before believing any `rt` verdict.

**A bare decompile needs the gate too, not only `iterate.sh` and `sweep.sh`.**
On 2026-09-05 six agents put the machine at load 59 with **ten concurrent
`ConsoleDecompiler` processes**, because the `flock` convention had been stated
for the round and the sweeps and each agent's own validation decompile was
outside it. A module decompile is three minutes alone and unbounded under
contention -- one agent's validation produced no output in forty minutes. Put
every `java -m alliin.decompiler` that reads a whole module or corpus behind
`flock /root/alliin/.tmp/gate.lock`; `-only=` on a single class is the
exception and stays free.

**Never wait on a process-name pattern; use `./test/waitfor.sh`.**
`until ! pgrep -f 'make/make.sh'` matches the very shell running it -- `pgrep -f`
reads the whole command line, and that shell's contains the pattern -- so the
condition never goes false. **Six such loops were killed in one session**, one
after 28 minutes and one after 55, and the rule was in this file and in every
brief each time, which is why it is a script now rather than a paragraph:

```sh
sh test/waitfor.sh pid  <pid> [timeout]        # wait for a process to exit
sh test/waitfor.sh file <path> [timeout]       # until the file is non-empty
sh test/waitfor.sh text <path> <string> [to]   # until the file contains it
```

It prints `WAITFOR-DONE` or `WAITFOR-TIMEOUT`, exits 1 on timeout so the two are
distinguishable, defaults to an hour, and **refuses a pattern mode on purpose**.

**One bounded wait per turn, and never a second waiter on a sentinel you are
already waiting on.** A tool call that blocks is killed at the harness timeout
and the agent reissues it, so a long gate accumulates waiters: on 2026-09-05
there were **31 sleeping shells on two sentinel files**, fourteen of them on
`sw.done`. They cost no CPU and they cost turns, which is the expensive part --
an agent's cost grows with the square of its turn count. Wait once with a long
sleep, report "not done yet", and check again on the next turn; a `flock`ed gate
is already serialising the work, so nothing is gained by watching it more often.

**Never edit `src/` while a build that reads it is in flight, and take a
baseline decompiler from `git archive main` rather than from
`build/modules`.** On 2026-09-05 an agent launched `make.sh` plus a baseline
decompile in the background and edited `CloiureNs.java` while stage one was
still compiling; javac picked the edits up, so the "baseline" ran the *changed*
decompiler, `diff -rq base new` reported 0 files, and the change read as inert
while both sides measured 687. That is the same shape as a stale `-d` directory
and it survives `rm -rf`, because the staleness is in *which sources* the build
saw rather than in which classes it wrote.

**On 2026-09-05 a dropped cast made `gen-class` emit unloadable classes and
every count in this project read clean.** `(. gen push (int 0))` in
`genclass.clj` came back `(.push gen 0)`, which resolves to
`GeneratorAdapter.push(long)`, so `gen-class` wrote `LDC2_W 0L` where
`RT.nth(Object,int)` wants an `int`. A `:gen-class` namespace with `:init` and
`:state` compiled without a word and threw at class load -- `VerifyError: Bad
type on operand stack ... Type long_2nd is not assignable to integer`. The rule
is that `emitTypedArgs` can only insert `intCast:(J)I` where resolution could
land on an `int` parameter given a `long` argument, and **cannot when the owner
declares the same method with `long` there**; `CloiureBody.widerOverload` is that
test.

**A probe that never reaches the branch is not coverage.** On 2026-09-06
`cloiure/pprint$exponential_float` emitted an *infinite loop* -- the `loop` head
written out as the macro's own discarded test-`destructure` and the `recur` bound
to the function head with its arguments unchanged -- and `behave.sh`,
`cljsubst.sh`, the census and all four sweeps read clean, because the battery's
`~,2e` probe was `314.159`, which never rounds its mantissa up. `(cl-format nil
"~,2e" 9.999)` does, and it reads `"1.00E+1"` against `!java.lang.Exception`.
`grep -c 'goto  *0$'` over `javap -p -c` is the census that sees it without a
probe at all: batched over the module, master's round carried exactly one class
with a `goto 0` the reference has not.

**`behave.sh` could not see it, and why is the lesson.** Its one `genclass`
probe read `macroexpand-1` of the `gen-class` *macro*, so the 500 lines that
actually emit bytecode were untested. **A probe that exercises a macro's
expansion does not exercise the code the macro's runtime emits.** A
`generate-class` probe -- length and byte sum of the emitted class, `resolve`d
because the var is private -- reports `val=1` on the old emission and `val=0` on
the fixed one.

**The same hole cost `gvec` a thrown `hashCode`, and it is the second half of
the lesson.** Thirteen `gvec` probes called into `vector-of` and none of them
called `.hashCode`: `gvec/equality` asked `(= (hash (vector-of :int 1 2)) (hash
[1 2]))`, and `hash` is `hasheq`, which `Vec` answers with `Murmur3` in a method
the emitter gets right. The Java `hashCode` beside it was emitted at `long`
width and threw for any vector past about seven elements. **A probe that
exercises the Clojure-side hash does not exercise the Java-side one**, and two
elements is too few to overflow anything. Four probes see it now, and the
battery is 626 calls.

**And a value a wrong emission produces can be one nothing in the library reads
back.** `cloiure/pprint$compile_directive` wrote a `let` above the two-element
vector of `cl_format.clj:1708` whose second element it belongs inside, so the
`(struct compiled-directive ((:generator-fn def) params offset) ...)` in the
first element read the innermost `offset` rather than the function's own -- the
reference loads **slot 10** at that `IFn.invoke` and we loaded **slot 20**.
`cljsubst.sh` at 45 of 45, `behave.sh` at `val=0`, the placeholder census and
all four sweeps read clean for a week, because `:offset` on a compiled directive
is consumed only by `format-error`. `pprint/compile-directive-offset` is armed in
the battery now and reads `[9 ["a" 9]]` against `[5 ["a" 9]]` on the emission it
was found in. **Arm such a probe with the fix and not before it**: armed alone it
turns every concurrent agent's gate red for a defect none of them owns.

**A family in a symptom partition is not a reachable population, and reading it
as one overstated a target threefold.** `doc/FRONT.md` had the missing `case*`
as "the whole of `IDENTICAL` and most of `THROWARM`" -- 18 and 17 classes.
`javap -c` over both builds says the reference carries a switch in **9** classes
and the round in **3**, so exactly **6** lose one, and only 5 of the 18 and 5 of
the 17 are among them. `insnfam.py` groups by what the delta *looks like*; what
a rule can reach is a different question and has to be counted separately.

**`clears.py`'s total can move the wrong way for the right reason;
`cdelta.py`'s two columns are the arbiter.** The round's count is
`reference + extra - missing`, so *supplying* a clearing store the reference has
**raises** it. On 2026-09-05 a correct rule took it 14674 -> 14696 against a
reference of 14627 while `cdelta.py` went `60 classes, extra 114, missing 67` to
`48, extra 114, missing 45` -- twenty-two stores recovered and **none invented**,
which is the reading that matters. `clears.py` says only that something moved.

**And `cdelta.py`'s `extra` column is not a one-way test either, because it nets
per class.** On 2026-09-06 a correct rule took `41 classes, extra 110, missing
40` to `38, extra 112, missing 15`, and both new `extra` are right: closing
`cloiure.core.Vec`'s missing store left a cancelling `+1` that had been reading
as 0 while the class's javap delta fell 662 -> 636 lines, and
`cloiure.pprint$justify_clauses` now matches `cl_format.clj:1041-1056` exactly
inside a method that is otherwise nowhere near the reference. Read the per-class
delta before calling a risen `extra` an invention.

**`shape.sh` normalises nested types away and therefore cannot see one.** It
strips a package-qualified prefix so an isolated decompile's unqualified names do
not read as differences -- which also means `Map.Entry` against the round's
`Entry` passes it and then fails `iterate.sh` with `differing_java=1`. When
`shape.sh` is clean and the round is not, adopt the round's whole file rather
than looking for a third cause.

**An empty `git diff --stat` after an edit is a failed edit, not a clean tree.**
On 2026-09-05 a heredoc that re-applied one condition to `CloiureBody.java` did
not take -- the working tree had been reverted and re-merged between the first
application and the second -- and the build, the round, `cljround.sh`,
`cljsubst.sh`, `behave.sh` and all four sweeps then measured **master**, freshly
and correctly built from the wrong input. Every number was real and none of them
was about the change. This is the staleness rule below in the form it does not
cover: the stale thing was the *source*. The check costs nothing --
`grep -c '<the new token>' src/.../<file>.java` before building, expecting 1 and
not 0 -- and the signal was already on screen, since the step that applied the
edit printed an empty `git diff --stat` one line below a `shape ok`.

**Know which build is installed before reading any log.** A compound command
killed at a ten-minute tool timeout had already started its backgrounded
`verify.sh`, which sixteen minutes later wiped `build/rounds/1` and appended to
`cdiff.1` while the `verify.log` on disk was still the *previous* run's -- read
as the new gate, it says whatever the last run said. `cmp` one class of
`build/modules/alliin.decompiler` against the candidate build directory settles
it in one line. Start a long run as its own command, remove its log first, and
wait on an artifact that run creates.

**`rm -rf` a `-d` output directory before rebuilding into it, and check a
`.class` mtime before believing an inert result.** On 2026-09-05 a
`javac -d .tmp/cmods` reported success and wrote nothing; the decompile
that followed silently measured the *previous* build and read `0 files differ`,
which is exactly what a genuinely inert change looks like. `files=0` is only
trustworthy when the build under it is known to be fresh.

**A `places` reading has to be taken from the body that renders the class.** On
2026-09-09 `instant$validated$fn__1`'s `(new-instance …)` key read as *accepted
at 152* in a per-unit decompile covering six files, and carries **151** in its
own body's `places`: a different body's snapshot held the same key at 152. A
per-unit decompile's answer depends on which bodies are in it, which is the same
class of error as reading a stale log or the shared `build/rounds/1` -- the
number is real and it is about the wrong thing.

**`build/rounds/1` in the main checkout goes stale by whole rules, and
`differing=` will not tell you.** On 2026-09-06 it predated a landed cast rule
and still emitted `(RT/aset ret i ...)`, while both it and a fresh decompile
reported `differing=430` -- the number is identical and the tree is not.
**Measure a worktree emitter change against a decompile made in that worktree**,
never against the shared round.

**`test/corpus/.gitignore` hides three of the sweep inputs from `git status`.**
`cljaot.classpath`, `cljaot.groups` and `cljaot.excluded` are ignored by that
file rather than by the root one, so a worktree missing them looks clean and
`sweep.sh cljaot` reports `0 java files and 51 clj` -- the documented
missing-input symptom, not a regression. With them symlinked it reports 15 java
files, 0 errors, 0 regressed.

**`alliin-all.jar` goes stale in the main checkout too, and `verify.sh` does not
rebuild it.** It is our own three modules packed flat, so every merge that
changes them dates it -- and a stale one makes `sweep.sh alliin-all` print
nothing at all and the gate report `== FAILED` with the other three sweeps clean.
On 2026-09-06 the jar was two days and forty merges old; `./test/mkcorpus.sh
--alliin` then `./test/sweep.sh alliin-all` reported `0 errors across 0 files,
0 regressed`. An empty sweep section is a missing or stale input, never a
regression -- a regression prints counts.

**`test/corpus/moduleinfo` is a directory, and a committed link to it is a
symlink loop that empties both JDK sweeps.** On 2026-09-06 an agent's brief said
to link every corpus input from the main repository and an agent committed the
`moduleinfo` link along with its work; merged into the main checkout, where the
target *is* the link, `sweep.sh rt` and `rtg` printed nothing under their
headings and `verify.sh` reported `== FAILED` with `iterate.sh`, `cljround.sh`
and the other two sweeps clean. The sweep's own log says `cp: cannot stat
'corpus/moduleinfo/java.base/module-info.java': Symbolic link loop`. The nine
files are `<module>/module-info.java` out of `src.zip`, so `unzip -p` over
`test/corpus/modules` rebuilds the directory without touching the jars. Never
commit anything under `test/corpus/` that `mkcorpus.sh` writes.

**Every worktree goes under `.tmp/worktrees/`, never beside the repository.**
`git worktree add .tmp/worktrees/<name>` and nothing else: `.tmp/` is
gitignored, so the tree stays clean and `git worktree list` stays readable, and
one `rm -rf` of that directory reclaims them all. A sibling like
`/root/alliin-cast` puts build output next to the repository where nothing
ignores it, and on 2026-09-14 about two hundred such directories had
accumulated at 2.6 GB before anyone counted them. **`.claude/` is the
harness's and nothing of this project's goes in it**: temporaries and worktrees
both moved from `.claude/tmp` and `.claude/worktrees` to `.tmp/` on 2026-09-21.

**A fresh worktree has no `test/corpus/*.jar`, and `verify.sh --sweeps` reports
`FAILED` with four empty sweep sections until it does.** That reads exactly like
four regressions and is an absent corpus. Link the jars from the main repository
and run `mkcorpus.sh --alliin` locally before believing a sweep result in a
worktree; `alliin-all.jar` in particular must be rebuilt from that worktree's own
build, or the sweep measures master's classes and not the change's.

**The jars are not the whole of it, and the rest fails in two different ways
that both look like defects.** `mkcorpus.sh` also writes `modmap`, `moduleinfo`,
`cljaot.classpath`, `cljaot.excluded` and `cljaot.groups`, all gitignored.
Without `modmap`, `sweep.sh rt` and `rtg` abort at `corpus/modmap missing - run
./mkcorpus.sh` **after** the decompile, printing nothing `verify.sh`'s grep
matches, so those two sections come out empty rather than failed. Without
`cljaot.groups` the whole corpus is decompiled as one group, every `__init` is
present, the namer claims all the proxies, and the Java residue is **0 files** --
which `sweep.sh`'s empty-decompile guard, written for the OOM killer, reports as
`decompile failed, no output at all`. On 2026-09-05 that was diagnosed as a
closed residue and an instrument bug, and it was neither: the run's own
`0 java files / 51 clj` line is what a missing `cljaot.groups` looks like. Link
all five with the jars.

**Adopting the round's own rendering is often more than one edit.** On
2026-09-04 a round rendered a new helper with an `else` arm *and* hoisted a
`List<String> parts` out of its loop, so `differing_class=1` on
`CloiureBody.java` cost two full gates rather than one. Copy the round's text
for the whole file rather than patching the difference you noticed first.

**`behave.sh` has one flaky line and it is not a regression.**
`repl-deps/add-lib` shells out to the external `clojure` CLI, so
`cloiure/gvec.clj` can report `val=1` on one run and `differ=0` when re-run
alone. Re-run the one namespace before believing a `val=` that appears in a
single file; the other 44 give the stable answer in the same run.

**Compile the decompiler module standalone after every merge, before
measuring anything.** `javac -g --module-version 0.1 --module-source-path
'src/*/share/classes' -d .tmp/cmods -m alliin.decompiler` is a minute and
it is the only check that sees a merge git thought was clean. On 2026-09-04 two
rounds each added a parameter to a helper and a caller of the old signature in
different hunks of `CloiureSugar.java`; git merged both without a marker and the
result did not compile. The round before it, a line-based conflict resolver that
keeps both sides -- correct for an append-only document -- produced two `String
name = ...` declarations and two consecutive `return`s in `CloiureBody.java`.
**Keeping both sides is right for a doc and wrong for code.**

**Grep for conflict markers after every merge, before committing.** On
2026-09-03 a `git merge | tail -6` cut a third `CONFLICT` line off the top of the
output, `git add -A` committed the markers, and `<<<<<<< HEAD` sat in this file
through four subsequent rounds until an agent reading it said so. `git merge`
reports conflicts in an order that is not the order you will read them in; the
check that does not depend on that is `grep -rn '^<<<<<<<' CLAUDE.md doc/ src/
test/` returning nothing.

**Read the baseline before saving over it.** `--save` once wrote a 196-error
state over the baseline before anyone had looked at it and it had to be restored
from git. `verify.sh` drops `--save` for every step after one fails, which is
exactly the discipline a direct `sweep.sh --save` bypasses.

**Validate a change on everything it can reach, never only on the files it
targets.** On 2026-09-01 six agents each measured `0 regressed` on its own
build and two independently measured 61 -> 51 on disjoint files; the combination
measured **196**, because one import rule was correct on both modules its author
tested and misfired on a third -- the misfire needs a module where a protected
nested type's *outer* class is also referenced and must be imported. The same
shape recurred on 2026-09-02 in the Clojure emitter: two patches each measured
clean left `clojure.zip/down` a placeholder for two different stated reasons,
and *together* unblocked it into a map literal with a duplicate `nil` key. **A
placeholder is a problem hidden, not a problem parked.**

**The pair is a controlled experiment and the only thing that differs is the
debug information.** `rtg.jar` is built `-g:vars`, so `LocalVariableTable` and
`LocalVariableTypeTable` are present and nothing else is; `rt.jar` is `-g:none`,
which is what the JDK itself ships, so names come out `var1`, `var2` and locals
lose their generic types. A movement on one and not the other is the debug
information and nothing else. Note that javac with **no** flag is
`-g:source,lines`, so an unflagged build behaves like `rt`.

Build them on the machine that runs the sweeps: the jars carry the platform's
own constants, so a corpus built elsewhere reports pure noise.

**The three numbers, and what each can see.**

| measure | what it asks | now |
| --- | --- | --- |
| `iterate.sh` | do the two Java modules reproduce their own sources | 2155, 0, 0 |
| `iterate.sh` | and `alliin.cloiure`'s Java half | **0 of 812** |

| `iterate.sh` | and its clj half | **0 of 2718 differing** -- closed 2026-09-14, from `class=0` on 2026-09-03 |
| `equiv.sh` | is `javar` the same compiler as `javac` | 12829 of 12829 identical |
| `sweep.sh rt` / `rtg` | does the decompiled JDK corpus compile | 0 errors on both |
| `sweep.sh cljaot` | the 15-class `proxy$` residue only | 0 errors across 0 files, from 3 across 1 and 183 before that |
| `sweep.sh alliin-all` | does our own three modules' Java compile | 0 errors across 0 files |
| `cljround.sh` | does the emitted `.clj` compile to the same code | **117 of 117 instruction identical and byte identical, 100.00% inverted** |
| `cljsubst.sh` | can one emitted `.clj` stand in for its own original | **45 of 45 namespaces** |
| `behave.sh` | does the emitted `.clj` do what the original did | 626 calls + 1518 var shapes over all 45 namespaces; **`differ=0 ph=0 meta=0 val=0`**, all 45 clean, reached twice by closing real defects rather than by relaxing anything |
| `roundtrip.sh` | does the JDK corpus compile to the *same code* | 9862 of 9862, 100.00% |
| literal `cmp` | is it byte-identical, pool and frames included | **9499 of 9862, 96.32%** |

The two `roundtrip.sh` rows are the old front; everything Clojure is the new
one. `roundtrip.sh` compares `javap -p -c -constants`
with pool indices normalised away, so a class differing only in pool order or in
a `StackMapTable` frame passes it; `cmp` against
`test/corpus/.roundtrip-cache/refflat` is what sees those. **`doc/FRONT.md` is
the state of that front** and `doc/CORPUS.md` the mechanics, the traps and the
history.

**`differing=` and instruction mass rank the clj half in opposite orders, and
both are real.** `test/classify/mass.py <ref> <our> <list>` sums the two-way
multiset difference of normalised opcodes per class: at 522 differing the total
delta is 24499, of which **7 classes carry 77.5%** and `cloiure/core__init`
alone carries 73.5%, while **458 classes carry 10.2%** between them. `differing=`
asks how many classes are not byte-identical; mass asks how far from identical
they are. Report both, and never compare a rule that closes twelve classes of
the tail against one that closes a single class of the head.

**Run `lvtname.py` over the whole differing list, not over one symptom block.**
Taken over all 435 on 2026-09-05 it reports **41 classes with a name difference**
and five causes rather than the three the 468-era block gave -- `doc/FRONT.md`,
"The `LocalVariableTable` name partition re-derived at 435". Two of the five are
now understood rather than deferred. **7 are a `when-let` the resugarer read as
`if-let`**, because the continuation folded into the arm left the else non-`nil`
and the `temp__N__auto__` row is the only evidence of which macro was written; 7
of its 9 sites are a rule. And **the gensym renumbering is the `loop` macro's own
discarded test-`destructure`** -- `core.clj:4728` destructures the binding vector
once to find out whether it needs to and throws the result away -- so writing the
expansion out where the source wrote `(loop [...])` consumes one
`vec__/seq__/first__` set too few and renumbers the rest. **That one is a rule
as of 2026-09-06 and it closed 4, `434 -> 430`** -- and the 15 was the whole
renumbering column rather than this cause's share of it, which is **7 sites in 4
files**, enumerable off the emitted tree by shape before any decompiler change.
Two of the six named as instruction-identical are left with a single
`LineNumberTable` row each, both of which predate the rule.
The **29 with no name difference** are `cdelta.py`'s population minus the 15 that
have one, and 13 of the 29 are `RECURDUP` and `RECURSHARE`, which are the arm
continuation seen from both sides.

**`clears.py`'s totals cannot say which direction a binding-scope fix moved.**
The round's number is `reference + extra - missing`, so supplying a clearing
store the reference has raises it: on 2026-09-05 a rule took the round 14674 ->
**14696** against a reference of 14627 while `cdelta.py` went from
`60 classes, extra 114, missing 67` to `48, extra 114, missing 45`. **Read
`cdelta.py`'s two columns**; `clears.py` says only that something moved.

**The complement of mass is 74 classes carrying none of it**, and it is the
only part of the front `mass.py` is blind to by construction: 32 whose
`LocalVariableTable` or pool differs with the instructions identical, 26 whose
`Code` text differs in a field or class *name* only, and 16 with the same
instructions in a different order. `doc/FRONT.md`, "The zero-mass front, a cause
per sub-family", partitions all 74 and the reading is that **54 of the 58 that
are not `ORDER` are a scope or ordering question and 4 are a naming one** -- so
this front does not want a namer, and the 21 `const__N` renumberings in it are
an *effect* of what the emitted text mentions and in what order, never a fix of
their own.

Four things about the measures are worth knowing before reading any number.
**A file that does not compile is substituted out of the round-trip**, so a
compile fix moves files *into* the comparison and the differing count rises --
a correct fix reports as a regression. **`errfiles` failures produce attractive
numbers**, not obviously broken ones, because javac writes no class files for a
module when any input fails and the vanished classes leave the *new* side; read
`compiled=` and `errfiles=` on both sides before reading `diff=`. **A class
already differing absorbs a regression invisibly**, the verdict being one bit,
so a fix touching such a class must be checked per method. And **a percentage is
not comparable across a change to what is compared** -- read counts.

## Where the front is

**The authority is the files, not this paragraph.** `test/corpus/rtg.roundtrip`
and `rtg.semantic` are what `--save` writes; `doc/FRONT.md` carries the state of
the byte-identity front and `doc/NOTES.md` the chronological record.

**The Clojure front is closed and the JDK corpus is the only one left.**
`iterate.sh` reports `class=2718 differing=0` on the clj half and
`differing_class=0 differing_java=0` on the Java pair, so every class file this
project produces is reproduced byte for byte from its own decompiled source.
What remains open is the *corpus* question below: 9862 JDK classes all reproduce
the same code and 9499 are byte-identical, and the 363 that are not are priced
by family. The paragraph below is the reading from when both fronts were open.

On the Java side: `roundtrip.sh` reports **9862 of 9862, 100.00% inverted, 0
semantically differing**, both JDK sweeps are at **0 errors across 0 files**,
and literal byte identity is **9499 of 9862, 96.32%**. The 363 that differ are
307 constant pool, 55 `StackMapTable` alone, and `GathererOp`'s `NestMembers`
order. Every one of them is priced, below.

On the Clojure side, **`cljround.sh` is at 117 of 117 classes instruction-
and byte-identical, 100.00% inverted**,
and **none** of the 117 is renamed or absent. **The byte half was the gap the
goal named** -- the JDK corpus is 100.00% inverted against 96.32% byte
identical -- and 99.15% is past it, reached on 2026-09-04 from 79.49% by eight
rules against the placement map. One class is left, and the four that
`doc/FRONT.md`'s "`cljround.sh` at parity, and the four classes left" priced are
down to it. The **substitution probe** is at `45 of 45
namespaces`, and `behave.sh` -- the one that sees a wrong emission that
compiles -- is at **`differ=0 ph=0 meta=0 val=0` over 626 calls and 1518 var
shapes**, all 45 namespaces clean. It reached zero twice by closing real
defects rather than by relaxing anything. `cloiure/pprint/pprint_base.clj`
wrote `(def orig-pr pr)` and called `(orig-pr x)` inside `pr-with-base`, and we
emitted `(pr x)`; `cloiure.core/pr` is `{:dynamic true}` and `pprint` binds
`#'pr` to `pr-with-base` whenever `*print-base*` is not 10 or `*print-radix*` is
set, so the emitted function called itself and
`(binding [*print-base* 16] (write 255 :stream nil))` was
`!java.lang.StackOverflowError` where the original is `"ff"`. **The class file
records which name was written** -- `Compiler.ObjExpr.emitVarValue` emits
`Var.get()` for a dynamic var and `Var.getRawRoot()` for one that is not, and
the unit's own `__init` records the alias -- so the fix needed no cross-unit
lookup. The three probes that found it are `pprint/write-base`,
`pprint/write-radix` and `pprint/pprint-base`; the 20 earlier metadata lines in
`cloiure/core.clj` were closed by the forward-declaration stub.

**Measure an emitter change by re-running stage two with the emitted `.clj`
swapped, not by a full round.** Copy round 1's `src` and its stage-one classes,
overwrite the `.clj` from the decompile under test, and AOT-compile: it
reproduces the round's `differing=` exactly -- 469 either way -- in three minutes
against forty, and it isolates the emitter from the module rebuild. That is what
established the baseline this change is measured against: master's own number in
this worktree is **471**, not the 488 this file carried or the 481 a brief did.

**Every one of the 363 is priced.** `doc/NOTES.md` "Every one of the 363
differing classes, hand-patched by family" partitions them into 15 families,
each class in exactly one, and every family names a hand-patch that was built,
recompiled and compared -- 32 files edited into the shape the original has, of
whose 50 differing classes 44 reach byte identity. Read that before choosing a
target: the largest family, 81 classes, is a single fact -- **javac folded an
expression over a named constant and only the result survives** -- measured at
12 right against 197 wrong, and no naming rule can reach it.

`doc/OPEN-THREADS.md` is what has been looked at far enough to know where it
stops. `doc/DEAD-ENDS.md` is what looks like the right place and is not, with
what each cost; several entries there are worth more than a fix, because they
are the same mistake repeated. Two rules govern reading both:

- **Score a discriminator over the decisions it changes, not the situations it
  sees** -- that took one candidate from a recorded 46.7% to 71.3%, and then to
  54.4% when re-dumped after two rules had taken the well-behaved half.
- **A change that is wrong costs nothing on any measure and is still wrong
  output.** Score against `test/corpus/.roundtrip-cache/origsrc/` and report
  right and wrong separately. Twice a change has passed `cmp`, javap and both
  sweeps while inventing a construct the source does not have.
- **Ask where the evidence physically is before deciding whether two guards
  contradict.** `ifCore`'s `nilPop` counted the guard's discarded `aconst_null;
  pop` in the two arms and `nilBetween` refused it in the gap between them, and
  the pair is in **neither**: it merges into the first basic block of the
  fall-to statement, at exactly `fallTo.getStartEndRange().start`, which is
  outside both arms and is the open end of `nilBetween`'s own interval. Over
  7813 candidate sites `nilPop` of the falling arm is **0 at every one**. The
  two conditions were never in conflict -- one was reading a nested form's pop
  and the other was refusing it, both correctly -- and the fix was a third
  disjunct rather than a weakening of either.

## The rest of the record

Nine files under `doc/` carry what this one used to. None is loaded
automatically; read the part that covers a cluster before attacking it.

| | |
| --- | --- |
| `doc/NOTES.md` | the chronological record: every fix, its evidence, its numbers, and the dead ends, in the order they happened |
| `doc/RULES.md` | the index of rules now in the decompiler, grouped by what they touch |
| `doc/FRONT.md` | the state of the byte-identity front, ranked and priced |
| `doc/CLJ-FRONT.md` | how the clj half went from 404 differing to 0: every tier partition, census and refused rule of 2026-09-03 to -14, moved out of this file |
| `doc/OPEN-THREADS.md` | what has been looked at far enough to know where it stops |
| `doc/DEAD-ENDS.md` | what looks like the right place and is not, with what each cost |
| `doc/CORPUS.md` | corpus mechanics, the traps, and the history of the measures |
| `doc/INSTRUMENTS.md` | each analysis tool, and the ways each has silently lied |
| `doc/DIALECT.md` | where the source language is going, and the measured ambiguity inventory behind it |
| `doc/tables/` | per-cause tables of a population at a date, one file each, as an agent left it -- the 2026-09-13 and -14 files are the endgame, and `2026-09-13-unsolvable-dossier.md` is the record of the write-offs the preimage frame overturned -- `2026-09-06-code-big-36.md`, `-code-small-103.md`, `-lines-rest-62.md`, `-recurdup-slots-40.md`, `-38-reopened.md`, `-other-79.md`, `-hits-seconds.md`, `2026-09-07-seam-wall-1621.md`, `2026-09-07-rowless-forms.md`, `2026-09-07-pprint-lines-19-rederived.md`, `2026-09-07-pool-tier-7.md`, `2026-09-07-code-tier-44.md`, `2026-09-08-ifarg-population.md`, `2026-09-08-ifarg-two-gates.md`, `2026-09-08-four-classes.md`, `2026-09-08-zero-delta-code-25.md`, `2026-09-07-lines-arbitration-2183.md`, `2026-09-07-clj-half-159-partition.md`, `2026-09-08-column-sipush-nine.md`, `2026-09-08-clj-half-134-partition.md`, `2026-09-08-lifted-census-511.md`, `2026-09-08-clj-half-128-mass-partition.md`, `2026-09-08-rowless-spec-methods.md`, `2026-09-08-vec-128-cause-per-row.md`, `2026-09-08-lineat-three-offsets.md`, `2026-09-08-cut-never-fired-268.md`, `2026-09-08-nine-cause-per-row.md`, `2026-09-08-code-tier-39.md`, `2026-09-08-line-tier-concentration.md`, `2026-09-08-opcode-at-the-row.md`, `2026-09-08-one-fix-classes.md`, `2026-09-08-mechanism-per-class.md`, `2026-09-09-front-at-87.md`, `2026-09-09-front-at-81.md`, `2026-09-09-code-tier-34.md`, `2026-09-09-lines-tail-19.md`, `2026-09-09-lines-tier-44.md`, `2026-09-09-text-keyed-maps.md`, `2026-09-09-group-three-at-79.md`, `2026-09-09-the-seven-lowered.md`, `2026-09-09-the-six-per-class.md`, `2026-09-09-front-at-78.md`, `2026-09-09-sixteen-one-placement.md`, `2026-09-09-code-tier-eleven.md`, `2026-09-09-front-at-77-final.md`, `2026-09-09-macro-deficit-screen.md`, `2026-09-13-unsolvable-dossier.md`, `2026-09-14-the-final-three.md`, `2026-09-09-doubled-pc-break.md`, `2026-09-09-front-at-68.md`, `2026-09-13-front-at-54-and-the-pll-experiment.md`, `2026-09-13-token-census-at-54.md`, `2026-09-13-placement-census-at-54.md`, `2026-09-14-nesting-lowerings-133.md` |
**`doc/DEAD-ENDS.md` is the cheapest file here.** It is the expensive part of
every past session, and the only thing that stops the next one repeating it.

## Cost discipline

An agent's cost grows with the **square** of its turn count, because every turn
re-sends the whole conversation. The runs on this project have been 50 to 240
tool calls and 270k to 440k tokens each, and three at once is about a million
tokens a round. Almost all of it is measurement output that was read once and
then carried forever.

**`./test/measure.sh <module-path> [basedec]` is the whole verdict in four lines**, and it
replaces the dozen large tool results it was distilled from. It decompiles
`test/corpus/rtg.jar` with the given module path, runs the three checks no corpus number can
see, compiles the result with `bulk.sh` and compares it to the reference build
both ways -- the javap verdict that `roundtrip.sh`'s percentage is made of, and
literal `cmp` against `refflat`:

```
files=98  compiled=700 errfiles=0 diff=0 noref=0 javapfail=0
cmp: same=643 differ=57 noref=0
semi=1 (expect 1)  al=0 (expect 0)  noexit=5 (expect 5)
work=.tmp/measure.NNN   list=...   cmp=.../cmp.txt   bulk=.../bulk.log
```

Given a **base decompile** it compiles only the files that differ, which is
seconds rather than 83, and names the gain and the loss per class in
`cmp.txt` -- `grep '^DIFF' | comm` against the base's own `cmp.txt` is the
comparison, not a second full run. A decompile of master's build is kept at
**`.tmp/al-basedec`**; re-make it with `MEASURE_WORK=<dir> ./test/measure.sh
<master's build/modules>` whenever master moves. `files=0` means the change is inert and it
says so without compiling anything.

**`measure.sh` reads `test/corpus/rtg.jar` and nothing else, and that cost a revert.**
Any rule that changes a **declaration** can be neutral with debug information
and wrong without it, and that whole class of defect is invisible to it -- and
to `bulk.sh`, `iterate.sh` and a repro, all of which the worktree ran clean
while `sweep.sh rt` reported `java/util/HashMap.java 0 -> 1` and `verify.sh`
FAILED. `arrayInitLoop` resugared `for (Node<K,V> e = tab[i]; ...)` into
`for (Node e : tab)`, and on `rt` a local is typed from its initializer, so the
type arguments went with it. Take the `rt` verdict for any such rule; it is two
decompiles and two `bulk.sh` runs:

```sh
T=.tmp
java -Xmx24g -p <mods>  -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler -g -s test/corpus/rt.jar $T/new.rt
java -Xmx24g -p <base>  -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler -g -s test/corpus/rt.jar $T/base.rt
diff -rq $T/base.rt $T/new.rt              # the radius
sh test/bulk.sh $T/new.rt  <list> $T/w.new # read errfiles= before anything else
sh test/bulk.sh $T/base.rt <list> $T/w.base
```

then `cmp` both `probe` trees against `test/corpus/.roundtrip-cache/refflat` for the
byte-identity half. Expect the `rt` radius to be far wider than `rtg`'s wherever
the fix is a **type** inference, because those rules are `rt`-only by
construction: `arrayInitLoop`'s was 51 files against 3.

Four habits follow, and they are worth more than the script:

- **Never `cat` a large output.** `grep -c`, `head -1`, `awk` for the field.
  A `javap -v` is hundreds of lines and a `bulk.sh` verdict thousands; reading
  one whole costs the rest of the run.
- **Dump once, score offline.** The four rules of the window round were all
  priced from a *single* instrumented decompile -- a `getenv`-gated print at the
  naming site, 32437 lines to a file, scored against `origsrc` by a Python
  script in a second. That is the pattern: one expensive run, then arithmetic.
  `scratch/r35/patchdbg2.py` is the working example.
- **Batch the candidates.** Building and measuring one predicate at a time is
  the same decompile paid for repeatedly. Instrument the decision point, collect
  what every candidate would have done, and choose from the table.
- **Redirect and report.** Send verbose output to a file, print the counts, and
  name the path. Everything in `measure.sh` does this.
- **Score a naming rule per site, not per field.** `scratch/ledger.py`'s `grade`
  asks whether the field appears in the class's source at all, which is the right
  question for a rule that names an owner for the first time and a **circular**
  one for a rule that names more occurrences of something already named. The
  candidate "an undistinctive literal is a folded read when the class already
  writes that constant by name" scores **94.5%** by `grade` and **57%** by
  counting the source's reads of that field against the namings it would make.
  Count occurrences whenever the rule can fire twice on one field.

## Instruments

```bash
./test/probe.sh <class>...              # the roundtrip's question of one class, 2s
./test/shape.sh <src-path>               # does the decompiler reproduce its own source file, 3s
./test/waitfor.sh pid|file|text ...       # wait on a job without the self-matching pgrep trap
./test/cljone.sh <dec> <ns> <class>      # one class's partitioned delta, 2 minutes not 40
./test/bulk.sh <dec> <list> <work>      # of a whole file list at once
./test/measure.sh <module-path> [base]  # the whole verdict in four lines
./test/equiv.sh [own|corpus]            # is javar the same compiler as javac
./test/cljround.sh [--save]             # the Clojure emitter's round-trip
./test/cljsubst.sh <dec>                # can one emitted .clj stand in for its original
./test/cljone.sh <dec> <ns> <class>     # one class's delta against the reference, 2 min
./test/behave.sh <dec>                  # does the emitted .clj do what the original did
./test/cljcause.sh <dec>                # what actually stopped the AOT compile, as a cause chain
./test/ambiguity.py                     # which source distinctions reach the class file
```

**The two Cloiure instruments fill the gap between a one-bit round-trip and a
four-namespace one.** `cljsubst.sh` puts one emitted `.clj` in front of an
otherwise-original tree and AOT-compiles the whole library, for each of the 45:
**45 of 45 stand in for their own original**, and a failure names the file that
caused it rather than the first one in load order. `behave.sh` runs 626 calls
and 1518 var shapes over all 45 namespaces against the original sources and
against each substituted one and compares the values -- **the only instrument here that sees a wrong
emission that compiles**, and the one that caught six `cloiure.string`
functions throwing on every character argument while every count in the project
stayed flat. `doc/INSTRUMENTS.md` has both.

**`cljone.sh` is the third and it is the cheap one.** It substitutes one emitted
`.clj` the same way, keeps the compiled output instead of deleting it, and prints
one class's two-way opcode delta against `build/modules/alliin.cloiure`,
partitioned and with the per-slot table. It reproduces the round's own number --
`cloiure/core$generate_class` reports **992** either way -- in two minutes rather
than forty, so a **hand patch to the emitted `.clj` can be priced before any
decompiler change is written**. That is how the static-initialiser `let` in
`generate_class` was priced at 138 and the three `dotimes` loop-exit
continuations at a further 66. It compiles 44 original files and one emitted, so
take the round's number before believing a close.

**`ambiguity.py` is what `doc/DIALECT.md` is built on.** It compiles each pair
of source forms twice and sorts the pair by what survives: 29 probes today,
**19 `IDENTICAL`** -- no information reaches the class file, so the decompiler
invents an answer -- 1 recoverable only from the debug tables, 9 recoverable
from the code. The 19 are the questions a canonical dialect answers by not
having two forms, and they are why 26k of this decompiler's 92388 lines exist.

**`equiv.sh` is what keeps `iterate.sh` interpretable.** A round builds round
N+1 with round N's own recompiler, so a divergence between `javac` and `javar`
would arrive as drift that no decompiler change could explain. It compiles the
same sources twice with identical flags and compares every class bytewise:
**2957 of 2957 on the modules here -- the two Java modules plus
`alliin.cloiure`'s 812 Java classes -- and 9872 of 9872 across the
nine JDK modules of `origsrc`, 12829 in all, zero differing.** Byte equality is
stronger
than the semantic equivalence it is standing in for. Run it after any change to
`alliin.recompiler`.

**`cljround.sh` has a control floor and it is the first line to read.** It
AOT-compiles the *shipped* `.clj` sources with the compiler `clojure.jar` ships
-- upstream's, not ours -- and compares against the reference build before it
compares anything of ours: 117 classes, byte differ=2, instruction differ=0. If
that line moves, upstream's compiler or its jar changed and no emitter number
in the run means anything. The harness takes only the decompiler from
`build/modules` and builds everything else against upstream `/root/clojure`, so
neither `CLJ_NAMESPACES` nor the Cloiure rename can reach its class names, and
the `.clj` it recompiles is emitted with the `clojure.` prefix its input
carried.

**One decompile of a single class is 2 seconds** with `-only=<pattern>`, against
three minutes for the module, which is what makes instrumenting a rule
affordable. It writes no files -- it does the analysis and discards it -- so it
answers "what did the rule decide" and not "what did the output look like".

**`measure.sh` is the one to reach for.** It decompiles `rtg`, runs the three
checks no corpus number can see, compiles the result and compares it against the
reference build both ways, printing four lines and the paths of everything
verbose. Given a base decompile it compiles only the files that differ --
seconds rather than 83 -- and its `cmp.txt` names the gain and the loss per
class, so comparing two builds is a `comm`, not a second measurement.
`files=0` means the change is genuinely inert.

**Everything temporary lives in `.tmp/`, not in `/tmp`.** Every script
under `test/` sets `ALLIIN_TMP=${ALLIIN_TMP:-$TOPDIR/.tmp}` and puts its
work directory, its `cdiff.N`/`jdiff.N` and its caches there; `.tmp/` is
gitignored, so the tree stays clean and a worktree's temporaries stay with the
worktree instead of colliding in a shared `/tmp`. Override with `ALLIIN_TMP` if
a run needs a different disk. These directories are large -- a corpus decompile
is gigabytes -- so delete them when a round is finished.

`test/classify/` holds the analysis tools, all reading a work directory left by
`KEEP=1 ./test/roundtrip.sh` or by `bulk.sh`:

| | |
| --- | --- |
| `pool.py` | the constant-pool front, bucketed and attributed |
| `frames.py` | the `StackMapTable` front, per class, method and pc |
| `strict.py` | everything except `Code` and the debug tables |
| `equiv.py`, `audit.py` | provable semantic equivalence, and a check of it |
| `sem.py`, `only.py`, `hunks.py`, `opcodes.py` | ranking what is left, by different questions |
| `noexit.py` | `while (true)` with no exit -- a dropped exit no sweep can see |
| `ifarg.py` | the operand-stack depth at every branch target -- the `if` in argument position, counted |
| `insn.py`, `insnfam.py` | the instruction front hunk by hunk, and each hunk's family |

`doc/INSTRUMENTS.md` documents each of them and, more importantly, **the ways
they have silently lied**: stale javap memos, a `differing.u` missing its
`.class` suffix, `lib.sides` memoising across work directories, a missing
`probeflat` symlink putting every class in the wrong-program bucket. Read it
before trusting a number that surprises you.

Three greps over a decompile catch what no corpus measure can. `grep -rn '^\s*;$'`
finds a dropped exit (**one** expected, `SeedGenerator`'s empty
`synchronized`); `grep -rh '\$AL:'` finds a method the decompiler gave up on
(**none** expected); `test/classify/noexit.py` finds a loop whose exit was structured
away (**five** expected, all genuine daemon loops). `measure.sh` prints all
three.

`ALLIIN_TRACE=<substring>` prints one line per pass whose statement tree changed,
which is what answers "which pass did this". It is the one deliberate `getenv`
in the tree; `grep -rn 'getenv(' src` before committing, because a debug print
gated on an environment variable is inert on every ordinary run and survives
indefinitely.

## What the evidence is

Almost every fix below has the same shape, and it is worth stating once. A pass
rewrites A into B on a structural pattern that holds for two different sources,
and the class file already says which one was written. So when a pass folds A
into B, the first question is what javac emits for each of them -- and if the
answer is the same instructions, no measurement here will ever justify a change,
which is the whole reason `!(a || b)` against `!a && !b` is left alone.

Four kinds of evidence recur:

- **The dup.** javac evaluates a receiver, an array and index, or a value once
  and duplicates it when the source wrote one expression, and loads it twice
  when the source wrote two statements. That decides compound assignment on a
  field and on an array element, the array initializer, the synthetic null
  check, the assignment folded into a return, and half of the fold family. For
  an `int` local there is no dup and the same question is asked of `iinc`.
- **Bytecode order.** javac lays the then-branch immediately after the
  conditional jump and the else-branch after it, writes a loop's exit code after
  the loop, and writes an `else` last. Comparing where two subtrees start is
  what orients if/else, ternaries, switch cases and loop extraction. Compare
  *medians* rather than starts wherever a stray offset can leak in -- a pattern
  binding, a resugared switch, expression folding across branches.
- **The jump that is only in the instruction sequence.** `removeGotos` deletes
  goto blocks during CFG construction, so a written `continue`, a written
  `break`, an empty branch and a `while (true)` back edge survive only in
  `root.mt.getInstructionSequence()`. `MethodProcessor` calls
  `releaseResources()` before anything renders, so a render-time rule needs
  `IfHelper.markJumpFollows` to record the answer while the sequence is alive.
- **The LocalVariableTable.** Whether the source declared a variable, where its
  scope ended, and which slot javac gave it. Rules keyed on it are inert on `rt`
  by construction, which is correct: without debug information there is no
  evidence the source declared anything.

**This pipeline destroys facts, and that is a design property rather than a list
of bugs.** Six times in one stretch a rule failed because something true earlier
was gone by the time the decision was made, in both directions: `split`, `src`,
`seconds` and `EXACT` were facts about the *original* that wrongly survived a
rebuild, and the nesting loop discarding a resugarer's own line and `ifCore`
erasing the `:when`/`when`-in-body distinction are the rebuild's own facts being
lost downstream. **The emitter is a sequence of rewrites over a text, and a text
carries no provenance**: `CloiureBody` renders with the instruction sequence in
hand, `CloiureSugar` sees only the rendered string, and every channel between
them is keyed on that string. So the general question to ask of any rule is not
only "what does the class file record" but **"is that still visible where the
decision is taken, and can it be carried there without a text key"** -- and the
answer is no wherever two source shapes render alike, which is exactly the case
a resugar exists to tell apart.

**The bytecode has corrected a source-level reading three times in four rounds.**
"One out-of-order cut near the front costs thirty" was a sequence skimmed for its
first offender; "`core/Vec` emits a `reversed()` the reference lacks" was method
order; and "`pprint_ns_reference$fn__1` is a clearing
store rather than the recur-duplication mirror" was **the mirror after all**,
the reference carrying 1 back-edge against our 2 -- a correction of a correction,
and both were read off a diff rather than off the instructions. Each was read off the source
or off a diff head rather than off the instructions. **Print the bytes before
naming the mechanism**, not only before deriving an offset.

**Key a recorded fact on a bytecode offset, not on a statement.** `prettifyIfs`
and `reorderIf` run from `ClassWriter`, after `MethodProcessor
.releaseResources()`, so a shape they build cannot be found in the tree while the
instruction sequence is alive -- three separate attempts to hang a flag on the
`IfStatement`, on the exiting if's next sibling, and on every `Statement` all
found nothing for `keytool/Main`, because no node carried that offset range yet.
`IfHelper.recordJumpOffsets` stores two maps on the `RootStatement` instead --
every `goto`'s target, and every jump's sources by destination -- and the render
asks the maps what it would have asked the sequence. Nothing downstream can
invalidate them, because they are facts about the input. 20 lines, one pass, and
it is the way to reach any rule whose shape only exists after `MethodProcessor`.

Two process rules follow. Do it at render time where the answer is only a
spelling -- no edges move, nothing downstream of structuring is disturbed, and
the whole change is one comparison. And when a rule looks like it is not firing,
check whether an earlier pass has already answered the question: the iinc rule
had four sites and the compound-assignment rule two, and fixing one at a time
only changes which pass does the damage.

## What has been fixed

`doc/RULES.md` is the index of the rules now in the decompiler,
grouped by what they touch, with the evidence each keys on and what it was
worth. It is 1700 lines and is not loaded into context automatically; read the
section that covers a pass before touching it, and append there when a rule
lands. The sections are:

- Branch orientation and if shape
- continue, break and the jumps that only exist in the instruction sequence
- Loops
- Decomposition
- Switches
- Returns and exits
- Folds
- Casts, overloads and inference
- The last of the error columns (2026-08-22/23)
- Variable declarations and slot allocation
- Nested, local and anonymous classes
- Class members
- Initializers, fields and constants
- The constant pool
- Annotations
- Asserts, and the crashes that hide method bodies

The three files divide as: this one carries the mechanics, the state of the
front and the rules of engagement; `doc/RULES.md` is what the decompiler now does
and why; `doc/NOTES.md` is the chronological record of how each of it was arrived
at, including the dead ends that did not become rules.

## Class file versions

Everything version-dependent is in `code/BytecodeVersion.java` and every
predicate there is a `>=`, so a bumped major number is transparent: a forged
copy of this project's own 427 classes with the major set to 70 (JDK 26)
decompiles to output byte-identical to the major-69 original. The `MAJOR_*`
constants are documentation -- nothing reads them -- and run to 26.

What a format bump actually costs is not a version gate but a parse failure,
and there is no such thing as a partial one. `ConstantPool` throws on a tag it
does not know; before 2026-08-24 that was a `RuntimeException`, which no
handler caught, so one unreadable class in a jar aborted the whole run and
wrote nothing at all. It is an `IOException` now, which reaches the handler
`StructContext.tryLoadClass` already had, and the two places that assumed
every named class loads -- `getOwnClasses` and `ContextUnit.save` -- skip it
with an ERROR naming the class. A jar with one unreadable class now decompiles
the rest.

Unknown *attributes* were always safe: `StructMember.readAttribute` discards
the body of anything not in `ClassAttributeRegistry`, so a new class attribute
costs nothing. New access flags are safe by masking -- `CLASS_ALLOWED`,
`FIELD_ALLOWED` and `METHOD_ALLOWED` in `ClassWriter` are allow-lists, so
`ACC_IDENTITY` on a class and `ACC_STRICT` on a field render as nothing rather
than as `synchronized` and `strictfp`. Both were tested by forging the flags
onto a major-70 class.

The one thing not covered is a new *opcode*: `StructMethod`'s decoder is a
chain of ranges with a fall-through, so an unknown opcode decodes as a
zero-operand instruction and produces silent garbage rather than an error.
Nothing in the corpus exercises it, and it would want a repro before a fix.

## javac

`lib/src.zip` beside the JDK on `PATH` -- the same zip `mkcorpus.sh` unpacks to
build `rtg` -- holds the whole JDK and not just `java.base`. 368 of its files
are `jdk.compiler`, which is javac's own source. Since the goal here is
inverting javac, that is the specification rather than a hint, and reading it
is often cheaper than another experiment:

```bash
unzip -q /usr/lib/jvm/default-jvm/lib/src.zip 'jdk.compiler/*' -d /tmp/javac
```

Where the answers are. `jvm/Gen.java` is the code generator -- `visitIf`,
`visitConditional`, `genLoop`, `visitAssignop` -- and is what settles a
question of the form "does javac emit the same instructions for A and B",
which this file has answered by experiment a dozen times.
`jvm/ClassWriter.java` decides which attributes get written; its
`writeMemberAttrs` is four lines and is what explained the anonymous-diamond
`Signature` after a matrix of eleven test classes had only outlined it.
`comp/Lower.java` desugars inner classes, captures and assertions,
`comp/LambdaToMethod.java` the invokedynamic shapes, `comp/TransPatterns.java`
pattern matching, and `comp/Attr.java` with `comp/Resolve.java` carry the
overload and inference rules `InvocationExprent` keeps having to reproduce.

Read it against a repro rather than instead of one. The diamond note was wrong
for a session because its two-line repro was real and the rule drawn from it
was not; what the source supplied was the missing condition, and the repro is
what confirmed it.

## Toward a specified API

The *specification* half of the decompiler would be a fourth `alliin.*` module,
standing to it the way `java.compiler` -- `javax.tools` and `javax.lang.model`
-- stands to the `jdk.compiler` that merely implements it. **That precedent is
now half retracted here**: `alliin.recompiler` vendored `java.compiler` into
itself on 2026-09-02 rather than requiring it, so the platform's own split is a
model this project has already declined once, for the reason that a module
required from outside is a dependency and the goal was `java.base` alone. A
specification module of our own would not have that problem, being ours to
version, but the argument for splitting is weaker than it was. **It cannot be
carved out of what is here anyway, and the reason is measurable.** The packages that look like an API are not one:
`decompiler/api/**` imports `decompiler.struct` in 7 files, `decompiler.util` in
6, `decompiler.main` in 3, and `decompiler.modules.decompiler.stats`,
`decompiler.code.cfg`, `decompiler.main.rels`, `decompiler.struct.gen`,
`decompiler.struct.attr`, `decompiler.modules.decompiler.vars` and
`decompiler.modules.decompiler.exps` besides; `decompiler/main/extern/**` reaches
`decompiler.struct.gen` three times and `decompiler.modules.decompiler.vars`
once. It is a **plugin SPI that hands out internal types**, not a surface that
could stand in its own module -- a specification module extracted mechanically
would `requires` the implementation it is supposed to specify.

So the split is a design job, not a move, and the shape it wants is the one
`javax.tools` already demonstrates: a small vocabulary of interfaces that names
inputs, outputs and diagnostics without naming a statement tree. Two facts make
it cheaper than it sounds. The exports are already only five packages, so the
blast radius of a redesign is bounded and visible. And nothing in the corpus
machinery depends on the API packages at all -- `sweep.sh`, `roundtrip.sh`,
`probe.sh` and `bulk.sh` all go through `ConsoleDecompiler` -- so the API can be
rebuilt without touching a single measurement.

Until then the honest statement is: **`alliin.decompiler` is an implementation
with a built-in language SPI**, and there is no specified API.

## Runtime dependencies

**All three modules require `java.base` and nothing else**, as of 2026-09-02.
`java -p build/modules --describe-module <m>` prints `requires java.base
mandated` and no other line for each of them. What each had to give up:

**`alliin.decompiler`** lost `jdk.zipfs` when loadable plugins were removed.
`JarPluginLoader` was the only `FileSystems.newFileSystem` caller in the tree,
and 131 lines went with it -- `JarPluginLoader`, `InJarClassLoader`,
`JarPluginSource`, `ServicePluginSource`, `PluginSources` and
`api/plugin/PluginSource.java` -- along with `uses decompiler.api.plugin.Plugin`.
Jars are read with `java.util.zip.ZipFile` and the runtime image through
`util/JrtFinder.java`'s `jrt:/`, both inside `java.base`.

**`alliin.recompiler`** lost `jdk.zipfs` with `--release`, `ct.sym` and
`--multi-release`, and lost `java.compiler` by vendoring it. `javax.lang.model`
is `recompiler.lang.model` and `javax.tools` is `recompiler.tools`, 116 files.
Jars now go through `ZipFile`: `JavacFileManager.ArchiveContainer` indexes every
entry once at construction, and `PathFileObject.ZipFileObject` holds the
`ZipFile` and the entry name with a **synthetic** default-filesystem path as
identity, never opened, which is what keeps all six `instanceof PathFileObject`
sites working untouched. Two things it cost, both deliberate: **`.jmod` on the
module path is gone**, because a jmod's `classes/` root can only reach the
location model as a `Path` inside a zip filesystem -- modular jars on `-p` do
survive -- and **the module is no longer discoverable as a platform tool**,
since it provides `recompiler.tools.JavaCompiler` rather than the platform's.
Annotation processing went at the same time, 3103 lines; `-proc:` survives as a
hidden no-op because five scripts under `test/` pass `-proc:none` to `javar`.

**`alliin.cloiure`** lost `java.desktop`, `java.sql`, `java.xml` and
`jdk.unsupported`, all by deletion rather than by reflection.
`cloiure.inspector`, `cloiure.xml` with `cloiure/lang/XMLHandler.java`,
`cloiure.java.browse-ui`, `bean`, `resultset-seq`, `set-break-handler!` and
`browse-url`'s Desktop and Swing arms are gone. The one place deletion was not
available is `cloiure.instant`: `core.clj` gated `(load "instant")` behind
`java.sql.Timestamp` resolving, so dropping the module would silently have
stopped `#inst` literals working in both directions. The gate went instead of
the namespace, and only the `Timestamp` half of `instant.clj` with it. There is
no `sun.misc.Unsafe` anywhere in the module.

**A second language is built in, not discovered.** `LanguageSpec` --
a chooser, a graph parser, a `StatementWriter` and an output extension -- is the
seam `ClassesProcessor` and `Alliin` already consult, and `PluginContext
.findPlugins()` now registers a fixed built-in list rather than scanning. That
seam had **no implementor at all** until Cloiure: `LanguageChooser` had zero,
`new LanguageSpec` was never called, so `spec` was always null and the writer was
always `ClassWriter`.

There was a `mkimage.sh` here that jlinked the modules into a ~39 MB
runtime, with a ~53 MB variant carrying `jdk.compiler`, `jdk.jartool` and
`jdk.jdeps` so the development cycle needed no JDK installed. It was an
experiment and it is gone; everything now uses the JDK on `PATH`.

## Layout

`src/alliin.decompiler/share/classes/` is the first module's source root:
`module-info.java` at its top and the package root beside it, so every path in
the list below is under `src/alliin.decompiler/share/classes/decompiler/`.

`src/alliin.recompiler/share/classes/` is the second module's source root, laid
out the same way. Its packages are javac's with the platform's names retired
the way Vineflower's were: `com.sun.source` is `recompiler.source`,
`com.sun.tools.javac` is `recompiler.javac`, `com.sun.tools.doclint` is
`recompiler.doclint` and `sun.tools.serialver` is `recompiler.serialver`.
**That rename is load bearing and not cosmetic.** A module carrying
`com.sun.source.tree` cannot resolve at all: `java.compiler` declares `uses
javax.tools.JavaCompiler`, service binding pulls the platform's `jdk.compiler`
into the boot layer, and the boot layer refuses two modules with the same
package -- `LayerInstantiationException: Package com.sun.source.tree in both
module alliin.recompiler and module jdk.compiler`. `--limit-modules
alliin.recompiler` also works and was rejected, because it would have to ride
on every command line forever.

Two edits were needed beyond the rename. `jdk.internal.opt.CommandLine` is
qualified-exported to `jdk.compiler` and nothing else, so its one file is folded
back into `recompiler.javac.main` where it lived before JDK 14, and `Main`'s
bare `UnmatchedQuote` became `CommandLine.UnmatchedQuote`. Five `package-info.java`
carried only javadoc, so javac emitted no class for them and they are gone;
`recompiler/serialver/Res.java` appeared, an auxiliary top-level class the
decompiler gives its own file. 370 imported sources, 366 after convergence, and
472 once `java.compiler` was vendored in as `recompiler.lang.model` (98 files,
after dropping 5 `package-info.java` that carry only javadoc) and
`recompiler.tools` (18).

- `main/` — driver. `Alliin`, `ClassesProcessor`, `ClassWriter` (source
  output), `DecompilerContext` (thread-local config/state), `rels/` for
  nested-class, lambda and initializer reconstruction.
- `struct/` — class file model: `StructClass`, `attr/` attributes, `consts/`
  constant pool, `gen/` type and descriptor handling, `gen/generics/` signatures.
- `code/` — bytecode instructions and `cfg/` control flow graph.
- `modules/decompiler/` — the actual decompilation. `stats/` statement tree,
  `exps/` expression tree, `flow/` and `decompose/` graph-to-statement
  structuring, `vars/` variable naming and typing, `sforms/` SSA-ish dataflow.
  The `*Helper`/`*Processor` classes here are the transformation passes.
- `api/` — plugin and pass-registration surface; `main/plugins/` loads them.
- `util/` — `TextBuffer` (output buffer, tracks line mapping), collections,
  `token/` source-token metadata.

Biggest and most delicate: `main/ClassWriter.java`, `modules/decompiler/vars/
VarDefinitionHelper.java`, `modules/decompiler/exps/InvocationExprent.java`.

`main/cloiure/` is the Cloiure emitter and is the newest thing here:
`CloiurePlugin` registers the `LanguageSpec`, `CloiureNames` demunges and
decides what is a Cloiure class, `CloiureUnit` groups a namespace's classes
behind its `__init`, `CloiureWriter` renders the namespace, `CloiureBody`
renders one function body and `CloiureSugar` resugars the macroexpansions that
body came back as -- `and`/`or`, destructuring, `#()`, `if-let`/`when-let` and
the syntax quote -- because each of them consumes reader gensyms the expansion
does not, and those name every generated class. `doc/RULES.md` has its own
section.

`src/alliin.cloiure/share/classes/` is the third module's source root, laid out
the same way. Its packages are Clojure's with the upstream names retired the
way Vineflower's and javac's were: `clojure` is `cloiure`, `clojure.lang` is
`cloiure.lang`, `clojure.asm` is `cloiure.asm` and `clojure.java.api` is
`cloiure.java.api`. **Source and compiler had to move together**, because the
compiler emits a reference to `cloiure.lang.RT` into every class it compiles
and every `.clj` names `cloiure.core`; the build is the check, since stage two
AOT-compiles with the module stage one just built. The `.java` sources are the
runtime and the compiler; the `.clj` sources are the standard library, and
`make/conf/cloiure-build` holds the order they AOT-compile in.

**`clojure` survives in this module in five places, and each names something
foreign.** `cloiure/tools/deps/interop.clj` shells out to the external
`clojure` CLI and speaks its `:clojure.exec/*` protocol;
`cloiure/repl/deps.clj` names `clojure.tools.deps/create-basis` and two more
symbols resolved *in that other process*; `cloiure/java/basis/impl.clj` reads
the `clojure.basis` system property the CLI sets; `cloiure/main.clj` and
`Compiler.java` name `clojure.spec.alpha`, a library this module does not
contain; and twelve docstrings link to `clojure.org`, `code.google.com/p/clojure`
and `kotka.de`. Nothing else.

## Style

Match what is there, because the decompiler will enforce it anyway: 4-space
indent, no tabs, no trailing whitespace, no comments.

The indent width is not a convention you can apply by hand — it is emitted by
the decompiler, from the `indent-string` default in
`main/extern/IAlliinPreferences.java`. Changing the style means changing
that default, rebuilding, and adopting the re-emitted sources; editing the
sources alone would be reverted by the next round-trip.

Line wrapping is off: `preferred-line-length` defaults to `Integer.MAX_VALUE`,
so one statement is one line, however long. That is a statement about `.java`
only -- the Cloiure writer registers no `NewlineGroup` at all, so `-pll` cannot
reach a `.clj`, and the line breaks a `.clj` does carry are placement cuts. Statements are not broken across
lines to fit a width. 582 lines exceed 160 characters and the longest is 5369
(the `stack_impact` table in `code/interpreter/InstructionImpact.java`).

The wrapping engine itself is still present in `util/TextBuffer.java` —
`reformatGroup` and the `NewlineGroup` tree, which also carry the bytecode
line mapping — and only its threshold is unreachable. Passing `-pll=160`
restores the old wrapped output, so this is a default, not a deletion.

## Register

This applies to commit messages, to entries in this file, in `doc/RULES.md` and
in `doc/NOTES.md`, and to what is said in the chat. The register of this file is the
register to write in: the whole document is prose in it, so when in doubt,
match the paragraph above whatever is being written.

Lead with the finding, not the search that produced it. `SimplifyExprentsHelper
.isAssignmentReturn` after all, then why it looked otherwise. A reader wants
the conclusion first and the derivation only far enough to check it.

Numbers instead of adjectives. "19 classes, 730 differing to 714 and 89.96% to
90.19% inverted, both sweeps flat" carries what "a significant improvement"
does not, and it can be checked. Name the classes, the files and the offsets;
`13 282 285` becomes `13 284 285` is the whole argument in one line.

Say what was verified and what was not, and separate a real regression from the
bookkeeping. A file that starts compiling enters the roundtrip comparison and
is reported as newly differing; calling that damage is wrong, and so is
quietly leaving it out. State which of the three checks was run and what each
said.

Keep the dead ends and the reason each failed. They are the expensive part of a
session and the only thing that stops the next one repeating them. Four
approaches to the capture cluster, and the sweep cost of each, is worth more
than the one that worked.

Correct this file plainly when it turns out to be wrong. Two of the four passes
cleared by experiment for the return-inside-try cluster had not really been
cleared; the fix is a paragraph rewritten and a sentence in the commit message
saying so. No apology, no tally, no hedge left behind to be safe.

Don't narrate the work while it is running. Surface text at the points where a
decision was made or the user could change the plan, and once at the end. A
finished piece of work is a short paragraph on what it was, what the fix is,
and a table of the numbers -- not a walk through everything that was tried in
the order it was tried.

No praise, no emoji, no exclamation, no "I hope this helps". A sentence that
says only that something went well is a sentence carrying no evidence.

## History

Commit `8a6f8da` holds the original hand-written sources, before they were
replaced by the converged output. `git diff 8a6f8da HEAD` shows what
decompilation costs — mostly comments and blank lines.
