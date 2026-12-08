# The corpora

The round-trip above only ever feeds the decompiler code it already emits, so
it cannot find a bug in a construct this project does not itself contain. The
corpora are the counterweight: large bodies of third-party code, measured by
recompiling the decompiled output and counting what javac rejects.

```bash
./test/mkcorpus.sh           # build test/corpus/rt.jar and test/corpus/rtg.jar
./test/sweep.sh rt           # decompile, recompile, compare against the baseline
./test/sweep.sh rtg --save   # record current counts as the new baseline
```

Both are the eight modules named in `test/corpus/modules` -- `java.base`,
`java.compiler`, `jdk.compiler`, `jdk.internal.opt`, `jdk.jartool`, `jdk.jdeps`,
`jdk.jlink` and `jdk.zipfs`, **9851 classes** from 4194 source files -- compiled from
`lib/src.zip` beside the JDK on `PATH`, and the only thing that differs between
the two jars is the debug information. `test/corpus/rtg.jar` is built
with `-g:vars`, so `LocalVariableTable` and `LocalVariableTypeTable` are present
and the output carries real names and generic local types, and **nothing else
is**. It was `-g` until 2026-08-26: decompiling both jars with the same build
gives **byte-identical output across all 3388 files** of the then `java.base`-only corpus, so `LineNumberTable` and
`SourceFile` reach nothing the decompiler emits, and dropping them makes the
pair differ in exactly one attribute rather than three. The cost is that bare
`-g` is what build tools actually pass. Note also that javac with **no** flag is
`-g:source,lines` — vars is opt-in — so an unflagged build carries no variable
evidence and behaves like `rt` here. `test/corpus/rt.jar` is built with
`-g:none`, so names come out as `var1`, `var2` and locals lose their generic
types — what the JDK itself ships.

Build them on the machine that runs the sweeps. The jars carry the platform's
own constants -- `Architecture.isX64`, `UnixConstants.O_DIRECT` -- so a corpus
built elsewhere reports six classes of pure noise against a local reference
build.

Building both from one source tree is what makes the pair a controlled
experiment: a movement on one and not the other is the debug information and
nothing else. It needs the JDK's sources installed (`apk add openjdk25-src`) or
`JDK_SRC_ZIP` pointing at a src.zip, and compiling the sources of the JDK we
already run keeps the class files readable by this toolchain. About thirty
seconds each.

**Multi-module is a build shape, not a comparison shape.** javac takes at most
one `--patch-module` -- *"too many patched modules, use --module-source-path"* --
so every build here is per module: `test/mkcorpus.sh`, the reference build,
`test/roundtrip.sh`'s probe and `test/sweep.sh` all pass
`--system=none --module-source-path <dir> -m <the eight>`. Everything downstream
is **flat**: the eight share no package, so 9851 class files land at 9851
distinct paths, and every class id, every `differing.u` entry and every
`test/classify/` tool keeps working on the package path alone. **The module list is
part of `test/roundtrip.sh`'s cache key**, because everything cached is a function of
it -- the unpacked originals, the reference build, its flattening and the modmap.
It was not, until `jdk.jartool` was added; without it the reference build would
have kept the old module set and every new class would have read as `noref`. The jars are flat too.
What the flattening costs is two small files `test/mkcorpus.sh` now writes beside
them, both gitignored:

- `test/corpus/modmap`, one line per original source, `<package path> <module>`. It
  is what puts a flat decompile back into module directories, and what
  `test/probe.sh` reads to pick the one module it patches.
- `test/corpus/moduleinfo/<module>/module-info.java`, the seven module declarations.
  They are not in the jars -- `test/mkcorpus.sh` excludes `module-info.class` -- and
  a module source path build will not start without them.

Three consequences worth knowing before touching any of it. javac prints
**absolute** paths under a module source path build where the single-module
build printed the `./`-relative names it was given, so both `test/roundtrip.sh` and
`test/sweep.sh` normalise `$WORK/...` back to `./<module>/<path>` before anything
greps for a failing file; getting that wrong reports *"compile failed with no
attributable file"* and substitutes nothing. A class the JDK declares beside
another in one source file has no `modmap` entry of its own, so the staging
falls back to the **package**, and dropping it instead leaves the module short
of a class the rest reference -- that fallback is 37 files and 24 substitutions
against 61. And `test/roundtrip.sh`'s `javap` comparison runs under `xargs sh -c`,
which sees only what is exported: the run that exported `REF` but read
`$REFFLAT` javap'd an empty path for every class and reported **1437 differing
where the truth was 143**. The WARNING line it prints for that names the count
and goes to stderr, so never read a corpus run through `tail`; tee it.

**The `rt` side is the front, and it was re-measured on 2026-08-27 over the
seven-module corpus.** Every number in the paragraph this replaces was from a
376-differing snapshot on a corpus that no longer exists; the state when it was
re-opened was **431 differing of 9850, 219 provably equivalent, 212 semantically
differing -- 95.62% and 97.85% inverted**, against `rtg`'s 65 / 62 / **3** at
that build. **Measured again at `d8fc62c` on 2026-08-28, after five rt rules:
314 differing, 168 provably equivalent, 146 semantically differing -- 96.81% and
98.52%**, against `rtg`'s 63 / 61 / **2** unmoved. The buckets that remain are
73 `instruction count`, 49 `slot collision` and 24 `code`, and the
`branch target` bucket -- the wrong-program detector -- is **empty**. Take an rt
baseline from master head, not from a previous work directory: two agents
measuring on either side of one rule reported 426 -> 411 and 349 -> 329, and the
combined truth is neither sum.
`test/bulk.sh` over a whole-corpus decompile is what produces it (`NOTES.md`, "The rt
front, ranked"), and run the same way over the *rtg* decompile it reproduces
`test/roundtrip.sh` exactly, which is what bounds the rt side: **the rt-only headroom
is 366 classes strict and 209 semantic**, and there are only **3 shared
semantically differing classes in the whole corpus** -- `JavaCompiler`,
`JavacParser` and `ConcurrentSkipListMap`, every one of `rtg`'s. So the rt mass
is what debug information supplies and the class file does not, and the question
per rule is what the class file says *instead*. Three answers, in order of what
they were worth: **a field name** (the `val$` capture field, 239 classes), **the
slot** (`getVarOriginalIndex`, present whatever the `-g` setting), and **the
instruction sequence**. Five LVT-gated rules ported to `rt` by replacing a range
test with a slot test. **The recorded 63-class interface-typing cluster is
closed** -- `invokevirtual` is now "more" in 1 class and `invokeinterface` in
none -- and nothing has replaced it: `only.py` on `rt` tops out at **4
carriers**, the same exhaustion `rtg` reached. What was left was slots -- 5542
slot hunks against 2859 code hunks -- and `hoistOverSlotOrder` has since taken
**99 classes strict and 54 semantic** of it in one rule, on the fact that
javac's register allocator is a bump allocator and slot order is therefore
declaration order. Re-ranked after it, `rt` is **300 differing, 156 cleared,
144 semantically differing**, `split.py` is 3748 slot hunks against 1754 code,
and the `slot collision` bucket is **79 to 50 with its arithmetic flipped** --
53 merges against 25 splits before, 20 against 30 after, so what is left is
mostly variables we declare and the source did not.

**The LVT gates were swept by counting rather than by reading**, and the sweep
is finished -- `NOTES.md`, "The LVT-gate sweep, counted" and "...finished".
`hoistOverSlots` fires **4430** times on `rtg` and **0** on `rt`, the `rt` port
covers **1353** of them, and disabling it on `rtg` costs 63 differing to 132 and
an `errfiles`, so declaration hoisting is the largest LVT-gated family by an
order of magnitude. **Count firing points, not bails**: the recorded 2939
`moveIntoLoopInit` bails on `rt` were an early return with
`moveIntoLoopInitNoLVT` running straight after, and the real counts are 125 on
`rtg` against **181** on `rt`. `grep -n 'hasLVT()\|NoLVT'` finds the already
ported ones in one step.

**What ports is a slot-number question; what does not is a range question.**
The four rules that landed -- `slotNeverLoaded`, `hoistOverSlotOrder`,
`bindingSlot`, the pairwise hoist -- all ask which slot a variable has or
whether anything is stored to it, and `getVarOriginalIndex` plus the instruction
sequence answer exactly. The four gates left ask where a scope starts and ends,
and the sequence's use spans are coarser than scopes wherever a slot is reused:
`keepDeclaredBefore` (790 firings) ports in six lines using the existing
`liveInSpans` and is **0 files on both jars**, because 783 of its 789 `rt` calls
clear the map anyway; `distinctByLVT` (291) needs names; `scopedBranch` (31)
needs ranges; and `aboveMonitor` (4) *looks* like a slot test but reads its
`lvt` from `findLVT(varindex, body)`, a containment query, so substituting the
slot pushes a declaration into a `synchronized` its uses outlive -- **3 error
files**. Check which kind of question a gate asks before porting it.

**A synthetic field name is not debug information.** javac keeps a captured local
in a field named `val$` + the local's name, and `test/corpus/rt.jar`'s `Executors$1`
declares `final PrivilegedAction val$action` either way. `insertLocalVars`
derived that name in the *other* direction, from the enclosing method's
variable, so every anonymous and local class recompiled with `val$var0` --
`putfield`/`getfield` at 294 and 290 classes, nine times the next signature.
Reading it back is 239 classes and it restores the source's own variable names
on a no-debug decompile.

**On `rt`, a local's declared type is read from the conversion javac did *not*
emit.** Six rules now answer it and they share that shape: the invocation owner
(`Gen.binaryQualifier` clones the symbol onto the qualifier's own type -- 148
classes), the capture parameter (11), the descriptor position an `int` local
reaches with **no** `i2b`/`i2c`/`i2s`, a for-each variable being `Object` unless
the class file **casts** the element (`Iterator.next()` erases to `Object`, so
javac casts to whatever the variable is declared as and casts to nothing when it
is `Object`), a resource's type from the owner of the `close()` the
try-with-resources desugaring ate, and a pattern temporary being synthetic only
when its slot is the higher one.

**Only a descriptor is evidence for narrowing.** Reading `VarTypeProcessor`'s own
`upperBounds` instead is **4 gained against 18 lost**: that map is filled during
the type fixpoint from *derived* expression types and only ever meets downwards,
so one early iteration types `var3 < var2 ? var3 : -1` from the constant arm and
pins `CharacterData00.digit`'s `var3` at `BYTECHAR` forever, taking `Integer`,
`Long`, `Arrays`, `URI`, `TimeZone`, `LambdaMetafactory` and a dozen more with
it. The rule collects its own map from four descriptor positions instead --
invocation argument, field store, array-element store, return.

**The raw generic local is closed, and none of it needed a type argument
inferred.** The ceiling was measured at **8 classes** by hand-patching the
declaration and recompiling; 7 were taken. `TransTypes.visitApply` translates
each argument against the *instantiated* formals, so
`Hashtable<String,Vector<..>>.put(e.getKey(), v)` compiles to
`getKey ; checkcast String ; put` -- rendered over the raw declaration the formal
is `Object` and the instruction is lost, and writing `put((String)e.getKey(), v)`
over the **raw** declaration reproduces the reference byte for byte. Same for
lambdas: the invokedynamic's third bootstrap argument already **is** the
instantiated method type. The list of ten recorded here was wrong on two --
`CompletionStage` and `Collectors` are javac's **lambda deduplication**
(`LambdaToMethod.DedupedLambdas`) defeated by an inconsistently rendered cast,
two textually identical source lambdas coming back with the cast doubled in one,
so javac emits a fourth synthetic where the reference has three. The eighth
class is unreachable as posed: `IntFunction<T[]>` and `IntFunction<Object[]>`
erase identically, so the class file carries no evidence at the declaration at
all.

`split.py` is 249 both / 72 slots-only / 61 code-only; excluding equiv-cleared
classes no code-hunk signature has more than **4 solo carriers**.

**The `goto` signal on `rt` is `Code.endScope`, confirmed by repro.** `endScope`
calls `curCP()`, which resolves the pending jumps at that pc and sets `fixedPc`,
so a block that declares a local of its own **pins whatever was still pending at
its end**; a block that declares none leaves the chain pending, and
`Gen.genLoop`'s `code.resolve(code.branch(goto_), startpc)` merges it into the
back edge and patches it straight to the loop head. Two visible forms: a
conditional jumping to the loop head directly (`Inet6AddressImpl` `50: ifeq 19`
against our `50: ifeq 81` with `81: goto 19`), and a trailing goto javac would
otherwise elide. Not all of `+goto` is this -- `ConcurrentMap.compute` is
structural.

`test/corpus/dropped` is **gone**. It listed packages withheld from both jars for
having no compile errors and no differing class -- 96 of `java.base`'s 195
packages, 1193 classes and about 16% of the corpus at its largest -- on the
argument that they cost verification time and reported nothing. The argument
was wrong in the one way that matters: a package that reports nothing today is
exactly where the next regression hides, and the saving was small anyway
(decompiling `rtg` 24.3 seconds to 22.2, a whole `test/roundtrip.sh` 53.4 to 48.6,
the sweeps not at all). Two mechanical traps it cost sessions to find are worth
keeping: the match was on the containing directory exactly, so `grep -Ff` over a
list of package paths took every **subpackage** of a dropped one with it -- 72
such collisions -- and dropping a clean package **lowers the inverted
percentage**, because it takes correct classes out of the denominator and leaves
the differing count where it was. Read a differing count across any change to
what is compared, never a percentage.

Baselines are committed, as one line per file:

| | classes | errors | files | recoverable | polymorphic |
| --- | --- | --- | --- | --- | --- |
| `rt` | 9851 | 0 | 0 | 0 | 0 |
| `rtg` | 9851 | 0 | 0 | 0 | 0 |

Both columns were **0 on `java.base` alone** and stayed there for four rounds.
Everything in them arrived on 2026-08-26 with the other six modules -- 78 errors
in 24 files on `rtg` and 114 in 38 on `rt`, 20 of the 24 `jdk.compiler`, because
javac's own source is the hardest thing in the corpus and had never been
decompiled here. Three rounds took `rtg` to 1 error in 1 file and `rt` to 5 in
4; a fourth took **both to zero**, and all five fixes are in
`RULES.md`'s `Casts, overloads and inference` with their derivations in
`NOTES.md` under 2026-08-27. The four remaining causes and what closed each:

- **`Lower`** wrote `var scanner = new TreeScanner() { boolean noClassDef =
  true; ... }`. `raiseDeclaredTypes` collected `getfield Lower$1.noClassDef`
  correctly and threw it away, because it and `VarProcessor.raise` only move a
  type **up**; a `loweredTo` map beside `raisedTo` takes it, and the render
  already writes `var` for an unnameable type.
- **`ExhaustivenessComputer`** lost `Set<RecordPattern> current = new
  HashSet<>(e.getValue())` to `trustedArguments` refusing every `CAST`
  argument. A cast that would be redundant if the source had written it is
  javac's erasure cast, so it is read through instead.
- **`JavacParser`** was two causes. `storeEnd((JCTree)vdefs.last(), ...)`: a
  `? super` capture cannot satisfy a bounded method type variable, so the call
  cannot have been written bare and the `checkcast` names what was. And
  `List.of(mods, toP(...))`: two arguments binding one method type variable pin
  its join, not the first of them.
- **`ClassWriter`**'s `impls.forEach(impl -> ... putClass(impl))` needed the
  lambda cast a raw receiver supplies, and `syntheticParam` blocks
  `rawInstance` for a lambda parameter. Deleting that guard is the recorded
  net-zero trade against `Collectors`; separating the two things `rawInstance`
  does -- erasing the whole call, and opening `getRawLambdaCast` -- costs
  nothing, and `getRawLambdaCast`'s existing refusal of an uninformative
  instantiated method type is what tells the two files apart.

The zero in the table above was measured without a sweep, by the argument the
blast radius supports: a whole-corpus decompile with the round's build differs
from one with its base in **7 files on `rt` and 1 on `rtg`**, every other file
being byte-identical, and every file the baselines named is among them. Those
8 compile with `errfiles=0` under `test/bulk.sh` where the base had 4 and 1. The
committed `test/corpus/*.baseline` files are untouched, so the parent's `test/sweep.sh`
reports the improvement rather than a flat line.

Both sweeps compile with `-XDshould-stop.ifError=FLOW`, so javac attributes
every file before giving up rather than stopping at the first failure. Without
it between a third and a half of the failing files were never attributed and
never counted, and a regression landing in one was invisible to the per-file
comparison, which is the one thing the script exists to do. Numbers recorded
before that change are in `NOTES.md` and are not comparable with these.

The last two columns are the same total split in half, and the polymorphic one
is now empty. It held 174 errors from calls to signature-polymorphic methods --
`invokeBasic`, `linkToStatic` and the rest of the `MethodHandle` intrinsics --
recorded here as a floor with "no source form and never will". That was wrong:
the source form is the cast the call is wrapped in, which is where javac reads
the descriptor from, and writing it recovers every one of them. `test/sweep.sh` still
separates the column by reading the source line javac prints under each error,
so a future regression of the same kind is visible rather than hidden. Drive the
recoverable column, and read "clean" as that column reaching zero.

**Literal byte identity is the last measure, and it is 9499 of 9862, 96.32%.**
It was 8514 when the front opened on 2026-08-29 and 9218, 9340, 9397, 9427,
9444, 9463, 9474, 9484 and 9492 at the rounds before this one; the goal's
threshold is **9665, 166 away, and it is not reachable** -- see `NOTES.md` "The
9665 threshold is not reachable, and the arithmetic that says so". Rolled up
**per class** rather than per extra, everything not already blocked by a settled
wall is **98 pool classes + 9 over-namings + 4 unexplained + 55 frames classes +
`GathererOp` = 167**, against 166 needed, so the threshold is an identity rather
than a target: it requires closing every class not already proved impossible,
and each of the five blocks in that 167 has a measured refusal standing against
it. The round of 2026-08-30 gained seven and the ceiling fell by exactly seven,
which is what an identity does.

**The pricing half of the goal is finished**: `NOTES.md` "Every one of the 370
differing classes, with its cause and its price" accounts for all of them, block
by block, and the four blocks that were unpriced when it was written are closed
there -- the 4 `pool.py` cannot explain (one is **method declaration order**,
which the pool records and the member table does not; three are a
`StackMapTable` verification type reaching the pool), the 10 that intern
something javac interns later (**`Lower.access`'s pruned unqualified constant
read**, interned before any code in reverse source order), the 7 frames classes
with no LVT row (**an unresugared for-each**, six of them closed) and the 11
where the declaration belongs in an outer scope (**four shapes, not one**).
The 370 that are not
identical are **308 constant pool, 61 `StackMapTable` alone and 1 singleton**
(`GathererOp`'s `NestMembers`;
`Scope$ErrorScope`'s `MethodParameters` closed with
`inheritedBridgeParameters`); the original 1348 are characterised in `NOTES.md`
"The last 1348". The pool half is **367 extra `putClass` calls, 189 before any
code and 178 at a read in the code**, 204 classes needing exactly one and **55
interning one javac does not**.

**Every one of those extras is now attributed to what blocks it**, in `NOTES.md`
"The pool front priced extra by extra". The table is the thing to read before
opening this front again, and its headline is that **261 of 386 are one fact:
javac folded an expression over a named constant and the class file keeps only
the result** -- `KS_SIZE_INTS = KS_BLK_SIZE / Integer.BYTES` rendered `= 16` is
the whole reason `ChaCha20Cipher`'s pool opens with two entries ours lacks, and
`new byte[DES_EDE_KEY_LEN + DES_BLOCK_SIZE]` rendered `new byte[32]` is the
in-code form. Writing such an expression anyway is the recorded 12 right against
197 wrong. Of the rest: 143 extras are an owner we **do** name, interned
somewhere else (78 of them a leading entry no method-body naming can reproduce),
68 are a positional owner with no usable window, 16 are a 0/1/-1, and only 5 are
an owner no list offers to the naming machinery at all. The census costs three
instrumented decompiles and about six minutes; the harness is `ALLIIN_OWNERS`,
`ALLIIN_SET` and `ALLIIN_WHY` as described there. **Use `ALLIIN_SET`, a walk over the method
roots at the end of `nameFoldedConstants`, and not the render-time naming log:
`CURRENT_CLASS` during rendering is whatever nested class is being written, so a
naming made for an outer class is attributed to a nested one.**

**A leading `Class` entry is an unqualified read, and an in-code one is a
qualified read.** `Lower.access` replaces an unqualified read of another class's
constant by its literal and records the tree with `addPrunedInfo`;
`Gen.genClass` runs `generateReferencesToPrunedTree` **before any `genDef`**, so
those owners are interned ahead of everything the code produces, in reverse of
Lower's traversal because the list is built by `prepend`. `normalizeDefs` walks a
`static final` constant field's initializer with the same
`ClassReferenceVisitor`. A qualified read interns the owner where the constant is
materialised. That is what the census's "78 leading entries" are, it is what
`SecondaryFunctionsHelper.readsUnqualified` reads, and it is why the ten classes
that intern something javac interns later are an **ordering** problem: the owner
interned first is the one whose *last* unqualified read is latest in the class,
so reproducing it needs the naming right at every site rather than at one.

**The pool front is now priced extra by extra** (`NOTES.md`, "The pool front
priced extra by extra"), and **261 of the 386 are one fact**: javac folded an
expression over a named constant and only the result survives, which is the
recorded 12-right-against-197-wrong wall. 143 are an owner we do name interned
elsewhere, 68 a positional owner with no window, 16 an undistinctive value, and
only 5 an owner never offered to the machinery. That is the ceiling to read
before briefing any round on this front.

**Only 4 `Class` entries in the whole corpus are ones we intern and the
reference lacks entirely**, against 99 it has and we lack -- so about four
fifths of the extras name a class already in our pool, just interned later.
**The owner is known and the remaining question is the site**: where javac
first materialised the value.

Three of `pool.py`'s own counters mislead and are corrected here. The
**`InnerClasses` reorder count is a consequence, not a front** -- it records
simple-name `Utf8` entries the walk had to let move when a nested class is
interned, and naming the one array-index site in `x64/windows/CallArranger`
makes all eight classes of that file byte-identical, attribute included. The
**`unexplained` bucket is three separate things**, of which three classes are
`ConcurrentHashMap` search tasks where a `full_frame` we emit against a
reference `chop` puts `Class java/lang/Object` in the pool -- which means
**`frames.py` undercounts by 3**, taking only pool-identical classes -- and one
is `Lower$TypePairs`, **method source order** -- the pool is interned in `Gen`'s
order, which is the source's declaration order, while the member table is
`c.members()` order, so the pool records a fact the method table loses -- the
only such class in 9862. And
the **before-code half is at a ceiling of 4 decidable classes**: of 61 blocked
on a single leading extra, 50 carry a matching literal in our own rendered body
and exactly 4 have a candidate both distinctive and unambiguous by value.

**That last bucket is not the opposite defect it looks like -- it is "we intern
it earlier than javac", and since javac numbers the pool in order of first use,
an early index is direct evidence that the source did not write that name at
that offset.** `FdLibm$Cosh` has `#16 = Integer 2147483647` and
`Class java/lang/Integer` only at #44, from an unrelated `compareUnsigned`, so
the `Integer.MAX_VALUE` we wrote is not what the source spells there.
`dropEarlyNamings` removes such a naming and removed 43, every one of them
wrong. **`test/classify/pool.py`'s split is only trustworthy after 2026-08-29**: its
`explain` tried the insertion branch before the deferral branch, so a `Class`
entry we do emit and emit late read as one we never emit, and correcting it
moved 49 classes out of the before-code half.
`test/classify/pool.py` and `test/classify/frames.py` are the two instruments, and both
front-run every other number here -- a class differing only in pool order or in
a frame passes `test/roundtrip.sh`, both sweeps, `test/bulk.sh`, `test/probe.sh` and
`strict.py`. **The `StackMapTable` half is declaration placement**: a frame's
locals vector is `Code`'s own `lvar[]`, so a local present in our frame and
chopped in the reference is a scope we opened too wide -- 281 sites in 138
classes on 2026-08-29, against 58 the other way. On `rtg` that is the same fact
the LVT already carries and the fix is an existing rule's guard; on `rt` it
would be new evidence and needs a `StackMapTable` parser, which
`StructMember.readAttribute` discards today. Two rules landed against it for 12
classes on `cmp`, and the arm worth 67 more is priced and parked in `NOTES.md`
"The StackMapTable front".
**The 55 that are left are partitioned by what the LVT says**, in `NOTES.md`
"Every one of the 363 differing classes, hand-patched by family", which is the
audited census and is what to read rather than a paragraph here: every one of
the 363 maps to exactly one of 15 families, each family names a hand-patch that
was built, recompiled and `cmp`'d against `refflat`, and **44 of the 363 are
shown to close from a source edit transcribed out of `origsrc`**. The frames
split is 26 a declaration the source wrote inside the loop body (negative in
**five** formulations, the best of them 0 gained against 24 lost with javap
`diff=45`), **11 a declaration the source wrote in an outer scope**, 4 other,
2 with no LVT row at all, 9 mixed and 3 with no such site -- a frame at **pc 0**
where we invent a `while (true)`, or a loop we rendered as an `if` because its
body always exits.
**The no-row pair are the two directions of one fact** and both need the parked
`StackMapTable` parser: an invented `default:` group inside a `String` switch
(`DisabledAlgorithmConstraints$Constraint$Operator`) and a missing one
(`AttrRecover`). Six of the seven that were here closed on 2026-08-30 as
`MergeHelper.arrayInitLoop`: an array or iterable **for-each that was not
resugared**, whose three synthetic locals javac scopes to the `for` itself,
`chop 3` in the reference against our `chop 1`.
**And the 11 are four shapes, not one**, which is why `hoistOverScope`'s
row-past-exit disjunct reaches at most one of them: a bare declaration above a
loop (`UBiDiProps`, `BidiLine`, `xml/impl/Parser` -- the disjunct's 1 gained
against 2 lost), a bare declaration in a **`for` init** (`ArrayList`,
`ArrayPrefixHelpers` x3, `ConcurrentSkipListMap`, `ConcurrentLinkedDeque` --
`bodyInitHole`'s territory, and widening its loop-type test to a null-init `FOR`
is **inert, 0 files**), an `instanceof` pattern binding with no loop at all
(`HPKE`), and a plain initialized declaration in an outer block
(`ConsoleCallbackHandler`, `SimpleDateFormat`, `ParserVerifier`,
`NormalizerImpl`).
And read a decline's blast radius against `refflat`: the recorded
`extractNestedExit` pricing calls its seven declined classes "already
IDENTICAL", which is true of javap and false of `cmp` -- `TimSort`'s 18
`StackMapTable` sites are that swallow and nothing else.

**The measure's blind spot is measured: 47 classes of 9850, 0.48%**, re-measured
on the eight-module corpus on 2026-08-27 and down from 75 by five fixes that
round. `test/classify/strict.py $WORK` parses the class files and compares everything
except `Code`, `StackMapTable` and the debug tables, resolving every pool
reference to the thing it names so pool ordering normalises away by construction
-- it runs no javap and touches neither cache, and it reads a `test/bulk.sh` work
directory as well as a roundtrip one. Under a strict measure the number would
read **111 differing and 98.87%** against the recorded 64 and 99.35%. The
buckets are disjoint: `InnerClasses` order 27, `InnerClasses` 17, `NestMembers`
order 1, `MethodParameters` 1, a field annotation 1. **Nothing else moves at all** -- not access flags
(`ACC_SYNTHETIC`, `ACC_BRIDGE`, `ACC_MANDATED` included), not field or method
declaration order, not `Signature`, `Exceptions`, `Record`, `NestHost`,
`PermittedSubclasses` or `SourceFile`. The rate is the same as the 58 of 7438
recorded on the `java.base`-only corpus, so sixty rules neither widened nor
narrowed it; the shape moved only where it was fixed. The three closed were **an
annotated no-argument constructor** we hid with its annotation (`java/lang/Object`
among them), **the type annotations on a type parameter**, which nothing was
wired to render, and **an anonymous class moved out of the constructor** into a
field initializer, which its own `EnclosingMethod` names. All three are
invisible to `test/roundtrip.sh`, which sat at `diff=64` through every one of them.
The fourth was **`final` on a parameter**, which reaches the class
file only through a bridge, `TransTypes.createBridgeParams` copying the
implementing parameter's flags -- we had been guessing from the
captured-variable rule and guessing wrong in both directions.
The fifth was the **unnecessary type witness** -- not a
bootstrap-argument problem at all: `Collectors.<String, List<String>>toCollection`
where the source writes `Collectors.toCollection`, the instantiated method type
already parsed into `LambdaInformation.method_descriptor` and consulted by
nothing, 6 of the 113 witness sites in the corpus.
What is left is the folded constant of a nested interface (13 of the
`InnerClasses` 17, blocked on `nameFoldedConstants`' value and context
restrictions), the 28 `[order]` classes that are spelling, and three
singletons: the one `Scope$ErrorScope` bridge whose implementation is inherited
from another class, `GathererOp`'s `NestMembers` order, and `@Stable` on a
record component.
`NestMembers` order is meaningful and **`InnerClasses` order is not**, and that
is now verified against javac rather than inherited: `PoolWriter.innerClasses` is
a `LinkedHashSet` filled by `enterInner` from `putClass`, so the attribute is
constant-pool interning order, the same instability as `ldc`/`ldc_w`, where
`writeNestMembersIfNeeded` builds its set from `listNested` over the class's
members and so is declaration order. The pool is **modified** UTF-8 and 39
classes fail a plain `utf-8` decode.
**A whole-corpus `test/bulk.sh` is the cheap way to re-measure this**: 4148 files
report `compiled=9850 errfiles=0 diff=64` in **83 seconds warm**, and
`strict.py` over that work directory costs ten more. Nothing on this front is
visible to `test/roundtrip.sh` at all, so `diff` staying put is the regression check
and `strict.py` is the measure.

**The `InnerClasses` bucket is a measured negative, and the mechanism behind it
is worth more than the bucket.** All 17 are a nested type whose only trace in
the reference pool is an orphan `Class` entry -- 13 of them the
`X86_64Architecture$StorageType` family, `byte INTEGER = 0` -- and the row is
that entry's interning. **javac interns the owner of a folded constant exactly
when the constant is materialised as an operand**, which a seventeen-case
experiment settles: a call argument, an assignment, a return, an array
dimension, `&`, `|`, and a comparison against a **non-zero** constant all
intern; a comparison against **zero** and an unused static member import do
not, because neither puts the value in the code. **The `case` label reading was
wrong and is corrected**: a *bare* `case A:` under a static import does intern
its owner at pool #1, and only the qualified `case K.A:` does not -- a
three-class repro settles it. That is `Lower.access` pruning an unqualified
read rather than anything about materialisation, and it reopens the
`X86_64Architecture$StorageType` cluster, whose two hand-patches were both
written qualified.

That corrects the recorded reading twice over. Naming the constant is **not**
sufficient in general -- patching `type == StorageType.INTEGER` and
`case StorageType.INTEGER ->` into the decompiled `CallArranger` leaves the row
absent, because neither materialises -- and naming the one site that does, the
call argument `nextStorage(sse ? StorageType.VECTOR : StorageType.INTEGER)`,
closes `StorageCalculator` on its own, `strict.py` 3 classes to 2 on that file.
So the row cannot be written without naming the constant at a materialising
site, and at that site the values are 0 and 1 and the class body is full of
unrelated 0s and 1s -- which is `nameFoldedConstants`' second restriction and
the recorded `new StringBuilder(128)` hazard exactly. **No discriminator
exists**; the 13 are not reachable, and the other four are the same shape
(`ZoneTextPrinterParser.UNDEFINED` as a constructor argument,
`Lookup.MODULE` in a `static final` initializer whose leading-run match cannot
pick a field because `Lookup.PUBLIC/PRIVATE/PROTECTED/PACKAGE` are 1/2/4/8 and
the class declares 1, 2, 4 and 8 of its own).

**The measure has a known blind spot, and it is wider than it looks.**
`test/roundtrip.sh` re-checks anything differing bytewise with `javap -p -c
-constants`, which prints neither **`NestMembers`** nor **`MethodParameters`**
nor the **`ACC_SYNTHETIC`** flag -- so a class whose only difference is member
order, a record's compact-constructor form, or a synthetic field's presence
counts as identical. A class-structure battery changed hundreds of classes'
member order and 12 records' constructor form for **zero** movement in the
number, and three separate fixes that took non-compiling output to compiling
have no corpus instance at all. Every one is a real improvement that the number
cannot see.

Bytewise identity is a *proxy* for the thing that matters, which is that the
decompiled source says the same as the original. Two kinds of difference
provably cannot change what a class does: which slot a local was given, and the
width of a constant-pool reference (`ldc` against `ldc_w`). `test/classify/equiv.py`
upgrades a class whose two sides differ only in those, and `test/roundtrip.sh`
prints the count beside the strict one:

```
== 5969 of 6201 classes reproduce the same code, 232 differ
   96.26% inverted
   24 of those are provably equivalent (slot numbering, ldc width, goto chains)
   208 semantically differing, 96.65% by that measure
```

The second number is the one to drive, and **it now has a baseline of its own**:
`test/roundtrip.sh` writes `test/corpus/rtg.semantic` beside `test/corpus/rtg.roundtrip` and
reports `SEMANTIC REGRESSION` for any class that leaves the provably-equivalent
set. That is not the same event as a strict regression and the strict list cannot
see it -- `declaredBelow` moved `BidiBase` out of the cleared set in one round and
the falling total hid it, so the semantic number rose by a class while every
check reported clean. Both baselines are saved by `--save` and both are checked. The slot check is a bijection in both
directions across a whole method, not a permission -- a method where two
reference slots would have to become one is *not* equivalent -- and since an
equivalent class has the same instructions in the same order, its offsets and
therefore its exception table are identical, so nothing is waved through
there. Everything else stays strict: an extra instruction, a different opcode,
a different protected range.

Keep the strict list anyway, and keep the baseline on it. It is the bug
detector: six wrong programs were found in one session, every one of them
because the class was in the differing set and something looked at the diff,
and none of them was visible to either sweep. Loosening what is *reported* is
not the same as loosening what is *compared*.

`test/roundtrip.sh` asks a stronger question of `rtg`, the one that matters if the
goal is inverting javac: decompile, compile the result back, and compare the
class files against a build of the original sources. A file can compile
cleanly and still say something else — a swapped pair of captured variables
compiles perfectly well — and only the bytecode catches that. About four fifths
of classes come back identical, against 97% of files merely compiling, and the
gap is where the interesting bugs are.

Three things make that comparison mean something. Both sides are built with
`-g:none`, so a difference is in the code and not in how the source was laid
out. javac numbers the constant pool in order of first use, so anything
differing bytewise is re-checked with `javap` and the indices normalised away;
skipping that step overstates the damage by about 15%. And javac writes no
class files at all when any input fails, so a decompiled file that will not
compile is replaced by its original and excluded from the count — which
cascades, since substituting one file exposes errors in the next.

The substitution rounds are a loop because javac writes no class files at all
when any input fails; `FLOW` shortens the path to the fixpoint from about four
minutes to about two, and both settings converge on the same substituted set and
the same differing count. Two of java.base's classes are declared beside another
in one source file, so substituting that original makes the decompiled sibling a
`duplicate class`; javac attributes the error to whichever file it reads second,
so the loop drops the decompiled one whichever way round it is reported. Without
the second direction it never converges and builds no probe at all.

Three parts of it depend only on `src.zip` and javac and are the same on every
run: unpacking the sources, compiling them into the reference build, and running
`javap` over that build's classes. All three are cached under
`test/corpus/.roundtrip-cache`, keyed on the size and mtime of `src.zip` and the
javac version. Delete the directory or point `ROUNDTRIP_CACHE` elsewhere to
force a rebuild. What is left is the decompile, the substitution rounds and the
`javap` of the freshly built classes, none of which survive a change to the
decompiler; on the machine this was measured on that is 27 seconds, 33 and 77.

Which is worth knowing before trying to make the loop cheaper by dropping a
corpus. A full verification is `test/iterate.sh` at 8 seconds and the two sweeps and
the roundtrip at roughly 27, 27 and 49 — so `rt`, the only thing here that
exercises the no-debug-information paths, is about a fifth of the cycle.
`./test/verify.sh` runs all four and reports one verdict; `./test/verify.sh --save`
records new baselines.

The `javap` comparison runs at `xargs -P $(nproc)`. It was `-P 8`, written on
a smaller machine, and on 32 cores that one word is 98 seconds against 53 for
the same work -- user time is unchanged at about 10m30 either way, so it is
parallelism and not less work. That phase is thousands of `javap` JVM starts
at two classes each, which is why it dominates and why it scales.

RAM does not help beyond that, and a RAM disk actively hurts: `TMPDIR=/dev/shm`
took the same run from 53 seconds to 120. The page cache already holds the work
directory -- 12 GB of it -- and ext4 writes there are cheap and evictable,
where tmpfs pages are pinned and compete with the 24g heaps for the same
memory. The machine's spare resource is cores, not memory.

The `javap` comparison is memoised on both sides -- the reference by class name,
since that build never changes, the probe by content hash, which is what makes
an incremental run cheap. Two failure modes are checked rather than paid for by
hand: a `javap` that returns nothing is retried and then reported as a WARNING,
so any such warning is a real problem rather than noise, and a decompile the OOM
killer stopped used to read as every file improving to zero errors, so
`test/sweep.sh` and `test/roundtrip.sh` check the file count and the decompiler's stderr
and fail.

That last one is why `test/verify.sh` is serial. Each of these decompiles a corpus
with a 24g heap; on the 32-core cloud box the binding constraint is cores
rather than memory -- two concurrent decompiles split the cores instead of
adding throughput -- and on the smaller machine this was written on it was
memory, two fitting and three not, with the loser killed rather than slowed — fifteen seconds saved against a run that looks clean
because it did nothing. Lowering the heap is not the answer either: the
decompiler does not fail with a small one, it gives up on individual methods
and reports them as new errors, and 8g scores 1848 on `rt` against 1741.

The rhythm that follows from those costs is to batch. Classifying costs a
`KEEP=1` roundtrip and a probe cache rebuild; verifying costs two minutes.
Neither is worth paying per fix when a fix is worth a dozen classes. Classify
once, develop several fixes against local repros — a twelve-line repro and a
`javap` of the recompiled output answer the question in seconds, and that is
what caught the do-while guard being worse than doing nothing before it ever
reached the corpus — then run `./test/verify.sh` over the batch. Keep one fix per
commit so a sweep regression can be bisected rather than untangled.

That last property decides when the roundtrip number means anything. The set of
classes being compared is a function of the error count, so a change that fixes
a compile error moves files into the comparison and the differing count rises —
a correct fix reports as a regression. Verify those with the two sweeps and
`test/iterate.sh`, and read the roundtrip afterwards only to record a new baseline,
expecting the files that started compiling to arrive as regressions.

A change that is semantically neutral is the opposite case. Nothing enters or
leaves the comparison, both sweeps stay flat to the error, and the roundtrip
number is then the only thing that can see the change at all — orienting an
if/else by bytecode order was 95 classes with both sweeps unmoved. For that kind
of work roundtrip is the verification, not an afterthought. Flat sweeps are part
of the evidence that it was neutral.

## The optional corpus: every module in src.zip

`./test/mkcorpus.sh --full` builds `corpus/rt.full.jar` and `corpus/rtg.full.jar`
from `corpus/modules.full`, and `./test/sweep.sh rt.full` measures them. It
writes beside the primary corpus rather than over it -- its own `modmap.full`,
`moduleinfo.full/` and baselines -- so building or running it can never disturb
the primary's numbers.

**The primary corpus stays the `jdk26slim` module set.** Those nine modules are
what that tree builds, so the corpus and the source this project was carved from
are the same code, and `sweep.sh` decompiles the primary in a single run exactly
as it always has. Everything below applies only to `--full`.

**What is in it.** The **complement of the primary**: the 59 modules of
`src.zip` the primary does not already measure, **17727 classes**. The two lists
are disjoint by construction, so a finding belongs to exactly one corpus, and
`java.base` (7440 classes) and `jdk.compiler` (1609) are decompiled once rather
than twice -- 9863 classes and the two slowest modules saved.

The primary's nine are still needed, because `--system=none` means nothing
compiles without `java.base`. They are unzipped beside the corpus so javac
resolves them from the module source path, kept in `corpus/context.full` so
`sweep.sh` can put them back beside the decompiled output, and **never
decompiled and never measured**.

All 68 modules compile from `src.zip` alone with **zero errors in 53 seconds**,
which was not obvious: no generated sources are missing and no `--add-exports`
is needed. Flattening has **zero path collisions**, so the flat design the
primary uses holds unchanged. Five modules contribute no classes at all --
`java.se`, `jdk.crypto.ec`, `jdk.graal.compiler`,
`jdk.graal.compiler.management`, `jdk.jdwp.agent` -- being aggregators or
native-only with just a `module-info.java` in `src.zip`.

**It does not fit one decompile, and that is a property of the decompiler.**
27590 classes pin **57.6 GB of resident memory** on a 62 GB machine and make no
progress; at `-Xmx48g` individual classes throw `OutOfMemoryError` and are
reported as failures.

The cause is **a phase barrier, not buffered text.** `ContextUnit.save()` runs
`processClass` over every class, waits for all of them, then runs
`getClassContent` over every class, then writes. `getClassContent` already calls
`destroyWrappers` in its `finally`, so a class's statement tree *is* freed the
moment it is rendered -- the problem is that no class is rendered until every
class has been processed, so every tree in the corpus is alive at once. The
rendered strings are the smaller term.

**Merging the two phases was tried and reverted**; see `OPEN-THREADS.md`. It is
not a free pipeline: rendering a class can depend on other root classes having
been processed.

A note on measuring this: **peak RSS tracks `-Xmx`, not the requirement.** The
same `java.desktop` decompile reports 12.4 GB at `-Xmx24g` and 25.6 GB at
`-Xmx48g`. Only "did it finish", and at what ceiling, means anything.

**So `sweep.sh` splits it by module** using `modmap.full`, and decompiles each
module with the whole flat tree passed as `-e=` external context. That runs
comfortably at `-Xmx24g`, and the split is lossless: 27590 classes in, 27590
out, none unassigned. The cost is a rendering difference and not a correctness one. A
nested class belonging to another module is spelled `import p.Outer.Inner` with
`Inner` at the use site, where a single run spells it `import p.Outer` with
`Outer.Inner` -- `ExprProcessor.buildJavaClassName`'s `isOwn()` branch, which
keeps the `$` for an own class and dots it for an external one. Both are valid
Java compiling to the same bytecode; it was checked across all 42 files that
differ between the two schemes for `jdk.compiler`, and every difference is that
one spelling.

**What it costs.** The decompile alone runs past twenty minutes.
`jdk.hotspot.agent` is the outlier by a wide margin: 1486 classes still going
after **twenty minutes** on their own, against 26 seconds for `java.desktop`'s
5419. That module is worth a look on its own before the full corpus is used
routinely.

**Two modules are pathological, not one.** `jdk.hotspot.agent` (1486 classes)
and `jdk.localedata` (1579, nearly all generated CLDR resource bundles) both
exceed ten minutes and are the only two that do. `jdk.localedata` also produces
the per-class `OutOfMemoryError`s -- `sun/util/resources/cldr/ext/*` at
`-Xmx24g` -- so it is expensive in both directions.

**So a module gets a deadline**, `ALLIIN_MODULE_TIMEOUT`, 600 seconds by
default. One pathological module must not be able to hang the whole corpus, and
without it `jdk.hotspot.agent` does exactly that. A module that runs out of time
is **named in the output** and its classes are simply absent from the decompile,
which shows up as a smaller file count rather than as errors -- read the
`TIMEOUT` lines before reading any other number, for the same reason
`errfiles=` has to be read before `diff=`.

**And the abort guard is split by corpus.** On the primary, any
`OutOfMemoryError` or `Killed` in the decompile log aborts the run: that corpus
is a controlled body the decompiler is expected to handle whole, so a heap that
ran out means every number after it is measuring a partial decompile. On
`.full` the opposite holds -- it is deliberately hostile, per-class failures are
the result rather than a broken run, and only an empty decompile is fatal. The
failures are counted and named instead. Without that split the full corpus
aborts on its own first CLDR bundle after twenty minutes of work, which is what
it did.

**The parked note about `java.desktop` is wrong and is now retired.** It was
recorded as not decompiling at 20g. It decompiles in **26 seconds at 13 GB
peak**. Whatever the original obstacle was, memory on this machine is not it.

**Its first clean run: 473 errors across 104 files**, where the primary corpus
reports zero. 8721 sources decompiled from 17727 classes, after two modules hit
the deadline and 12 CLDR classes ran out of heap at `-Xmx24g`. The largest
single category is 94 instances of `not an enclosing class: HttpNExchangeImpl`
-- one class producing a fifth of the total. 26 are `= expected`, which is a
syntax error and means output that is not Java at all. Full ranking in
`doc/OPEN-THREADS.md`.

**What it has already found**, which is the whole argument for having it:

- `ERROR: Statement cannot be decomposed although reducible!`, twice, which the
  primary corpus never produces.
- A `$AL:` give-up in `sun/awt/X11/XNETProtocol`. The primary corpus expects
  **zero** give-ups, and `measure.sh` prints that count as an invariant, so this
  is a method the decompiler abandons and no existing measure could see.

Both are in `doc/OPEN-THREADS.md`.

## The Clojure corpus, and the javac half that was retired from it

`./test/mkcorpus.sh --clojure` builds it from `/root/clojure` (`CLOJURE_SRC`),
and it is a **classpath** corpus rather than a module one. Clojure is not
modular, so there is no `modmap`, no `moduleinfo` and no
`--module-source-path`: the decompile is already the package-rooted tree javac
is handed. What a classpath corpus records instead is two side files, both
gitignored, both written by `mkcljcorpus.sh`:

- `corpus/<name>.classpath`, one path per line relative to `test/`, joined with
  `:` for javac's `-cp` and with `,` for the decompiler's `-e=`.
- `corpus/<name>.groups`, `<relpath> <group>` lines -- the classpath corpus's
  answer to `corpus/modules`, the unit `sweep.sh` decompiles under a deadline,
  so one pathological class cannot hang the corpus.

Two jars are left after 2026-09-02, and they are the only Clojure-compiler
bytecode in the project that this project did not produce itself:

| jar | classes | what it is |
| --- | --- | --- |
| `cljaot.jar` | 3362 | the AOT half, lifted verbatim out of `clojure.jar` -- **not javac output**, so there is no Java source to compare against and no `-g` pair to build |
| `cljlib.jar` | 807 | the javac-built `clojure.lang`/`clojure.asm` runtime, lifted from the same jar. Never measured: it is the compile classpath and the decompile context the AOT half needs |

807 + 3362 is the jar's 4169 classes, a partition with nothing counted twice
and nothing dropped silently. `mkcljcorpus.sh` still compiles
`$CLOJURE_SRC/src/jvm` for no reason but to compute that partition -- the
classes javac emits are `cljlib`, and what `clojure.jar` has besides them is
`cljaot`.

**`clj.jar`, `cljg.jar` and `cljact.jar` were retired on 2026-09-02.** They
were Clojure's own 178 `src/jvm/**.java` plus 207 sources from four `javax.*`
API source jars, compiled here at `-g:none` and `-g:vars` -- 1031 classes from
385 sources each way, a controlled pair exactly like `rt`/`rtg`. That is the
reason they went: they are **ordinary javac output**, which is the question
`rt`/`rtg` already ask on ten times the code, so the pair was paying for two
decompiles and reporting nothing `rt`/`rtg` could not. `cljact.jar` went with
them, being context for those `javax` sources and nothing else.

**They were not retired at 0, and that is the difference from `rtg.full`.**
Both baselines stood at **7 errors** -- `clj` across 4 files, `cljg` across 5 --
and between them the two jars name **six files and nine sites**. Each is one
line:

- `javax/xml/bind/ContextFinder` **3** (both jars). The source is
  `return (ClassLoader) java.security.AccessController.doPrivileged(new
  java.security.PrivilegedAction() {...})` at three `getXxxClassLoader`
  methods: a **raw** anonymous `PrivilegedAction`, so the call returns `Object`
  and the written cast is what makes it compile. We keep the raw type and drop
  the cast -- `incompatible types: Object cannot be converted to ClassLoader`.
- `javax/xml/bind/helpers/AbstractMarshallerImpl` **1** and
  `AbstractUnmarshallerImpl` **1** (both jars). The source is
  `setAdapter((Class)adapter.getClass(),adapter)`, a cast to **raw `Class`**
  written to erase the call; without it `Class<CAP#1>,XmlAdapter` does not
  match the declared `Class<A>,A`.
- `javax/xml/bind/JAXB` **1** (`cljg` only). The source is a **raw**
  `new JAXBElement(new QName(inferName(clazz)),clazz,jaxbObject)`; we render
  `new JAXBElement<>(...)` and the diamond cannot infer. The same file compiles
  on `clj`.
- `clojure/lang/Compiler` **1** (`cljg` only, and only because `clj`'s
  `clojure.lang` group never decompiles -- see the deadline below). The source
  is `for(Map.Entry entry : (Set<Map.Entry>) ((Map) value).entrySet())`; the
  cast on the raw `entrySet()` is dropped, so the loop iterates `Object`.
- `javax/xml/ws/spi/FactoryFinder` **2** (`clj` only). The source is
  `provider = (T) fromJDKProperties(...)`, a cast to a type variable, which
  **emits no instruction at all** -- there is nothing in the class file to
  read. On `clj` we put the cast on the *use* instead of the assignment,
  `var3 = fromJDKProperties(...)` and then `return (T)var3`, which does not
  compile; on `cljg` the `LocalVariableTypeTable` types the local `T`, the cast
  lands at the assignment, and the file compiles. The pair working exactly as
  designed, on the way out.

**Seven of the nine sites are one fact**: the source deliberately erased a
generic call -- a cast to a raw type, a raw `new` -- and the decompiler renders
the erasure away, dropping the cast or supplying a diamond. That is the
`rawInstance`/`trustedArguments` family in `RULES.md`'s *Casts, overloads and
inference*, and it is the same shape as the `rtg` cluster closed on 2026-08-27.
None of the seven was probed far enough to price a fix and **none is a two-line
change**; the two `FactoryFinder` sites are a different thing again, a cast
**placement** on a cast with no bytecode evidence at all.

**How the retired pair was built, kept deliberately** -- the `rtg.full` rule,
that the know-how is worth more than the jar. Sources: `$CLOJURE_SRC/src/jvm`
plus four artifacts from `$M2_REPO` (`javax/xml/bind/jaxb-api/2.3.1`,
`javax/xml/ws/jaxws-api/2.3.1`, `javax/xml/soap/javax.xml.soap-api/1.4.0`,
`javax/annotation/javax.annotation-api/1.3.2`), unpacked from their
`-sources.jar` after `mvn dependency:sources` in `$CLOJURE_SRC`, with
`module-info.java` and `META-INF/versions` excluded -- the first would drag in
a `java.activation` module that no longer exists, the second duplicates
`javax.xml.bind.ModuleUtil`. Compiled `javac -g:none|-g:vars -nowarn
-proc:none --release 17 -cp corpus/cljact.jar`, `--release 17` being what
Clojure's own `pom.xml` sets, so the javac half was built the way the shipped
classes were. `cljact.jar` was `javax/activation/javax.activation-api/1.2.0`
copied verbatim, 31 classes, context and never measured **because its own
source jar does not build**: three of its files reach
`com.sun.activation.registries`, which the artifact does not ship, for 94
`cannot find symbol` and 5 `package does not exist`.

**And the pair was asymmetric in cost in a way worth remembering.** Grouped by
the first two package components -- `clojure` 1, `clojure.asm` 40,
`clojure.java` 1, `clojure.lang` 765, `javax.annotation` 15, `javax.xml` 209 --
`cljg` decompiled all 1031 classes in **41 s**, while `clj`, the same classes
at `-g:none`, did `clojure/asm` in 6 s and `javax` in 1 s and then ran
`clojure.lang` for **45 minutes without finishing**, 13 GB RSS at the deadline,
no `OutOfMemoryError` and no output. It is not one pathological class: with
`-only=` against the same tree `Compiler` is 7 s, `RestFn` 28 s, `RT` 2 s,
`IFn` and `Numbers` 1 s each. So `clj`'s recorded 7 errors were always measured
with its 765 largest classes **absent**, the corpus jar put back on the
classpath so the surviving groups still compile. `cljg` was grouped the same
way even though it did not need to be, because decompiling in groups changes
the rendering -- a class outside the group resolves through `-e=` rather than
as one of our own, `buildJavaClassName`'s `isOwn()` branch -- and an ungrouped
`cljg` against a grouped `clj` would have stopped being a controlled pair.

## alliin-all: the three modules this project builds

`./test/mkcorpus.sh --alliin` jars every `.class` under
`build/modules/alliin.decompiler`, `alliin.recompiler` and `alliin.cloiure`
except `module-info.class`, and `./test/sweep.sh alliin-all` measures it. It is
a **classpath** corpus, so it follows the Clojure mechanics above rather than
`rt`/`rtg`'s: decompiled flat, compiled as the tree the decompile already is,
with no `modmap`, no `moduleinfo` and no `--module-source-path`. The three
modules share no package, so the flat jar is a partition with nothing counted
twice -- the same argument `mkcorpus.sh` makes for the nine JDK modules.
**5690 classes, 9.3 MB**: 436 + 1709 + 3545.

**It exists for the half `iterate.sh` cannot see.** `iterate.sh` compares class
files for the two Java modules and for `alliin.cloiure`'s Java half at 0
differing, but `alliin.cloiure`'s **2733 AOT classes never enter its count**,
because the `.clj` half does not compile and its classes are therefore *absent*
rather than differing. This corpus reads them. The second reason is drift: as
the source language moves away from the platform's Java, `rt`/`rtg` stop being
representative -- a sweep failure there would mean the dialect moved -- while
`alliin-all` stays meaningful, being our own dialect by construction.

**Read what it measures before reading its number, because the population is
not the class count.** 5690 classes decompile to **930 `.java` and 46 `.clj`**,
and only the 930 are compiled:

| | classes | out |
| --- | --- | --- |
| `alliin.decompiler` | 436 | 276 `.java` |
| `alliin.recompiler` | 1709 | 471 `.java` |
| `alliin.cloiure`, Java half | 812 | 183 `.java` |
| `alliin.cloiure`, AOT half | 2733 | 46 `.clj`, and **no Java residue at all** |

276 and 471 are the repository's 277 and 472 less each module's
`module-info.java`, which the jar excludes. The AOT half leaving no Java
residue is the one difference from `cljaot`, whose namer declines 14 `proxy$`
classes: this module has no proxies, `cloiure.inspector` and the rest having
gone when `alliin.cloiure` was cut down to `java.base`. So **the number covers
the 2957 classes of the three modules' Java, and the 2733 AOT classes are
measured only by their `.clj` count and by `cljround.sh`** -- a percentage over
this corpus is not comparable with one over `rt`/`rtg`.

**Its first run: 0 errors across 0 files**, which is the closed front the Java
half was expected to report on day one -- these are the same sources
`iterate.sh` round-trips at 0 differing, so anything else would have been a
contradiction. What the corpus adds over `iterate.sh` is that the compile
happens on a **classpath**, in the unnamed module, and that nothing outside the
jar is on it: `corpus/alliin-all.classpath` does not exist, and does not need
to, because the AOT half leaves no Java behind to resolve.

**The `--add-exports` grant is the one real obstacle, and it is why
`make/conf/module-exports` now derives two variables from one list.**
`sweep.sh` runs `javar` as `$JAVA $ADD_EXPORTS -p build/modules -m
alliin.recompiler/...`, and that `$ADD_EXPORTS` is a *runtime* grant to the
module running the compiler. Compiling the decompiled `alliin.recompiler`
sources needs a second, different one: a classpath compile puts them in the
**unnamed** module, where
`--add-exports=java.base/jdk.internal.misc=alliin.recompiler` reaches nothing.
`ADD_EXPORTS_UNNAMED` is the same four packages granted to `ALL-UNNAMED`, and
`sweep.sh` passes it as a javac option for `alliin-all` and for nothing else.
Both variables are built by a loop over `ADD_EXPORTS_PACKAGES`, so there is
still one copy of the package list and the two cannot drift apart.

**The groups are four**: one per module, plus `cloiure/core__init` on its own.
That last is the measured precedent from `cljaot` -- ours is the same 343 KB of
a single `<clinit>`, compiled by us this time -- and a deadline tripping on it
then costs one class rather than the whole module.

**The `$AL:` marker scan needed fixing for this corpus, and the fix is worth
knowing.** `alliin.decompiler`'s own source carries every give-up marker as a
**string literal**, because `ClassWriter` is what writes them, so the bare
`$AL:` pattern reported **39 give-ups across 19 files**, every one our own
source and not one of them a give-up. Requiring the comment opener and refusing
a preceding `"` takes it to **2**, and those two are the literals whose opener
is not the first thing in the string -- `.append("{} // $AL: monitorenter ")`
and `.append(" // $AL: Couldn't be decompiled")`. No grep can reach them, so
**2 is what `alliin-all` is expected to report and a third would be real**.
`cljaot` is unmoved by the change: nothing in Clojure's AOT output spells the
marker inside a string. The other two checks are clean --
`grep -rn '^\s*;$'` finds 0 dropped exits and `test/classify/noexit.py` 0
exitless loops, against the 1 and 5 `rtg` expects.

**One finding on the first run, and it belongs to the emitter rather than to
the decompiler**: the 46th `.clj` is `cloiure/core/core.clj`, two lines reading
`(ns cloiure.core.Eduction)`, where the repository has 45 `.clj` sources and no
such namespace. `cloiure/core/Eduction.class` is a `deftype` class the namer
routes to a namespace file of its own. Recorded, not chased.

## `verify.sh --sweeps` fails in a fresh worktree, and it is not the change (2026-09-05)

**Every input the four sweeps need is gitignored**, so a new git worktree has the
scripts and the baselines and none of the corpus. The failure modes are
distinct and each looks like a regression:

- `rt` and `rtg` stop at `corpus/modmap missing - run ./mkcorpus.sh`.
- `cljaot` runs and reports **`decompile failed, no output at all`** with
  `0 java files and 51 clj`. That is `cljaot.groups` missing rather than a
  routing defect: without it the jar is decompiled as one group, every `__init`
  is in the same group as its proxies, `isProxy` finds them all, and the Cloiure
  writer keeps every class -- so the 15-file Java residue the sweep exists to
  compile never appears.
- `alliin-all` is the one that works, because `mkcorpus.sh --alliin` builds its
  jar from `build/modules` in the worktree itself.

Symlinking `rt.jar`, `rtg.jar`, `cljaot.jar`, `cljlib.jar`, `modmap`,
`moduleinfo`, `cljaot.classpath`, `cljaot.groups` and `cljaot.excluded` from the
main checkout is enough, and it costs nothing: they are platform-built inputs
that no worktree changes. **Delete `test/corpus/moduleinfo` afterwards** -- it is
the one of the nine that `.gitignore` does not cover, so it shows up as
untracked and a `git add -A` would commit a symlink into the tree.
