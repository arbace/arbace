# Where the front is

**This count is a function of the build, so read it with the commit it was
taken at.** The authority is `test/corpus/rtg.roundtrip` and `test/corpus/rtg.semantic`,
which `--save` writes and which a round should re-read rather than trust a
paragraph. They currently hold **65 and 4**, saved before the round of
2026-08-27/28, and the readings since are:

| build | differing | cleared | semantic |
| --- | ---: | ---: | ---: |
| the saved baseline | 65 | 61 | 4 |
| after the blind-spot round (2026-08-28, worktree 1) | **64** | 60 | **4** |

On the custom **JDK 26** build and the **eight-module** corpus adopted on
2026-08-26 and extended with `jdk.jartool` on 2026-08-27, that reading is
**9786 of 9850 classes reproducing the same code, 99.35% inverted**, and
**99.96%** by the measure the goal names; `test/classify/audit.py` says 60 cleared, 0
with a difference the clearance does not cover. **Both error columns are at
zero**, from 114 and 78 when the corpus was adopted, across all 9850 classes.

**Two of the four have closed since that reading and are not in it.**
`jdk/internal/icu/impl/NormalizerImpl` and `com/sun/tools/javac/main/JavaCompiler`
are both recorded IDENTICAL on both corpora in `NOTES.md` (2026-08-27, worktrees
3 and 2), landing after the measurement above was taken, so the next `--save`
should be expected to show fewer than 4 rather than more. The four as measured
were `NormalizerImpl` (3 code hunks), `ConcurrentSkipListMap` (4),
`JavaCompiler` (5) and `JavacParser` (5), each with a hand-measured ceiling of
**1 class needing all of its causes at once**. The `branch target` bucket is
**empty**: all four are `instruction count`, so nothing left in the corpus
differs only in where a jump lands.
`ConcurrentSkipListMap` was decomposed on 2026-08-27 and is **four methods and
five causes**, not the five methods recorded -- `compute` and `findPredecessor`
are owed nothing. Three of its five causes are closed and the class went from
**37 normalised hunks to 11**: what is left is `doPut` at 9, which is a
declaration placement measured at 0 gained against 3 lost, and one `goto` each
in `doGet` and `findLast`. See the first entry under `Open threads`.

**The 64 differing classes are a short enough list to be an anchor, and any
class named in a dead end or an open thread that is not on it is byte-identical
today.** Measured 2026-08-28 at the build above: `Check$SerialTypeVisitor`,
`ExhaustivenessComputer`, `Lower`, `Modules`, `Resolve`, `ClassReader`, `Gen`,
`JavaCompiler`, `DocCommentParser$Markdown`, `DocCommentParser`, `JavacParser`,
`DocTreeMaker$SentenceBreaker`, `AnnotationWriter`, `AttributeWriter`,
`StackMapWriter`, `CSV`, `LoadProc`, `ObjectInputStream$HandleTable`,
`FdLibm$IEEEremainder`, `String`, `Proxy$ProxyBuilder`, `BigDecimal`,
`SocksSocketImpl`, `DecimalFormat`, `SimpleDateFormat`, `GregorianCalendar`,
`HashMap$TreeNode`, `IdentityHashMap`, `ConcurrentHashMap$TreeBin`,
`ConcurrentHashMap`, `ConcurrentSkipListMap`, `DelayScheduler`, `ForkJoinPool`,
`FutureTask`, `LinkedTransferQueue`, `RandomGenerator`, `Pattern`,
`ClassPrinterImpl`, `CodeStackTrackerImpl`, `StackMapGenerator`,
`NormalizerImpl`, `BidiBase`, `BidiLine`, `xml/impl/Parser`, `ZipFileSystem`,
`StripNativeDebugSymbolsPlugin$StrippedDebugInfoBinaryBuilder`, `FtpClient`,
`MessageHeader`, `HttpURLConnection`, `JarFileFactory`, `ChannelInputStream`,
`EPollPort$EventHandlerTask`, `FileChannelImpl`, `EUC_TW$Encoder`,
`GB18030$Encoder`, `PKCS12KeyStore`, `DSAParameterGenerator`, `ML_DSA`,
`URICertStore`, `keytool/Main`, `GeneralSubtrees`, `OIDMap`, `jar/Main`,
`ZoneInfoFile`. So `JarFile`, `URI$Parser`, `ArrayBlockingQueue`, `TreeSet`,
`ProcessImpl`, `DualPivotQuicksort`, `BigInteger`, `Date`, `Check`,
`ChunkedInputStream`, `ModuleInfo$ConstantPool`, `StreamTokenizer`,
`ParserVerifier`, `StackCounter`, `ObjectStreamClass$FieldReflector`,
`ZipOutputStream`, `SignaturePrinter`, `MethodHandleNatives`, `LambdaFormEditor`,
`Signature`, `Inet6AddressImpl`, `EUC_JP$Encoder`, `IntegerPolynomial25519`,
`ConcurrentLinkedDeque`, `ArrayList`, `ArrayDeque`, `RandomSupport`,
`Spliterators$ArraySpliterator` and `WeakHashMap` -- all named below as
carriers of something -- are **IDENTICAL and owed nothing**, whatever the
paragraph that names them says.

**The chain half of the cleared set is enumerated by cause**, one row per class,
in `NOTES.md` "The chain bucket enumerated by cause". The disjoint partition at
`d2c144a` is **28 slot / 28 chain / 3 `ldc` / 2 not cleared**; the chain 28 carry
**13 causes and 23 of the 26 still open are single-cause**, so each is one fix
from IDENTICAL. The four that group: the inner-switch `break` written `continue`
(24 sites, would close `CSV`, `DocCommentParser` and `LoadProc` outright),
declaration placement (19 sites over 8 classes, **not this bucket's problem** --
`ConcurrentHashMap$TreeBin`, `HashMap$TreeNode` and `FutureTask` are one source
shape, a multi-variable `for` init), the jump rendered inside the declaring block
rather than after it (`keytool/Main`, `Pattern`, `Check$SerialTypeVisitor` and a
`SimpleDateFormat` site -- the recorded `StackCounter` shape, now with four
carriers), and the arrow arm rendered colon-form
(`DocCommentParser$Markdown`, `DocTreeMaker$SentenceBreaker`, one
`GregorianCalendar` site). `test/classify/partition.py` prints the
disjoint partition and `test/classify/sites.py $WORK <class>...` prints each hop site
with the method it is in, the reference target, our target and the target's own
goto; both read a `test/bulk.sh` work directory, which needs `differing.u` (the
`DIFF` lines of `verdict.txt`, `.class` suffix kept), `bytediff.h` (a copy of
`h.txt`) and `ln -s probe probeflat` beside it, and `test/bulk.sh` must be given
**absolute** paths or its per-module `@files` argument does not resolve.

**Read the roundtrip count against the compared total, not on its own.** It was
143 of 9482 when the corpus was adopted and is 130 of 9777 after four rounds that
removed **all** of `rtg`'s 78 compile errors and all of `rt`'s 114: 295 classes
entered the comparison because their files started compiling. The count went up
for two rounds and then down for two, which is what a compile-error campaign
looks like -- the rise is the documented bookkeeping and not damage, and both
sweeps improved with nothing regressed at every step of every round.

**The next expansion is scouted and costed, and the proposal is in `NOTES.md`
under "Scouting the corpus expansion".** The corpus is 8 of the **68** modules
`src.zip` ships, 4194 source files of 15458. Nineteen candidates were built,
decompiled and compared with a private copy of the harness: **4164 files, 5875
classes, 211 differing at 3.6% against the adopted eight's 0.7%**, 224 compile
errors in 38 files where the eight cost zero, and **13 `$AL` markers in 8 files**
where both corpora are at zero today. Two tranches are recommended --
`java.logging`, `jdk.httpserver`, `java.security.sasl`, `java.naming`,
`java.security.jgss`, `java.rmi`, `java.management`, `java.net.http`,
`jdk.internal.md`, `jdk.javadoc` first, then `java.xml` with the SQL group that
requires it -- and three modules are recommended against: `jdk.dynalink`,
`java.scripting` and `java.transaction.xa` find **nothing at all**.
`jdk.localedata` is 1570 near-identical resource bundles, and **`java.desktop`
does not decompile at 20 g** -- 1093 full GCs, 876 s of GC in 910 s, no output --
where the 27-module set at 15727 classes decompiles in 81 s, so it is the module
and not the size. A full `test/verify.sh` goes from six minutes to about eight with
the first tranche and fifteen with everything.

**When the six modules arrived they cost 78 and 114 compile errors and 86
differing classes, and `java.base` itself did not move.** The corpus went from
7438 compared classes to 9482 and the percentage barely moved, which was the
useful reading then and is the useful reading now: the decompiler generalises,
and what it did not handle was concentrated in javac's own source. That is also
the most valuable place for it to fail, since inverting javac is the goal and
`jdk.compiler` is javac. Four rounds later both columns are empty and the
percentage is higher than it was on `java.base` alone.

The measure jitters by **two classes**, `com/sun/tools/javac/code/Type$4` and
`Type$UndetVar$1`, which read 143 in three runs of four and 145 in the other.
The decompiles were byte-identical and the 24 substitutions the same, so it is
in the probe *build*, not in the decompiler. Unexplained; do not chase a
two-class movement on those two.

`NOTES.md` "The JDK 26 migration and the four rounds after it" is the entry to
read before anything else; it carries the migration, what the version bump did
and did not cost, why the measure was loosened and how, and the two process
findings that matter more than any single fix.

Before that, on JDK 25 and the reduced corpus, `NOTES.md` "The parallel round"
(nineteen commits, 276 to 238) is the other entry worth reading, for the shape
of a fan-out round rather than for its fixes.

Ranked by *sole* cause nothing above **1** remained on `java.base` alone, and
`only.py` had no signature with two carriers at all -- the corpus indexes were
exhausted, which is what the expansion was for. The eight-module corpus has
reached the same place: on 2026-08-28 `only.py` on `rtg` reports two signatures
with one carrier each and both are the `ldc`/`ldc_w` width, `hunks.py` tops out
at 3, and `opcodes.py` has nothing above 2. **The "there are now 97" that stood
here is dead** -- it was the semantically differing count when the corpus was
adopted and it is 4. `rt` is where the indexes still rank a front, and
`NOTES.md` "The rt front, ranked" is the current one. **Re-rank before believing
the paragraph below**; it describes the 24 semantically differing classes of the
`java.base`-only set.

**The "unreachable" list was audited on 2026-08-27 and most of it was wrong.**
Seven classes carrying 77 of the 29-class set's hunks were recorded as blocked,
closed or unreachable; hand-patching each decompiled source into the shape the
original has and recompiling with `test/bulk.sh` gives a verdict per class, and
**five of the seven verdicts had to be corrected**. `java/util/Date` is entirely
the `final`-local trade and reaches IDENTICAL with the two words deleted;
`sun/nio/cs/EUC_TW$Encoder` and `sun/security/provider/ML_DSA` are the trade
*alone* on the measure the goal names, their recorded "second cause" being a
one-slot shift `equiv.py` clears. `com/sun/tools/jdeprscan/DeprDB` is **not**
"correct, not a defect": it is two real defects and both are now closed, the
class IDENTICAL on both corpora. `jdk/internal/classfile/impl/ClassPrinterImpl`
is **not** an inherent goto, and the arrow-form reading of it was also wrong --
`toXml` carries no hunk at all, and the two fixes it needed are in `RULES.md`
and it is cleared on `rtg`.
`jdk/internal/icu/text/BidiLine` is **not** unsettleable from the class file:
the loop nesting plus two declaration placements reach IDENTICAL. Only
`ArrayList`'s post choice survived as recorded, and it has since been closed.
The detail is in `NOTES.md` "The seven recorded as blocked, audited one at a
time". `BigInteger`'s `int[] y;` is closed; `ParserVerifier`'s six
ternaries were not re-examined. Every remaining undiagnosed class carries **11 to 44 code hunks**
(`ProcessImpl` 21, `BidiBase` 26, `DualPivotQuicksort` 44), and the largest
shared code signature has 3 carriers that each carry 13 to 39 other hunks. What
still finds defects is the **construct battery**, not ranking. `test/classify/split.py`
over the current set divides the differing classes into code-only, slot-only and
both as **85 : 7 : 64** -- the slot-only column has almost emptied, and the
classes carrying both are now the bulk of the work. `hunks.py` still shows
`+goto L` at 20 carriers and `-ifeq L ; +ifne L` at 7, but beware of reading a
shared opcode signature as a shared cause: `-ifX L ; -goto L ; +ifY L` was
carried by 26 classes and was at least two different bugs.

The error columns are the harder failure: a file that does not compile is
substituted out of the round-trip entirely, so it hides whatever else is wrong
with it. They emptied, came back on the JDK 26 migration, emptied again, came
back on the seven-module corpus at 78 and 114, and **are 0 and 0**, which the
baseline table above records and which a whole-corpus `test/bulk.sh` re-confirms as
`errfiles=0` on both jars. The "1 and 5 after three rounds, four classes and
four causes" that stood here was the state before the fourth round closed them,
and the four causes are in `RULES.md` under `Casts, overloads and inference`.

That there is no cluster is what decides how to run a round. Depth buys nothing
and coverage buys everything, so the shape that worked was **three agents on
disjoint clusters** -- six was too many and hit the session limit -- each in its
own `git worktree` with `test/corpus/rtg.jar`, `test/corpus/rt.jar` and
`test/corpus/.roundtrip-cache` symlinked in individually (not the whole `test/corpus/`
directory, which is tracked) and `build/modules` prebuilt. Give each one a
**scratch directory of its own** and say so in the brief: two agents in one
round both defaulted to `/tmp/r15` and one clobbered the other's file list
mid-measurement. And do not let an agent `git add -A`: the
`test/corpus/.roundtrip-cache` symlink rode into a commit that way, and cherry-picking
it into the main tree replaced the real cache directory with a link to itself,
so `test/probe.sh` and every `classify` script broke in all three trees at once.
`.gitignore` now covers the symlink as well as the directory. Bar them from
`test/verify.sh`, the sweeps and the roundtrip -- those are serial and 24g, and two
at once starve each other of cores -- and have them validate with `test/probe.sh`,
their own `iterate.sh <n>` round number and a control set of matching classes.
The parent applies each diff alone, runs the full cycle, and commits or reverts
on the number. Split a multi-fix diff by hunk before measuring: the fix that had
to be reverted was a three-class gain hiding twelve sweep errors, and it would
have been invisible inside a batch. Note `git apply --3way` stages what it
applies, so `git checkout -- decompiler` will not undo it; use
`git reset -q HEAD -- decompiler` first. A commit message containing a double
quote needs `-F file`, not `-m`.

**Adding a member near the top of a class can silently un-name
a folded constant elsewhere in that same class.** `SecondaryFunctionsHelper
.attributionClasses` returns the Class pool entries *preceding* the class's own,
so a new field or accessor placed before the constructors can intern its owner
first and leave that list empty -- which cost one round-trip round when two
accessors added to the head of `CatchAllStatement` made
`Statement.STATEDGE_DIRECT_ALL` lose its name in this project's own source.
Moving them after the constructors restored 0/0. If `test/iterate.sh` drifts on a
file you did not touch after adding a member, look there first.

**"At the end of the class" is not the safe place, and that is the second
instance of the same hazard.** The decompiler emits a class's **static
initializer and its nested types last**, so a method written after them in the
source is re-emitted before them and the round-trip drifts on the file you are
editing rather than on another one. A helper appended to the end of
`main/ClassWriter.java` on 2026-08-28 gave `differing_class=2 differing_java=1`
on `ClassWriter` itself; moving it **above the `static {}` block** restored 0/0.
The rule is: put a new member after the constructors and before the static
initializer and any nested class or enum. Both instances are formatting rather
than behaviour -- compare `javap -p -c -constants` to confirm that before
chasing the rule you just wrote.

**A `until <no decompiler is running>` guard is not a way to serialise
decompiles**, and the failure mode is not an OOM. With three agents each able to
start one, two such guards fire at the same moment and both proceed; if they
write the same output directory the second `rm -rf`s the first mid-run and both
produce nothing, which reads as a hung job rather than as a collision. It cost a
cycle. Serialise inside your own work, give every decompile an output path of
its own, and prefer `test/probe.sh` or `test/bulk.sh` over a whole-corpus decompile
wherever the blast radius is small -- an instrumented count needs one decompile,
not one per candidate.

**`git stash` is shared across every worktree of a repository**, so it is not
usable in a round where agents work in parallel: one agent's `git stash pop`
takes whichever entry is on top, which may be another's. It happened today --
an agent's pop took a stash pushed from the main worktree, and its own pop then
hit a foreign entry and conflicted. Use `git diff > /tmp/x.patch` and
`git apply` to park a change instead, and check `git stash list` is empty before
trusting a measurement taken across a stash.

**Run every battery in both modes.** `-g:none` in and `-g:none` out is the `rt`
question; `-g` in and `-g:none` compared is what `test/roundtrip.sh` asks of `rtg`.
They disagree on about a third of the findings -- four of six defects in the
203-shape battery were invisible in one mode or the other. A harness that runs
only the first will miss half of what is there.

**Check a batch against the batteries by decompiling, not by re-running them.**
A battery run is fifteen minutes and most of it is `javac`, the driver and
46980 invocations. What a decompiler change can move is the *decompiled source*,
and nothing else -- so keep each battery's workdir, and for a new build decompile
its `out_n` and `out_g` with the base jar and with the new one and `diff -rq` the
two trees. **0 files differing makes every javap verdict and every invocation
verdict identical by construction**, which is a stronger statement than
re-measuring them and it costs about a twelfth as much: six batteries in both
modes is twelve 8g decompiles of a few hundred small classes, under two minutes.
Re-run the batteries themselves only when a tree does differ, and then only that
one. Note the logs are written with `\r` progress lines, so a `grep` over
`run5.sh`/`run6.sh` output loses the first mode's numbers; recompute them by
calling `cmp5.py`/`cmp6.py` and `Drv5` on the kept workdir instead.

**`./test/battery/run.sh [workdir]` is the battery, installed and reusable, and it
is the only instrument here that checks what the decompiled code *does*.**
`gen.py` writes 235 methods over {pattern switch, old-style pattern switch,
switch expression, try-with-resources, try-with-resources + finally, for-each
over an array, for-each over an iterable, synchronized, nested lambda} x
{return, break, continue, throw, labelled break, labelled continue, none} x
{while(true), for, do/while, labelled block, for-each}, every one taking the same
four arguments and returning an `int` -- which is what makes the second verdict
possible. It runs both modes. `cmp.py` is the per-method `javap` comparison;
`Drv.java` then loads both builds in **separate class loaders** and invokes every
method over 108 argument combinations, comparing the return value or the
exception class name. **25380 invocations per mode.** A method that does not
terminate reports `H:hang` on both sides rather than hanging the run, and the
generated loops carry a `++g > 20` guard so that should not happen -- note that
`Thread.stop` is gone in JDK 26, so a hung call cannot be reaped and the guard is
not optional.

First run, 2026-08-27: 49 of 235 methods differ in `rt` mode and 76 in `rtg`,
and 0 of 25380 invocations disagree in either. **After one round against it:
11 and 38**, still 0 disagreeing, and the battery's own bare-`;` count 7 to 1.
So everything it finds is spelling -- and note what that round bought on the
corpus: **nothing, measurably.** The seven modules contain **304
try-with-resources and not one writes a jump out of a body that has a handler**,
so a six-commit fix for the battery's largest cluster moved 2 files and 0
verdicts. The battery is a fidelity instrument for code the corpus does not
contain; it is not a proxy for the roundtrip and must not be briefed as one. Two things in that are worth keeping. **More differs with debug
information than without** -- 76 against 49 -- which is the opposite of the
intuition and unexplained. And the failures are concentrated:
**try-with-resources is 30 of the 49 and 36 of the 76**, with `synchronized` and
the old-style pattern switch next. A minimal carrier is `m075_twr_cont_wtrue`:
`try (AutoCloseable c = res()) { if (n > 1) continue; }` inside a
`while (true)` comes back as `if (n <= 1) break label48; continue;`, an inverted
branch with a label into the try -- reference `24: if_icmple 42` against our
`24: if_icmpgt 42`. That is the same family as the `Arguments` wrong program, one
level in.

**`./test/battery/run2.sh [workdir]` is a second axis set, disjoint from the first.**
435 methods over {try-with-resources, two resources, try/finally, try/catch,
synchronized, plain block} x {try-with-resources, try/finally, synchronized, if,
switch} x {return, labelled break, labelled continue, throw, none} x
{while(true), for, for-each} -- that is, what the construct is *nested in*, and
where the resource, monitor or handler boundary sits relative to the exit. Same
two verdicts, **46980 invocations per mode**.

First run, 2026-08-27: **30 of 435 differ in `rt` mode and 24 in `rtg`, 0 of
46980 invocations disagreeing in either**, no bare `;` and no `$AL` marker. Note
that here **fewer differ with debug information than without**, which is the
opposite of the first battery's 49 against 76 and says the asymmetry is not a
general property of the LVT.

**`./test/battery/run3.sh [workdir]` is the third axis set, and it is the conditions
and headers the first two never vary.** Every controlling expression in `run.sh`
and `run2.sh` is `n > 1` or `z < 5`, every loop header is a plain counted or
for-each one, and every jump leaves exactly one loop -- so `IfHelper`'s
orientation and merging family, `MergeHelper.matchFor` and `commaSteps`, and
`LabelHelper`'s label binding are between them almost untested. 625 methods over
{nested labelled loop pair} x {dispatch} x {controlling expression} x {exit},
with **every jump two levels in**: the loop pairs carry a multi-declaration init
with a comma update, a condition that assigns, and two infinite loops in a row;
the dispatches are a `String` switch, an `enum` switch, a `char` switch, an
`else if` chain and an `assert`, which are four javac lowerings neither other
battery reaches; the conditions are plain, `&&` over `||`, a negated `||`, a
ternary and a compound assignment; the exits are `return`, `break outer`,
`continue outer`, `continue inner` and `throw`. **67500 invocations per mode.**
`gen3.py` compiles each method as a class of its own first and drops what javac
rejects -- so a bad combination costs one method rather than the run -- and then
emits the single `B` the two verdicts key on. `Drv` enables assertions on both
loaders, without which the `assert` axis would be inert on both sides.

First run, 2026-08-27: **45 of 625 methods differ in each mode and 482 of 67500
invocations disagree** -- the nineteenth wrong program, `break outer;` written in
the inner of two labelled loops rendered as a bare `break;` that binds to the
inner one, with 40 latent carriers. `IfHelper.crossesClosure` closed it and the
battery reads **5 and 5 with 0 disagreeing**. **Its blast radius on the corpus
was zero files on both jars**, which is the point to hold on to: it is a real
wrong program that no corpus measure here can see.

The **5 that are left are one shape and have no corpus carrier**: an infinite
inner loop whose only exit is a trailing `break inner`, where javac spells the
back edge as the conditional and we spell it as a goto -- `62: if_icmple 14 ;
65: goto 68` against our `62: if_icmpgt 68 ; 65: goto 14`, two instructions and
the same program. 25 corpus files render the shape and **20 of them are
byte-identical under `test/bulk.sh`**; the 5 that are not are all differing for
recorded reasons elsewhere. It is branch orientation, which is the recorded
0-gained-against-52-lost territory, so it is not worth taking on the battery's
say-so.

**`./test/battery/run4.sh [workdir]` is the fourth axis set, and it is depth.** All
three earlier generators nest exactly one loop, so none of them can demote a
label at all -- with one enclosing loop every jump binds to it whether it is
labelled or not. This one is three levels deep and varies which of the three a
jump names and what sits between the jump and its target: {three loops, a switch
between two loops, a labelled block between two loops, a try/finally between
them, a synchronized between them, try/finally innermost, try/finally outermost,
switch innermost} x {break or continue naming L1, L2, L3 or nothing, return,
throw} x {plain, `&&` over `||`} x {the jump leads or trails the innermost
body}. 320 combinations, **292 after javac rejects the 28 that are not legal
Java**, which is what the one-class-per-method compile check is for. Every loop
is finite by construction and the `++g > 60` guard cannot fire on the reference.
**31536 invocations per mode.**

First run, 2026-08-27: **16 of 292 differ in each mode, 0 of 31536 invocations
disagree**, no bare `;` and no `$AL` marker. The 16 are **one shape**: a `break`
naming a labelled `try`/`finally` or `synchronized`. javac inlines one finally
copy per written jump out of the try and opens a gap in the protected range
around it -- `43 48 72 any` and `54 66 72 any` against our single `43 63 69` --
and we put the label on a block invented *inside* the try instead of on the try,
so the jump reaches a shared copy. That is the recorded open item under
`resourceContinueSplit`, "a bare block wants the same thing".

**It has no corpus carrier and the obvious guard is 0 gained against 8 lost.**
There is exactly **one labelled `try` in the 4194 source files** --
`AbstractExecutorService.invokeAll`, which has a `catch` and not a `finally` and
is already IDENTICAL on both corpora with the label on the `try` -- and **no
labelled `synchronized` at all**. Extending `lowClosures`' existing refusal to a
`CatchAllStatement`, and letting `coveringHandlers` run for one, makes a 12-line
repro IDENTICAL and costs **8 classes on `rtg`** (`JavaCompiler`, `JavacTrees`,
`JavacMessager`, `AbstractDiagnosticFormatter`, `SubmissionPublisher`,
`Resource`, `LinuxFileSystem`, `RevocationChecker`) and takes `rt` from 4 to 9.
The gap test cannot tell a `break` of the try from a `break` of a loop that is
the last thing in the try body: both land on the same instruction after the
finally copy, and `jdk/internal/loader/Resource.getBytes` writes the second and
got the first. A correct guard has to know whether the lowering comes to rest on
a real breakable construct or on an invented block, which `lowClosures` cannot
see at the step where it decides. Reverted; not committed.

**`./test/battery/run5.sh [workdir]` is the fifth axis set, and the first that is not
control flow.** Batteries 1-4 are all jumps, loops and handlers, and that is not
where inverting javac is hardest: `InvocationExprent` is one of the three most
delicate files here, `comp/Attr` and `comp/Resolve` carry the rules it keeps
having to reproduce, and every error-column campaign this project has run ended
in that family. 118 classes over overload resolution, generic method inference,
wildcard captures, the unchecked call through a raw receiver, intersection
bounds, `TransTypes` against instantiated formals, for-each over a generic and a
raw iterable, bridge methods, array covariance, the invokedynamic shapes,
conditional-expression typing, implicit narrowing, a generic field read through
`this`, and signature-polymorphic calls.

Two things make the type axis different and the harness is built for both, which
is why it has `Drv5`, `recompile5.py` and `cmp5.py` of its own. **A wrong type
spelling usually does not compile, so javac rejecting a decompiled class is
itself a verdict** -- this battery is one class per method all the way through
and `recompile5.py` runs the roundtrip's own drop-and-retry loop to attribute
the failures, with the **rejected count reported as a number**. And **an
overload chosen wrongly often computes the same answer**, so every helper
returns a distinct constant per candidate, or something read off the argument's
runtime class, so a silently different resolution is a disagreement rather than
the same number by luck.

First run, 2026-08-27: `rt` mode **3 of 118 classes rejected** and 11 of the 115
that compiled differing; `rtg` mode 0 rejected and 5 of 118 differing; **324 and
216 of ~12500 invocations disagreeing**. Three wrong programs in one run, which
is more than the four control-flow batteries found between them:

- **`g(new int[]{n, n})` where `g(int,int)` and `g(int...)` both exist** came
  back as `g(n, n)`, a different method. The spread's guards asked about the
  last parameter at the same arity; spreading `k` elements makes the arity
  `fixed + k`, and `spreadChangesOverload` asks whether an applicable
  non-varargs method sits there. **Accessibility is part of applicability**:
  without `canAccess` the rule refused the spread in four files where
  `MethodHandles`' package-private `dropArguments(MethodHandle,int,Class)` is
  not reachable from the caller.
- **`q((Object) arr)` where `q(Object)` and `q(int[])` both exist** came back as
  `q(arr)`, and `String.valueOf((Object) charArray)` as
  `String.valueOf(charArray)` -- `"[C@1b6d"` against `"ab"`. `matches` requires
  the same array dimension, so the array overload was never a candidate and the
  set was a singleton. `getArrayWidenAmbiguities` asks the narrow question
  separately, and `applicableHere` requires the competitor to be applicable at
  **every** position: checking only the one position invents a cast
  `java/text/ListFormat` does not have.
- **`f(null)`** came back as `f((Integer) null)`, an extra `checkcast` javac
  does not emit. `nullPicksThis` leaves the argument bare when the descriptor's
  own parameter is the most specific of those that can take a `null`.

**All three have a blast radius of zero files on both corpora** -- three real
defects, one of them changing what a method returns, that no corpus measure here
can see. After them the battery reads **1 of 118 differing on `rtg` and 6 of 115
on `rt`, with 0 invocations disagreeing in either**.

What is left is named and split by carrier. On `rtg` it is one class:
`(String) (Object) x`, where the intermediate widening makes the outer cast
non-redundant and javac keeps the `checkcast`, and we drop both. On `rt` it is
**the declared-type family and nothing else**: with no LocalVariableTable a
local is typed from its initializer, so `Object[] a = new String[2]` comes back
as `String[] a`, `Object x = Integer.valueOf(n)` as `Integer x`, and the later
store or cast then does not compile -- that is all three rejects. The corpus's
`rt` error column is **0**, so the non-compiling form has no carrier there; the
silent form does, and `String.valueOf` was one until the cast rule above closed
it.

**`./test/battery/run6.sh [workdir]` is the sixth axis set: the shape of the class,
and it is the first with a verdict the roundtrip does not have.** Batteries 1-5
all generate method bodies. This one varies declarations and members -- nested,
inner, local and anonymous classes, generics with bounds and intersections,
records in four constructor forms, enums with constant bodies, sealed
hierarchies, interface default/static/private methods, annotations with
defaults, arrays, nested and repeated forms, type annotations in seventeen
positions, initializer ordering, bridge-generating overrides and member
modifiers -- 87 classes over `ClassWriter`, `NestedClassProcessor`,
`ClassesProcessor` and the `rels/` reconstruction.

**The third verdict is the point.** `javap -p -c -constants` prints neither
`NestMembers` nor `MethodParameters` nor `ACC_SYNTHETIC`, and no `Signature`,
`Record`, `PermittedSubclasses`, `EnclosingMethod`, `InnerClasses` or annotation
at all, so a battery judged on the code alone is blind exactly where this axis
lives. `cmp6.py` runs `test/classify/strict.py`'s comparison beside the code diff and
also reports a class present on one side only, which is what a lost anonymous or
local class would look like. **The behavioural verdict is weaker here** and that
is stated rather than hidden: a declaration defect often changes nothing
observable. Where it can be made observable it is -- initializer order through a
static field, a bridge through what an override returns via a supertype
reference, an annotation through reflection, a sealed hierarchy through
`getPermittedSubclasses` -- and where it cannot, the strict comparison is the
verdict and the run is a guard.

First run, 2026-08-27: `rt` **1 of 87 rejected** and 6 differing in code, `rtg` 0
rejected and 4 differing, **4 classes differing outside the code in both modes
and 108 of ~9300 invocations disagreeing**. All four were type annotations
dropped, and **this is the first battery finding of the session with a corpus
carrier**: a scan of all 9851 reference classes finds exactly six
`RuntimeVisibleTypeAnnotations` entries, every one target 0 on a class type
parameter, and they are `PhantomReference`, `Reference`, `ReferenceQueue`,
`SoftReference`, `WeakReference` and `WeakHashMap` -- the whole of
`strict.py`'s `type annotations` bucket. Four positions are now written
(the type parameter, its bounds, the `throws` clause and the `extends`/
`implements` clause) and all six carriers match the original. **`test/bulk.sh` over
the whole corpus is `compiled=9850 errfiles=0` on both jars, `diff=64` on `rtg`
and `431` on `rt`, identical to the base** -- which is the point of the bucket:
`javap -c` cannot see an annotation, so the fix is invisible to every number
except the strict one.

Three findings are left and their carriers are known:

- **the explicit receiver parameter**, `int meth(@T1 G this)` (target 21), which
  needs a parameter form the render does not have. **No such declaration exists
  in the eight modules.**
- **`rt` types a pattern-switch selector from the lub of its ternary arms**, so
  `S s = n > 1 ? new X(n) : new Y("q")` comes back as `Record s` and the switch
  over a sealed interface is then **not exhaustive and does not compile**. The
  evidence is exact and free -- the `invokedynamic` descriptor is
  `typeSwitch:(LT037$S;I)I`, naming the selector's static type -- and this is the
  same family as battery 5's three `rt` rejects. The corpus `rt` error column is
  0, so there is no carrier for the non-compiling form.
- **an instance constant variable loses its name**: `final int f = 3;` with
  `static final int sf = 4;` and `return this.f + sf + ...` comes back as
  `3 + 4`, which javac folds to `bipush 7` where the reference keeps
  `iconst_3 ; iconst_4 ; iadd`. Note that the `Objects.requireNonNull(this)` we
  emit is **correct** -- javac writes it for a constant-variable read through a
  receiver. This is the recorded `nameFoldedConstants` cluster, whose widening
  is measured at 2 gained against 16 lost.

**`test/battery/cmp5.py` had a normalisation bug worth remembering.** It collapsed
the constant pool index but not the run of spaces before the trailing comment,
so `#4` and `#12` left a column-width difference and identical classes read as
differing -- three false positives in battery 6. `test/bulk.sh` and `test/roundtrip.sh`
have always done both substitutions.

Between the six batteries the behavioural check now covers **1792 methods and
about 193000 invocations per mode**.

**`test/battery/Drv.java`'s timeout is not a verdict, and it used to be.** It joined
each invocation with 150 ms and compared the resulting `H:hang` with a returned
value, so a slow call on a loaded machine read as a disagreement -- one run read
3 of 25380 where three re-runs of the same build read 0. The budget is now 4 s,
20 s on a re-check, which costs nothing because a method that terminates does so
in microseconds; and when the two sides disagree and either is stuck the pair is
re-run at the larger budget and a still-stuck side is reported on its own line
as a **one-sided hang** rather than counted. Read that line: one side looping
forever where the other returns is a candidate wrong program in its own right.
`-Ddrv.fast=` and `-Ddrv.slow=` override both.

**A combinatorial battery finds what no index can.** 113 methods over
{switch, if, try/finally, synchronized, try/catch} x {return, break, continue,
throw} x {while(true), for, do/while, labelled block, labelled while},
decompiled, recompiled `-g:none` and `javap`-compared per method: **17 of 113
differed and two differed in meaning**. Both were wrong programs no detector
here could see -- `removeRedundantReturns` turning a `default: return;` into a
bare `break;` that binds to the *switch* and falls onto the loop's back edge
instead of leaving the method, and `LoopExtractHelper` turning a leading
`continue` into a `break`, so a value that made the source spin forever ran the
tail. `noexit.py` sees the first only when nothing else in the loop returns, so
the variant with a `return` in another case group is invisible to everything.
Two further batteries, 25 expression methods and 12 control-flow methods, were
all IDENTICAL. This is the cheapest way to find a wrong program once the corpus
indexes are exhausted.

**Ask a battery for behaviour, not only for bytecode.** A second 136-method
battery of the same family on 2026-08-27 -- one class per method, so a
combination javac rejects costs one class rather than the run -- came back **12
differing and 0 wrong programs**, and what settled the 0 was running them. Each
generated `h(int)` appends its argument to a capped `StringBuilder`, and a
driver calls every method for `n` in -3..12 on a daemon thread with a 300 ms
join, recording the return value, the exception class, the trace and whether it
timed out. 136 verdict lines, 75 of them distinct, **identical between the
reference and both modes' recompiles** -- which is a stronger statement than
reading twelve diffs, and it costs a minute. Cap the trace inside `h`: without
it the 28 methods that genuinely spin forever fill the heap and the driver dies
with an OOM rather than a verdict.

Two habits are not optional, because the numbers lie without them. **A
shrinking diff is not evidence** -- a rejected fix took a raw diff from 759
lines to 649 while turning a method into an infinite loop, and only
`grep -rn '^\s*;$'` over a decompile caught it. And a corpus decompile at less
than about 20g **OOMs silently**, emitting `$AL` markers for real classes and
partial results that look complete.

## The Cloiure front (2026-09-03)

**The `clojure` spelling in this section is deliberate and it is not stale
(2026-09-03).** The module was rebranded `alliin.cloiure` and its packages
`cloiure`, `cloiure.lang`, `cloiure.asm` and `cloiure.java.api`, but every
number below was measured by `./test/cljround.sh` and `./test/sweep.sh cljaot`,
which read upstream's own `clojure.jar` and recompile with upstream's own
compiler. Those classes are still `clojure/zip$down` and their emitted `.clj`
still says `clojure.lang.RT`, because **the emitter carries the prefix its
input used**: `CloiureNames.canon` rewrites a leading `clojure/`, `clojure.` or
`Lclojure/` to `cloiure` for *matching* only, and `CloiureUnit.lang()` and the
`runtime`/`interop` pair emit whichever of the two the class file named. So a
rule stated here in terms of `clojure/...` holds unchanged for `cloiure/...`,
and a finding restated in the new spelling would no longer name the class it
was measured on.

**Four functions in the emitted tree throw where the originals return a value,
and five private vars come back public.** Those are the only two things here
that are wrong rather than merely different, and they lead because nothing else
in this partition changes what the code does. Everything below was measured on
one `KEEP=1 ./test/cljround.sh` at `7c781918`, which reproduced the saved
baselines exactly -- `0 now match, 0 newly differ` on both -- so the noise floor
did not fire and no count here needs a second run.

`./test/cljround.sh`: 4 namespaces, 117 classes, control byte differ=2
instruction differ=0; **compared=115 renamed_or_absent=2, byte identical 59,
differing 56, of those 10 differ in the instructions, 89.74% inverted, 50.43%
byte identical**. The baselines are `test/corpus/cljround.baseline` (56) and
`test/corpus/cljround.semantic` (10). **`CLAUDE.md`'s Clojure rows are behind
this** -- it still says 102 of 115 and 87.18% inverted, and `behave.sh` at 18
differing lines rather than 6; those are the numbers of an earlier build and the
baselines in the tree are the authority.

### What is wrong output rather than different

**The four give-up placeholders throw.** `./test/behave.sh` over the emitted
tree: 105 calls, `clojure.set` and `clojure.walk` identical on every one,
`clojure.string` differing on 5 lines and `clojure.zip` on 1, and every one of
the 6 is a `(throw (ex-info "alliin: undecompiled body" ...))` reached:

| call | original | emitted |
| --- | --- | --- |
| `(string/blank? nil)`, `-ws`, `-no` | `true` `true` `false` | `!ExceptionInfo` ×3 |
| `(string/escape "ab<c>" ...)` | `"ab&lt;c&gt;"` | `!ExceptionInfo` |
| `(string/trim-newline "ab\n")` | `"ab"` | `!ExceptionInfo` |
| `(zip/next ...)` path walk | `[[1 [2 3] 4] 1 [2 3] 2 3 4]` | `!ExceptionInfo` |

These throw by construction and say so, which is the honest failure mode; they
are still the only calls in the battery that do not answer.

**Five private vars are emitted public.** `defn-` is written as `defn`:
`clojure.set/bubble-max-key`, `clojure.string/replace-by`,
`/replace-first-by`, `/replace-first-char`, `/replace-first-str`. Loading both
trees and comparing `(meta v)` over the 76 vars of the four namespaces:
`:private` differs on 5, `:doc` on 72, `:added` on 71, and 25 vars carry a
`:tag` the emission does not -- 15 of those the return tag on the name
(13 `^String` in `clojure/string.clj`, `:tag Boolean` on `set/subset?` and
`/superset?`) and the rest parameter hints that survive at the call site but no
longer appear inside `:arglists`. `:line`, `:column`, `:file` and the printed
`:arglists` all match on all 76.

The return tags matter beyond the metadata map: a caller in another namespace
reads `^String` off the var, so dropping it makes that caller's interop
reflective. Nothing in `cljround.sh` can see that, because only the four
namespaces under test are rebuilt.

**The type-hint family of the previous edition is closed.** The six
`clojure.string` functions that threw `IllegalArgumentException` on every
character argument now return the original's value on all of them,
`*warn-on-reflection*` over the emitted `clojure/string.clj` is **0** -- the one
warning `behave.sh` prints comes from `clojure/java/io.clj` in the tree behind
it, not from the emission -- and `(.charValue ^Character value)`,
`^java.lang.CharSequence`, `^int` and the `^long` arglist hint are all back.

### The 10, one line each

| class | what differs in the instructions | cause |
| --- | --- | --- |
| `string$blank_QMARK_` | whole body is `ex-info` + `athrow` | `(loop [index (int 0)] ...)`, given up as "infinite loop that is not a recur" |
| `string$escape` | same | `(loop [index (int 0) buffer (StringBuilder. ...)] ...)`, "statement with no value" |
| `string$trim_newline` | same | `(loop [index (.length s)] ...)`, "condition TERNARY" |
| `zip$next` | same | `(loop [p loc] (if (up p) (or (right (up p)) (recur (up p))) ...))`, "infinite loop that is not a recur" |
| `set__init` | 13 Var metadata maps short of `:doc`, `:added`, `:private`, `:tag`; every `const__N` above 14 shifts | `(defn union ...)` written without the doc string, the attr-map and the `defn-` |
| `string__init` | 27 maps, same | same |
| `walk__init` | 11 maps, same | same |
| `zip__init` | 29 maps, same | same |
| `string$join` | calls `core$first__5521`/`next__5523` for `first__5523`/`next__5525` | `clojure.string` consumes 38 `RT.nextID()` against the original's 40, and it loads inside `RT.doInit` before `clojure.core` finishes naming its own fns |
| `zip$up` | `aload 4; pop` at 106 absent | the `:as path` of `(let [[node {... :as path}] loc]` binds a value the body never reads; the store is already dropped and the `:as` cannot be seen |

Four families, and two of them are one family seen from both ends: restoring the
three `clojure.string` placeholders is what closes the 2-id deficit, which is
also what renames `clojure/string$fn__12142` and
`clojure/string$loading__6897__auto____12140`, the `renamed_or_absent=2`.
Measured per namespace, `(let [a (RT/nextID)] (load-file f) (- (RT/nextID) a))`:

| namespace | original | emitted |
| --- | ---: | ---: |
| `clojure.set` | 63 | 63 |
| `clojure.walk` | 39 | 39 |
| `clojure.string` | 40 | **38** |
| `clojure.zip` | 110 | **81** |

`clojure.zip`'s 29 costs nothing in class names -- zip is not loaded at
`doInit` -- but it is exactly what moves the gensyms in the residue below.

### The 46

Every byte-differing class was parsed directly and compared attribute by
attribute with every pool reference resolved, so pool order normalises away by
construction. The partition is clean and has four buckets:

| bucket | classes |
| --- | ---: |
| `LineNumberTable` only | **32** |
| the above, plus `LocalVariableTable` **names** and the pool | **8** |
| the above, plus `LocalVariableTable` **order** and pool **order** | **5** |
| `LocalVariableTable` names and the pool, `LineNumberTable` already identical | **1** |
| `SourceDebugExtension`, `StackMapTable`, `SourceFile`, flags, fields, methods, attribute order | **0** |

**Not one of the 56 differs in `SourceDebugExtension`.** That is the change from
the previous edition, where all 95 did; the SMAP is emitted right now, including
the `lineBefore#1,(lineAfter+1-lineBefore):lineBefore` chain across consecutive
top-level forms that no other attribute carries.

**Every `LineNumberTable` difference is a line *inside* a form, and top-level
placement is already correct.** The first entry of every class -- the `defn`
form's own line -- matches everywhere. What is wrong is that the emitter writes
one arity per line and one form per line, so each arity lands one or two lines
after the `defn` instead of at its own line, and every subform of the body
collapses onto that one line. `clojure/zip$children`: reference
`[(0,75),(0,79),(14,80),(22,80),(58,80),(67,80)]`, emitted
`[(0,75),(0,76),(14,76),(22,76),(58,76),(67,76)]`.

**Three probes, seven classes, and line placement alone is sufficient.**
Rewriting the emitted `.clj` by hand so that each arity, each body form and each
inner `(fn` sits at the line its own `LineNumberTable` names, changing nothing
else and preserving the file's total line count:

| probe | classes reaching byte identity |
| --- | --- |
| 1 | `zip$children` |
| 2 | `set$difference`, `set$difference$fn__9496`, `set$intersection`, `set$intersection$fn__9491`, `string$triml` |
| 3 | `zip$root` |

The inner-`fn` classes are the point of the second probe: `set$intersection$fn__9491`
is line 40 in the reference and 35 in the emission because the `(fn [result item]`
is written inline on the arity's line, and putting the `(fn` on line 40 with its
body on 41 is the whole fix for that class.

**11 of the 46 also differ in the `LineNumberTable`'s pc *set*, and both causes
are now established.**

*The redundant explicit coercion -- 4 classes* (`string$replace`, `$trim`,
`$triml`, `$trimr`). The emitter writes `(int index)` where the original leaves
the coercion to the parameter hint, and `(.charValue ^Character replacement)`
where the original leaves the unboxing to `^Character`. The instructions are the
same either way -- `RT.intCast`, `Character.charValue` -- but a written form gets
a `LineNumberTable` entry and a compiler-inserted conversion does not. `triml`
with the lines right and the two `(int index)` still in it had exactly two extra
entries, at the two coercions; removing them made it byte identical. The emitted
tree has 4 explicit `(int ...)` sites, all in `clojure/string.clj` at lines 123,
236, 253 and 265, and the `.charValue` form at line 76; the site at 123 is in
`$replace_first_char`, whose lines are wrong for the ordinary reason and whose
pc set therefore cannot be read until 3 has landed.

*`{}` written for `clojure.lang.PersistentArrayMap/EMPTY` -- 7 classes*
(`zip$insert_left`, `$insert_right`, `$left`, `$leftmost`, `$remove`, `$right`,
`$rightmost`). `destructure`'s map expansion ends
`... (if (seq m) (first m) clojure.lang.PersistentArrayMap/EMPTY)`, a static
field read that carries a line; the emitter folds the `getstatic` back to the
empty-map literal, which carries none. Probe 3 put `zip$left` at the original
lines and every line *value* came right; the one entry still missing is at pc 92,
`getstatic clojure/lang/PersistentArrayMap.EMPTY`.

**The `LocalVariableTable` differences are two separate things.**

*Gensym drift -- 9 classes* (the 8 of bucket two plus `zip$replace`). Where the
emitter re-sugars a form that gensyms, the Clojure compiler allocates a fresh
id and lands on a different number: `vec__9672` against `vec__9660` in
`zip$left`, `and__5653__auto__9678` against `__9664`, `vec__9698` against
`vec__9678` in `zip$replace`. The names it *hard-codes* from the
`LocalVariableTable` are exact -- `map__9675`, `seq__9644`, `first__9645` all
match -- so the idiom that fixes this is already in the emitter and is simply not
applied to `vec__` or to `and`. The drift itself is the `nextID` deficit: 8 map
destructures written out rather than sugared and 3 `if-let`s unsugared account
for 11 of `clojure.zip`'s 29, and it grows through the file -- 3 ids by
`zip$up` at line 123, 12 by `zip$left` at 166, 20 by `zip$replace` at 202.
`clojure.set` and `clojure.walk` are at 0 drift and neither has a gensym
difference, which is the control.

*The nested `let` chain -- 5 classes* (`set$join`, `string$replace_first_by`,
`$replace_first_char`, `$replace_first_str`, `zip$down`). `LetExpr.doEmit`
writes its bindings' `LocalVariableTable` entries after the body in
`bindingInits` order, so the flat `let*` that `destructure` produces writes
`aa bb cc` and the emitter's chain of single-binding `let`s writes `cc bb aa`.
The names and the pool contents are identical; only the order moves, and the
`Utf8` order follows it. `zip$down` reference
`vec__9640 node path vec__9643 seq__9644 first__9645 seq__9644 c cnext cs`
against the emission's exact reversal of the tail.

*One more, and it is the same rule as `zip$up` seen without the instructions.*
`zip$remove` names the first destructuring element `_` where the original names
it `node`: an unread binding loses its name here and is dropped outright there.
Two classes, one rule.

### Each family priced

| family | classes | where | cost | evidence |
| --- | ---: | --- | --- | --- |
| `loop`/`recur` give-ups | 4 (+1 +2 renamed, via the id deficit) | `CloiureBody` | large | three distinct give-up reasons across four sites |
| declaration metadata (`:doc`, `:added`, `:private`, `:tag`) | 4 | `CloiureNs` / `CloiureWriter` | medium | every key is in `__init0()`, which `CloiureNs` already walks |
| line placement inside a form | 32, and a precondition for the other 14 | `CloiureWriter` | medium | probe-confirmed on 7 classes |
| redundant explicit coercion | 4 | `CloiureBody`, interop argument render | small, with care | `triml` probe; 4 sites in the tree |
| `{}` for `PersistentArrayMap/EMPTY` | 7 | `CloiureBody:2131`, the `EMPTY` field render | small | `zip$left` probe, pc 92 |
| gensym drift | 9 | `CloiureSugar` | small to medium | the `map__`/`seq__`/`first__` names already come out exact |
| flatten the nested `let` chain | 5 | `CloiureSugar` | small | `LetExpr.doEmit`'s write order, probed in the previous edition |
| the unread binding | 2 | `CloiureBody` / `CloiureSugar` | small, with a hazard | `zip$up` pc 106, `zip$remove` slot name |

**Nothing in this partition is unreachable, and each family's evidence is named
above.** The two that look unreachable are not. The gensym numbers are not
recoverable by arithmetic, but they do not have to be: the `LocalVariableTable`
names them and the emitter already hard-codes three other gensym families from
it. And the Var metadata is not lost with the doc string, because the `__init`
class's `<clinit>` reconstructs every key of every map the emitter is missing.

Two hazards to carry into the work. **The unread binding must be gated on the
`LocalVariableTable` slot, not on "restore dropped bindings"** -- what is dropped
at `zip$up` is a binding whose init is a bare local read and is inert, and the
same rule on a binding whose init has side effects is a wrong program. And
**dropping an explicit coercion is only safe where the hint reaches the same
method** -- `(int index)` was removable in `triml` because `index` is a primitive
long and the compiler inserts `RT.intCast` anyway; the rule wants the resolved
descriptor as its evidence, not the presence of a hint.

### Ranked order of attack

1. **The four `loop`/`recur` give-ups. 4 classes, and the only calls in the
   battery that throw.** They are also the only family that moves
   `compared=115` upward: three of them are in `clojure.string`, whose 2-id
   deficit is what renames `core$first__5523` in `string$join` and leaves
   `string$fn__12142` and `string$loading__6897__auto____12140` out of the
   comparison entirely. Worth 4 directly and 3 more through the deficit, 7 of
   117. It is the largest piece of work on the board and the reasons are
   heterogeneous -- two "infinite loop that is not a recur", one "condition
   TERNARY", one "statement with no value" -- so it is loop-shape
   reconstruction, not one predicate.
2. **Declaration metadata. 4 classes, and it is the second correctness defect.**
   Five private vars are public, `(doc ...)` is nil for 72 vars, and 15 dropped
   return tags make callers in other namespaces reflective. All four `__init`
   classes are in the instruction-differing 10 and this is their whole
   difference; the data is in `__init0()` and `CloiureNs` is already reading
   that method. Independent of everything else here.
3. **Line placement inside a form. 32 classes outright and a precondition for
   the other 14.** The largest count by a factor of four, probe-confirmed
   sufficient on seven classes, and it needs no evidence the decompiler does not
   already read. Do the arity lines and the inner-`fn` lines first -- those two
   alone carried `set$intersection` and its inner fn -- then the body subforms.
   It is a fixpoint by construction: once the emitted file's lines equal the
   original's, recompiling reproduces them. It costs the emitted `.clj` its
   one-form-per-line shape, which is a deliberate choice to make before the work
   rather than during it.
4. **Gensym drift. 9 classes.** Small, local, and the idiom already exists in
   the emitter for `map__`, `seq__` and `first__`; extending it to the `vec__`
   of a vector destructure and the `and__5653__auto__` of an `and` is the whole
   fix. Only reaches byte identity behind 3.
5. **`{}` for `PersistentArrayMap/EMPTY`. 7 classes.** One arm of one switch --
   `CloiureBody:2131` renders a static `EMPTY` field read as the literal `{}`
   -- and it is the last thing between the seven `zip` classes and byte
   identity once 3 and 4 have landed.
6. **Flatten the nested `let` chain. 5 classes.** Small, cause measured, pays
   only behind 3.
7. **The redundant explicit coercion. 4 classes.** Small but it needs the
   resolved descriptor as its gate, and it pays only behind 3.
8. **The unread binding. 2 classes.** Two instructions in one and a slot name in
   the other; carries the hazard above.

## The map of the 18 (2026-09-03)

**Fifteen of the eighteen namespaces that fail `cljsubst.sh` are blocked by
nothing but their own placeholders; three carry a defect no placeholder fix
reaches.** That is the shape of the set, and it was measured rather than
argued: replacing all 165 placeholders with `nil` and restoring the 53 lost
`:macro` flags takes the probe from **27 of 45 to 39 of 45**, and of the six
that still fail, three fail only because the `nil` destroyed a value the
compile needs. What is left over -- `genclass`, `main` and `java/process` --
is wrong output, and no amount of give-up work will move it.

Everything below is one build at `6aebcb4c`, `make/make.sh` then a decompile of
`build/modules/alliin.clojure` with all three modules on the module path. It
reproduces the recorded census exactly: **165 placeholders in 28 of the 45
emitted `.clj`**. State the convention with the number, because two rounds have
mixed them: the 165 are every `:reason` in the emitted text; the **138** are the
placeholders carrying `{:class, :method}`, one per function arity, and they are
already all distinct -- the remaining **27** carry `{:namespace}` and are whole
top-level forms. 138 is not a deduplication of 165.

### What is wrong output rather than a placeholder

This outranks the rest of the section, and one of the three was invisible to
every count in the project.

**Every `defmacro` outside `clojure/core.clj` comes back as a `defn`. 53 vars in
18 files.** `ClojureNs` records the flag -- `Def.macro`, set from the
`Var.setMacro()` call in the `__init` -- and `ClojureWriter` writes
`(. (var f) (setMacro))` only on the **bootstrap** path, the one `core.clj`
takes. The ordinary path, the `(defn ...)` at `ClojureWriter:485`, never emits
it. Measured: the booted original runtime reports **124 macro vars** whose
`:file` is one of the 45, **71 of them from `clojure/core.clj`**, and the
emitted `core.clj` carries 73 `setMacro` calls against that file's 70
`(defmacro` and 3 explicit ones -- while the other **53, across 18 files, carry
none**. Loading the emitted `clojure/core_deftype.clj` over a booted runtime
leaves `(:macro (meta #'defprotocol))` **nil** where the original leaves it
**true**.

**Twenty of those 53 are in namespaces `cljsubst.sh` reports OK** --
`clojure.test` 10, `clojure.repl` 3, `clojure.core.server` 2,
`clojure.java.shell` 2, `clojure.template` 1, `clojure.test.junit` 1,
`clojure.test.tap` 1. `deftest`, `is`, `testing` and `are` are all plain
functions in the emitted `clojure/test.clj`, and every count in this project
says the file is fine. The library compiles because nothing in the 32
AOT-compiled namespaces uses them.

The other 33 are what stops three namespaces outright. `core_deftype` dies at
`clojure/core/protocols.clj:13` with `Unable to resolve symbol: CollReduce`,
which is what `(defprotocol CollReduce ...)` becomes when `defprotocol` is a
function; `core_proxy` dies at `core_print.clj:576` with `Unable to resolve
symbol: close`, the `(close [] ...)` of a `proxy`; `pprint_base` dies at
`dispatch.clj:84` with `Can only recur from tail position`, because
`print-length-loop` stopped being a macro and its `(recur ...)` is now an
argument. **Appending the 53 `setMacro` calls to the emitted files takes the
probe 27 -> 28 and closes `pprint_base` outright**, and moves `core_deftype`
and `core_proxy` on to their next blocker.

**A top-level `def` whose value gives up is erased along with its value. 14
definitions gone.** `ClojureWriter` writes a bare `(throw (ex-info ...))` for a
`Top` with no `Def`, so the var is never interned and every later reference is a
compile error rather than a run-time throw. Thirteen are the `->Type` and
`map->Type` factories of a `deftype`/`defrecord` -- `->Cat`, `->Vec`,
`->VecNode`, `->VecSeq`, `->ArrayChunk`, `->AsmReflector`, `->Constructor`,
`->Field`, `->JavaReflector`, `->Method`, `map->Constructor`, `map->Field`,
`map->Method` -- and the fourteenth is `clojure.java.process/io-thread-factory`,
a whole `(defonce ^:private io-thread-factory (reify ThreadFactory ...))`
replaced by a bare throw while the `io-executor` defonce three lines later still
refers to it. **This is why `java/process` is one of the three that survives the
`nil` probe**: making the placeholder inert cannot help a var that does not
exist.

**Two `recur`s are emitted outside the loop they belong to.** Neither carries a
placeholder and neither compiles.
`clojure/genclass.clj:671:1570` is `Mismatched argument count to recur, expected:
1 args, got: 4` -- the outer chunked-`doseq`'s four-argument `recur` was written
into the else-branch of an inner `(loop [i 0] ...)` instead of after it.
`clojure/main.clj:369:3568` is `Cannot recur across try` -- `repl`'s `(recur
options)` was written inside the `with-bindings` `try`/`finally` while its
`loop` head was hoisted outside.

**Metadata beyond `:macro`.** `:doc`, `:added`, `:private` and `:tag` are all
reproduced now -- the 2026-09-03 section above is stale on that, and
`cca9e2de` is what closed it. What is left is `:arglists`, on 8 vars in 5
namespaces: a destructuring parameter is rendered from its slot, so
`clojure.core.server/prepl` reads `([in-reader out-fn & p__1])` where the
original reads `([in-reader out-fn & {:keys [stdin]}])`, and
`clojure.repl.deps/add-lib` has its two arities in the wrong order.

**The behavioural battery is at 105 calls, 13 substituted namespaces, 1
differing line.** `string/trim-newline` still throws its placeholder;
`blank?`, `escape` and `zip/next` have all closed since the previous edition's
six. Three of its 13 now fail to load -- `java/io`, `reflect/java`, `instant` --
which is the battery catching three of the 18.

**Widening it is 45 short JVMs and needs no battery written.** The instrument
that found the `:macro` family is: boot the original runtime, `(require ns)`,
snapshot `(meta v)` for every var of the namespace, `load-file` the emitted
`.clj`, snapshot again, and print the keys that moved. It covers all 45 files
rather than 13, runs 10-way parallel in about two minutes, and it is what
produced every number in this subsection. It cannot see a wrong *body* -- only
`behave.clj` does that -- so the two are complementary: metadata over all 45,
values over the 13. Extending `behave.clj` to `clojure.test`, `clojure.repl`,
`clojure.pprint` and `clojure.core.server` would put the four largest untested
namespaces under the value check as well, at the cost of writing calls whose
output is stable.

### The 18, one line each

Namespace, where it dies, and the recorded reason. `cljcause.sh` walks the chain
because `ExceptionInfo.toString()` cannot be read out of a failed bootstrap; the
culprit is frame 0 of the innermost cause and the `CompilerException` above it
carries the file and line.

| namespace | dies at | culprit | recorded reason |
| --- | --- | --- | --- |
| `clojure.core` | `core_print.clj:56:13`, macroexpanding `loop` | `clojure.core$drop`, emitted 1936 | `closure core$drop$step__1: condition NE` |
| `clojure.core.reducers` | `reducers.clj:229:1` | `reducers$fn__5$__GT_Cat__1` | `closure with no invoke clojure/core/reducers/Cat` |
| `clojure.core` (`core_deftype`) | `core/protocols.clj:13:1` | none reached | `Unable to resolve symbol: CollReduce` -- `defprotocol` is not a macro |
| `clojure.core` (`core_print`) | `core_print.clj:176:1` | `clojure.core$fn__30` | `statement with no value` |
| `clojure.core` (`core_proxy`) | `core_print.clj:576:11` | none reached | `Unable to resolve symbol: close` -- `proxy` is not a macro |
| `clojure.core` (`genclass`) | `genclass.clj:671:1570` | none reached | `Mismatched argument count to recur, expected: 1, got: 4` |
| `clojure.core` (`gvec`) | `gvec.clj:17:1` | `core$fn__67$__GT_VecNode__1` | `closure with no invoke clojure/core/VecNode` |
| `clojure.instant` | `instant.clj:155:79` | `instant$fn__3` | `proxy form clojure/instant/proxy$java/lang/ThreadLocal$ff19274a` |
| `clojure.java.io` | `io.clj:223:1` | `java/io$fn__48` | `condition ARRAY_LENGTH` |
| `clojure.java.javadoc` | `javadoc.clj:25:41` | `java/javadoc__init` | `new java/lang/Object` (an `Object[]` spill) |
| `clojure.java.process` | `process.clj:129:1` | `java/process$fn$reify__1` | `closure with no invoke` -- and the `defonce` beside it is erased |
| `clojure.main` | `main.clj:369:3568` | none reached | `Cannot recur across try` |
| `clojure.pprint` (`cl_format`) | `cl_format.clj:1327:39` | `pprint$fn__21` | `new java/lang/Object` (the `directive-table` map) |
| `clojure.pprint` (`dispatch`) | `dispatch.clj:102:36` | `pprint$fn__54` | `closure captures cf__2__auto__ as cf__2__auto__1` |
| `clojure.pprint` (`pprint_base`) | `dispatch.clj:84:3` | none reached | `Can only recur from tail position` -- `print-length-loop` is not a macro |
| `clojure.pprint` (`pretty_writer`) | `pretty_writer.clj:147:1` | `pprint$fn__5$fn__1` | `expression AssignmentExprent` |
| `clojure.pprint` (`utilities`) | `dispatch.clj:102:36` | `pprint$tuple_map$iter__1__1$fn__1`, utilities 61 | `closure captures size__1__auto__ as size__1__auto__1` |
| `clojure.reflect` (`reflect/java`) | `java.clj:115:1` | `reflect$fn__9$__GT_Constructor__1` | `closure with no invoke clojure/reflect/Constructor` |

Five of the 18 die inside a file that is **not** the substituted one --
`core.clj`, `core_deftype` and `core_proxy` in someone else's file,
`pprint_base` and `utilities` in `dispatch.clj`. That is the probe working as
designed: the emitted file compiled and the form it defines broke something
downstream.

### The families

Counted over the 165 placeholders, with the innermost link of each reason chain
taken as the family. Every one of them is an arm of `ClojureBody`, so "where"
below names the arm rather than the file wherever it is one line.

| family | raw | files | where | cost | unblocks |
| --- | ---: | ---: | --- | --- | --- |
| `defmacro` written as `defn` | 53 vars | 18 | `ClojureWriter`, the non-bootstrap def path | tiny | `pprint_base`; first blocker of `core_deftype`, `core_proxy` |
| the erased `def` | 14 vars | 4 | `ClojureWriter`, the `Top` with no `Def` | tiny | precondition for `java/process`, `reflect/java`, `gvec`, `reducers` |
| `deftype`/`defrecord`/`reify` | 25 | 5 | `ClojureBody.newExpr` + a form writer | large | `reflect/java`, `gvec`, `reducers`, `java/process` |
| `unbound var varN` | 22 | 4 | `ClojureBody.slotName` | medium | `core.clj` residue (19 of the 22 are there) |
| `statement with no value` | 19 | 8 | `ClojureBody.value`/`seq` | medium | `core_print` |
| `if branches merge on different variables` | 15 | 10 | `ClojureBody.branch` | medium | second blocker of `core_proxy` |
| condition not a comparison | 24 | 12 | `ClojureBody.condition`, the general truthy path | medium | `java/io` outright; first blocker of `core.clj` |
| gensym-suffixed capture mismatch | 31 | 12 | `ClojureBody` closure capture, `ClojureNames.demunge` | small-medium | `dispatch`, `utilities` |
| `expression AssignmentExprent` | 11 | 4 | `ClojureBody.expr` | medium | `pretty_writer`; second blocker of `core_deftype` |
| `proxy form` | 9 | 6 | `ClojureBody.newExpr` + a `proxy` writer | large | `instant` outright |
| `new Object[]` | 5 | 4 | `ClojureBody.newExpr`, `arrayDim > 0` | small | `javadoc` outright; first blocker of `cl_format` |
| the mis-nested `recur` | 2 sites | 2 | `ClojureBody` loop reconstruction | medium, two bugs | `genclass`, `main` |
| the tail: `MonitorExprent` 2, `finally with a value` 1, `variadic tail` 1, `if branch falls through` 1 | 5 | 5 | various | small each | -- |

The condition family is one arm, not five: `ClojureBody.condition` recognises a
comparison against a `*cmp` result and falls through on everything else, so
`TERNARY` 12, `EQ` 5, `ARRAY_LENGTH` 3, `NE` 2 and `DIV` 2 are all the same
missing general truthiness path. Likewise the capture family is one predicate
seen through five suffixes -- `cf__N__auto__` 12, `size__N__auto__` 8, `cnt` 5,
`s__N__auto__` 3, `lockee__N__auto__` 2, `__meta` 1 -- though `captures cnt as
N` and `captures __meta as nil` are a capture whose argument is not a plain
local read and may not fall to the same fix.

### The recorded reason is not the reason, 26% of the time

`fail()` keeps the first refusal of a body and returns `"?"`, so the walk
continues and every later refusal is discarded. Instrumented -- a copy of
`src/alliin.decompiler` under `/tmp`, one `getenv`-gated line in `fail()`, one
decompile, output byte-identical to the uninstrumented one -- the whole
decompile makes **994 refusals, of which 586 are recorded and 408 are thrown
away**. Grouped by body and by leaf reason: **166 bodies refuse, 122 for one
reason only, and 44 -- 26.5% -- refuse for a second reason the census cannot
see.** The reasons that hide behind another are `if branches merge on different
variables` (17 bodies), `binding read outside the statement that binds it` (12,
and it is *never* recorded first), `condition NE` (12), `if branch falls through
with no value` (5), `statement with no value` (5), `finally with a value` (2),
`unbound var` (2).

Two of the 18 are concrete cases. `clojure/core$drop$step__1` records `condition
NE` and also refuses `if branch falls through with no value`, so the NE fix
alone will not restore `drop` and will not move `clojure.core`.
`clojure/pprint$fn__5$fn__1` records `expression AssignmentExprent` and also
refuses `condition NE` three times and `if branches merge` once, so
`pretty_writer` needs three families and not one. Against that,
`clojure/java/io$fn__48` refuses exactly once, and `clojure/java/javadoc__init`
once, which is why those two are the cheapest on the board.

**And the counterfactual probe lies in the same direction.** Nulling every
placeholder leaves six failures, of which three -- `core.clj`, `core_deftype`,
`cl_format` -- are artefacts of the null itself: `destmap*`, `emit-protocol` and
`directive-table` are placeholders whose *values* the compile needs, so setting
them to `nil` breaks the next form rather than the emission. `clojure.core`'s
`Unable to resolve symbol: G__1` and `core_deftype`'s `Unable to resolve symbol:
internal-reduce` are both that, and half an hour went into the first before the
`destmap*` placeholder at emitted `core.clj:2562` explained it. Read a `nil`
probe's residual against the file's own placeholder list before believing it.

### Ranked order of attack

1. **`defmacro` written as `defn`. One line, 53 vars, and the largest
   correctness defect on the board.** It closes `pprint_base` (measured 27 ->
   28), removes the recorded blocker from `core_deftype` and `core_proxy`, and
   it is the only thing standing between `clojure.test`'s ten macros and being
   macros. `ClojureNs` already sets the flag; `ClojureWriter`'s non-bootstrap
   path simply never reads it.
2. **Never erase the `def`. 14 vars.** Write `(def name <placeholder>)` where
   the value gives up rather than a bare throw. It turns "does not compile" into
   "throws when called" for `->Cat`, the four `gvec` factories, the eight
   `reflect` factories and `io-thread-factory`, and it is a precondition for
   `java/process` under any other fix.
3. **The general truthy condition. 24 placeholders, 12 files.** Closes
   `java/io` outright -- one placeholder, one refusal, nothing hidden -- and is
   `clojure.core`'s first blocker, though `core$drop` needs the fall-through
   family too.
4. **`new Object[]`. 5 placeholders.** Closes `java/javadoc` outright, same
   single-refusal shape, and is `cl_format`'s first blocker. The two sites are a
   `(sorted-map ...)` and a `(hash-map ...)` spilling their arguments into an
   array.
5. **`deftype`/`defrecord`/`reify`. 25 placeholders, 4 namespaces.** The largest
   unblock and the largest piece of work: a form writer, not a predicate. It is
   `reflect/java`'s *only* family -- nine placeholders, all of them this -- so
   that namespace closes on this fix alone, behind 2.
6. **The gensym-suffixed capture. 31 placeholders.** `dispatch` (12 of its 20)
   and `utilities`. The emitter already hard-codes `map__`, `seq__` and
   `first__` from the `LocalVariableTable`; this is the same idiom one suffix
   further.
7. **`proxy`. 9 placeholders, 6 files.** Closes `instant` outright and is one of
   `cl_format`'s eight families. A form writer like 5, and independent of it.
8. **The mis-nested `recur`. 2 sites.** `genclass` and `main`, two different
   bugs -- a nested loop and a `try` -- and the only two failures that are
   invalid output with no placeholder in sight.
9. **`statement with no value`, `AssignmentExprent`, `if branches merge`,
   `unbound var`.** 67 placeholders between them and the whole of the residue
   behind `core.clj` (37), `cl_format` (22), `core_print` (8) and
   `pretty_writer` (4). These are the long tail and they should be attacked
   after the count above has stopped moving, because every one of them is also a
   *hidden* second reason and their true radius is larger than the census says.

**Twelve families, and the 18 are not twelve rounds.** Steps 1, 2, 3, 4 are four
small fixes that close `pprint_base`, `java/io` and `javadoc` -- three
namespaces -- and put five more one family from closing. Steps 5, 6, 7 and 8 are
four larger ones worth `reflect/java`, `gvec`, `reducers`, `java/process`,
`dispatch`, `utilities`, `instant`, `genclass` and `main` -- nine more. That is
twelve namespaces in eight rounds. The last six -- `clojure.core` with
`core_deftype`, `core_print` and `core_proxy`, plus `cl_format` and
`pretty_writer` -- carry **78 of the 165** placeholders between them and are the
long tail; call them six to ten rounds, and re-measure before planning them,
because every fix above moves what they are waiting on.

## The Clojure front (2026-09-02, superseded)

**Superseded by the 2026-09-03 section above; read no number out of this one.**
What is kept is the method -- the partition, the probes, and the three family
diagnoses that building them corrected.

**The counts below are as measured on 2026-09-02 and every family in them has
since moved.** Nine rounds landed between `0723850d` and `a0b6b17d`; the state
is `cljround.sh` at **10 instruction-differing of 115, 89.74% inverted, 59 byte
identical (50.43%)**, the placeholder census at **227**, and
`./test/cljsubst.sh` at **26 of 45** namespaces able to stand in for their own
original. What survives here is the *method* -- the partition, the probes, and
what each family turned out to be -- and three of the six family diagnoses were
corrected by building them, which is noted inline where it happened. Read the
commit messages from `0723850d` forward for the numbers.

`./test/cljround.sh` at this build: 4 namespaces, 117 classes, control byte
differ=2 instruction differ=0; **compared=115, byte identical 0, differing 115,
of those 20 differ in the instructions, 81.20% inverted**. `renamed_or_absent=2`.
The baselines are `test/corpus/cljround.baseline` (115) and
`test/corpus/cljround.semantic` (20). Everything below was measured on that run
with `KEEP=1`, and every family carries a probe.

### The emitted `clojure/string.clj` is wrong, not merely different

**Six of fourteen calls into the emitted `clojure.string` throw where the
original returns a value.** Loaded side by side against the shipped source and
called:

| call | original | emitted |
| --- | --- | --- |
| `(index-of "abcabc" \b)` | `1` | `IllegalArgumentException` |
| `(index-of "abcabc" \b 2)` | `4` | `IllegalArgumentException` |
| `(index-of "abcabc" \z)` | `nil` | `IllegalArgumentException` |
| `(last-index-of "abcabc" \b)` | `4` | `IllegalArgumentException` |
| `(last-index-of "abcabc" \b 3)` | `1` | `IllegalArgumentException` |
| `(replace-first "a-b-c" \- \+)` | `"a+b-c"` | `IllegalArgumentException` |

The message is `No matching method indexOf found taking 1 args for class
java.lang.String`. Every one is a **character** argument: the original writes
`(.indexOf (.toString s) ^int (.charValue ^Character value))` and the emitter
writes `(.indexOf ^String (.toString s) value)`, so the call goes through
`Reflector.invokeInstanceMethod`, which will not box a `Character` into the
`int` parameter of `String.indexOf(int)` and finds nothing. The string-argument
arms still work, which is why the failure is invisible to anything that does not
call with a char.

**`clojure.set` and `clojure.walk` are behaviourally clean** on the same
treatment -- 11 and 7 calls, identical output on every one -- so this is
confined to the type-hint family below. `clojure.zip`'s three placeholder
bodies throw by construction and were not probed.

Two things follow. The type-hint family is a **correctness** defect and not a
byte-identity nicety, which is why it leads the ranking. And `cljround.sh`
cannot see it: those six classes report as "instruction differing" alongside
everything else, and the emitted file compiles, loads and passes every count in
this document. A behavioural probe is the only instrument that saw it, which is
the `doc/FRONT.md` battery lesson arriving on the Clojure side.

**The emitted `index-of` also carries a construct the original does not have**:
`(if (instance? java.lang.Character value) (.indexOf ^String (.toString s)
value) (.indexOf ^String (.toString s) value))` -- an `if` whose two arms are
character for character identical, in four places across `index-of` and
`last-index-of`. The branch survives and its meaning does not, because the
argument hint was the only thing that distinguished the arms.

### The 20, by family

**`loop`/`recur` not reconstructed -- 7 classes.** Each emits `(throw (ex-info
"alliin: undecompiled body" {...}))` with a stated reason, and each of the seven
is a `loop`/`recur` form in the original:

| class | original form | reason recorded |
| --- | --- | --- |
| `clojure/string$blank_QMARK_` | `(loop [index (int 0)] ... (recur (inc index)) ...)` | infinite loop that is not a recur |
| `clojure/string$escape` | `(loop [index (int 0) buffer (StringBuilder. ...)] ...)` | both if branches fall through |
| `clojure/string$replace_by` | `(loop [found true] ... (recur (.find m)) ...)` | condition NE |
| `clojure/string$trim_newline` | `(loop [index (.length s)] ... (recur (dec index)) ...)` | condition TERNARY |
| `clojure/zip$next` | `(loop [p loc] (if (up p) (or ... (recur (up p))) ...))` | infinite loop that is not a recur |
| `clojure/zip$prev` | `(loop [loc lloc] (if-let [child ...] (recur ...) loc))` | condition NE |
| `clojure/zip$remove` | `(loop [loc (with-meta ...)] (if-let [child ...] (recur ...) loc))` | condition NE |

**Interop type hints -- 6 classes.** `clojure/string$reverse`,
`$replace`, `$replace_first_char`, `$replace_first_str`, `$index_of`,
`$last_index_of`. What is dropped is the hint on an **argument** or on the
**arglist**, never on the receiver -- the emitter already writes
`(.replace ^java.lang.String s ...)` correctly:

- `reverse`: `(StringBuilder. s)` for `(StringBuilder. ^CharSequence s)`, so
  `invokespecial StringBuilder.<init>:(Ljava/lang/CharSequence;)V` became
  `Reflector.invokeConstructor`.
- `replace`: both arms lose `^Character`/`^CharSequence` on the two arguments,
  so `String.replace:(CC)` and `String.replace:(CharSequence,CharSequence)`
  both became `Reflector.invokeInstanceMethod`.
- `replace_first_char`: the `(int match)` coercion is gone -- the reference has
  `RT.intCast(Object)` before `String.indexOf:(I)I` and the emission has neither.
- `replace_first_str`: `^String match` gone.
- `index_of` and `last_index_of`: the **arglist** hint `^long from-index` is
  gone, so `invokeStatic` is `(Object,Object,Object)` against the reference's
  `(Object,Object,long)` and the class no longer implements
  `clojure.lang.IFn$OOLO`; `^long` on the `let` binding is gone, so `(= result
  -1)` came back as `(== result -1)` and `lcmp` became `Numbers.equiv`; and
  `(.charValue ^Character value)` is dropped entirely, which is the wrong output
  above.

**The `__init` class's Var metadata -- 4 classes.** `clojure/set__init`,
`clojure/string__init`, `clojure/walk__init`, `clojure/zip__init`. Each `def`'s
metadata map is missing `:doc` and `:added` and carries the emitted file's
`:line`/`:column` rather than the original's. `walk__init`'s first map is
`bipush 12` against `bipush 8` and every `const__N` from 14 up is off by one.
This is the residue `doc/RULES.md` predicted when the `ns` form landed: "their
`<clinit>` also carries every Var's `:doc`, `:added`, `:line` and `:column`".

**The `ns` symbol's own line metadata -- 1 class.**
`clojure/zip$loading__6897__auto____9618` differs in exactly two instructions:
`{:line 16, :column 28}` in the reference against `{:line 2, :column 2}` emitted.

**A `let` binding whose value nothing reads -- 1 class.** `clojure/zip$up`. The
reference has `aload 4; pop` at offset 106 and the emission has nothing there:
the map destructuring's `:as path` binds a value the body never reads, the
decompiler has already dropped the store, and the `:as` cannot be seen. This is
the one wrong destructuring `doc/RULES.md` already records. Two instructions,
and it is the whole difference in that class.

**The residual `RT.nextID()` deficit -- 1 class, plus the 2 not compared.**
`clojure/string$join` calls `clojure/core$first__5523` and `core$next__5525`
where the emission calls `__5521` and `__5523`; `clojure/string$fn__12142` and
`clojure/string$loading__6897__auto____12140` are the `renamed_or_absent=2`.
Measured with `(let [a (RT/nextID)] (load-file f) (- (RT/nextID) a))`:

| namespace | original | emitted | emitted with the placeholder bodies restored |
| --- | ---: | ---: | ---: |
| `clojure.set` | 81 | 81 | -- |
| `clojure.walk` | 51 | 51 | -- |
| `clojure.string` | 42 | **40** | **42** |
| `clojure.zip` | 115 | 80 | 95 |

**So this family has no independent cost: it is `loop`/`recur` seen from the
other end.** Restoring `replace-by`, `trim-newline` and `escape` by hand takes
`clojure.string` from 40 back to exactly 42, and `clojure.string` is loaded
during `RT.doInit` before the compile-read of `clojure.core`, which is why a
2-id deficit renames `core$first`. `clojure.zip` is 35 short and none of it
costs anything today, because zip is not loaded at `doInit` and its own two
numbered classes are named before the deficit accumulates.

### Each family priced

| family | classes | where | cost | reachable |
| --- | ---: | --- | --- | --- |
| interop type hints | 6 (+ wrong output) | `CloiureBody`, the interop call render | small | **probe-confirmed** |
| `loop`/`recur` | 7 (+3 by way of the id deficit) | `CloiureBody` | large | open |
| `__init` Var metadata | 4 | `CloiureNs` / `CloiureWriter` | medium | data is in `__init0()` |
| `ns` symbol line metadata | 1 | line placement, below | free with it | yes |
| the dead `:as` binding | 1 | `CloiureBody`/`CloiureSugar` | small, with a hazard | yes |
| the id deficit | 1 + 2 | -- | free with `loop`/`recur` | yes |

**Type hints: built, measured, and it is six for six.** Hand-patching the
emitted `clojure/string.clj` with the argument hints, the `(int match)`
coercion, the `^long` arglist and `let` hints and `(.charValue ^Character
value)` makes **all six classes instruction-identical to the reference**, and
takes `*warn-on-reflection*` over the emitted file from **13 warnings to 0**.
The evidence the emitter needs is in the class file and is conclusive: the
resolved `invokevirtual`/`invokespecial` names every parameter type in its
descriptor, the `checkcast` before each argument names the class the source
hinted, and for the arglist the class's own `invokeStatic` descriptor names the
primitive directly. Hinting the *argument* rather than the parameter is enough
and is more local -- `(StringBuilder. ^CharSequence s)` and
`(StringBuilder. s)` with `^CharSequence s` on the arglist emit the same
instructions -- except for a primitive, which must go on the arglist because it
changes the descriptor.

**`loop`/`recur` is the largest piece of work on the board.** Four distinct
give-up reasons across seven classes -- "condition NE" (3), "infinite loop that
is not a recur" (2), "condition TERNARY" (1), "both if branches fall through"
(1) -- so it is a loop-shape reconstruction rather than one predicate: recognise
the loop head, name the loop bindings from the slots the back edge reassigns,
and emit `(recur ...)`. Worth 7 classes directly and 3 more through the id
deficit, 10 of 117.

**The `__init` metadata is data the emitter already reaches.** `CloiureNs`
already walks `__init0()` for the namespace's own metadata map; every Var's
`:doc`, `:added`, `:line` and `:column` is in the same method, in the map that
`Var.setMeta` consumes. Putting it back means emitting `(defn name "doc"
{:added "1.1"} [args] ...)`, and the `:line`/`:column` half only comes right
once forms are placed at their original lines, so this family is behind the
line work.

**The dead `:as` carries a hazard and should not be fixed blind.** What is
dropped at `zip$up` is a `let` binding whose init is a bare local read, which is
inert. The same rule fires on a binding whose init has side effects, and there
the drop is a wrong program. Any fix wants the LVT slot as its gate -- a slot
the table names was a binding in the source -- rather than "restore dropped
bindings".

### The `byte identical 0` residue

95 classes differ outside the instructions. The partition is clean and there are
only two buckets:

| bucket | classes |
| --- | ---: |
| `LineNumberTable` + `SourceDebugExtension` only | **85** |
| the above, plus constant-pool and `LocalVariableTable` **order** | **10** |
| any other attribute -- `StackMapTable`, `SourceFile`, attribute order, flags | **0** |

Every one of the 95 differs in `LineNumberTable`, and every one differs in
`SourceDebugExtension`, which carries the same information a second time as an
SMAP `<lineBefore>#1,<count>:<lineBefore>` naming the form's line span.

Split by what it would take:

| | classes |
| --- | ---: |
| a single constant line shift -- the form is at the wrong line and nothing else | **50** |
| the deltas vary, 2 to 6 distinct -- subforms need their own original lines | **35** |
| also pool + LVT order, of which 6 also differ in the `LineNumberTable` pc set | **10** |

**Byte identity is reachable from line placement alone, and the original's
formatting is not needed.** Probe: rewrite `bubble-max-key` in `clojure/set.clj`
as a single line at line 13, pad to line 18, and put `#(identical? max %)` on
line 18 where the original has it. `clojure/set$bubble_max_key` and
`clojure/set$bubble_max_key$fn__9486` both come back **byte-identical**. The
same file one-lined without moving the `#()` leaves two differences and names
them exactly: the SMAP count, `11#1,8:11` against `11#1,3:11`, and the inner fn
class reporting `line 13` where the reference reports `line 18`. So the emitter
needs two facts per form and both are in the input class files -- the line the
outer class's `LineNumberTable` names, and the line each nested fn class's own
`LineNumberTable` names -- and the SMAP then follows for free, because it is a
function of where the form starts and ends.

**That last sentence was wrong and building it disproved it (2026-09-03).** The
SMAP does not follow from the `LineNumberTable`, because **a form's end line is
derivable from nothing else in the class file**: `clojure/set$union`'s last
line-numbered subform is at 26 and its form ends at 31, so a placement driven
only by `LineNumberTable` gives `18#1,9:18` where the reference has
`18#1,14:18`. The SMAP is
`lineBefore#1,(lineAfter+1-lineBefore):lineBefore` from `Compiler.java:4890`,
where `lineBefore` is the *previous* top-level form's last line -- a chain
across consecutive forms that no other attribute carries.
`SourceDebugExtension` is parsed now, 20 lines of attribute and one registry
line, and it is in `StructMember`'s `DEBUG_TABLES` beside `LineNumberTable`,
because it is line information and `-g` has to mean the same thing for it.

**The 10 that also move the pool are a nested `let` chain, and the cause is
exact.** `LetExpr.doEmit` in Clojure's `Compiler` writes its own bindings'
`LocalVariableTable` entries *after* the body, in `bindingInits` order, so a
flat `(let [aa .. bb .. cc ..] body)` writes `aa, bb, cc` and a nested
`(let [aa ..] (let [bb ..] (let [cc ..] body)))` writes `cc, bb, aa`. Probe: two
namespaces differing only in that, compiled -- flat gives `aa bb cc`, nested
gives `cc bb aa`, and the code is otherwise identical. The emitter writes the
nested chain (`clojure/zip$up` is
`(let [l (get map__9650 :l)] (let [ppath (get map__9650 :ppath)] ...))`), the
reference's source writes one flat `let`, and the reversed name order reorders
the `Utf8` entries in the pool with it. The classes are `clojure/set$join`,
`clojure/string$replace_first_by`, `clojure/zip$down`, `$insert_left`,
`$insert_right`, `$left`, `$leftmost`, `$replace`, `$right`, `$rightmost`.
Flattening a tail chain of single-binding `let`s into one `let` is the whole
fix and changes no instruction. Six of the ten also differ in the
`LineNumberTable` pc set -- `zip$left` has a `line 170: 92` entry the emission
has no site for -- so those six need something beyond the flattening.

### Ranked order of attack

1. **Interop type hints. 6 classes, and the only wrong output on the board.**
   Probe-confirmed at six for six, evidence conclusive and local, and it is the
   difference between a `clojure.string` that works and one that throws on every
   character argument. Nothing else here is a correctness defect.
2. **Line placement. 85 classes, 0 instructions.** The largest count by a factor
   of ten, probe-confirmed sufficient, and it needs no new evidence -- only the
   `LineNumberTable` the decompiler already reads. Do the 50 constant-shift
   classes first (form start and span), then the 35 that need subform lines. It
   is a fixpoint by construction: once the emitted file's lines equal the
   original's, recompiling reproduces them.
3. **`loop`/`recur`. 10 classes.** The most instruction-level value left and the
   most work; it also closes the id deficit and the two renamed classes, so it
   is the only family that moves `compared=115` upward.
4. **`__init` Var metadata. 4 classes.** The `:doc`/`:added` half is independent
   and the data is in `__init0()`; the `:line`/`:column` half is behind 2.
5. **Flatten the nested `let` chain. 10 classes.** A small change with a measured
   cause, but it only reaches byte identity behind 2, and 6 of the 10 need more
   besides.
6. **The dead `:as` binding and the `ns` symbol's line metadata. 1 class each.**
   Two instructions apiece; the second is free with 2.

**One warning about 2.** Placing forms at their original lines means padding the
emitted `.clj` with blank runs -- `clojure/set.clj` is 49 lines emitted against
the original's 181 -- so the emitted sources under `src/alliin.cloiure` would
grow to the originals' length with the gaps visible. That is a deliberate
choice, not a side effect, and it should be made before the work rather than
discovered by it.

## The `cljround.sh` byte-identity front, priced by family (2026-09-03)

**`cljround.sh` has two numbers and only one of them had been worked: 115 of
117 classes reproduce their names and 109 of them reproduce their
instructions, but 62 reproduce their bytes.** The gap between 94.87% inverted
and 53.91% byte identical is what "parity with the base corpus" names -- the
JDK corpus is 100.00% inverted against 96.32% byte identical -- and this
section is the partition of it. Every class in the 53 is in exactly one family
and the classification is mechanical: `javap -p -c -constants` with pool
indices normalised decides INSTR, then the `LocalVariableTable` and
`LineNumberTable` sections of `javap -v` decide the rest.

At `d8f3b8ef` the 53 partitioned as **6 INSTR, 17 LVT+LNT, 30 LNT only**, and
**every one of the 53 differs in its `LineNumberTable`**. There is no constant
pool family here at all, which is the first difference from the JDK front,
where 307 of 363 are pool order.

**The cause of the LNT family is one fact: the emitter writes a whole function
body on one line.** It already pads so that each top-level form *starts* on the
line the original did -- `CloiureWriter.Lines.to(target)` and the blank runs in
the emitted `.clj` are that -- so what is left is every line the original used
*inside* a form. `clojure/set$intersection` wants four entries at line 38 and
got 35; `clojure/walk$walk` wants 43, 44, 46, 47, 49, 50 and 51 and got 36
seven times.

Three rules landed against it (see `doc/RULES.md`, "Placing the emitted `.clj`
on the lines the class file names"), taking the byte count **62 of 115 to 76 of
117** and the instruction count from 109 of 115 to **111 of 117**, and a fourth
on 2026-09-04 -- "A line per sub-form inside one body" -- took the byte count
**76 to 89 of 117**, 64.96% to 76.07%, with the instruction count unmoved at
111. **What is left is 28**, and the multi-line body, the closure needing two
lines and the `#()` closure are gone as families:

| family | classes | what it needs |
| --- | ---: | --- |
| the multi-line body | 16 | a line per sub-form inside one body: `string$capitalize` needs 201-205, `walk$walk` needs 43-51 |
| the zip destructuring | 12 | the hard-coded `map__9650`/`vec__` gensym **and** three or four inner lines; both halves at once |
| the closure needing two lines | 5 | `set$join$fn__9530` wants 128 and 129, `set$rename_keys$fn__9507` wants 84 and 85 |
| the `#()` closure not placed | 2 | `set$subset_QMARK_$fn__9544` and `set$superset_QMARK_$fn__9549`, 152 -> 151 and 160 -> 159 |
| INSTR | 6, now **2** | below |
| LVT only | 1 | `zip$replace`, whose line table already matches |
| the zip destructuring | 11 | the hard-coded `map__9650`/`vec__` gensym; the inner lines are placed now |
| INSTR | 6 | below |
| the redundant `(int ...)` | 3 | `string$trim`, `triml`, `trimr`. The `LineNumberTable` lines are right and the entry *count* is not: the explicit `(int (dec rindex))` the emitter writes where the compiler inserted the cast is a `StaticMethodExpr` that emits a line entry the reference has none of -- `triml` gains one at pc 30 and one at pc 60. Blocked behind the same `implicitCast` fact as `blank?` below |
| the nested `let` | 3 | `string$replace_first_by`, `replace_first_char`, `replace_first_str`. The line table already matches the reference exactly; what differs is `LocalVariableTable` order. `(let [s (.toString s) i (.indexOf s (int match))] ...)` writes `s` then `i`; the emitter's two nested `let`s write `i` then `s`, and the pool follows |
| the non-monotonic body | 3 | `set$join`, `string$replace`, `string$replace_first` want a **lower** line at a higher pc -- `set$join`'s arity 2 has 123 at pc 61 and 122 at pc 104 -- and a text cut can only move forward |
| the `cond` chain's own line | 1 | `walk$walk`. Every `if` the `cond` expands to carries the `cond` form's line 43, because macroexpansion inherits the metadata, so the text reads 43 44 43 46 43 47 43 49 43 50 43 51 and would have to return to 43 five times. Resugaring `cond` is the only route |
| the repeated sub-form | 1 | `string$replace_by`, and it is one entry: `70: 97` against `69: 97`. `(.find m)` is rendered twice, at 65 and at 70, and the placement map is keyed by text, so the two merge to -1 and neither is placed |

**The destructuring half of the zip family closed on 2026-09-04 and the byte
count is 77 of 117, 40 differing, 6 of them INSTR.** `CloiureSugar.normalised`
asked for a bare `next` and `clojure.zip` excludes `next`, so the qualified
`clojure.core/next` the emitter writes failed the match -- see `doc/RULES.md`,
"A qualified `clojure.core/next` is still `next` to the destructuring matcher".
The 14 zip classes now partition as: `zip$replace` **byte identical**; **ten
that need only lines** -- `children`, `insert_left`, `insert_right`, `left`,
`leftmost`, `next`, `prev`, `right`, `rightmost`, `root`, all `LVT` identical
and `LineNumberTable` differing; `zip$down`, whose `LocalVariableTable` holds
the same three entries in a different **order**; `zip$remove`, one LVT *name*,
`_` against the original's `node`, for the dropped positional binding; and
`zip$up`, still INSTR and now for one reason only -- the `:as path` slot, three
instructions and slot 12, which the decompiler has already dropped as a dead
store. `clojure/zip.clj`'s id consumption is **93 to 115 against the original's
115**, and all 9 `map__`/`vec__`/`seq__`/`first__` gensyms in the file are gone.

The whole 40 classified by `javap`, which is the table to work from:

| | classes |
| --- | ---: |
| INSTR | 6 -- `string$blank_QMARK_`, `string$escape`, `string$loading__6897__auto____12140`, `string$trim_newline`, `string__init`, `zip$up` |
| LVT and LNT | 6 -- `set$join`, `string$replace_first_by`, `string$replace_first_char`, `string$replace_first_str`, `zip$down`, `zip$remove` |
| LNT only | 28 |

**The six that differ in the instructions, each read whole.**

1. **`clojure/string$blank_QMARK_` -- the loop init lost its `(int 0)`.** The
   reference is `RT.intCast(0L); i2l; lstore_1`; the emission is `lstore_1`.
   `CloiureBody.implicitCast` erases `intCast` whenever the descriptor's
   parameter is primitive, which is right for the three compiler-inserted sites
   and wrong here: a source-written `(int 0)` feeding a **long** loop local is
   `intCast:(J)I` immediately widened back with `i2l`, and that `i2l` is the
   discriminator nothing reads yet.
2. **`clojure/string$escape` -- the same `(int 0)`, plus an inverted `if`.**
   The original is `(if (= (.length s) index) (.toString buffer) (let [ch ...]
   ...))` and the emission is `(if (not (== ...)) (let ...) (.toString ...))`.
   The `not` is what makes it INSTR rather than LNT.
3. **`clojure/string$join` -- fixed.** It direct-linked to
   `clojure/core$first__5522` where the reference has `first__5523`, which is
   not a `join` defect at all: **`clojure.string` is loaded during the RT
   bootstrap** -- `clojure.spec.alpha` pulls in `clojure.walk`, `clojure.main`
   pulls in `clojure.string` -- so a one-id deficit in the emitted `string.clj`
   shifted `RT.nextID()` for the whole build and renamed **1442 of the 2878
   classes**, `clojure.core`'s included. The deficit was `if-let`, and
   resugaring it closed it.
4. **`clojure/string$loading__6897__auto____12140` -- the `ns` clause's own
   line and column.** One instruction: `bipush 42` against `bipush 10`, the
   `:line` of `'(replace reverse)` inside `(:refer-clojure :exclude (replace
   reverse))`, with `:column` beside it. This class entered the comparison only
   when the id deficit closed; before that it was one of the two
   `renamed_or_absent`.
5. **`clojure/string$trim_newline` -- `const__3`/`const__4` against
   `const__5`/`const__6`.** The emitted body registers two constants the
   original does not before reaching the two it shares, so the `ObjExpr`
   constant fields are numbered two apart.
6. **`clojure/string__init` -- the `^CharSequence` on an arglists parameter.**
   The reference wraps the `[s]` vector in a `withMeta` carrying `{:tag
   CharSequence}` before `Tuple.create`; the emission passes the bare vector.
   Four `defn-` also come back as `(defn ^{:private true} ...)`, which is
   id-identical and meta-identical and is *not* the difference.
7. **`clojure/zip$up` -- fixed on 2026-09-04, and what is left is the `:as
   path`.** The diagnosis recorded here was wrong: `CloiureSugar.map` matches a
   `map__` gensym in a vector pattern perfectly well, because the rewrite is
   bottom-up and the map chain is a plain `let` chain by the time `vector()`
   walks past it. What refused was `normalised`, which asked for a bare `next`
   where `clojure.zip` excludes `next` and the emitter therefore writes
   `clojure.core/next`. With `isCoreCall` stripping the qualification the
   emission is `(let [[node {l :l ppath :ppath pnodes :pnodes r :r changed?
   :changed?}] loc] ...)` and the file's id deficit is 22 to 0. It is still
   INSTR for the `:as path` alone: the reference stores slot 12 from a sixth
   `RT.get` and the decompiler has already dropped that store as dead, which is
   a three-instruction offset through the rest of the method.
**Four of the six that differ in the instructions closed on 2026-09-04, and
the front is 2 of 117 instruction-differing, 78 byte identical, 98.29%
inverted.** `doc/RULES.md`, "The four instruction differences of
`clojure.string`, and the six rules behind them", has each rule and its score.

1. **`clojure/string$blank_QMARK_` -- closed.** The loop init's `(int 0)` is
   back: a source-written `(int ...)` feeding a **long** primitive local is
   `intCast:(J)I` immediately widened with `i2l`, and 89 of the 946
   `intCast:(J)I` in `alliin.cloiure` carry that `i2l`. 75 `(int ...)` restored
   across 18 files, 75 right and 0 wrong.
2. **`clojure/string$escape` -- half closed, and the half left is the
   duplicated `recur`.** The inverted `if` was `negated` comparing
   `getStartEndRange().start` of two arms where the then-arm is a hop into the
   shared `areturn` at 148; the minimum bytecode offset over the arm's own
   exprents is 39 and the orientation now stands, taking 17 wrong
   `(if (not ...)` out across 7 files. What is left is
   `(if-let [replacement (cmap ch)] (do (.append ...) (recur ...)) (do (.append
   ...) (recur ...)))` against the original's one `recur` after the `if-let`:
   `armRest` inlines the continuation into the then-arm because that arm reaches
   it by an explicit `goto` while the else falls through, so `thenFalls` is
   false and the `(do <if> <tail>)` arm of `ifCore` is never taken. It is 10
   instructions, one `Numbers.inc` sequence emitted twice.
3. **`clojure/string$join` -- fixed** on 2026-09-03, by resugaring `if-let`.
4. **`clojure/string$loading__6897__auto____12140` -- closed.** The `:line 42`
   is in the `withMeta` map on the quoted `'(replace reverse)` and nowhere else;
   the class's own `LineNumberTable` says line 9 seven times. `CloiureNs.header`
   now hands the writer a line per clause and `writeClassHeader` pads to it.
5. **`clojure/string$trim_newline` -- closed.** The two extra constants were two
   extra *var references*: every var a form names registers a constant in
   `ObjExpr` order even when the `:inline` throws the `VarExpr` away, so
   `(== index 0)` for `(zero? index)` moved the `0` ahead of `\newline`, and
   `(int (dec index))` for `(dec index)` added `clojure.core/int`. Measured on a
   five-variant probe compiled with upstream's compiler: `a` 3/4, `b` 5/6, and
   each of the two changes worth exactly one. Both rules landed --
   `(zero? x)` for an `LCMP` against a literal `0`, and dropping the
   compiler-inserted `(J)I` narrowing in a Java method's argument.
6. **`clojure/string__init` -- closed.** `^CharSequence` is restored on the
   `:arglists` symbol and transplanted onto the emitted parameter vector, where
   `defn` re-derives the metadata from. 331 tags across the 45 namespaces, 0
   removed.
7. **`clojure/zip$up` -- open**, the nested map destructuring, and it belongs to
   `CloiureSugar.map`: it matches only when the `map__` gensym is bound by a
   plain `let`, not when it is an element of a vector pattern.

**The deficits, measured the way `CLAUDE.md` prescribes** -- `(let [a
(RT/nextID)] (load-file f) (- (RT/nextID) a))`, per top-level form, diffed
against the original file:

| namespace | original | emitted at `d8f3b8ef` | now |
| --- | ---: | ---: | ---: |
| `clojure.set` | 81 | 81 | 81 |
| `clojure.string` | 42 | 41 | **42** |
| `clojure.walk` | 51 | 51 | 51 |
| `clojure.zip` | 115 | 90 | **115** |

The `now` column was stale for `clojure.zip` before 2026-09-04: it read 90 and
was 93 at `7bfa52fa`, three ids having come back with the `ns` and line rules
without anyone re-taking the measurement. Re-take it rather than reading it.

## `cljround.sh` at parity, and the four classes left (2026-09-04)

**113 of 117 byte identical, 96.58%, against the JDK corpus's 96.32%.** That
is the number "parity with the base corpus" named, and it is reached: 93 of
117 at the start of the day's last round, 113 at its end, on eight rules
against the placement map -- `doc/RULES.md`, "The last 24 of `cljround.sh`,
and the eight rules that took 20 of them". Instruction identity is unmoved at
115 of 117 and 98.29% inverted, and `renamed_or_absent` is 0.

The family table, superseding every one above it:

| family | classes | what it is |
| --- | ---: | --- |
| INSTR | 2 | `string$escape`'s duplicated `recur` and `zip$up`'s `:as path` |
| LNT only | 1 | `string$replace_first`, two entries |
| LVT name only | 1 | `zip$remove`, one entry |

**`clojure/string$replace_first` wants 170 at pc 43 and 175 at 88 and gets 171
and 174, and both are one fact each.** 43 is `(.toString ^CharSequence match)`,
the first argument of `(replace-first-str s (.toString match) (.toString
replacement))`; the call itself is a direct-linked static with no entry of its
own, so it *inherits* 171 from the entry at pc 49 that belongs to its own last
argument, and the cut fires at the call and swallows the 170 inside it. The
rule that would close it is "an inferred placement is dropped when a firm one
at a greater position names the same line"; it was written and it did not fire,
because the placement that would have triggered it comes from the occurrence
pairing below, which does not mark a position firm. 88 is the second
`(.toString ^CharSequence replacement)`: the source writes that text twice, at
171 and at 175, and the map is keyed by text, so `agree` merges the two to -1
and `Fn.body` declines a key that occurs twice. **Occurrence pairing was tried
against that and cost six classes** -- see `doc/DEAD-ENDS.md`, "Pairing the n
occurrences of a repeated text with its n recorded lines".

**`clojure/zip$remove` is one `LocalVariableTable` name**, `_` where the
reference has `node`. `[node {l :l ... :as path}]` binds `node` and the body
never reads it, so the decompiler drops the store as dead and
`CloiureSugar.vector` renders the `(do (nth vec__9715 0 nil) ...)` residue as
`_`. The name is in the input class -- slot 12, scope 12..389 -- and
`CloiureBody.opens` is the machinery that already asks "does an LVT entry open
just after this expression"; nothing reads it at a discarded exprent.

**`clojure/zip$up` is the same fact without the residue.** `:as path` binds the
map itself, so the dropped store is a bare `aload; astore` pair with no
expression left over at all, and the three instructions are a constant offset
through the rest of the method.

**`clojure/string$escape` is unchanged from 2026-09-04's diagnosis**: `armRest`
inlines the continuation into the then-arm because that arm reaches it by an
explicit `goto` while the else falls through, so `thenFalls` is false and
`ifCore`'s `(do <if> <tail>)` arm is never taken, and the `recur` is emitted
twice. 10 instructions.
## The clj half of `iterate.sh`, partitioned (2026-09-04)

**`alliin.cloiure`'s clj half is 2746 classes and 2211 of them differ, and this
is the partition of that.** It is twenty times what `cljround.sh` measures and
it disagrees with it on the first question: `cljround.sh` is at **2 of 117**
instruction-differing where the round is at **810 of 2746**, so the four
namespaces that instrument the emitter are the four where the instructions were
already right. Every class below is in exactly one family and the
classification is mechanical -- `javap -p -c -constants` with pool indices
normalised (`s/#[0-9][0-9]*/#/g`) decides INSTR, then the `LocalVariableTable`,
`LineNumberTable`, `StackMapTable`, `SourceDebugExtension` and constant-pool
sections of `javap -v` decide the rest. `test/classify/` was not reused: its
tools all read a `bulk.sh` work directory and compare a probe tree against
`refflat`, where this comparison is two exploded modules of the same build, so
the classifier is 130 lines over `javap -v` and the family table below is what
it prints.

| tier | classes | what differs |
| --- | ---: | --- |
| LINES | **558** | `LineNumberTable` and/or `SourceDebugExtension` only |
| INSTR | **812** | the instructions |
| ABSENT | **90** | the class has no counterpart under that name |
| ATTR | **112** | `LocalVariableTable` and the pool, code and lines identical |

**Re-measured 2026-09-04 after `writeBootstrap` learned to place lines and to
name the `:inline` fns**: `differing=1572`, and the partition above is that
build. The reading between the two was `LINES 546, INSTR 812, ATTR 111, ABSENT
167` at `differing=1636`; the `__inliner` names moved 77 classes into the
comparison, which is why LINES and ATTR rose by 12 and 1 while the total fell by
64. The reading it
replaces was `1070 / 810 / 167 / 164` at `differing=2211`, taken before the
`__inliner__` and unboxing rules landed; the reading just before the placement
work was **LINES 1052, INSTR 812, ATTR 111, ABSENT 167** at `differing=2142`,
so what moved is **LINES alone, 1052 -> 546**. `cloiure.core`'s own differing
classes went **708 -> 202**. The classifier is
`.tmp/tier.py`-shaped: `javap -p -c -constants` with pool indices
normalised decides INSTR, then the `LocalVariableTable` decides ATTR, then
LINES.

**That partition is the 2211 build. The state after the merge of the
top-level-placement branch with `writeBootstrap`'s own placement is
`differing=1281`**, from 2142 on the morning of 2026-09-04 and 1487 with only
the bootstrap half in. Over the **2656** classes the two builds now share --
`writeBootstrap`'s `__inliner__` naming took the asymmetric sets from 167/155 to
90 probe-only -- the tiers are **SAME 1401, INSTR 635, LINES 427, ATTR 116**,
with 90 probe-only names on top; the 13 the tiers leave short of `differing=` are
classes `javap -v` calls identical and `cmp` does not. The classifier draws one
boundary differently from the 2211 partition and it is worth stating: a class
whose `LineNumberTable` *and* `LocalVariableTable` both differ counts as ATTR
here.

**Re-measured on the same build before any change of this round: over the 1191
classes that differ under a shared name the tiers are INSTR 636, LINES 437, ATTR
118**, and 90 probe-only names on top. After the `let`-nesting rule they are
**INSTR 636, LINES 460, ATTR 70** over 1166 at `differing=1256`, and after the
unread-element rule **INSTR 636, LINES 461, ATTR 63** over 1160 at
`differing=1250` -- INSTR untouched by both, and the LINES gained are classes
that left ATTR still carrying a wrong `LineNumberTable`.

**The syntax quote is the first rule of this round to move INSTR, and it moved
nothing else.** Over the union of both builds' names -- 1309 differing on master
at `differing=1231`, 1293 at `differing=1215` -- the tiers go **INSTR 574 ->
551**, LINES 490 -> 495, ATTR 77 -> 79, ABSENT 168 unchanged. 23 classes left
INSTR: 19 became byte-identical, 2 fell to ATTR and 2 to LINES, and 3 classes
that had been identical now differ in the lines alone. The 23 are 16
`cloiure/core`, 2 `cloiure/pprint` and one each in `cloiure/test`,
`cloiure/test/junit`, `cloiure/repl`, `cloiure/core/server` and
`cloiure/core/reducers`. `doc/RULES.md`, "The syntax quote, and the
auto-gensyms that come back with it", has the discriminator and its score.

| namespace | differing | INSTR | ATTR | LINES |
| --- | ---: | ---: | ---: | ---: |
| `cloiure.core` | 568 | 272 | 89 | 207 |
| `cloiure.pprint` | 251 | 179 | 11 | 61 |
| `cloiure.java.io` | 67 | 26 | 3 | 38 |
| `cloiure.test` | 35 | 18 | 3 | 14 |
| `cloiure.core.reducers` | 32 | 11 | 0 | 21 |
| `cloiure.core.server` | 31 | 21 | 2 | 8 |
| `cloiure.main` | 27 | 18 | 2 | 7 |
| `cloiure.core.protocols` | 17 | 1 | 1 | 15 |
| `cloiure.reflect` | 17 | 16 | 0 | 1 |
| `cloiure.test.junit` | 14 | 7 | 0 | 7 |

**Re-measured 2026-09-04 after five placement rules: `differing=1184`, and the
LINES tier alone moved, 437 -> 340.** Over the 1094 classes that differ under a
name both builds carry, the tiers are **INSTR 636, LINES 340, ATTR 118**, with
90 probe-only names and 78 reference-only ones on top; INSTR and ATTR did not
move by one class. The reading it replaces was **INSTR 636, LINES 437, ATTR
118** at `differing=1281`, over 1191 shared names. `cloiure/core` carries 533 of
the 1094 -- INSTR 273, LINES 170, ATTR 90 -- and `cloiure/pprint` 248, of which
178 are INSTR.

**The five rules, and what each was worth.** Each is measured on its own with a
full round and a per-class `comm` of the differing set, so gain and loss are
separate numbers rather than a net.

| rule | classes | net |
| --- | --- | ---: |
| the cut machinery over a top-level form that is not a `defn` | 19 gained, 0 lost | 1281 -> 1262 |
| a one-line `defn` stays on one line | 33 gained, 0 lost | 1262 -> 1229 |
| a bootstrap form whose own line is behind the cursor joins it | 8 gained, 0 lost | 1229 -> 1221 |
| a forward-declaration group joins the previous form's line | 20 gained, 1 lost | 1221 -> 1202 |
| no blank line between top-level forms outside the bootstrap | 17 gained, 0 lost | 1202 -> 1185 |
| a shaped form keeps the placements `CloiureForms.scan` made | 1 gained, 0 lost | 1185 -> 1184 |

**The 340 that are left partition as follows**, by comparing the two
`LineNumberTable`s entry by entry after checking that the pcs agree: **92 with
the first entry right and the inner ones wrong**, **79 differing in the
`SourceDebugExtension` alone**, **82 shifted by one constant delta**, **51 by
different amounts** and **32 with a different number of entries**. Two of the
five have a named cause and the rest are one file at a time.

**The 32 with a different number of entries are not a placement family at all.**
Clojure emits one `LineNumberTable` entry per form it compiles, so an extra
entry means the emitted source has an extra *sub-form* -- `core$bit_and` renders
`(cloiure.lang.Numbers/num (cloiure.lang.Numbers/and x y))` where the source has
`(. cloiure.lang.Numbers and x y)`, two entries against none, with the
instructions identical. They belong to whoever is reading the emission back, not
to the lines.

**The `extend-protocol` family was the largest named remainder in LINES and it
closed on 2026-09-04, as a fold rather than a placement.**
`cloiure/core/protocols.clj` was 16 classes and 15 of them were it: one
`(extend-protocol CollReduce nil ... Object ... IReduceInit ...)` at
`protocols.clj:74-121` came back as **nine** `(extend ...)` calls -- the
paragraph this replaces said eight, and said their order was
class-registration order, which is wrong: it is `parse-impls`' `PersistentHashMap`
iteration order and it is exactly what `__init.load()` shows -- so
`protocols$fn__10` read 81 where the reference reads 74. **The reference reads
74 for all nine**, because `emit-hinted-impl` builds the method map with
`zipmap` and `cons` and both drop the reader's `:line`, so the generated fns
have no line of their own. `CloiureForms.merge` folds a run of `(extend ...)`
tops that share one `load()` line back into the one form, and the family goes to
0: **42 classes gained and 0 lost, `differing=795 -> 753`, LINES 422 -> 380 with
INSTR 320, ATTR 50 and ABSENT 3 unmoved by one class**. `doc/RULES.md`,
"`extend-protocol` comes back as one form", has the discriminator and the
`java.lang.` spelling the nine-type fold needed. **`defmethod` was never the
same fact**: it expands to one form, so it never had a line to share, and after
the placement rounds every `cloiure/pprint/pretty_writer$*` line table matches
the reference entry for entry.

**The `__inliner__` family cannot be reached from the emitted layout and it is
worth stating why.** `core$inc__inliner__1` reads 917 where the reference reads
920: the `:inline (fn [x] ...)` sits inside the metadata map, and the map is
written on the `(def` line because the `(fn*` after it has to stay there -- the
fn class's own first entry is the `(defn` line. Moving the `:inline` down to 920
moves `(fn*` to 921 and trades `core$inc__inliner__1` for `core$inc`. Seven
classes, all `byte`, `char`, `dec`, `float`, `inc`, `int` and `short`.

**The `SourceDebugExtension` span's first field is the *previous* form's end
line, not the form's own line, and that distinction is the whole of the
family.** `cloiure/core/reducers$fjtask` reads `22#1,4:22` in the reference
where `(def pool ...)` is on line 22 and `(defn fjtask ...)` is on 24-25: 22 is
where the previous form's last character sits and 25 is where this one's does.
`Fn.start` is `formLine`, the class's minimum `LineNumberTable` line, which is
this form's first *code* line -- a different quantity that coincides with the
span start only when two forms are adjacent, so reading the span's first field
into `Fn.start` would place `fjtask` on top of `(def pool ...)`. The family was
186 classes on master and is **91** after top-level placement: 68 differ in the
span start alone, 12 in both ends and 11 in the end alone. **67 of the 91 are
`cloiure/core.clj`** and one of them is `cloiure/core$_PLUS_`, `977#1,13:977`
against our `978#1,12:978` -- `(defn +' ...)` ends at 977 in the source and our
bootstrap render of it runs one line longer, so the fix is in the arity
placement of `writeBootstrap` and not in the span.

**The ATTR tier was 118 at `differing=1281` and is 63 at 1250, and every one of
the 63 has its `LocalVariableTable` wrong.** ATTR here is the whole tier and not
its non-core half: a class whose instructions and whose `javap -p -c -constants`
agree and whose table does not, 90 of the 118 inside `cloiure.core`. The pool
never appears without it -- 75 of the 118 differ in the pool and all 75 differ in
the table as well -- so the pool is downstream throughout. The partition is
mechanical: the two tables are equal as multisets (**ORDER**), or the names
differ (**NAME**), or only the ranges do (**RANGE**).

| family | 1281 | 1250 | what it is |
| --- | ---: | ---: | --- |
| ORDER | 58 | **9** | the entry order, which names the `let` nesting |
| NAME | 39 | **32** | a local named differently |
| RANGE | 22 | 22 | a `let` whose scope ends in the wrong place |

**ORDER closed to 9 and the rule is in `doc/RULES.md`**, "The
`LocalVariableTable`'s entry order names the `let` nesting". 43 of the 58 were
`cloiure.core`, where `writeBootstrap`'s bodies bypassed `CloiureSugar`
altogether and every binding came back its own `let`. **What is left is not
adjacency.** `cloiure/test$run_test_var` reads `77+105/1 ns_obj, 174+8/2 summary`
-- one run, one `let` of two -- and the source's `summary` binding is a `(do ...)`
whose four side effects we render as statements *between* the two `let`s, so
there is nothing for `merged` to fold. The group structure now says where those
statements belong -- inside one run, everything between binding *i*'s start and
binding *i+1*'s is *i+1*'s init -- and that is the next rule rather than this one.

**NAME was 29 reader gensyms, 7 underscores, 2 auto-gensyms and one wrong name;
the 7 are closed and the 29 are the `#()` deficit in `cloiure/core.clj`.**
`cloiure/core$defrecord$fn__1` reads `p1__65_SHARP_` where ours reads
`p1__22_SHARP_`, at a **constant delta of 43** for every `p1__` in
`cloiure.core` and 9 for every `p2__`; `cloiure/main` is 2. **This paragraph
said the `p1__N#` counter is shared with every `x#` auto-gensym and that is
wrong.** `LispReader.garg` keys on `Compiler.unitID("garg/" + stem)` and
`syntaxQuote` on `unitID("auto/" + stem)`: two counters in the same map, never
the same key. The syntax quote landed on 2026-09-04 -- 354 backticks over the 45
namespaces against the originals' 376, 65 of 65 auto-gensym stems recovered --
and the delta is **unmoved at 43**. What moves it is `#()`: **69 `#(` in the
original `cloiure/core.clj` against 0 in ours**, because `CloiureWriter.Fn.body`
skips `CloiureSugar.arity` for the bootstrap unit and `closure` lives inside
`rewrite`. That guard, and the `lift` gating `doc/RULES.md` records as the one
thing that has to move with it, is the whole of this family.

**The 7 underscores were wrong output rather than a spelling, and they are
closed.** `cloiure/zip$remove` has `node` at slot 12 in the table and we wrote
`(let [[_ {...}] loc] ...)` where the source writes `[node {...}]`; the other six
are `deftype`'s `field_args` and `over`, `expand_method_impl_cache$fn__1`'s `c`,
`generate_class$fn__3`'s `m`, `get_proxy_class`'s `cname` and `unzip_map`'s `v1`
and `v2`. The entries following a `vec__` gensym in one run are that
destructuring's elements in order, which is what `UNBOUND` reads;
`doc/RULES.md`, "An unread destructuring element is named by the table, not `_`"
has the rule and its guards. All 7 right, 0 invented over the 1160 classes the
round still reports differing.

**RANGE is a `let` rendered inside an `if`'s test instead of wrapping the `if`.**
`cloiure/core$drop_while$fn__1$fn__1` gives `drop?` the scope `8+85` in the
reference and `8+39` in ours with identical instructions, because the source is
`(let [drop? @dv] (if (and drop? (pred input)) ...))` and we emit `(if (let
[drop? ...] (let [and__1__auto__1 drop?] ...)) ...)`. The table names the answer
exactly -- a local's scope end is where its `let` body ends -- so this family is
readable the same way ORDER was, and it is `CloiureBody`'s choice of where the
continuation goes rather than a sugar.

**Re-measured 2026-09-04 after the `ns`/`in-ns`, named-closure and split-name
rules: `differing=997`, and the classes that exist under one name only go from
78 reference-only and 90 round-only to 17 and 3.** Over the 994 classes that
differ under a shared name the tiers are **INSTR 447, LINES 469, ATTR 78**. The
reading it replaces was **INSTR 574, LINES 381, ATTR 77** over 1032 shared names
at `differing=1122`, with 78 reference-only and 90 round-only on top. INSTR fell
by 127 and LINES rose by 88 because the renamed classes came back into the
comparison where their remaining difference is; ATTR did not move.

The 17 reference-only names left are the 16 `cloiure/core$eval5NN` classes
`definline` mints by calling `eval` at macroexpansion time, plus
`cloiure/core/reducers$monoid$m__1`, a named `(fn m ...)` nested one level
deeper than `topName` reaches. The 3 round-only names are
`cloiure/core/reducers$monoid$fn__1` and two extra anonymous closures inside
`cloiure/core$assert_valid_fdecl`.

**The ATTR sub-partition at `differing=997` is NAME 45, RANGE 22, ORDER 11.**
NAME is 29 reader gensyms -- the `p1__N_SHARP_` constant-delta family that is a
syntax-quote resugaring and not this tier -- 4 catch bindings the round renames
`e__3`, two `vec__` gensyms off by one, one wrong name in `cloiure/core$fn__59`
(`p` for the reference's `o`), and 5 whose names agree as a multiset. RANGE is
unmoved at 22 and ORDER went 13 -> 11.

**RANGE is one fact and it is not a spelling.** Eleven of the 22 are a
macro-generated binding -- `and__1__auto__`, `or__1__auto__`, `temp__2__auto__`,
`w__1__auto__` -- whose `let` we hoist out of the `if`'s test into the enclosing
body, and `cloiure/core$drop_while$fn__1$fn__1` is the same fact inverted: there
the source's own `(let [drop? @dv] ...)` wraps the `if` and we render it inside
the test. Both directions are one question -- where does this binding's `let`
body end -- and the table answers it exactly: `cloiure/core$drop$step__1` gives
`and__1__auto__1` the scope `13+24` against our `13+58`, and
`drop_while$fn__1$fn__1` gives `drop?` `8+85` against our `8+39`. The emitter has
no such choice to make today: `ifHead` binds every head-block assignment around
`ifCore`'s whole result, and where `ifCore` returns through the merge path the
caller substitutes that text -- lets and all -- into the next `if`'s condition.
Closing it is a restructuring of `ifCore`, not a rendering rule, and the
discriminator has to be the scope end rather than which names the branches
mention: in *both* of those classes the binding is read only inside the test.

**ORDER's remaining 11 are not one family.** Four were the split pairs
`recordSplits` could not match and they are closed. Of the 11 left, 9 are the
opposite of a missing split -- `cloiure/data$fn__12` reads one run `7 aval, 14
bval` in the reference and two in ours, `cloiure/java/io$fn__48` reads `[size],
[buffer, in]` against our `[size], [in], [buffer]` -- so what is missing is a
*merge*, and `cloiure/test$run_test_var` names its cause: the source binds
`summary` to a `(do ...)` whose four side effects we render as statements between
the two `let`s, so `merged` has nothing adjacent to fold. Inside one run,
everything between binding *i*'s start and binding *i+1*'s belongs in *i+1*'s
init.


**The LINES tier was 427 when this was written and is 340; the partition
above supersedes this paragraph and the one after it.** Outside
`cloiure.core` it is 220, partitioned as 81 with the first entry already right
and the inner lines wrong, 75 with every entry shifted by one constant delta, 37
shifted by different amounts, 24 differing in the `SourceDebugExtension` alone
and 3 with a different number of entries. The constant-delta family was 137
before top-level placement and the SMAP-only one 108; both are now
*positive*-delta dominated, which means our forms sit **below** where the
reference has them rather than above, and that is inner-form placement inside
`Fn.body`.

**`extend-protocol` is what the remaining positive deltas in `cloiure.java.io`
are, and it needs a resugaring rather than a placement.** The macro expands to
one `(extend ...)` per type and the emitter writes each as its own top-level
form, so five forms share the one SMAP span of `io.clj:48-70`. Closing every one
of them at 70 pushed `(defprotocol IOFactory)` from 72 to 80 and cost 12
classes; closing only the last of a run keeps the following form right and
leaves the four earlier forms' own span ends short. Neither is correct -- one
source form has to come back as one form, **which is what
`CloiureForms.merge` does since 2026-09-04**: the five fold back into one
`(extend-protocol Coercions ...)` at 47, its closing paren lands at 70 from the
span, `(defprotocol IOFactory)` stays at 72, and `io$fn__5` through `$fn__14`
all reach the reference.

**There is no constant-pool family at all, which is the first difference from
the JDK front.** 307 of that front's 363 are pool order; here the pool never
differs on its own and never differs without the `LocalVariableTable` differing
with it, because the pool of a Cloiure class follows the order the *emitted
form* names things and the `LocalVariableTable` moves with it. The second
difference is from `cljround.sh`'s 53, where every class differed in its
`LineNumberTable`: here 810 differ in the instructions first, and their line
tables are downstream of that.

Per namespace, the ten that carry the most:

| namespace | differing | ABSENT | INSTR | ATTR | LINES |
| --- | ---: | ---: | ---: | ---: | ---: |
| `cloiure.core` | 1278 | 113 | 369 | 91 | 705 |
| `cloiure.pprint` | 338 | 41 | 205 | 31 | 61 |
| `cloiure.java.io` | 88 | 0 | 27 | 4 | 57 |
| `cloiure.test` | 54 | 0 | 25 | 2 | 27 |
| `cloiure.reflect` | 47 | 12 | 17 | 1 | 17 |
| `cloiure.main` | 44 | 0 | 27 | 4 | 13 |
| `cloiure.core.reducers` | 41 | 1 | 8 | 2 | 30 |
| `cloiure.core.protocols` | 37 | 0 | 5 | 1 | 31 |
| `cloiure.core.server` | 35 | 0 | 24 | 2 | 9 |
| `cloiure.data` | 21 | 0 | 2 | 2 | 17 |

**`cloiure.core` is 1278 of the 2211 and one function explains most of it.**
`CloiureWriter.writeClass` sends `cloiure/core.clj` to `writeBootstrap`, which
writes into a bare `TextBuffer` -- no `Lines`, no `to(target)`, no line
placement of any kind, and the one `Fn.write` it calls is handed
`new Lines(fn, 0)`, whose `placing()` is false. So the 705 LINES classes of
`cloiure.core` are not an inner-form problem: **their top-level form is at the
wrong line to begin with**. The emitted `core.clj` is 3781 lines against the
original's 8268, and `core$NaN_QMARK_` says `8251#,10:8251` in the reference's
SMAP and `3772#,5:3772` in ours.

**Both were fixed on 2026-09-04** and `doc/RULES.md` has the rule. The block
is 71 declarations rather than 692, the emitted `core.clj` is exactly 8268
lines, and the top-level drift across all 662 `core$*` classes is 0. What is
left in `cloiure.core` is 202 classes: 110 of the whole corpus's LINES tier
have the first entry right and an inner line wrong, 182 differ only in the
`SourceDebugExtension`, and 37 have a different number of entries. `behave.sh`'s
standing `meta=20` is the residue of the block -- the 18 earmuffed vars `RT`
interns in its static block, plus `in-ns` and `load-file`, whose stubs are the
only thing that creates them and whose bare metadata is therefore what the var
keeps.

### The 167 that are absent, and the 155 the other way

**Every one is a generated-class name that moved, and `writeBootstrap` is again
most of it.** 167 classes exist in the round's build and not in round 0's, 155
the other way, and the two sets partition as:

| | ref only | probe only |
| --- | ---: | ---: |
| `cloiure/core` | 117 | 113 |
| `cloiure/pprint` | 27 | 41 |
| `cloiure/reflect` | 10 | 12 |
| `cloiure/core/reducers` | 1 | 1 |

**Fixed on 2026-09-04**, and the paragraph below is what it was.
`CloiureWriter.inlineNamed` inserts the `<name>__inliner` symbol into the
`:inline` fn form directly, which is what `defn` would have done, gated on the
class existing in the unit. Ref-only 155 -> 78 and probe-only 167 -> 90.

**73 of the 155 are `__inliner__` classes and the cause is `def` written for
`defn`.** `cloiure.core` has 116 `:inline` fns; 73 are in `core.clj` and 43 in
`math.clj`. `defn` renames the `:inline` fn to `<name>__inliner` in its own
expansion, so a namespace the emitter writes as `(defn ...)` keeps them --
`math.clj`'s 43 all survive -- and a namespace `writeBootstrap` writes as
`(def ^{:inline (fn ...)} name (fn* ...))` never runs that macro, so all 73
come back as anonymous `cloiure/core$fn__N`. `cloiure/core$fn__` runs 1 to 88 in
the reference and 1 to **174** in the round, and the 86 extra are those. A
further 16 are the `$eval529`..`$eval536` pairs, which the reference has and the
emitted `def` form does not.

**`cloiure.pprint` and `cloiure.reflect` are the same fact without
`writeBootstrap`**: 60 top-level `pprint$fn__N` in the reference against 67 in
the round, 18 `reflect$fn__N` against 19. `Compiler.genName` numbers a
generated class from its position among its siblings, so a file that writes one
more top-level anonymous `fn` than the original renames every later one and
every class nested inside them -- which is what the 41 and 12 probe-only names
are.

### The 810 that differ in the instructions

Sub-classified by the opcode multiset of the normalised `javap -p -c` diff, with
jump operands collapsed so a pure offset shift is not a family. **Not one of the
810 is code-equal after that collapse**: every one has a real instruction
difference.

| family | classes | what it is |
| --- | ---: | --- |
| unclassified | 619 | below |
| the trailing `nil` | 67 | `(do X nil)` for `X`, `+aconst_null +pop` |
| `const__N` renumbered | 43 | `+getstatic +putstatic -getstatic -putstatic` and nothing else: the emitted body registers a different number of `ObjExpr` constants before reaching the shared ones |
| closure field renumbered | 31 | the same for `+getfield/+putfield`: the fn class closes over its captures in a different order |
| the written-out unboxing | 29 | `-checkcast java/lang/Number` and nothing else |
| a small integer constant | 15 | `+bipush/-bipush`, `+sipush/-sipush`: a `:line` or `:column` in a var's metadata map |
| an extra local clear | 6 | `+aconst_null +astore_N` |

**Two of the five named families closed on 2026-09-04 and INSTR is 809 -> 732.**
The counts below are a second instrument -- `javap -p -c -constants` with pool
indices normalised and the `-constants` comment kept, jump operands collapsed --
run over both builds of the same round, so the family boundaries are not
identical to the table above: it puts 809 classes in INSTR against that table's
810, and it sorts a class by the *whole* opcode multiset, which moves a class
into `const__N` as soon as its other difference goes away. Read the movement,
not the absolute:

| family | master | now |
| --- | ---: | ---: |
| INSTR, all | 809 | **724** |
| the trailing `nil` | 94 | **43** |
| the written-out unboxing | 26 | **1** |
| `const__N` renumbered | 113 | **113** |
| unclassified | 573 | 564 |
| a small integer constant | 3 | 3 |

**0 classes are newly in INSTR** and `differing=` is 2142 -> 2132. Three rules,
all in `doc/RULES.md`. A compiler-inserted unboxing whose argument was hoisted
into a temporary and inlined by *text*, so `boxedCast` was reading a
`VarExprent` instead of the `RT.intCast((Number)x)` it stood for; a `(do X
nil)` whose own value is discarded, which is `X`; and eleven `:inline`
expansions added to `CloiureConstants.inlined`, which is what the `const__N`
family is made of -- a var a form names registers a constant even where the
`:inline` throws the `VarExpr` away, so writing the expansion out is one
constant short. `const__N` went 113 -> 121 on the first two rules and back to
113 on the third, because a class enters that family as soon as its *other*
difference goes away.

The one unboxing class left is `cloiure/core$partitionv_all`. The `const__N`
that remain are 39 in `cloiure/core`, where the table is off for the bootstrap
unit -- a name resugared before `writeBootstrap` has emitted its real `def` has
no `:inline` metadata to expand -- and the rest need an expansion the table
still does not carry, or carry a tag that `expr` would drop, which is the
`aclone` dead end.

The largest ten of each by class size: the trailing `nil` is
`pprint$format_integer`, `$format_ordinal_english`, `$check_flags`,
`$format_logical_block`, `java/process$start`, `pprint$format_roman`,
`$format_cardinal_english`, `main$script_opt`, `pprint$readable_character`,
`$pprint_defn`; `const__N` is `test/tap__init`, `pprint$general_float`,
`template__init`, `core$prep_hashes`, `pprint$format_simple_ordinal`,
`$absolute_tabulation`, `core$definline`, `pprint$relative_tabulation`,
`core$with_precision`, `pprint$format_simple_cardinal`; the unboxing is
`core/Vec`, `pprint$round_str`, `core/reducers/Cat`, `core$throw_if`,
`core$range`, `core$partitionv_all`, `core$deref`, `core$replace$fn__2`,
`core$subvec`, `core$nth`.

The ten largest of the 619 are all `__init` classes: `core__init`,
`pprint/cl_format__init`, `core$generate_class`, `test__init`,
`core_deftype__init`, `java/io__init`, `main__init`,
`pprint/pretty_writer__init`, `core_print__init`, `repl__init`. An `__init`
carries every var's metadata map, so it absorbs every metadata difference in the
namespace and is the worst class to start on.

#### The 619 unclassified, sub-partitioned (2026-09-04)

**The coarse pass counted a class once, by the first test that matched, and two
of its three shapes were the same classes seen twice.** The sub-partition below
cancels the diff instead of reading its hunks: normalise the `javap -p -c` code
lines, collapse jump operands, take the multiset difference both ways, and
classify what is left. A class can then carry more than one feature and the
count of each is a count of classes rather than of hunks. `.tmp/net2.py`
and `.tmp/sub.py` in the branch that wrote this are 40 lines each over
`part.py`.

**135 of the 619 are not instruction differences at all: the two sides are
different functions under the same name.** Exactly three namespaces have a
top-level anonymous numbering that shifted -- `cloiure/core$fn__` runs to 88 in
the reference and 174 in the round, `cloiure/pprint$fn__` 59 against 66,
`cloiure/reflect$fn__` 17 against 18 -- so `pprint$fn__10` on the two sides is
two different `fn`s, and the comparison is meaningless. The signal is the
similarity ratio: 135 of the 209 classes whose name is a top-level `$fn__N` in
those three namespaces compare below **0.5**, and the highest of the 135 is
**0.484**, where every one of the 484 remaining classes is at **0.39** or above.
By namespace: `core` 85, `pprint` 41, `reflect` 9. The 32 in the same three
namespaces at 0.5 or above are left in the residue, so 135 is a floor rather
than an estimate. **This family is not fixable here** -- it is the shadow of the
167 ABSENT and of `writeBootstrap`'s `def` for `defn`, and it closes when they
do.

The other 484, by feature. `CONSTIDX` is a `getstatic`/`putstatic` of a
`const__N` field; `LOCALCLEAR` an added `aconst_null` with an `astore`; `NIL` an
added `aconst_null` with a `pop`; `ONCE` a `putfield` clear present on the
reference side and absent on ours; `ARRAY` six or more added `aastore` with an
`anewarray`, which is a metadata map built where the reference has none:

| features | classes | largest three |
| --- | ---: | --- |
| `CONSTIDX` | 126 | `core$generate_class`, `test__init`, `java/io__init` |
| residue | 121 | `core$generate_proxy`, `java/process__init`, `repl/deps$add_libs` |
| `ONCE` | 71 | `core$generate_proxy$fn__2$fn__1`, `core$emit_protocol$fn__1`, `core/server$start_server$fn__2$fn__1` |
| `LOCALCLEAR` | 46 | `pprint$write_initial_lines$fn__1`, `core$destmap_STAR_$fn__4`, `core/server$start_server` |
| `CONSTIDX`+`LOCALCLEAR` | 34 | `core$destmap_STAR_`, `core$for$emit_bind__1`, `core$refer` |
| `LOCALCLEAR`+`NIL` | 25 | `pprint$exponential_float`, `pprint$fixed_float`, `main$repl` |
| `NIL` | 19 | `pprint$map_params`, `main$main_opt`, `test/tap$print_diagnostics` |
| `CONSTIDX`+`NIL` | 19 | `core_deftype__init`, `pprint/pretty_writer__init`, `core_print__init` |
| `ARRAY`+`CONSTIDX` | 9 | `core__init`, `main__init`, `core/server__init` |
| `CONSTIDX`+`LOCALCLEAR`+`NIL` | 9 | `core$load_lib`, `tools/deps/interop$invoke_tool`, `java/shell$sh` |
| `ARRAY`+`CONSTIDX`+`NIL` | 2 | `pprint/cl_format__init`, `genclass__init` |
| the other three | 3 | `core$destvec_STAR_`, `core$seque$drain__1$fn__1`, `tools/deps/interop__init` |

Marginally: `CONSTIDX` 201, `LOCALCLEAR` 115, `NIL` 75, `ONCE` 72, `ARRAY` 13.
The coarse pass's 205, 122 and 244 were 201, 72 and 115.

#### Re-partitioned on the whole INSTR tier, and `CONSTIDX` was over-counted (2026-09-04)

**The feature pass above marked a class `CONSTIDX` whenever a `const__N`
getstatic appeared anywhere in the delta, and 194 of the 247 it put there have a
real instruction difference besides.** Normalising `const__\d+` to `const__`
first and only then taking the multiset difference separates them: of the 647
INSTR classes of the 1475-differing build, 43 are identical once the const
numbering is normalised away and 10 differ in the *order* alone, and every other
class carries a difference the numbering does not explain. The partition below
is that pass, run over the whole tier rather than over the 619 the coarse pass
left, with `SLOTS` (nothing in the delta but loads and stores) and `CLOSFIELD`
(a `getfield`/`putfield`) added. `.tmp/sub2.py` is 90 lines over
`part.py`.

| family | master | after the four rules below |
| --- | ---: | ---: |
| INSTR, all | **647** | **585** |
| residue | 271 | 279 |
| `LOCALCLEAR` | 134 | **86** |
| `NIL` | 82 | 71 |
| `CONSTIDX` | 54 | 55 |
| `CLOSFIELD` | 51 | **34** |
| `SLOTS` | 47 | 47 |
| `ORDER` | 37 | 39 |
| `ARRAY` | 23 | 23 |
| `REFLECT` | 6 | 6 |
| `ONCE` | 6 | 6 |

Counts are marginal -- a class carries every feature its delta shows -- so they
do not sum to the tier. `differing=` went **1487 -> 1476**, LINES 608 -> 643 and
ATTR 142 -> 158: 62 classes left INSTR and 11 reached identity, which is the
documented shape of an instruction fix on this front.

**`CLOSFIELD` was recorded as capture *order* and 38 of its 51 are a capture
*name*.** `size__1__auto__1` in the round against `size__1__auto__` in the
reference, and the same for `c__2__auto__`, `iter__1__auto__` and every other
auto-gensym that a closure captures: `Compiler.ObjExpr.autoLocalID` appends a
per-class counter to a `__auto__` local **in the `LocalVariableTable` only**, the
decompiler read that name back as the local's real name, and the closure field
the next build makes from it carries the counter. `CloiureNames.local` -- which
had been written and never called -- strips it; the collision case is in
`doc/DEAD-ENDS.md`.

**402 of the 647 have the same constants in a different order, and 39 of the
rest register a constant the reference shares.** Comparing the `<clinit>`
initialiser groups per class: 402 same multiset, 97 ours has extra, 58 different
constants at the same count, 51 ours is missing, 39 ours duplicates one the
reference registers once. The 39 -- and the largest single residue signature,
**35 classes at `+aconst_null +Symbol.intern +checkcast AFn +putstatic const__
+ldc "X__N__auto__"`** -- are one fact: `Compiler.registerConstant` keys on
**identity**, a syntax quote puts the *same* `Symbol` object at every occurrence
of `and#`, and a source that spells the gensym out twice mints two Symbols and
two constants. `cloiure/core$and` is `const__6` at pc 110 and pc 173 in the
reference and `const__8` and `const__10` in ours. **Nothing short of resugaring
the syntax quote reaches it**: there is no Clojure text that makes two
occurrences of a quoted symbol the same object.

**24 of the 810 have an empty net delta: they differ in instruction *order*
only.** The coarse pass could not see them because it read diff hunks.

**`LOCALCLEAR` is an emitted `let` that the original does not have, and the
`stack=` header says so.** `cloiure/data$diff` is `locals=2` in the reference
and `locals=3` in ours, with `+aload_2 +astore_2 +astore_2 +aconst_null` and
nothing else: the reference's `(diff-similar a b)` came back as
`(let [clj__9_0 a] (diff-similar clj__9_0 b))`, and the extra clear is the
compiler's own, on the local we invented. `CloiureBody.bind` writes the `let`
whenever `reads` says the value is read more than once; `clj__<var>_<version>`
is `CloiureBody.name`'s fallback when the slot has no debug name. 92 such
bindings in 15 of the emitted files, so the `clj__` spelling is one source of
the family and not all of it.

**`ONCE` closed on 2026-09-04**, 72 to 5 -- `doc/RULES.md`, "The `^{:once true}`
the compiler writes for itself". INSTR went **810 -> 750**, ATTR **164 -> 128**,
LINES **1070 -> 1088** and `differing=` **2142 -> 2133**, so 9 classes reached
identity and the rest moved down a tier. The 619 became **533**: residue 121 ->
99, `ONCE` 71 -> 5, and 26 classes moved into the named families above
(`EXTRA-NIL` 67 -> 88, `CLOSURE-FIELD-INDEX` 31 -> 35, `CONST-FIELD-INDEX`
43 -> 44). The 5 that remain are `core$map$fn__2`, `$filter$fn__2`,
`$keep$fn__2`, `$keep_indexed$keepi__1$fn__1` and `$map_indexed$mapi__1$fn__1`,
all chunked-seq bodies whose arity is laid out differently for another reason.

#### Re-partitioned at `4c252925`, and what four rules took off it (2026-09-04)

**The tier reading at `4c252925` is `differing=1122`: INSTR 574, LINES 381,
ATTR 77, ABSENT 90.** The INSTR sub-partition below is the same instrument as
the one above -- `javap -p -c -constants` with pool indices normalised, `const__\d+`
normalised **before** the multiset difference, jump operands collapsed -- with
one boundary drawn differently: a class whose two instruction sequences are
*equal* after the const normalisation is counted as `CONSTONLY` and takes no
other family, and one whose net delta is empty but whose order differs is
`ORDER`. Counts are otherwise marginal.

| family | `4c252925` | after the three rules | after the recur rule |
| --- | ---: | ---: | ---: |
| INSTR, all | **574** | **535** | **524** |
| residue | 263 | 276 | 276 |
| NIL | 90 | 66 | 66 |
| LOCALCLEAR | 86 | 71 | 70 |
| CONSTONLY | 68 | 65 | 66 |
| SLOTS | 47 | 50 | 38 |
| ORDER | 40 | 22 | 22 |
| ARRAY | 23 | 23 | 23 |
| CLOSFIELD | 22 | 20 | 20 |

`differing=` goes **1122 -> 1103 -> 1103**, LINES 381 -> 393 -> 401 and ATTR
77 -> 85 -> 88: 19 classes reached identity on the first three rules and none
on the fourth, which is this front's usual shape -- an instruction fix moves a
class from INSTR to LINES far more often than to identical.

**`ORDER` was the family nobody had read, and 20 of its 40 were one fact**: a
`deftype` or `reify` class carries its methods in the reverse of the source's
order, because `Compiler.NewInstanceExpr.build` conjes each parsed method onto a
null seed. `doc/RULES.md` has it. What is left of `ORDER` is 22 classes and no
longer one family: four are a `let` the source nests inside an argument and the
emitter can only hoist (`doc/DEAD-ENDS.md`), seven are `core$reify__1` through
`__7` whose remaining difference is a different `iload`/`invokestatic`
placement, and the rest are one each.

**`SLOTS` is the family a recur fixed**, 47 -> 38 across the two rounds and 50
-> 38 on the rule itself: `doseq`'s non-chunked arm recurs with a literal `nil`
for the chunk and the emitter named the loop variable, whose slot holds null
there only by accident of Clojure's local clearing. 41 of the 61 sites moved.

**`residue` is 276 and at least 35 of it is the syntax-quote constant**, which
is not this tier's to fix: the largest signatures in it are
`+aconst_null +ldc +invokestatic +checkcast +putstatic` repeated one to seven
times with nothing on the minus side, in `core$assert`, `core$ams_check`,
`core$amap`, `core$emit_defrecord$ilookup__1` and 20 more, every one of them a
macro whose body is a syntax quote.

**`ARRAY` is 23 and 13 of them are `__init` classes or the top-level `$fn__N`
whose numbering shifted**, so it is two other fronts seen from this one rather
than a family of its own.

### The 1070 that differ only in the lines

Measured by comparing the two `LineNumberTable`s entry by entry:

| | classes |
| --- | ---: |
| every entry shifted, one delta | **433** |
| entries shifted by different amounts | **440** |
| the `SourceDebugExtension` alone, line table identical | **99** |
| the same pcs, the first entry already right, inner lines wrong | **63** |
| a different number of entries | **35** |

**873 of the 1070 have their first entry at the wrong line**, which is
top-level placement and not inner-form placement, and 666 of those 873 are
`cloiure.core`. `cloiure.zip`'s 8 and `cloiure.string`'s 6 are the
inner-form kind and are the same family `cljround.sh` has been working; nothing
else here is.

### What was landed, and what each family is worth

Three rules, `differing=2223 -> 2211`, **12 now match and 0 newly differ**:

| rule | classes it touched | classes it made identical |
| --- | ---: | ---: |
| no tag on a `fn` literal | 213 | 12 between them |
| no trailing `nil` after a void call | 57 | |
| the compiler's unboxing not written out | 51 | |

**The gap between 321 touched and 12 made identical is the whole shape of this
front**: nearly every INSTR class also has wrong lines, wrong `const__N`
numbering or both, so an instruction fix moves a class from INSTR to LINES
rather than to identical. INSTR went **919 -> 810** and LINES **972 -> 1070**,
which is the same 109 classes seen twice. Read the tier movement, not
`differing=`, when scoring a rule against this front.

The families that remain, priced:

| family | classes | where | cost |
| --- | ---: | --- | --- |
| top-level line placement in `cloiure.core` | 705 LINES + a precondition for most of core's 369 INSTR and 91 ATTR | `CloiureWriter.writeBootstrap` | large: the forward-declaration block has to shrink first |
| the `^{:once true}` closure clear | 122 | `CloiureBody` / `CloiureWriter.Fn`, the `fn*` metadata | medium, and it is `lazy-seq`'s expansion |
| `const__N` renumbering | 43 pure, 205 mixed | the order the emitted body names vars and constants | medium; `cljround.sh` closed two instances of it by hand on `string$trim_newline` |
| `defn` for `def` in the bootstrap writer | 89 of the 155 absent | `CloiureWriter.writeBootstrap` | large, same change as the lines |
| closure capture order | 31, and 38 of the 51 measured on 2026-09-04 are the `__auto__` capture *name* rather than the order | `CloiureBody`'s capture collection | small to medium |
| the written-out unboxing, residue | 29 | `CloiureBody.interop` | small, below |
| `:line`/`:column` in a var's metadata | 15 | `CloiureNs` | small |

**The 29 that still write the unboxing out have a named cause.**
`CloiureBody.interop` passes the method descriptor to `arguments` only when
`overloaded(inv)` says the callee has more than one method of that name and
arity, so a call to a *non*-overloaded Java method never reaches `argument` at
all and no coercion rule can fire on it.
`(cloiure.lang.Numbers/boolean_array (cloiure.lang.RT/intCast size) init)` is
the shape. Passing the descriptor unconditionally would reach them and would
also add a hint at every argument where `resolves` fails, which is a wide
change and was not measured.

**Two `iterate.sh`-only hazards this round, both worth carrying.** A class
already differing absorbs a regression with no count moving: the first form of
the unboxing rule returned the operand bare rather than re-running `argument`
on it, which dropped the box hint the operand needed as well as the cast and
sent `(.write ^java.io.Writer w c)` on a `Writer` reflective in 7 classes --
and `differing=` fell by the same 12, `cljsubst.sh` stayed at 45 of 45 and
`behave.sh` at `differ=20 ph=0 meta=20 val=0`, because all 7 were already
differing. **Count `Reflector.invoke*` carriers against master's own round**:
47 in the reference, 49 on master, 56 with the bad rule, 48 with the good one.
And **`grep -rac 'invokeStaticMethod\|invokeInstanceMethod' --include='*.class'`
over the two module trees is the whole check**, five seconds.

## The LINES tier at 364, and the four families left (2026-09-04)

**`differing=1122 -> 1105` and only the LINES tier moved: 381 -> 364.** Over the
1105 the tiers are **INSTR 574, LINES 364, ATTR 77, ABSENT 90**; INSTR, ATTR and
ABSENT did not move by one class. Three rules, each measured on its own with a
full clj-half round and a per-class `comm` of the differing set:

| rule | classes | net |
| --- | --- | ---: |
| a bootstrap top that is not a fn knows its own line | 5 gained, 0 lost | 1122 -> 1117 |
| a secondary file's header sits on its own `in-ns` line | 10 gained, 0 lost | 1117 -> 1107 |
| a chain of `if`s that all carry one line is a `cond` | 2 gained, 0 lost | 1107 -> 1105 |

**The 364 partition as `firstok` 104, `constdelta` 85, `mixed` 55, `count` 51
and `SDE`-only 69**, where `firstok` is a `LineNumberTable` whose first entry is
right and an inner one wrong, `constdelta` every entry off by one constant,
`mixed` off by different amounts and `count` a different number of entries. By
namespace, `cloiure/core` carries 192 of the 381 it started from,
`cloiure/pprint` 65 -- `cl_format.clj` 30, `pretty_writer.clj` 18,
`print_table.clj` 8 before this round took it -- `cloiure/java/io` 24 and
`cloiure/core/protocols` 14.

**The direction of the error is the thing to read, because `Lines.to()` only
pads forward.** Of the 246 `firstok`, `constdelta` and `mixed` classes, **159
have our line *below* the reference's** and cannot be reached by padding at all;
only 79 are above it. Spending a line on something the source does not have is
charged to every form below, and it is unrecoverable.

**60 of them are macro expansions and need a resugaring, not a placement.** The
reference `LineNumberTable` of 60 classes *descends* -- a later pc carries an
earlier line -- where ours is monotonic, which is the signature of a macro whose
generated forms carry the macro call's own line while its arguments keep theirs.
`cloiure/java/shell$stream_to_bytes` is `with-open`: `(.toByteArray bout)` is
line 64 and the generated `(.close bout)` in the `finally` is line 62, so the
text would have to go backwards. `cond` was the same fact and is closed;
`with-open`, `condp` and `doseq` are not.

**The `count` family is still not a placement family.** 12 of its 51 are the
`bit-*` fns of `core.clj`, where `(. cloiure.lang.Numbers and x y)` comes back as
`(cloiure.lang.Numbers/num (cloiure.lang.Numbers/and x y))` -- two extra
sub-forms, two extra entries, identical instructions.

**The `SDE`-only tier is 69 and its largest sub-family is the previous form
ending too early**: 12 at -1, 9 at -2, 4 at -20 and a tail down to -112, all of
them `cloiure/core.clj` where `writeBootstrap` pads no form's closing paren to
its span end. 9 more are `start+1 end+1`, one-line `defn`s of `core.clj` whose
arity we put on a second line; that one has a named fix and a measured cost in
`doc/DEAD-ENDS.md`. 11 are the `extend-protocol` trade, closed on 2026-09-04
by `CloiureForms.merge`.
## `cloiure/core.clj` gets the sugar every other namespace gets (2026-09-04)

**`differing=961 -> 920`, and it is almost entirely the `LocalVariableTable`.**
Over the classifier the tiers move **ATTR 92 -> 51**, INSTR 373 -> 366, LINES
493 -> 500, ABSENT 3 unchanged; `cloiure/core*` carries 485 of the 920 -- INSTR
177, LINES 281, ATTR 24, ABSENT 3 -- against 492 of the 961 before. A gensym
binding that leaves the emitted text takes a `LocalVariableTable` entry with it,
which is why ATTR moves and INSTR barely does, and the LINES rise is the
documented bookkeeping: 7 of the 41 classes that left ATTR had their lines wrong
as well and are now counted where their remaining difference is.

**`CloiureWriter.Fn.body`'s `!boot` guard was the last blanket refusal in the
resugarer and it is gone.** It is replaced by a per-form availability set built
in `writeBootstrap`'s own render loop, which walks `CloiureNs.tops` in load
order, so the names already `def`ed when a form is rendered are exactly the ones
that form may use. `doc/RULES.md`, "The bootstrap's sugar is gated per form on
the macro that form needs", has the mechanism, the two predicates the bootstrap's
runtime spelling of `nth` and `get` needed, and the per-construct score.

**What came back, per construct, counted outside string literals over an
emitted `cloiure/core.clj` that is line-aligned with the shipped source at 8268
lines each:**

| construct | emitted | original | wrong |
| --- | ---: | ---: | ---: |
| `#(` | 65 | 69 | **0** |
| `(and` | 68 | 75 | 0 |
| `(or` | 56 | 65 | 0 |
| `(if-let` + `(when-let` | 51 | 44 | 0 |

The `if-let`/`when-let` surplus is 14 sites inside a `doseq`, `for` or `loop`
expansion that no rule here folds further; they are right about what the class
file holds. The reader-gensym family closes with them: **106 of the reference
build's `cloiure/core*` classes carry a `pN__K_SHARP_` name and `core.clj`
emitted 0 `#(` before this**, so all of them were mismatched; over the whole
module the emitted names are now **131 distinct against the reference's 132, 0
invented**, the one missing being `p1__100_SHARP_`.

**What is left in that file, by gensym stem:** `vec__` 16, `map__` 13, `seq__`
22, `first__` 8, `and__` 10, `or__` 17, `temp__` 15, `p1__` 9. Every `vec__`,
`map__`, `seq__` and `first__` before line 4618 is a correct refusal -- `let`
cannot destructure until then -- and the `and__` at 3671/3672 and the `or__` at
2090 are top-level forms `writeBootstrap` writes raw, which is a dead end priced
in `doc/DEAD-ENDS.md` at 88 ATTR classes.

**The next lever in this file is the top-level `lift`.** 9 `p1__` and the `p__`
parameter destructurings stay because `Fn.write` emits `(fn* ([params] body))`
in the bootstrap and `fn*` does not destructure; reaching them means emitting
`(fn ...)` for those arities, which changes 641 sites' head and was not
measured.
#### Re-partitioned at `2569a438`, and what three rules took off INSTR and ATTR (2026-09-04)

**Read on `02f5ab78` the same three rules give `differing=900 -> 886` and the
tiers land at INSTR 344, LINES 489, ATTR 50, with 3 round-only and 17
reference-only names.** The sub-partition there is `residue` 119, `CONSTIDX` 59,
`SLOTS` 42, `CONSTONLY` 42, `LOCALCLEAR` 37, `ORDER` 24, `CLOSFIELD` 20, `ARRAY`
7, `NIL` 5, `REFLECT` 3; and ATTR RANGE 23, NAME 18, ORDER 9. **ATTR is 50 rather
than 91 because the boot-sugar round closed most of the `p1__N_SHARP_` NAME
family**, which the paragraph below called this tier's largest and which is no
longer it: RANGE is.

The table and the attribution below are the reading on `2569a438`, where both
sides were measured. **The tier reading there is `differing=961` over
`class=2720`: INSTR 373, LINES 494, ATTR 91, with 3 round-only names and 17
reference-only ones on top.**
By file the 947 that are left after this round's three rules sit mostly in two:
`cloiure/core` 455 and `cloiure/pprint` 241, then `cloiure/java/io` 29,
`cloiure/core/server` 28, `cloiure/test` 27 and `cloiure/main` 26.

The INSTR sub-partition is the instrument `4c252925` used -- `javap -p -c
-constants` with pool indices normalised, `const__\d+` normalised **before** the
multiset difference, jump operands collapsed, a class whose two sequences are
equal after the const normalisation counted `CONSTONLY` and one whose net delta
is empty `ORDER`. Counts are otherwise marginal.

| family | `2569a438` | now | cause |
| --- | ---: | ---: | --- |
| INSTR, all | **373** | **353** | |
| residue | 129 | **121** | ≥13 the syntax-quote constant; 8 were `set!` |
| CONSTIDX | 59 | 59 | a `const__N` the emitted body registers out of order |
| SLOTS | 45 | 45 | loads and stores only: a local count that shifted |
| CONSTONLY | 45 | 45 | `const__N` renumbering alone, 33 of them `cloiure/core` |
| LOCALCLEAR | 37 | 37 | a `let` the emitted source has and the original does not |
| ORDER | 25 | 25 | empty net delta -- instruction *order* only |
| CLOSFIELD | 32 | **20** | 21 were the `__auto__` capture name; 9 are left |
| ARRAY | 7 | 7 | a metadata map built where the reference has none |
| NIL | 5 | 5 | a `nil` in statement position |
| REFLECT | 3 | 3 | |

**`CONSTONLY` is 45 and 33 of them are `cloiure/core`, which is the bootstrap
writer's `def`-for-`defn` seen from this tier.** The indices are off by a small
constant -- `core$_SLASH_` is `const__0` in the reference and `const__2` in ours,
`core$fits_table_QMARK_` `3 5 6` against `1 3 4` -- because the metadata map a
`(def ^{...} name (fn* ...))` registers is not the map `defn`'s expansion
registers. It closes when that does.

**22 classes have a delta consisting of nothing but integer pushes and it is the
`:column` of a var's metadata**, not an instruction difference at all;
`doc/DEAD-ENDS.md`, "The `:column` a var's metadata carries is a property of our
layout", has the measurement -- 46 vars of 1502 differ in `:column`, 26 of them
`defonce` and `defmulti` written out, and 157 differ in `:line`, which is the
LINES tier arriving through an `__init` class's metadata map.

**The ATTR sub-partition is NAME 50, RANGE 29, ORDER 11 at `2569a438` and NAME
53, RANGE 29, ORDER 9 after these rules; on `02f5ab78` it is NAME 18, RANGE 23,
ORDER 9.** NAME was dominated by the `p1__N_SHARP_` constant-delta
family, which was the `#()` deficit in `cloiure/core.clj` behind `Fn.body`'s
`!boot` guard and which the boot-sugar round has largely closed; the three it gained are classes whose
instruction difference went away and whose table was wrong as well. RANGE is
unmoved at 29 and is still the one fact in two directions recorded above -- a
macro-generated binding whose `let` we hoist out of the `if`'s test, and
`core$drop_while$fn__1$fn__1` inverted. ORDER's 9 are what is left of the missing
*merge*: `cloiure/data$fn__12` and `cloiure/java/io$fn__48` read one run where we
write two, and the rule that closed two of the 11 needs the two bindings to be
adjacent in the run *and* to share a scope end.

## The LINES tier at 436, and what the emitter still spends (2026-09-04)

**`differing=886 -> 834` and only the LINES tier moved, 488 -> 436.** Over the
834 the tiers are **INSTR 344, ATTR 51, LINES 436**, with 3 round-only and 17
reference-only names; INSTR did not move by one class and ATTR by one. Four rules, each
measured on its own with a full clj-half cycle and a per-class `comm` --
`doc/RULES.md`, "Four rules against the LINES tier of the clj half", has the
evidence for each:

| rule | classes | net |
| --- | --- | ---: |
| an arity head sits at the lowest line its own closures name | 14 gained, 0 lost | 886 -> 872 |
| an inferred cut cannot push past a firm one below it | 23 gained, 2 lost | 872 -> 851 |
| a `reify` is placed at its own class's form line | 1 gained, 0 lost | 851 -> 850 |
| an arity whose method has one line entry is written on that line | 16 gained, 0 lost | 850 -> 834 |

**The direction of the error, which is what decides whether padding can reach a
class at all: 93 of the 436 are *below* the reference, 73 above and 270 have
their first entry right.** The 93 were 131 at `differing=886`, and the 159 the
previous reading recorded were over a different tier. Of the 93, the largest named
groups are the `extend-protocol` and `defmethod` families -- `cloiure/java/io`'s
8 classes at span 47, `cloiure/core/protocols`' 11, `cloiure/pprint`'s
`pretty_writer.clj` 12 -- which are still one source form coming back as several
and still a resugaring rather than a placement. **The `extend-protocol` half
closed on 2026-09-04**, as `CloiureForms.merge`; the `defmethod` half turned out
never to have been the same fact and had already closed under the placement
rules, `pretty_writer.clj`'s line tables now matching the reference entry for
entry.

**The compaction question has a direct instrument now and it does not need a
class file.** The emitted `.clj` and the shipped one are compared line for line:
a line the source leaves blank and the emitter fills is a line the emitter
spends. Over all 45 files that is **60 lines**, 24 of them `cloiure/core.clj`,
and **40 of the 45 come out at exactly the source's line count** -- the
exceptions are `pprint/dispatch.clj` at 470 against 542, `genclass.clj` at 737
against 753, and three files one line over. Most of the 60 are absorbed by the
next `to()` and cost nothing; the 93 below is what they actually cost.
`.tmp/spend.py` in the worktree is the four-line script.

**The `SDE`-only tier is 96 and 60 of it was `cloiure/core.clj` at 850**: 40 differing
in the span start alone, 10 in both ends, 10 in the end alone, with the start
delta split 14 at +1 against 12 at -1 and a tail to -38. The start field is the
*previous* form's last line, so each of those is one form of the bootstrap
ending one line early or late and none of them is one family. 31 more are
`cl_format.clj`'s `defmethod` trade.

**The `LineNumberTable` partition of the 436**, by comparing the two tables
entry by entry after checking that the pcs agree: **varying delta 174, constant
delta 103, SDE only 96 and a different number of entries 63.** The 63 are not a
placement family at all and 27 of them are one fact -- our emission has one
*extra* sub-form, `(cloiure.lang.Numbers/num (cloiure.lang.Numbers/and x y))`
against the source's `(. cloiure.lang.Numbers and x y)`, with the instructions
identical -- so they belong to whoever reads the emission back.

**Two things measured here and reverted are in `doc/DEAD-ENDS.md`**: running the
cut machinery over a `(def name <value>)` top's value, which is inert because
`CloiureNs.itemLine` writes such a top at its own *end* line and nothing inside
it can then reach a lower one; and overriding a top's line with the lowest line
its own exact placements name, 0 gained and 6 lost.
#### The two constant-numbering families, and the bootstrap guard behind both (2026-09-04)

**`CONSTONLY` is 42 at `bfc4fbbc` and 22 after this round, and 30 of the 42 were
one guard.** `CloiureBody.runtime` read `this.unit.bootstrap() ? null :
CloiureConstants.inlined(...)`, so inside `cloiure/core.clj` -- and only there --
no `:inline` expansion was ever resugared: `(/ 1 x)` came back
`(cloiure.lang.Numbers/divide 1 x)`, `(< (- a b) c)` came back
`(cloiure.lang.Numbers/lt (cloiure.lang.Numbers/minus a b) c)`. The instructions
are identical either way, which is why the tier is `CONSTONLY`, and the constant
*numbering* is not: **every var a form names registers a constant in `ObjExpr`
order even where the `:inline` throws the `VarExpr` away**, so the host form
registers one fewer and every index after it shifts. `cloiure/core$_SLASH_` is
`const__0` in the reference and `const__2` in the round, and a five-line probe
compiled with the module's own compiler reproduces exactly that: `([x] (/ 1 x))`
gives `const__0` and `([x] (cloiure.lang.Numbers/divide 1 x))` gives `const__2`.

**The guard was blanket where the fact it stands for is positional.** A sugar
cannot be written before its `def`, and `writeBootstrap` already keeps the set --
`avail`, which it hands `CloiureSugar.arity` as `macros`. Handing the same set to
`CloiureBody` through a `ThreadLocal` and asking it per name is the whole rule.
It is exactly right on this file: every explicit `(. cloiure.lang.Numbers (op
...))` the original writes is either inside that op's own `defn`, which
`this.defined` already blocked, or *above* the op's definition --
`>1?` and `>0?` at `core.clj:964-965` write `cloiure.lang.Numbers/gt` where
`>` is not defined until 1065, and `chunk-cons` at 708 writes
`Numbers/isZero` and `RT/count` where `zero?` is at 862 and `count` at 869.
`Numbers/` in the emitted `cloiure/core.clj` goes **206 -> 106** and `RT/`
**279 -> 123**.

**The recorded cause was wrong.** `2569a438`'s note said `CONSTONLY` is "the
bootstrap writer's `def`-for-`defn` seen from this tier" and that "the metadata
map a `(def ^{...} name (fn* ...))` registers is not the map `defn`'s expansion
registers". A `def`'s metadata map registers into the *`__init`* class's
constants, not the fn class's -- `FnExpr.parse` pushes a fresh `CONSTANTS`
binding before it parses a single method -- so it cannot reach `core$_SLASH_`'s
`const__0` at all. What reaches it is the body.

**Two smaller rules came out of the same guard.** The `""` arm of
`CloiureConstants.inlined` -- the compiler's own coercion, `RT/intCast`,
`RT/longCast`, `Numbers/num` -- was disabled in the bootstrap by the same
expression, and re-enabling it is what makes the first rule safe:
`(nth coll (rand-int (count coll)))` resugared to `nth` had left the explicit
`(cloiure.lang.RT/intCast ...)` inside it and lost the `checkcast Number` the
reference's implicit unboxing emits. It is gated the same way, on the erased
name (`int`, `long`, `unchecked-int`, `unchecked-long`) being defined already,
and on `Numbers.num`'s *descriptor*: `(Ljava/lang/Object;)Ljava/lang/Number;` is
`num`'s own body and the only such call in the module, against 111 primitive
ones the compiler inserted.

And **`Util.identical` against a literal `nil` is `nil?`, not `identical?`**.
`nil?`'s `:inline` is `(clojure.lang.Util/identical x nil)`, so the two are the
same call; the originals write `(nil? ...)` **79** times and
`(identical? ... nil)` **0** times, against 114 `identical?` in the emitted tree
before the rule. It has to be asked *before* the availability gate, because
`nil?` is defined at `core.clj:437` and `identical?` only at 772 --
`cloiure/core$spread` at 636 is inside that window.

| | `bfc4fbbc` | now |
| --- | ---: | ---: |
| clj half `differing=` | 886 | **847** |
| INSTR | 344 | **320** |
| LINES | 489 | **474** |
| ATTR | 50 | 50 |
| `CONSTONLY` | 42 | **22** |
| `CONSTIDX` | 138 | 132 |

39 classes reached identity and **0 newly differ**. Two intermediate states each
had one regression and each was closed by the next rule: `core$rand_nth` and
`core$replace$fn__2` by the coercion arm, `core$num` by the descriptor guard.
The `CONSTIDX` column is this round's own instrument -- any `const__N` line in
the un-normalised delta -- and reads 138 where `02f5ab78`'s reads 59; the two
disagree on the boundary, not on the classes.

**What is left of `CONSTONLY` is 11 `cloiure/core` and 11 `cloiure/pprint`, and
neither half is this family any more.** `cloiure/pprint$rtrim` writes
`(< n 0)` where the source writes `(neg? n)` and `cloiure/pprint$translate_param`
writes `(zero? (.length p))` where the source writes `(= (.length p) 0)`: both
pairs compile to the same `lcmp`/`if` through Clojure's intrinsics, so nothing in
the class file distinguishes them except the constant order itself, which is what
is being predicted. `cloiure/pprint$pprint_vector$fn__1` is a
`pprint-logical-block` expansion written out and belongs to the macro front.
`cloiure/core$_SLASH_` is the one class the guard still misses, and deliberately:
see `doc/DEAD-ENDS.md`.
## ATTR at `differing=886`, re-partitioned by hand (2026-09-04)

**RANGE 23, NAME 18, ORDER 9 over the 50 classes whose `LocalVariableTable`
differs and whose `javap -p -c -constants` does not.** The partition is
mechanical -- the two tables equal as multisets is ORDER, the names differing as
multisets is NAME, the rest RANGE -- so eight of the 23 in RANGE differ in the
entry order *as well as* the ranges and belong to both stories.

**RANGE is three families and only one of them is the `if` test.**

*Twelve classes are one binding whose range is wrong and nothing else.* Seven
have ours **longer** than the reference -- `core$print_tagged_object` `36+58`
against `36+138`, `core$the_array_class` `5+86/5+92`,
`pprint$pretty_writer$fn__2$fn__1` `72+16/72+54`, `pprint$set_pprint_dispatch`
`7+48/7+49`, `pprint$write_white_space` `111+15/111+31`, `test$fn__6`
`143+38/143+185`, `test$test_ns` `88+39/88+83` -- and every one of those is the
same fact: `oneExprent` wraps the whole continuation in the `let` it emits where
the source closed it earlier. Five have ours **shorter** --
`core$asm_type` `127+64/127+42`, `core$drop_while$fn__1$fn__1` `8+85/8+39`,
`core$the_class` `116+48/116+42`, `pprint$get_sub_section$fn__1` `42+73/42+68`,
`pprint$pprint_let` `5+106/5+105` -- and those are the merge path:
`cloiure/genclass.clj`'s `the-class` writes `(let [strx (str x)]
(cloiure.lang.RT/classForName (if ...)))` and comes back
`(cloiure.lang.RT/classForName (let [strx (str x)] (if ...)))`, because
`ifCore` returned through `setMerge` and `bind` pasted the whole text, `let` and
all, into the call argument. **Neither half is `ifCore`'s branch structure**;
both are where the `let` wrapper goes.

*Three classes are a uniform delta on every entry* -- `pprint$absolute_tabulation`
and `pprint$relative_tabulation` every length +3, `pprint$pprint_ns_reference`
every length -1 -- which is the `let` body ending in the wrong place rather than
any scope rule.

*Eight classes differ in the entry order too* -- `core$_reset_methods`,
`core$fn`, `main$report_error$fn__2`, `pprint$pprint_defn`, `pprint$pprint_map`,
`pprint$pprint_ns`, `pprint$readable_character`, `test$test_vars` -- and those
are the ORDER story with ranges attached.

**NAME 18 is four families and 29 of them are gone.** Nine are a **catch
binding** the round renames `e__N`: `core$deref_as_map$fn__1`,
`core$load_lib$fn__2`, `core/server$io_prepl$fn__1$fn__1` and
`remote_prepl$fn__1$fn__1` (both `ex` -> `e__3`), `main$repl$fn__3`,
`main$repl$fn__4`, `main$repl$read_eval_print__1` (`e` -> `e__8`),
`test$test_var$fn__1`, and `core$fn__85` (`t` -> `e__2`). Four are a `vec__`
gensym off by exactly one, all four in `emit-defrecord`:
`eqhash__1` `vec__2/vec__3`, `ijavamap__1` `6/7`, `iobj__1` `3/4`, `irecord__1`
`1/2`. Four are a reader gensym off by one or two --
`core$preserving_reduced$fn__1` `p1__99/p1__98`, `core$run_BANG_$fn__1`
`100/99`, `core$with_redefs$fn__1` `98/97`, `main$repl_opt$fn__1` `p1__6/p1__4`.
The last is `core$print_throwable`, whose `seq_1`/`chunk_1`/`count_1`/`i_1` run
comes back `seq_2` and which also carries ranges. **The `p1__N_SHARP_`
constant-delta family that used to be 29 of NAME is closed**: what is left is
four sites off by one or two, not a whole file off by 43.

**ORDER 9 is a missing merge in six and a missing split in one.** Six are an
adjacent pair of one run swapped -- `data$fn__12` `aval`/`bval`,
`java/io$fn__48` `buffer`/`in`, `$fn__50` `buffer`/`out`, `$fn__55`
`bytes_xferred`/`pos`, `instant$fn__2` `dim_norm`/`dim_leap`,
`core/protocols$fn__17` `s`/`len` -- the reference reading one `let` of two
where we write two. `core/server$start_server$fn__2$fn__1` is the opposite: the
reference has `G__2` in a run of its own inside `[conn in out client_id]` and we
merged all five. `pprint$fn__27$fn__1` and `pprint$fn__40$fn__2` are three runs
against the reference's one.

## The clj half after the top-level line discipline (2026-09-04)

**`differing=795 -> 782` over `class=2720`, 13 classes gained and 0 lost**, and
the two numbers that say where the LINES tier can still go moved with it: the
emitter's own overspend, measured with no class file at all by comparing the
emitted `.clj` to the shipped one line for line, is **60 lines to 43** over the
45 files, and the classes whose first `LineNumberTable` entry sits *below* the
reference's -- the ones no placement rule can reach, `Lines.to()` padding
forward only -- are **107 to 74**. The classes *above* the reference went 95 to
132, which is the other side of the same trade and is the half padding can still
reach.

The rule is in `doc/RULES.md`, "No blank line after a `defn` either, and a top
whose line is behind the cursor joins it". Its largest single effect is
`cloiure/pprint/pretty_writer.clj`, which leaves the over-spent tier entirely,
**16 classes to 0**: five `(deftype buffer-blob :data ...)` are one source line
each and four top-level forms each, and joining the tops of one
`SourceDebugExtension` span onto one line is what puts them back where the
source wrote them.

**The 74 that are left, by file**: `core.clj` 15, `core_deftype.clj` 14,
`io.clj` 10, `core/protocols.clj` 9, `gvec.clj` 8, `reducers.clj` 4,
`instant.clj` 4, `reflect/java.clj` 4, and six singletons in `main.clj`,
`datafy.clj`, `process.clj`, `repl.clj` and `test.clj`. Four of those groups are
already priced elsewhere and are not placement work: eight of `core.clj`'s 15
are the `definline` family, `io.clj` and `core/protocols.clj` are the
`extend-protocol` resugaring, and `gvec.clj`'s eight are the `ams` map of
`reify`s whose top is line-less. **The unpriced one is `core_deftype.clj`**, and
its largest member names its own cause: `emit-defrecord`'s whole `letfn` body is
written on a single line 91 below where the reference's `core$emit_defrecord
$eqhash__1` starts, so the six `letfn` closures all read 272 against 181, 209,
217, 237, 243 and 249. That is a cut *inside* one form -- an early cut with a
large line killing every later cut with a smaller one -- and not a placement
between forms.

**`.tmp/cljhalf.sh` is what made measuring this affordable.** It takes an
emitted `.clj` tree, AOT-compiles it against the stage-one Java classes of
`build/modules/alliin.cloiure` and `cmp`s every generated class, printing
`class= differing=` and the differing list -- `iterate.sh`'s clj half with its
Java half left out, so a variant costs one decompile and one AOT rather than a
full round, and the per-class `comm` that separates gain from loss is a sort and
a `comm` over two of its lists. It reproduced `class=2720 differing=790` for a
build whose full round had just reported the same, which is the check that it
measures the same thing.
## INSTR re-partitioned at `31c612ce` and taken to 312 (2026-09-04)

**Re-measured before any change of this round: `differing=795` over
`class=2720` partitions as INSTR 320, LINES 422, ATTR 50, ABSENT 3.** The
classifier is `part.py`-shaped -- `javap -v` with pool indices normalised, `CODE`
deciding INSTR, then `LocalVariableTable` deciding ATTR, then LINES -- and the
three ABSENT are names one build carries and the other does not.

**Two rules take INSTR to 312 with `differing=` unchanged at 795**: all 8
classes moved to LINES rather than to identity, and 0 entered INSTR.
`doc/RULES.md`, "Two rules off the INSTR tier of the clj half", has both --
`RT.booleanCast`/`RT.charCast` as `(boolean x)`/`(char x)` in
`CloiureConstants.inlined`, worth 3, and the `(var name)` a `defmacro` expansion
ends with, which the emitter dropped after `(. (var name) (setMacro))`, worth 5.
A third rule was measured and reverted, and it is in `doc/DEAD-ENDS.md`.

**The sub-partition of the 312.** The instrument is `javap -p -c -constants` with
pool indices normalised, `const__\d+` normalised **before** the multiset
difference and jump operands collapsed; a class equal after the const
normalisation is `CONSTONLY`, one whose net multiset delta is empty is `ORDER`,
and the rest carry one flag per feature present in the delta, so a class can be
in several. By namespace the 312 are `cloiure/core` 129, `cloiure/pprint` 91,
`cloiure/test` 14, `cloiure/main` 12, `cloiure/core/server` 10, `cloiure/repl` 5.

| family | classes | what it is |
| --- | ---: | --- |
| NIL | 152 | an `aconst_null` in the delta: a local clear or a `nil` in statement position |
| CONSTIDX | 118 | a `const__N` line in the un-normalised delta |
| SLOTS | 42 | loads and stores only: a local count that shifted |
| residue | 32 | none of the above |
| ARRAY | 28 | an `anewarray`/`newarray` in the delta |
| ORDER | 23 | empty net delta -- instruction *order* only |
| CONSTONLY | 19 | `const__N` renumbering alone |
| CLOSFIELD | 13 | a closure field name |
| REFLECT | 3 | |

**The delta *signatures* rank better than the flags, and the top four are four
different facts.** Grouping the 312 by the exact multiset delta of opcodes:

| n | signature | what it is |
| ---: | --- | --- |
| 13 | `-iconst_1 -iconst_1 +bipush +sipush` | the `:column` of a var written by a `defmulti`/`defonce` expansion |
| 9 | `-aconst_null -aconst_null -pop -pop -pop +astore_0` | `cloiure/core$binding` and eight like it: a near-total reordering with a five-instruction net |
| 9 | `-getfield -putfield +getfield +putfield` | the `__auto__` closure field name, `doc/DEAD-ENDS.md` |
| 8 | `+aconst_null +checkcast +invokestatic +ldc +putstatic` | one extra `Symbol` constant, the syntax-quote object identity already priced unreachable |
| 7 | `-aconst_null -pop` | a `nil` in statement position |

**The `:column` family is 21 classes and it is `defmulti` and `defonce` written
out.** `cloiure/core$fn__3` is `(defmulti print-method ...)`: the reference reads
`iconst_1` for `:column` at both `(def print-method ...)` sub-forms, ours reads
`bipush 28` and `sipush 258`. Both are the same fact -- the expansion's `(def
...)` forms carry no reader metadata, so `Compiler.DefExpr.Parser` gives them the
enclosing top-level form's position, which is column 1, while ours are literally
written at two different columns inside one line. There are 13 `(defmulti` and 12
`(defonce` in the 45 originals and the emitter writes the expansion of every one;
resugaring them is what closes this, and it has to reproduce `defmulti`'s
`:default`/`:hierarchy` options and its metadata merge exactly.

**The cheap alternative was considered and rejected.** `Compiler.java` line 1875
overwrites `:line`, `:column` and `:file` unconditionally, and the emitted source
*already writes the right values* -- `(def ^{:line 3672 :column 1 :file
"cloiure/core.clj"} print-method)` is exactly what the reference records. One
line making `def` honour explicit position metadata would close the whole
`:column` family and most of the 46-of-1502 `:column` and 157 `:line` var
differences with it. It is not taken, for two reasons: `cljround.sh` builds
against upstream's compiler, so the change would move `iterate.sh` and not it,
and a measure that improves on one instrument and not the other is masking
rather than convergence; and it retires the evidence that says whether our layout
is right at all.

## `defmulti`, `defonce` and the catch binding: INSTR 312 -> 291, ATTR 50 -> 41 (2026-09-04)

**Re-measured before any change of this round: `differing=741` over `class=2720`
partitions as INSTR 312, LINES 376, ATTR 50, ABSENT 3.** Two rules take it to
**`differing=722`, INSTR 291, LINES 387, ATTR 41, ABSENT 3**, with 19 classes
gained and **0 lost**. The three rounds since the reading this replaces had
already closed the second-largest signature of the 312 -- `cloiure/core$binding`
and its eight, `-aconst_null ×2 -pop ×3 +astore_0` -- so the re-measure was
worth the decompile: that family is gone and does not appear below.

**The delta signatures of the 312, re-measured.** The instrument is `javap -p -c
-constants` with pool indices normalised, `const__\d+` normalised **before** the
multiset difference and jump operands collapsed; `+` is ours and `-` the
reference's.

| n | signature | what it is |
| ---: | --- | --- |
| 43 | (empty net delta) | 20 `CONSTONLY`, 21 instruction *order*, 2 both |
| 14 | `+bipush +sipush -iconst_1 -iconst_1` | the `:column` of a var written by a `defmulti`/`defonce` expansion |
| 9 | `+getfield +putfield -getfield -putfield` | the `__auto__` closure field name, `doc/DEAD-ENDS.md` |
| 7 | `-aconst_null -pop` | a `nil` in statement position the emitter drops |
| 5 | `+aconst_null +aload_1 +astore_1 ×2 +bipush +sipush -iconst_1 ×2` | the `:column` again, with a local clear on top |
| 4 | `-aconst_null -aconst_null -astore_2 -pop` | |
| 4 | `+aload_0 +astore_0 ×2 -aload_1 -astore_1 ×2` | a slot that shifted |

**The `:column` family is 22 classes and it closed as a resugaring rather than
as a compiler change.** `doc/RULES.md`, "`defmulti` and `defonce` come back as
forms", has the shape, the guards and the score. The cheap alternative --
`Compiler.DefExpr.Parser` honouring explicit position metadata -- stays
rejected for the reason recorded at `31c612ce`: `cljround.sh` builds against
upstream's compiler, so it would move `iterate.sh` and not that. The resugaring
has no such asymmetry, being a change to the emitter that both instruments run.

**The remaining ATTR NAME family was 18 and is 9**, the other nine being the
catch bindings the round still named `e__N`; `doc/RULES.md`, "The catch
binding's clash guard asks the rendered text, not the assignment", has it. ATTR
is now **RANGE 23, NAME 9, ORDER 9** -- RANGE and ORDER unmoved by one class.
What is left of NAME is the four `vec__` gensyms off by one in
`emit-defrecord`, the four reader gensyms off by one or two, and
`core$print_throwable`'s `seq_1`/`seq_2`.

**The INSTR sub-partition after both rules is `OTHER` 248, `CONSTONLY` 22,
`ORDER` 21** over the 291, and by namespace `cloiure/core` 133,
`cloiure/pprint` 92, `cloiure/test` 13, `cloiure/java` 12, `cloiure/main` 12.

**`ORDER`'s six missing merges are all `extend-protocol` impl fns and the cause
is structural.** `cloiure/data$fn__12` gives `aval [7,45)` then `bval [14,45)`
in the reference's `LocalVariableTable` and the two the other way round in ours,
which is one `(let [aval .. bval ..] ..)` against our two nested `let`s.
`CloiureSugar.merged` merges nested `let`s **by default** and is declined only
by the `SPLITS` set, so this is not a missing discriminator: `merged` is never
called on these forms at all. It runs from `arity` and from `lets`, both of
which are per-*method* -- `clearSplits()` immediately before `CloiureBody.fold`
of one arity, so the default-merge is calibrated against exactly one
`LocalVariableTable`. A top-level `(extend Type Protocol {:diff-similar (fn
...)})` goes through `CloiureSugar.top`, which does not call `merged`, and it
cannot simply be made to: a top form spans several methods and their `SPLITS`
and `MERGES` would be mixed, so the default would merge every nested `let` in
the form with nothing calibrated to decline it. Six classes, and the change is a
per-fn-class scope for the two sets rather than a rule.
### The LINES tier as the `LineNumberTable` itself partitions it (2026-09-04)

**Over the 733 differing classes of the clj half, comparing the two
`LineNumberTable`s entry for entry: SAME 169, SHIFT 100, MIXED 241, COUNT 134,
PC 86.** SAME means the tables agree and the difference is elsewhere; SHIFT means
every entry is off by one constant delta with the pcs equal, which is the pure
placement family and the one a top-level or arity placement closes whole; MIXED
means the deltas differ; COUNT means a different number of entries, which is an
extra or missing sub-form and belongs to whoever reads the emission back; PC
means the pcs themselves differ, so the instructions do. The classifier is
`.tmp/shift.py`, 60 lines over `javap -v`.

**The largest homogeneous member is SHIFT-1 at 42 classes**, our whole table one
line above the reference's, and **28 of the 42 are `cloiure/pprint/cl_format.clj`
at 1327** -- one `(defdirectives ...)` form whose `(def directive-table ...)`
`CloiureNs.itemLine` gives -1 although `cl_format__init.load()` carries eighteen
entries at 1327. `doc/DEAD-ENDS.md` has the evidence. After it, SHIFT+3 is 11
(eight of them the `definline` family already priced unreachable), SHIFT+1 is 8
and SHIFT-6 is 7.

**Two other readings worth keeping beside `differing=`.** The emitter's own
overspend, `.tmp/spend.py`, is **43 lines over the 45 files** and did not
move this round; the count of classes whose first `LineNumberTable` entry sits
*below* the reference's -- unreachable by placement, `Lines.to()` padding forward
only -- is **43 of 2693, from 53**, and the paddable side is 134. `core.clj` 13
of the 43, `gvec.clj` 8, `core_deftype.clj` 5 -- from 14 -- `instant.clj` 4 and
`io.clj` 4.

## The 714, partitioned by delta shape, with an owner for each

Measured on `8ec75bed`. The four tiers of the clj half's 714 differing classes
are 378 that differ only in the lines, 291 in the instructions, 42 in the
`LocalVariableTable` and the pool, and 3 with no counterpart. `.tmp/part.py`
is the classifier and `.tmp/part714.txt` its output.

**The lines tier splits further, and the split is what makes it assignable.**
Over the 310 whose `LineNumberTable` differs while the `Code` attribute is
identical, classified by the shape of the delta:

| shape | classes |
| --- | ---: |
| `shift` -- one uniform displacement across every entry | 98 |
| `desc-both` -- both tables descend and disagree on one entry | 113 |
| `desc-ref` -- the reference descends, ours is monotonic | 59 |
| `entrydiff` -- the entry count or the pc sequence differs | 35 |
| `spread` -- neither, and the deltas do not agree | 5 |

The remaining 68 of the 378 have an **identical** `LineNumberTable` and differ
only in `SourceDebugExtension`. 58 of those 68 keep the end line exactly, so
every code-carrying line is placed right and only the line the form itself opens
on is wrong; the start delta runs from -38 to +3, and **both signs occur**, so
it is not simply overspend. A negative delta is our header standing taller than
the original's; a positive one is a line the original spends and we do not.
`Lines.to()` pads forward only, which is why the padding forces every code line
onto its recorded line and hides the whole defect everywhere except that field.

`desc-ref` and `desc-both` are different defects and reading them as one wastes
a round. Where the reference descends and ours does not, the macro was not
resugared at all. Where **both** descend, the shape was recognised and the two
disagree on how far one entry goes -- an attribution defect inside a form
already reconstructed:

    cloiure/core$conj__1        ref  line 91: 52     round  line 90: 52
    cloiure/core$deref_as_map   ref  line 445: 119, 197, 217
                                round line 446: 119, 197, 217

98 + 113 + 59 + 35 + 5 + 68 + 291 + 42 + 3 is 714, so the partition is complete
and nothing is counted twice.
## `doseq` and `with-open` fold: 714 -> 702 (2026-09-04)

**The macro family is the one no placement rule can reach, and `doseq` is the
largest of it.** A macro's generated forms carry the macro call's own line while
its arguments keep theirs, so the reference `LineNumberTable` descends where any
emitted text is monotonic; the only inversion is to emit the call. `cond` closed
one of these. The population across the 45 namespaces, counted on the emitted
text of `8ec75bed`, is **`doseq` 53, `with-open` 22, `condp` 6**.

**37 of the 53 `doseq` fold and 16 refuse, `class=2720 differing=714 -> 702`,
12 classes gained and 0 lost.** The gain is 5 `cloiure/core`, 3
`cloiure/core/server`, 1 `cloiure/test/tap` from the first form of the rule and
3 more `cloiure/core` from the widening; `round-only 3 / reference-only 17` did
not move, and neither did the reflective call-site count at 37 reference / 36
round. The 16 refusals are **7** where the walk recur passes the stale `chunk_`
local rather than `nil`, **4** whose loop head is not `(seq COLL)`/`nil`/`0`/`0`,
**4** whose `.nth` binding is not a single-binding `let`, and **1** whose seq
rebinding never sugared. The seven are the interesting ones: `(recur (next
seq_1) chunk_1 0 0)` is what the decompiler read out of Clojure's locals
clearing and `nil` is what the macro writes, so accepting them would emit the
macro's `nil` over our own reading, and the three
`cloiure/core$assert_same_protocol` classes that carry it already differ.

**`with-open` folds 16 forms out of 22 sites and is worth 0 on `differing=`.**
It moved the bytes of 10 classes and the instruction distance of all 10 to the
reference is unchanged, so it is a lines-and-table change; it is kept because
the emitted source stops carrying the expansion and because the hint it moves
onto the binding is what keeps `(. x close)` from going reflective.

**`condp` was left**: its 6 sites bind `pred__N`/`expr__N`, which would be
conclusive, but the emitter splits the pair across two `let`s in
`cloiure/pprint/cl_format` and merges it into a five-binding one in
`cloiure/pprint/pprint_base`, so the matcher would have to find a binding an
arbitrary distance above the chain it tests.

## The `SDE`-only tier closes to 11 (2026-09-04)

**`class=2720 differing=676 -> 617`, the tier goes 88 -> 11, and every one it
closes is a top-level form whose closing paren landed on its last code line
rather than on the line the class files record.** The partition below was
measured on the 68 the tier held at `8ec75bed`; master's `doseq` and placement
rounds took it to 88 by closing the other differences of 20 more classes, and
the rule closes those too.

The tier is defined by `SourceDebugExtension` being the
*only* attribute that differs -- same instructions, same `LineNumberTable`, same
`LocalVariableTable`, same pool, same frames -- which is what made it look like
a formatting nicety and is exactly why it was not: `Lines.to()` only pads
forward, so the padding forces every code-carrying line onto its recorded line
and hides the whole defect everywhere except in that one attribute.

**The unit of the defect is a form boundary, not a class.** A class's SMAP is
`<previous form's last line>#1,<n>:<same>`, so 68 classes were 35 distinct
mis-ended forms; `cloiure/core$map` and its six siblings are one fact -- the
first `dotimes`, whose form ends at `core.clj:2727` and which we closed at 2707
-- and the -19 pair is `trampoline`'s. Reading the tier per boundary rather than
per class is what made it eight edits instead of sixty-eight.

The partition of the 68, with what each needed:

| sub-family | classes | why | closed |
| --- | ---: | --- | --- |
| a bootstrap top `writeBootstrap` padded not at all | 47 | `cloiure/core.clj`; 20 of them have no `LineNumberTable` line of their own | yes |
| the separate `(. (var X) (setMacro))` form | 2 | `to_array`, `when`; the bootstrap writes it as its own top-level form and every `defmacro` below folds it in | yes |
| a one-line `def` we spread over two | 4 | `maybe_min_hash`, from `max-switch-table-size` at `:6723` | yes |
| a `writeClass` form with no class of its own | 4 | `(extend nil Diff ...)`, `(extend Object IOFactory ...)` | yes |
| `cloiure.pprint`'s `deftype` written as four top-level forms | 10 | our form ends *later* than the reference's, so padding cannot reach it | no |
| a top with no line at all | 1 | `impl$fn__3`; `CloiureNs.itemLine` finds no entry, so the form is placed where the cursor is | no |

**The two that are left are the two that need something other than a pad**, and
both are priced in `doc/OPEN-THREADS.md`: the `pprint` one needs a run of tops
that share one SMAP span emitted as one form, which moves a code line, and the
`basis/impl` one needs `itemLine` to find a line at all.

## The `CODE` tier of the clj half, sub-partitioned by delta signature (2026-09-04)

**Measured at `8a1d98d6`, `class=2720 differing=676`, which partitions as INSTR
288, LINES 345, ATTR 40, ABSENT 3.** The instrument is `javap -p -c -constants`
with pool indices normalised, `const__\d+` normalised **before** the multiset
difference and jump operands collapsed to a single token; the *signature* of a
class is the set of opcodes in the two-way multiset difference, `+` ours and `-`
the reference's. 31 of the 288 have an identical token stream after the `const__N`
normalisation, and of the 257 that carry a real delta, 22 have an empty net
delta -- the same instructions in a different order.

**Every class below is in exactly one family**, and the families are read off the
signature rather than off a set of flags: the flag partition the previous round
recorded (`OTHER` 248, `CONSTONLY` 22, `ORDER` 21) counted a class in several
families at once and named a cause for none of them.

| family | classes | what it is |
| --- | ---: | --- |
| residue | 81 | no single named cause, delta under 40 instructions |
| SLOTS | 43 | loads and stores only -- a local slot index that shifted |
| STRUCT-large | 43 | 40 instructions of delta or more and not one of the named families |
| CONSTONLY | 31 | identical after the `const__N` normalisation |
| DISCARD | 25 | the reference has an `aconst_null`/`pop`/load/`checkcast` we do not |
| ORDER | 22 | empty net delta -- instruction *order* only |
| SYNTAXQUOTE | 17 | one extra `Symbol` constant: `+aconst_null +checkcast +invokestatic +ldc +putstatic` |
| STMTIF | 12 | `+astore_0 -aconst_null -pop` |
| NUMBER | 8 | only push-constant opcodes differ -- a `:line` or `:column` |
| OURCLEAR | 6 | ours-only `aconst_null; aload_0; putfield` -- a closure field clear |

**The top exact signatures.**

| n | signature | what it is |
| ---: | --- | --- |
| 22 | (empty net delta) | instruction order |
| 13 | `+aconst_null +checkcast +invokestatic +ldc +putstatic` | the syntax quote's object identity, priced unreachable |
| 12 | `+astore_0 -aconst_null -pop` | a `when-not`/`assert-args` guard the emitter nests instead of leaving a statement |
| 11 | `-aconst_null -pop` | a `nil` in statement position the emitter drops |
| 11 | `+aload +astore -aload -astore` | a wide slot index that shifted |
| 4 | `+bipush -bipush` | a `:line` or `:column` constant |
| 4 | `-aconst_null -astore_2 -pop` | |
| 4 | `+aload_2 +astore_2 -aload_1 -astore_1` | a slot that shifted by one |
| 4 | `+aload_0 +astore_0 -aload_1 -astore_1` | the same, at the low slots |
| 3 | `+aconst_null +checkcast +invokestatic +ldc_w +putstatic -ldc` | the syntax quote again, past `ldc`'s 8-bit index |

**By namespace the 288 are `cloiure/core` 121, `cloiure/pprint` 87,
`cloiure/main` 13, `cloiure/test` 11, `cloiure/core/server` 8, `cloiure/repl`
6.** The families are not spread evenly across them: all 12 of STMTIF are
`cloiure/core`, 28 of SLOTS' 43 are `cloiure/pprint`, and 20 of CONSTONLY's 31
are `cloiure/pprint`.

**The delta *mass* is one class.** Over the 257 with a real delta the total
two-way difference is 29747 instructions and `cloiure/core__init` alone is
**20580** of them, with `core$generate_class` 1302, `repl__init` 815,
`core$generate_proxy` 492 and `core$derive` 387. An `__init`'s `load()` is one
method holding every top-level form of the file, so it aggregates the whole
namespace's emission and is not a target in its own right; the 43 of
STRUCT-large are mostly that shape.

**STMTIF is 12 classes and it is one fact.** They are `cloiure/core$binding`,
`doseq`, `dotimes`, `for`, `if_let`, `if_some`, `let`, `loop`, `when_first`,
`when_let`, `when_some` and `with_open` -- every `core.clj` macro whose body
opens with `assert-args`. `(assert-args (vector? bindings) "..." (even? (count
bindings)) "...")` expands to `(do (when-not A (throw ...)) (do (when-not B
(throw ...)) nil))` followed by the value form, so the reference compiles each
guard as a **statement** `if` whose surviving arm is `aconst_null; pop` and
whose other arm throws: `cloiure/core$let` reads `5: ifnull 19`, `11:
if_acmpeq 20`, `14: aconst_null`, `15: pop`, `16: goto 125`. The emitter folds
the continuation into the surviving arm instead and emits `(if (vector?
bindings) <the rest> (throw ...))`, which loses the `aconst_null; pop` and
shifts one local clear. `doc/DEAD-ENDS.md` has the two shapes that were built
against it, what each cost, and the discriminator that *does* separate them.

**DISCARD is 25 and its `-aconst_null -pop` core of 11 is already priced.** It
is `discarded()` firing on a `nil` the reference really has, and
`doc/DEAD-ENDS.md`, "The trailing `nil` cannot be told from a real one in the
text", records the probe: `(if c (throw ...))` and `(when c (throw ...))` compile
identically, so the fix is provenance carried from `CloiureBody` and not a better
pattern.

**SLOTS is 43 and it is downstream of the `let` nesting rather than a family of
its own.** `cloiure/pprint$write` reads `aload 5/6` where ours reads `aload
7/8/11/12` and `cloiure/test$run_test` `aload 4/5` against `aload 6/7`: our
emission binds more locals than the source did, so every slot above the first
extra one shifts. Nothing about the slot numbering is separately wrong.

### The ATTR tier at `8a1d98d6`, 40 classes

Partitioned by comparing the two `LocalVariableTable`s entry for entry: equal as
multisets is `ORDER`, the same ranges with different names is `NAME`, the same
names with different ranges is `RANGE`, and anything else `MIXED`.

| family | classes | what it is |
| --- | ---: | --- |
| RANGE | 16 | a `let` whose scope ends in the wrong place |
| ORDER | 9 | the entry order, which names the `let` nesting |
| NAME | 8 | a local named differently |
| MIXED | 7 | both, and the entries do not line up pairwise |

**RANGE splits 10 ours-longer against 6 ours-shorter**, which is the split the
previous round recorded and the reason it is not one fact: the longer side is
`oneExprent`'s named-`let` branch wrapping the whole continuation
(`core$print_tagged_object` `36+58` against `36+138`, `core$print_throwable` six
entries all longer, `pprint$relative_tabulation` five), and the shorter side is
the merge path (`pprint$pprint_ns_reference` six entries all shorter,
`core$drop_while$fn__1$fn__1` `8+85` against `8+39`).

**NAME is 8 and both halves are counter deficits rather than spellings.** Four
are `core$emit_defrecord`'s `vec__N` **one too high** -- `vec__2`/`vec__3`,
`vec__6`/`vec__7`, `vec__3`/`vec__4`, `vec__1`/`vec__2` -- so that emission
consumes one gensym the original did not; four are reader `p1__N#` gensyms
**one or two too low** -- `p1__99_SHARP_` against our `p1__98_SHARP_` in
`core$preserving_reduced$fn__1`, `p1__6_SHARP_` against `p1__4_SHARP_` in
`main$repl_opt$fn__1` -- so those files consume fewer. The two are opposite
signs and cannot be one rule.

**ORDER is 9 and 6 of them are `extend`/`extend-protocol` impl fns** --
`core/protocols$fn__17`, `data$fn__12`, `instant$fn__2`, `java/io$fn__48`,
`$fn__50`, `$fn__55` -- which is the structural gap the previous round
priced: `CloiureSugar.merged` is never called on a form that goes through
`CloiureSugar.top`, because a top spans several methods whose `SPLITS` and
`MERGES` would be mixed.

## The SHIFT family, and the 63 left of it (2026-09-04)

**`class=2720 differing=605 -> 570`, 35 classes gained and 0 lost, and the
`LineNumberTable` tier moves in one place: SHIFT 98 -> 63, of which SHIFT-1 goes
40 -> 9.** COUNT 101 and PC 78 do not move by one class; MIXED goes 213 -> 211
and SAME 112 -> 114, which is two classes whose lines are now right and whose
`SourceDebugExtension` or `LocalVariableTable` is not. The rule is in
`doc/RULES.md`, "A def's line is in the `bindRoot` its `setMeta` opens".

SHIFT means every `LineNumberTable` entry is off by one constant delta with the
pcs equal, which is the pure placement family. The classifier is
`.tmp/shift.py`, 70 lines over batched `javap -v`: pcs differ is PC, a
different number of entries is COUNT, all deltas zero is SAME, one non-zero
delta is SHIFT and anything else is MIXED. It runs the whole differing set in 10
seconds.

**31 of the 35 are one form.** `cloiure/pprint/cl_format.clj:1327`'s
`(defdirectives ...)` was `SHIFT-1` for its whole `pprint$fn__20` through
`$fn__53` family; `cl_format__init.load()` carries 70 entries at 1327 and
`CloiureNs.itemLine` matched them against the `setMeta` item's range rather than
the `bindRoot`'s. The other four are `cloiure/math__init`,
`cloiure/instant$fn__3`, `cloiure/java/javadoc$fn__2` and
`cloiure/pprint$fn__3`, each a `def` that now starts on its own line.

**The 63 that are left partition into six named things and nine singletons**,
and only two of the six are placement work.

| delta | classes | what it is |
| --- | ---: | --- |
| `+3` | 10 | 8 are the `definline` family, priced unreachable; 2 are `core_deftype.clj` |
| `-1` | 9 | macro expansions -- `core$fn$psig`, `core$ns$fn__2`, `pprint$single_defn`, `test$test_vars` |
| `+1` | 8 | 1 `gvec` `reify`, 7 singletons in `core`, `main`, `reflect`, `repl`, `reducers` |
| `-6` | 6 | 5 are `cloiure/reflect/AsmReflector`'s `proxy` methods, one form |
| `-2` | 5 | `core$import`, `core$ns`, `pprint$init_cap_writer`, `test$test_vars` |
| `+2`/`+4`/`+5`/`+6`/`+7` | 11 | 7 of them are `gvec.clj`'s `ams` ladder and 4 `io.clj`'s |
| `-40`/`-135`/`-168` | 7 | `cl_format.clj`'s directive closures, inside the form now placed at 1327 |

**The `+N` ladders are the compaction side and padding cannot reach them.**
`cloiure/core$reify__1` through `$reify__7` read `+7, +6, +5, +4, +3, +2, +1`:
`gvec.clj:506-514`'s `(def ^{:private true} ams {:int (mk-am int) ...})` is
eight `reify`s the reference spreads over 507 to 514 and we write on one line,
so each is below the reference by exactly its distance from the last.
`cloiure/java/io$fn__20` through `$fn__23` are the same shape at `+7, +6, +5,
+2`. `Lines.to()` pads forward only, so both want a more compact emission or a
cut inside the form, not a placement between forms.

**The three deep negative deltas are one form and they are now reachable for the
first time.** `pprint$fn__26$fn__2` through `$fn__5` at `-40`,
`pprint$fn__38$fn__1`/`$fn__2` at `-135` and `pprint$fn__41$fn__1` at `-168` are
all inside `cl_format.clj`'s `(def directive-table (hash-map ...))`, whose text
is 280 source lines written on one. `doc/DEAD-ENDS.md`'s "The cut machinery
reaches a top-level form that is not a `defn`" priced giving the `(def ...)` arm
of `writeClass` its cuts at **0 classes moved**, and its stated reason was that
the form is written at its own end line so no cut inside it can reach a line
below. That reason no longer holds for this form: it is written at 1327 with its
paren padded to 1606, and the 280 lines between are now addressable. It was not
tried in this round.
## `STRUCT-large` and `CONSTONLY` are not one fact, and the delta mass is one file (2026-09-04)

**The hypothesis was that both families are `const__N` renumbering off a
different `__init.load()` form order, 74 classes on one cause. It is false, and
three measurements say so.** Re-measured at `cf5b0184`, `class=2720
differing=617`, which partitions as INSTR 288, LINES 286, ATTR 40, ABSENT 3 --
the same 288 and the same ten families as the reading at `8a1d98d6`, so nothing
below moved with the two placement rounds between them.

**`cloiure/core__init` is 96012 instructions against the reference's 75644**, and
it carries **20582 of the 29749** in the whole tier's two-way delta. Normalised
and diffed line by line the reference's stream is very nearly a sub-multiset of
ours: **21541 added, 1173 deleted, over 1549 hunks**, of which **601 are
ours-only and every one of the 601 builds a 4-element `Object[]`, calls
`RT.map` and calls `withMeta`**. A renumbering adds no instructions, so whatever
this is, it is not the pool order.

**It is the reader's `:line`/`:column` on the literal quoted `:arglists` list,
and a two-line probe reproduces it.** Every string constant in `core__init` has
the same use count on both sides -- `arglists` 562, `doc` 529, `added` 524,
`static` 320, `x` 231, `tag` 225 -- **except** `line` 623 -> 1304, `column` 623
-> 1304 and `file` 585 -> 655. Compiled with the module's own compiler,

```clojure
(defn foo "doc" {:added "1.0" :static true} ([x] x) ([x y] y))
```

gives a `__init` of **165 instructions with one `line` constant**, and

```clojure
(def ^{:arglists (quote ([x] [x y])) :doc "doc" :added "1.0" :static true} foo (fn* foo ([x] x) ([x y] y)))
```

gives **193 with two**. The extra 28 are
`PersistentList.create(...).withMeta({:line 2 :column 25})` wrapped around the
`:arglists` value: `LispReader` attaches `:line`/`:column` metadata to every
*list* it reads, so a literal quoted arglist keeps it, where `defn` builds its
`:arglists` programmatically out of `sigs` and the list it produces carries no
metadata at all. **The family is confined to `cloiure/core.clj`**, the one file
`writeBootstrap` writes as `(def ^{...} name (fn* ...))`; every other namespace
is emitted with `defn` and does not have it.

**Reaching it is worth one class.** `core__init` is a single class file, so
closing 69% of the tier's delta mass moves `differing=` by 1. The change it
wants is `writeBootstrap` emitting `defn` below the point where `defn` is
defined, which is a large change in a file other rounds are live in, and there
is no spelling of the metadata map that avoids the reader: `'([x])`,
`(quote ([x]))` and any other literal list all take the same `:line`/`:column`.

**`cloiure/repl__init`, the second largest at 815, is the same tier and the
opposite sign.** `line` and `column` go **35 -> 17** and `doc` **28 -> 16**
while the instruction count goes 2964 -> 3351: we build *fewer* metadata maps
there and more of everything else. Two `__init` classes, two different facts, so
`STRUCT-large` is a size bucket rather than a family.

**`CONSTONLY` is not one shift either.** Comparing the `const__N` field indices
of all 31: `cloiure/core$load_one` is `const__0` -> `const__1` with the
instruction stream otherwise identical, `core$resolve_unqualified_class_tag` is
`const__0` -> `const__9` and `core$_SLASH_` `0` -> `2`, but
`pprint$convert_ratio` is `5` -> `4`, `pprint$rtrim` `8` -> `6` and
`pprint$pprint_set$fn__1` `[0,1,9,11,13]` -> `[0,1,5,11,13]`. The shifts go both
ways, so no single missing or extra registration explains them, and **13 of the
31 have identical indices on both sides**, which means their whole difference is
the constant pool. The numbering is per fn class and follows how many constants
that body's own analysis registers, so it is downstream of the emitted form's
shape -- the same causes that populate `SLOTS` and ATTR's `NAME`.

**What that leaves.** `STRUCT-large` 43 and `CONSTONLY` 31 are both *effects*
rather than causes, and neither should be targeted as a family. The mass in
`core__init` has a named mechanism and a one-class payoff; everything else in the
two buckets is one file at a time.

## `NUMBER`, `ORDER` and `OURCLEAR`, partitioned (2026-09-04)

Measured at `cf5b0184`, `class=2720 differing=617`, INSTR 288. None of the three
is one fact, and each partition below is over its whole membership.

**`NUMBER` is 8 and it is two facts, neither of them the `:arglists` reader
metadata that explains `core__init`.** Four are a **placement line**:
`java/javadoc$loading__1__auto____1` reads `bipush 12` where ours reads `9`,
`java/shell$loading__1__auto____1` 14 against 10, `pprint$loading__1__auto____1`
30 against 28, and `java/basis/impl__init` `41,45` against `39,46`. The other
four are a **`:column`**, and they are the price of the top-level packing rules:
`cloiure/test__init` reads `iconst_1` four times where ours reads four different
`sipush`, and `pprint/pprint_base__init` reads `iconst_1` ten times against our
`bipush 37` ten times. Column 1 is a top-level form that starts a line; our
`sipush 246` three times over is three forms packed onto one line by "a top
whose own line is at or before the cursor joins the current line" and "no blank
line between top-level forms outside the bootstrap". **Those rules trade a
`LineNumberTable` entry for a `:column` constant**, and unpacking to close these
four would reopen the 17 and 20 classes they were each worth. A trade, not a
fix.

**`ORDER` is 22 and it is four facts.** Comparing the two instruction streams
with pool indices and `const__N` normalised and aligning them with a sequence
matcher: **15 are one contiguous block relocated inside a method body**, 9 of
them earlier in ours and 6 later; **3 are `<clinit>` constant-registration
order**; **2 are the closure-field order in `<init>`**; and 2 need three or more
hunks.

**The 15 are one question -- where a `let` opens -- answered wrongly in both
directions.** `cloiure/core$subseq`'s five-argument arity is
`(when-let [[e :as s] (. sc seqFrom start-key true)] (take-while (mk-bound-fn sc
end-test end-key) (if ((mk-bound-fn sc start-test start-key) e) s (next s))))`,
so the reference runs the destructuring `RT.nth` at pc 40 and `mk-bound-fn` at
pc 68. Ours emits `(let [temp__2__auto__ ...] (if temp__2__auto__ (take-while
(mk-bound-fn sc end-test end-key) (let [[e :as s] temp__2__auto__] ...)) nil))`
-- the destructuring `let` pushed inside the argument that reads it rather than
wrapping the call -- so the two run in the other order. `core$rsubseq` is the
same form. This is the **start**-of-scope mirror of ATTR's `RANGE`, which is
about where a `let`'s scope ends, and the evidence is the same
`LocalVariableTable` plus the bytecode order.

**The 3 `<clinit>` ones are `CONSTONLY`'s mechanism seen from the other side.**
`cloiure/core$generate_class$to_types__1` registers `cloiure.asm.Type` as
`const__5` and `0L` as `const__6`, and ours registers them the other way round;
`generate_proxy$to_types__1` and `pprint$inc_s` are the same three instructions
moved. The class lands in `ORDER` rather than `CONSTONLY` only because the
normalised token multiset is unchanged.

**`OURCLEAR` is 6 and it is three facts.** Three are **two extra
`aconst_null; aload_0; putfield`** in a `for`'s iterator fn --
`core$maybe_min_hash$iter__1__1$fn__1$iter__2__1$fn__1`,
`pprint$map_params$iter__1__1$fn__1` and `pprint$tuple_map$iter__1__1$fn__1` --
so ours clears two closure fields the reference keeps. One is
`tools/deps/interop$invoke_tool` with three extra local stores. **The other two
closed this round**: `core$set_agent_send_executor_BANG_` and
`set_agent_send_off_executor_BANG_` had `+aload_0 +pop`, which is
`(do (set! (. C f) v) v)` where the source wrote `(set! (. C f) v)`;
`doc/RULES.md`, "`set!` on a Java field is its own value", has the rule.
`differing=617 -> 615`, 2 gained and 0 lost.
### `SLOTS` is a `let` nesting, and half of it is closed (2026-09-04)

**The slot a Cloiure local gets names the `let` nesting it was written in**, so
`SLOTS` is not a numbering defect: `Compiler.LetExpr.parse` saves and restores
`NEXT_LOCAL_NUM`, and a binding registered after an inner `let` has closed takes
that inner `let`'s slot back. `cloiure/pprint$write` gives `base-writer` slot 5
-- `condp`'s `pred__`'s slot -- because `condp` expands inside `base-writer`'s
own initialiser; the round puts all four bindings in one vector and lands at 7.

Measured at `9069a4a2` over the family's 41 classes, by the sign of the first
slot pair that differs:

| | classes | what it is |
| --- | ---: | --- |
| ours lower | 19 | a binding rendered *inside* the next binding's initialiser |
| ours higher | 15 | a binding the original scopes to the next initialiser, or to nothing at all |
| swap | 2 | two bindings in the other order, `2 <-> 1` |
| no counterpart | 5 | a load with nothing to pair it against; not a slot question |

**`CloiureBody.hoisted` closes the first row and the guard is the slot itself**
-- strictly below means still live, so sibling; equal means the counter was
restored, so nested. `class=2720 differing=617 -> 609`, 8 byte-identical and 0
opened, and all 19 lose their slot delta: 13 come back with no `Code` difference
at all and 6 with one that carries no slot. `doc/RULES.md` has the rule,
`doc/DEAD-ENDS.md` the symmetric sink that cost 7 and gained none, and
`doc/OPEN-THREADS.md` the 22 left with a cause read for two of them.


## `residue` is five markers of one question, not 81 facts (2026-09-04)

**Measured at `c193100d`, `class=2720 differing=603`, INSTR 286, `residue` 81.**
The exact-signature method that produced the ten-family table is exhausted here:
the 81 carry **65 distinct signatures**, the largest shared by 2 classes. What
separates them is a *marker* classifier rather than a signature, and two
independent ones agree that the bucket is small and old.

**The first is structural, and every class is in exactly one.**

| marker | classes | what it is |
| --- | ---: | --- |
| CLEARS | 30 | the delta is only loads, stores, `aconst_null`, `pop`, `goto`, `dup`, `checkcast` |
| REST | 28 | something else in the delta as well |
| DEAD | 14 | the two sides carry a different number of ASM dead blocks |
| CONSTBUILD | 5 | `anewarray`/`aastore`/`putstatic` constant construction |
| NUMLOCAL | 4 | push-constant opcodes on top of loads and stores |

**The second is causal and partitions the same 81 exactly**, by asking what the
delta says about one local:

| cause | classes | what it is |
| --- | ---: | --- |
| LOST-CLEAR | 20 | the reference clears a local we do not |
| PRIMLOCAL | 20 | one side has a primitive local where the other has an object |
| SLOTSHIFT | 18 | the slot indices alone |
| EXTRA-CLEAR | 17 | we clear a local the reference does not |
| BOUND-NOT-POPPED | 6 | the reference `pop`s a value we `astore` into a local |

20 + 20 + 18 + 17 + 6 = 81. **Four of the five are the same question the rest of
the tier already asks** -- where a binding opens, what type it has and when its
last read is -- because Clojure clears a local *at its last read* and never
clears a primitive. `SLOTS` 43, `ORDER`'s 15 body relocations and ATTR's `RANGE`
are the same fact seen through the slot number, the instruction order and the
scope end. So `residue` is not a source of new families and should not be
assigned as one.

**`BOUND-NOT-POPPED` is the exception, and it is 6 classes with a mechanism of
its own.** `cloiure/core$extend` has four `pop` in the reference against four
`astore 9`/`astore 11` in ours, `core$emit_protocol$fn__2` two of each,
and `core$fn$psig__1` and `core$_cache_protocol_fn` the same shape: the source
evaluates a value for effect and we bind it to a local nothing needs.

**`DEAD` is the readable marker and it names the largest mechanism in the
bucket.** ASM's `MethodWriter` replaces an unreachable basic block with `nop`s
and an `athrow` when it computes frames, so counting adjacent `nop; athrow`
pairs counts dead blocks: 10 classes have more in ours and 4 more in the
reference. **The 10 are the continuation duplicated into both arms of an `if`.**
`cloiure/string/escape` is the worked example: the source is

```clojure
(if-let [replacement (cmap ch)] (.append buffer replacement) (.append buffer ch))
(recur (inc index) buffer)
```

and we emit `(if-let [replacement (cmap ch)] (do (.append buffer replacement)
(recur (inc index) buffer)) (do (.append buffer ch) (recur (inc index)
buffer)))`. Both arms then leave by the back edge, the join is unreachable, and
ASM writes `nop nop athrow` where the reference has one back edge and no dead
block. `doc/DEAD-ENDS.md` has two attempts at hoisting that shared `recur` and
what each measured.

## `DEAD`'s duplicated `recur` and `BOUND-NOT-POPPED`, both closed as answers (2026-09-04)

**The site was one print away and the print settles it.** A `getenv`-gated line
at `ifCore`'s `iff` construction, on a single decompile of the module, printed
`thenFalls`, `elseFalls`, both merges, both `reached` flags and the last 34
characters of each arm wherever both arms mention `recur`. **3443 sites, and 75
of them across 17 classes have both arms ending in the *identical* `(recur
...)`.** All 75 are in one uniform state -- `tf=false ef=true ctm=false
cem=false ctr=false cer=false` -- so the shape is built where it was looked for
and the two earlier patches missed only because their guard demanded that
neither arm fall. The else arm *does* fall, and its `recur` is the continuation
that `joinArm(b, armTail(...))` appended; the then arm reached its own identical
`recur` through `hopTarget`. The 17, with their site counts:
`pprint$pprint_ns_reference$fn__1` 24, `core/server$remote_prepl$fn__1` 16,
`core$add_annotations`, `core$assert_same_protocol` and `main$repl` 4 each, and
2 each in `core$->`, `core$->>`, `core$ctor_sigs$iter__1__1$fn__1$fn__1`,
`core$filter$fn__2`, `core$fn__30`,
`core$generate_proxy$iter__1__1$fn__1$iter__2__1$fn__1$fn__1`,
`pprint$write_initial_lines$fn__1`, `repl$find_doc`, `string$escape`,
`test$test_vars$fn__1` and `$fn__2`, with `core$fn__58` at 1.

**Hoisting it produces the source's own shape and moves nothing.** With the
guard corrected to `ct.merge == null && ce.merge == null && !ct.reached &&
!ce.reached`, `cloiure/string/escape` comes back as `(let [temp__1__auto__ (cmap
ch)] (do (if temp__1__auto__ (let [replacement temp__1__auto__] (.append buffer
replacement)) (.append buffer ch)) (recur (inc index) buffer)))` -- one back
edge, no dead block, the statement `if` the source wrote. Measured against the
595 baseline it is **0 gained and 0 lost**: every one of the 17 differs for
other reasons as well, so removing the duplicated back edge is absorbed. It also
costs one `if-let` -- **45 to 44 over the 45 emitted files** -- because
`CloiureSugar`'s `if-let` matcher wants `(let [temp] (if temp (let [x temp] A)
B))` as the whole form and the hoisted `do` breaks the match. Two fidelity
effects in opposite directions and no measured movement, so it is **declined**
rather than parked: `doc/DEAD-ENDS.md` has the three attempts and their cost.

**`BOUND-NOT-POPPED`'s 6 are `STMTIF` seen through the local allocation, not a
new mechanism.** `cloiure/core_deftype.clj`'s `extend` is `(doseq [[proto mmap]
...] (when-not (protocol? proto) (throw ...)) (when (implements? proto atype)
(throw ...)) (-reset-methods ...))` and comes back as `(doseq [...] (if
(protocol? proto) (if (implements? proto atype) (throw ...) (-reset-methods
...)) (throw ...)))`; `-cache-protocol-fn` is `(when-not f (throw ...))` before a
`set!` and a value, and `fn`'s `psig` opens with `assert-args`. The reference's
four `pop` are the discarded `nil` of those guards and our four `astore` are the
locals the folded continuation needs. The discriminator for the family is
already recorded -- an `aconst_null` immediately followed by `pop`, 26 of 26
classes and 37 of 39 sites -- and it is blocked behind `armTail` for the same
reason the duplicated `recur` was: the question is asked after the continuation
has been folded in.

## COUNT and PC are not a placement front: 159 of 175 differ in the instructions (2026-09-05)

**Over master's `class=2720 differing=550`, the `LineNumberTable` partition is
MIXED 202, SAME 109, COUNT 101, PC 74, SHIFT 61 and 3 with no counterpart.**
COUNT and PC were the two unowned blocks. Classifying each member by whether
`javap -p -c -constants` with pool indices normalised agrees settles both at
once: **PC is 73 of 74 an instruction difference and COUNT is 86 of 101**, so
**159 of the 175 belong to whoever reads the emission back and not to the line
placement at all.** `.tmp/countpc.py` is the classifier.

**COUNT, by the sign and size of the difference.** A COUNT member has a
different *number* of `LineNumberTable` entries, which means the emitted source
has an extra or a missing sub-form -- Clojure writes one entry per form it
compiles.

| bucket | classes | example |
| --- | ---: | --- |
| instructions differ, `+1` | 24 | `core$case`, `core$cond`, `core$defmacro` |
| instructions differ, `-1` | 21 | `core$chunk_cons`, `core$defn__1` |
| instructions differ, `+2` | 11 | `core$cond__GT_`, `server$remote_prepl$fn__1` |
| instructions differ, `+3` to `+5` | 9 | `core$add_annotations`, `core$emit_defrecord` |
| instructions differ, `-2` to `-10` | 7 | `core$generate_interface`, `core$max_key` |
| instructions differ, `+8` and above | 12 | every `__init` -- `cl_format__init` `+72`, `core_proxy__init` `+64`, `repl__init` `+60`, `genclass__init` `+35` |
| **instructions identical** | **15** | below |

**The 15 that are line-only are three families and every one is named.** Five
have an entry the reference does not: `core$PrintWriter_on` reads `[561]` and we
read `[561, 584]`, `core$promise` `[7290]` against `[7290, 7301]` -- an extra
sub-form on a line the reference never names. Four have one fewer:
`core$array_map` loses 4391, `server$validate_opts` loses 54,
`pprint$capitalize_word_writer$fn__3$fn__1` loses 1145 -- a sub-form the
reference records as its own form and we fold away. Six have the **same set of
lines and a different number of entries**: `core$partition_all$fn__1` 3 against
4 at 7439, `io$fn__33` 6 against 7 at 233, and `core/ArrayChunk`,
`core$seq_to_map_for_destructuring`, `process$start` and
`pprint$capitalize_string$fn__1` -- one expression emitted as two sub-forms or
two as one, on the line it already occupies. Only the third family is cheap: it
needs no line at all, only the right number of sub-forms.

**PC is one class.** 73 of the 74 have differing instructions and are INSTR
wearing a different label. The one that is not is
`cloiure/core$drop_while$fn__1$fn__1`: identical instructions, **15 entries on
both sides, the same set of lines** `[2968, 2969, 2970, 2973, 2977]`, and the
pcs differ -- the same lines attached to different offsets, so the sub-forms of
one body are emitted in a different order. That is a body-ordering question and
not a placement one.

**By file, both tiers are `cloiure/core.clj` and the `__init` classes.** COUNT
is `core.clj` 37, twelve `__init` classes, `cl_format.clj` 9, `server.clj` 6,
`main.clj` 6, and 3 each in `core_deftype.clj`, `genclass.clj`, `gvec.clj`,
`process.clj` and `test.clj`. PC is `core.clj` 33, `dispatch.clj` 7,
`core_print.clj` 6, `core_deftype.clj` 5, `cl_format.clj` 5,
`pretty_writer.clj` 4.

**What this means for the line front.** The placement-reachable population is
MIXED 202, SAME 109, SHIFT 61 and the 16 above -- not 550 and not 175 more than
that. An `__init` class in COUNT is the strongest signal in the table: it
carries one entry per top-level form of its file, so `cl_format__init` at `+72`
says the emitted `cl_format.clj` has 72 sub-forms its source does not, which is
the same `(defdirectives ...)` expansion the SHIFT work has already priced as a
resugaring rather than a placement.
## The ATTR tier of the clj half, a cause per sub-family (2026-09-04)

Measured at `9069a4a2`, `class=2720 differing=617`, ATTR 40 -- the classes whose
`LocalVariableTable` differs and whose instructions do not. Partitioned by
comparing the two tables entry for entry: equal as multisets is `ORDER`, the
same ranges with different names is `NAME`, the same names with different ranges
is `RANGE`, anything else `MIXED`.

| sub-family | n | cause | state |
| --- | ---: | --- | --- |
| RANGE | 16 | where the emitter closes a `let`, against where the source did | open, and much larger than 16 |
| ORDER | 9 | a `let` we nest that the source wrote as one | **5 closed**, 4 left |
| NAME | 8 | two gensym counters, both downstream of something else | 4 unreachable, 4 downstream of an erased call |
| MIXED | 7 | both of the above in one class | open |

**`ORDER` is `LetExpr.doEmit` visiting its bindings after the body**, so a
nested `let`'s entries come first: `(let [a x b y] B)` reads `a, b` and
`(let [a x] (let [b y] B))` reads `b, a`. Five closed by giving
`CloiureSugar.top` the `SPLITS`/`MERGES` an arity already had -- see
`doc/RULES.md`. The four left are `core/server$start_server$fn__2$fn__1`,
`instant$fn__2` (a `def` whose value is `((fn [] (let ...)))`, so it goes
through the `Def` writer's two-argument `sugared` and never sees a `Top`), and
`pprint$fn__27$fn__1` and `$fn__40$fn__2`, whose groups interleave rather than
nest.

**`RANGE` is one question asked from both ends, and the instructions are
identical either way, which is the whole reason the tier exists.** 10 classes
close the `let` too late and 6 too early.

- *Too late* is `CloiureBody.oneExprent`'s `"(let [" + name + " " + init + "] "
  + out + ")"`, which puts the **whole continuation** in the body.
  `cloiure/core$print_tagged_object` is the shape in one line: the source is
  `(let [c (class o)] (if (.isArray c) ...))` followed by four more `.write`
  calls, and we emit `(let [c (class o)] (do (if ...) (do ... )))`. Reference
  `c@36+58`, ours `c@36+138`; `print_throwable`'s nine entries are all 12 to 15
  longer for the same reason.
- *Too early* is the same `let` sunk into an argument.
  `cloiure/genclass$the_class` has `(let [strx (str x)] (RT/classForName (if
  ...)))` and we emit `(RT/classForName (let [strx (str x)] (if ...)))`, so the
  scope closes six bytes early, before the `invokestatic` -- reference
  `strx@116+48`, ours `116+42`. `pprint$pprint_ns_reference`'s nine entries are
  each exactly one short of the reference's.

**The evidence is exact and unused: the reference's own `end`.** What is missing
is a way to spend it -- the continuation arrives at `oneExprent` as a single
string from `rest.get()`, and `doc/DEAD-ENDS.md`'s "The mirror of the `let`
hoist does not sink" is what a rule that reaches into that string costs.

**`NAME` is 8 and neither half is a naming rule.** The four `emit-defrecord`
`vec__N` run **one too high** and the four reader `p1__N#` **one to two too
low**, and the opposite signs are two different counters.

- The `vec__` four are `core$emit_defrecord$irecord__1`, `$eqhash__1`,
  `$iobj__1` and `$ijavamap__1`, at `vec__1/2/3/6` against our `2/3/4/7`.
  `gensym` is numbered per prefix within one top-level form
  (`Compiler.startForm` clears `FORM_NAMES` per form), so a uniform +1 is one
  extra `vec__` minted before all six. Scanning the pool of every
  `core$emit_defrecord*` class for `vec__N` names it: the reference gives
  `vec__7` to `core$emit_defrecord` itself and we give it `vec__1`. That is the
  `(let [[i m] (-> [interfaces methods] irecord eqhash ...)] ...)` the source
  writes **inside** the `letfn`, and `CloiureSugar.merged` flattens it into the
  same `let` that binds the six fns. `let` calls `destructure` on its whole
  binding vector before any `fn` in it is macroexpanded, so merging moves that
  one `gensym` from after the six to before them. **This is the one `ATTR`
  class where `merged` is over-merging rather than under-merging**, and
  `doc/DEAD-ENDS.md` records the split-key correction that fails to reach it.
- The `p1__` four are reader auto-gensyms, numbered per *compilation unit*
  (`Compiler.unitID("garg/p1")`). `main$repl_opt$fn__1` reads `p1__6_SHARP_`
  against our `p1__4_SHARP_` and is **unreachable**: `main.clj` has two
  `#(dissoc % :in)` forms inside a `#_` reader discard at `:294` and `:334`,
  which the reader reads -- minting two garg ids -- and throws away, so no class
  file records them. The other three, `core$with_redefs$fn__1`,
  `$preserving_reduced$fn__1` and `$run_BANG_$fn__1`, are **one fact and it is
  not in this tier**: `with-redefs-fn`'s `#(.getRawRoot ^Var %)` comes back as
  `(fn [p1__97#] p1__97#)` with the `.getRawRoot` erased, `#()` cannot spell an
  identity, so the reader mints nothing there and every `p1__N#` after it in
  `cloiure.core` runs one low. `core$with_redefs_fn$fn__1` is `CODE+LNT+LVT+POOL`
  -- fix the erasure and the three follow.

**`MIXED` is `ORDER` and `RANGE` in one class**, and six of the seven are the
same split-let: `pprint$pprint_defn` and `pprint$pprint_ns` have one
fifteen-binding `let` in the reference (starts 18 through 226, strictly
increasing, so one run) and we split the last three -- `vec__3`, `attr_map`,
`stuff` -- into an inner `let` that also ends one byte early. `core$fn`,
`pprint$pprint_map`, `test$test_vars` and `main$report_error$fn__2` are the same
shape; `pprint$readable_character` is `condp`'s `pred__`/`expr__` pair, already
priced under the `doseq` round.
## `NAME` closes to one, and the eight were never one family (2026-09-04)

Measured with the java half held fixed -- the same emitted `.clj` AOT-compiled
against one build's own java classes, which isolates an emitter change from a
module rebuild -- **`differing=552 -> 545`, seven gained and none lost.**

| was | n | now |
| --- | ---: | --- |
| `core$emit_defrecord` `vec__N` one high | 4 | 3 byte-identical, `$ijavamap__1` left with a `LineNumberTable` at 249 against 181 |
| `cloiure.core` `p1__N#` one low | 3 | all 3 byte-identical |
| `main$repl_opt$fn__1` `p1__N#` two low | 1 | unreachable and staying that way |

**The seventh class closed is not an `ATTR` class at all**:
`core$with_redefs_fn$fn__1` was `CODE+LNT+LVT+POOL`, and it is the *cause* of
the three `p1__` classes rather than a member of their family. An erased
`.getRawRoot` degenerated `#(.getRawRoot ^Var %)` into an identity `fn`, `#()`
cannot spell an identity, so no `garg` id was minted and the per-compilation-
unit counter ran one low from there on. **A `NAME` defect whose cause is an
erasure two tiers away is the shape to expect for the rest of them**: the
counter is a function of the whole emitted file, so anything that consumes one
fewer reader gensym anywhere above shows up as a name.

`main$repl_opt$fn__1` stays open on the same reasoning and cannot be fixed:
`main.clj:294` and `:334` hold `#(dissoc % :in)` inside a `#_` reader discard,
the reader reads them -- minting two ids -- and throws the forms away, so no
class file records them. Two low, permanently.
## The front by instruction mass, and the 79.5% nobody had priced (2026-09-05)

**Ranked by how many instructions differ rather than by how many classes do, the
clj half is six classes wide.** `test/classify/mass.py` sums the two-way
`javap` multiset difference over the 547 differing classes at `dc68156d` --
28971 instructions -- and partitions them by marker:

| family | delta | share | classes |
| --- | ---: | ---: | ---: |
| `META` -- a list constant our text writes carries reader line/column | **23041** | **79.5%** | 18 |
| `RECURDUP` -- ours writes a recur the reference shares | 2643 | 9.1% | 22 |
| `OTHER` | 2124 | 7.3% | 463 |
| `SLOTS` -- loads and stores only | 836 | 2.9% | 24 |
| `SYNTAXQUOTE` -- one extra `Symbol` constant | 225 | 0.8% | 16 |
| `RECURSHARE` | 102 | 0.4% | 4 |

`cloiure/core__init` alone is **20586, 71.1% of the whole front**, and 463 of
the 547 classes carry 7.3% between them. **`differing=` and instruction mass
rank the front in almost opposite orders**, which is why both numbers are worth
keeping.

**`META` is one construct and it is exact, from the compiler's own source.**
`LispReader.ListReader` attaches `{:line :column}` to **every non-empty list it
reads** (`LispReader.java:1245-1256`), and `Compiler.ObjExpr.emitValue` emits
`checkcast IObj; <the meta map>; checkcast IPersistentMap; invokeinterface
withMeta` for **any constant that is an `IObj` with non-empty meta**
(`Compiler.java:5924`). So a list constant written literally in source always
costs a `withMeta` call and a `{:line :column}` map constant, and **there is no
spelling of a list literal that avoids it** -- `^{...}` merges rather than
replaces, and anything built with `list` is a runtime call rather than a
constant.

**The reference does not pay it because `defn` builds its `:arglists` at
macroexpansion time.** `core.clj:319` is `m (conj {:arglists (list 'quote (sigs
fdecl))} m)`, and the seq `sigs` returns was never read from text, so it carries
no metadata. The round emits the expanded `def` with `:arglists '([x] [x y])`
written out, the reader attaches line and column to it, and every one of those
becomes a constant map and a `withMeta`.

Measured: `cloiure/core.clj` has **37** quoted lists in the original and **642**
in the round. Build-wide over the 2717 classes both builds name, `IObj.withMeta`
is **692** in the reference against **1356** in the round and the `:line`
constant **1559** against **2214**. `core__init` alone carries **+611**
`withMeta`, **+681** `{:line :column :file}` maps, **+1454** `RT.keyword` and
**+1362** `Integer.valueOf`, for 20477 extra instructions against 109 missing --
about 30 instructions per site, and `repl__init` agrees at 601 extra over 21
sites.

**The only route to it is resugaring `def` plus `fn*` back into `defn`**, since
that is the only way the arglists list stops being read from text. That is a
multi-round change -- it moves every `def` in every file, and with them the line
placement, the gensym positions and the generated class names -- and it should
not be attempted as a patch. It is, on this measurement, worth more than
everything else on the front combined.

## The COUNT tier's line-only half, and the 7 the unboxing closed (2026-09-05)

**COUNT and PC were 93 and 81 at `differing=538`, and 16 of the 174 had
identical instructions.** Those 16 were the only members either tier could offer
the line front; `test/classify/entrydiff.py`-style alignment of the two
`LineNumberTable`s by pc says what each has that the other does not, and the
answer partitions them into four questions rather than one.

| family | classes | what the extra or missing entry sits on |
| --- | ---: | --- |
| a probe-only entry on an `invokevirtual` | 7 | a `<Box>.<prim>Value()` the compiler inserted and we wrote out -- **closed** |
| a ref-only entry on a `getstatic` | 4 | `core$array_map` pc 0, `seq_to_map_for_destructuring` pc 54, `server$io_prepl` pc 79, `process$start` pc 165 |
| a ref-only entry on an `invokestatic` | 1 | `core$expand_method_impl_cache$fn__2`, two of them |
| the same pcs carrying different lines | 3 | `server$validate_opts` reads 51 where the reference reads 54 over nine entries; `pprint$init_cap_writer$fn__3` and `capitalize_word_writer$fn__3$fn__1` |
| identical entries at different pcs | 1 | `core$drop_while$fn__1$fn__1`, sub-forms emitted in a different order |

**The first family closed whole**: `doc/RULES.md`, "A host call's unboxing is the
compiler's too", 7 gained and 0 lost, `538 -> 531`. It is a *fidelity* fix that
`differing=` happened to be able to see, which is the exception rather than the
rule on this tier -- the same class of correction on class literals is
measurable only on mass.

**The `getstatic` four are the interesting remainder.** A `getstatic` carrying a
line entry is `StaticFieldExpr.emit`, which Clojure writes for `(. Foo BAR)` and
for a `Foo/BAR` symbol alike; the reference has the entry and we do not, so what
we emit in that position is not a static field read at all. `core$array_map`'s
0-arity is `([] (. cloiure.lang.PersistentArrayMap EMPTY))` and its reference
entry is at **pc 0**, the first instruction of the method. Not chased.
## The clj half re-partitioned at `4340bc5f`, 531 differing (2026-09-05)

**The partition every agent has been assigned from was measured at 714 and
refreshed at 538; nine rules have landed since. This is the whole of it at
`class=2720 differing=531`, one class to one family, tiers and mass together.**
The classifier is `.tmp/partition.py`: `javap -v -p -c -constants` with
pool indices normalised, the section that differs decides the tier, and the
two-way multiset delta of the opcode stream -- `const__N` normalised, jump
operands collapsed -- decides the family and the mass.

**Read the tiers and the mass together, because they rank the front in almost
opposite orders.** 7 classes carry 77.8% of the delta and 468 carry 10.2%.

| tier | classes | what differs |
| --- | ---: | --- |
| CODE | **252** | the instructions |
| LINES | **227** | `LineNumberTable` and/or `SourceDebugExtension` only |
| ATTR | **38** | `LocalVariableTable` and the pool, code and lines identical |
| SDE-only | **11** | `SourceDebugExtension` alone |
| ABSENT | **3** | no counterpart under that name |

**Crossed with the `LineNumberTable` delta shape (`test/classify/shift.py`),
which is what says how much of the line front is a line front at all.**

| lnt shape | CODE | LINES | ATTR | SDE | ABSENT | total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| MIXED | 40 | **153** | 17 | 0 | 0 | 210 |
| SAME | 63 | 0 | 20 | 11 | 0 | 94 |
| COUNT | 78 | 13 | 0 | 0 | 0 | 91 |
| PC | 71 | 0 | 1 | 0 | 0 | 72 |
| SHIFT | 0 | 61 | 0 | 0 | 0 | 61 |
| MISSING | 0 | 0 | 0 | 0 | 3 | 3 |
| total | 252 | 227 | 38 | 11 | 3 | 531 |

**The placement-reachable population is 227 and not 466**: 149 of the 175
COUNT-and-PC classes differ in the instructions too, which is the same reading
the 550 partition took and it has held. Inside LINES the shape is MIXED 153,
SHIFT 61, COUNT 13.

**The families, by class count and by mass.** Total delta 24300 over the 531
(`test/classify/mass.py` reports 24409 on the same list; it dumps per file where
this dumps in batches, and the 109 is that).

| family | classes | mass | state |
| --- | ---: | ---: | --- |
| LINES | 227 | 0 | the placement front, above |
| CODE-insn | 112 | 2331 | **the tail: 82 distinct signatures, largest 4** |
| ATTR-both | 26 | 0 | `LocalVariableTable` and pool |
| NILPOP-ref | 22 | 67 | the reference has an `aconst_null; pop` we do not -- the arm-continuation seam, closed |
| ORDER | 22 | 0 | the same instructions in a different order |
| CONSTN | 20 | 0 | `const__N` renumbering only -- an effect, priced 2026-09-04 |
| RECURDUP | 19 | 1894 | ours writes a recur the reference shares |
| SLOTS | 17 | 720 | loads and stores only |
| SYNTAXQUOTE | 15 | 208 | one extra `Symbol` constant -- unreachable |
| CODE-other | 12 | 0 | a field or class *name*, instructions identical |
| ATTR-lvt | 11 | 0 | |
| SDE-only | 11 | 0 | |
| META | 7 | **18978** | the reader's `:line`/`:column` on a literal list -- priced, `defn` resugar |
| RECURSHARE | 4 | 102 | |
| ABSENT | 3 | 0 | `reducers$monoid$m__1` and two `assert_valid_fdecl$fn__N` |
| LOCALS | 2 | 0 | `locals=` differs, instructions identical |
| ATTR-pool | 1 | 0 | |

**By mass the front is seven classes wide**: `cloiure/core__init` 18006 (74.1% of
everything), `core$generate_class` 992, `core$generate_proxy` 492,
`repl__init` 370, `pprint/cl_format__init` 235, `core$derive` 178,
`core$destvec_STAR_` 158. By class count it is two files: `cloiure/core` 220 and
`cloiure/pprint` 149 carry 369 of the 531, and 42 namespaces carry 47 between
them.

| namespace | CODE | LINES | ATTR | SDE | ABSENT | total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `cloiure/core` | 109 | 100 | 9 | 0 | 2 | 220 |
| `cloiure/pprint` | 67 | 53 | 19 | 10 | 0 | 149 |
| `cloiure/main` | 11 | 5 | 2 | 0 | 0 | 18 |
| `cloiure/test` | 9 | 5 | 2 | 0 | 0 | 16 |
| `cloiure/core/server` | 6 | 5 | 2 | 0 | 0 | 13 |
| `cloiure/java/io` | 1 | 12 | 0 | 0 | 0 | 13 |
| `cloiure/repl` | 4 | 5 | 1 | 0 | 0 | 10 |
| the other 45 | 45 | 42 | 3 | 1 | 1 | 92 |

**`CODE-insn` is the tail and it should not be attacked as a family.** 112
classes over **82 distinct opcode-delta signatures**, the largest holding 4
(`+bipush -bipush`, and `+ -aconst_null,astore_2,pop`). Three signatures hold 3
and the rest hold 1 or 2. Its mass is 2331, twenty averaged instructions a
class.

**`ORDER` at 22 is new as a named family and is worth a look.** The instruction
*multiset* is identical and the sequence is not: `cloiure/test/tap$print_diagnostics`
evaluates `(str "  actual: " X)`'s constant first in the reference and the nested
`(let [w (StringWriter.)] …)` first in ours, so a sub-expression the source left
in an argument is hoisted in front of it. It is the `RANGE`/"let sunk into an
argument" question of the ATTR tier showing up in the `Code` attribute rather
than in the table, and the mass it carries is zero by construction.

**`clears.py` reads 14627 in the reference against 14674 in the round**, 47
clearing stores we emit and it does not, unchanged by the two rules below.

**Re-measured after the `__auto__` collapse landed: `differing=522`, and the
partition moves by exactly the nine classes it closed.** The nine are all
`CODE-other` and `CONSTN` members of `cloiure/pprint`, so CODE goes 252 -> 243
and every other tier stands. `mass.py` goes 24409 -> 24499 over the smaller
list, the +90 being four already-differing `pprint` classes whose `locals=` count
moved; `doc/RULES.md` has why, and the emitted source is closer to the original
after it than before.
## `MIXED` in the LINES tier, 154 classes with a cause each (2026-09-05)

**Measured at `e38c134c`, `class=2720 differing=514`, whose partition is CODE
243, LINES 220, ATTR 37, SDE-only 11, ABSENT 3.** `MIXED` -- both
`LineNumberTable`s the same length with the same pcs, and the lines disagreeing
non-uniformly -- is 213 classes, of which **154 are in the LINES tier** and are
the placement front's largest block; the other 59 differ in the instructions or
the table as well and belong to whoever owns those.

**The instrument is a single `getenv`-gated dump of the placement pipeline**,
`ALLIIN_PLACEDBG=<file>` printing every `places` entry `hits()` considers with
its fate, every position `cuts()` turns into a cut or drops, and every `emit()`
decision with the cursor's line beside the cut's. 68752 records over 1293 forms,
and **the instrumented tree is `diff -rq`-identical to the round's**, so the
join is sound. Each class is joined to the form that rendered it -- the longest
`Fn` label that is a prefix of its name, else the nearest top-level form -- and
asked what the pipeline did with the reference line its first wrong entry wants.

**The shape of the disagreement, first, from the class files alone.** 127 of the
154 have the class's own opening entry **right**, so this is inner-expression
placement and not class placement; 109 have a third or less of their entries
wrong. Negative deltas outnumber positive **105 to 40**: the cursor more often
fails to reach a line than overshoots it.

| shape | classes | wrong entries |
| --- | ---: | ---: |
| `BEHIND-k` -- one uniform negative delta over a contiguous run | **55** | 114 |
| `AHEAD+k` -- one uniform positive delta over a contiguous run | 24 | 41 |
| `OWNLINE` -- the class's own first entry is wrong too | 19 | 103 |
| `DEFDIRECTIVES` -- every wrong entry reads 1327 | 17 | 130 |
| `DRIFT-` -- several negative deltas | 14 | 53 |
| `SCATTER` -- one uniform delta, non-contiguous entries | 13 | 79 |
| `DRIFT+` | 7 | 23 |
| `BOTH` -- deltas of both signs | 5 | 33 |

`BEHIND-1` alone is 28 classes: the cursor falls exactly one line behind and a
later exact cut resynchronises it, which is why these are `MIXED` rather than
`SHIFT`.

**And the cause, from the dump.** Every class is in exactly one cell.

| cause | BEHIND | AHEAD | OWNLINE | DEFDIR | DRIFT- | SCATTER | DRIFT+ | BOTH | total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| the line was never placed in that form | 18 | 3 | 7 | 17 | 1 | 1 | 0 | 0 | **47** |
| a cut fired at that line and the entry still differs | 17 | 3 | 2 | 0 | 5 | 2 | 1 | 2 | **32** |
| the cut was behind the cursor | 4 | 8 | 5 | 0 | 0 | 4 | 5 | 3 | **29** |
| the key does not occur in the emitted text | 6 | 8 | 0 | 0 | 0 | 3 | 0 | 0 | **17** |
| the cut was dropped by the monotone floor | 6 | 0 | 0 | 0 | 7 | 2 | 0 | 0 | **15** |
| the landing position is not cuttable | 3 | 1 | 0 | 0 | 1 | 1 | 0 | 0 | 6 |
| the key occurs more than once | 1 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 3 |
| the key hit and no cut followed | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| no form label | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 2 |
| total | 55 | 24 | 19 | 17 | 14 | 13 | 7 | 5 | **154** |

**24 of the 47 never-placed are already closed**: 17 are the `cl_format`
`(defdirectives …)` family, which a monotone cursor cannot reach, and 7 are
`__inliner__` classes whose `:inline` fn body `writeBootstrap` emits with no
placement at all. That leaves 23 open in the largest cause.

**`a cut fired at that line and the entry still differs` is 32 and is the
largest open cause.** It is not a filter question: the cut survived everything
and fired. `cloiure/core$add_annotation` is the shape -- line 5599 carries two
hits, `(add-annotation avec "value" vval)` at text position 121 and `"value"` at
142, and nine of the class's entries want 5599 and read 5598, so the code they
belong to is emitted from text *before* position 121. The cut is at the right
line and the wrong position, which needs a per-entry text join the class file
does not provide; the `LineNumberTable` says which pc, not which characters.

**The pipeline census is the number that reframes the whole line front.** Over
the 35343 placements the dump records:

| | count | share |
| --- | ---: | ---: |
| the key occurs exactly once and hits | 18313 | 51.8% |
| the key does not occur in the emitted text at all | 10974 | 31.1% |
| the key occurs more than once and `seconds` does not match | 5727 | 16.2% |
| a `seconds` count mismatch, no line, or beyond the bound | 329 | 0.9% |

and of the 17726 positions that reach `cuts()`, 15683 become cuts, 1113 are not
cuttable, 913 go to the monotone floor and 17 to the reach filter -- **but only
3245 of the 15683 cuts, 20.7%, ever fire.** 12438 are skipped because the
cursor is already past them. **The sentence that stood here -- "the filters are
not the bottleneck and the ordering is", with 79% of surviving cuts dying to
ordering -- is retracted by the section below**: 10308 of the 12438 want the
line the cursor is already on and are correct no-ops, and the genuine losses are
2130, 13.6%.
## The cut ordering scored against the sources, and the 79% retracted (2026-09-05)

**"79% of all valid cuts die to ordering" is wrong and this retracts it. The
real figure is 13.6%.** Of the 12438 cuts `emit()` skips, **10308 want the line
the cursor is already on** -- `cut[1] > out.line` is false when `cut[1] ==
out.line`, and a cut asking for the line the output is already on needs no
newline. `cloiure/pprint$c_write_char` is the shape: the blocker is
`(set-field this :line (inc (get-field this :line)))` at line 50 and the
"victim" is the `(inc (get-field ...))` nested inside it, also at line 50. That
is a correct no-op, not a lost cut.

| | cuts | share |
| --- | ---: | ---: |
| fired -- moved the cursor forward | 3245 | 20.7% |
| skipped, and the cursor was already on that line | **10308** | **65.7%** |
| skipped wanting an *earlier* line -- genuinely lost | **2130** | **13.6%** |
| total surviving every filter | 15683 | |

**So 13553 of 15683 cuts, 86.4%, get the line they asked for.** The ordering
question is 2130 cuts build-wide, not 12438.

**Of those 2130, the arbitration is 81.9% right and nothing cheap improves it.**
Each lost cut has a *blocker*: the last cut that fired before it in the same
`emit` pass. 1306 of the 2130 join both keys back to their `places` text (508
have a cut with no joinable key, 316 have no blocker in the pass -- the cursor
arrived from before it already ahead). Scoring those against the shipped `.clj`
by asking whether each key's text really occurs on the line it claims:

| | pairs | share |
| --- | ---: | ---: |
| a key does not occur in the source, or the form has no file | 982 | 75.2% |
| the earlier cut is right | 248 | 19.0% |
| neither line occurs in the source | 41 | 3.1% |
| the later cut is right | 33 | 2.5% |
| both right | 2 | 0.2% |

Restricted to the **127** pairs where both keys occur exactly once in the source
and the source decides between them, **the earlier cut is right 104 times and
the later 23 -- 81.9%**. A perfect arbitrator gains 23 of 127.

**Eleven candidate discriminators were scored over those 127 and none beats the
baseline.** `victim fixed` fires once, gains one and is noise; every structural
candidate is negative:

| candidate (fire = prefer the later cut) | fires | gains | loses | accuracy |
| --- | ---: | ---: | ---: | ---: |
| always the earlier (baseline) | -- | -- | -- | **81.9%** |
| victim `fixed` | 1 | 1 | 0 | 82.7% |
| victim `hard` | 9 | 3 | 6 | 79.5% |
| text gap < 20 chars | 28 | 6 | 22 | 69.3% |
| blocker not `hard` | 53 | 18 | 35 | 68.5% |
| line gap == 1 | 60 | 19 | 41 | 64.6% |
| victim key is a substring of the blocker's | 31 | 0 | 31 | 57.5% |
| line gap >= 2 | 67 | 4 | 63 | 35.4% |

**`hard` is a real signal on the blocker and still not actionable.** When the
blocker is an exact placement the earlier is right 69 times against 5 -- 93.2%;
when it is not, 35 against 18 -- 66.0%. But the policy already prefers the
earlier, so the only move `hard` licenses is preferring the later when the
blocker is *not* hard, and that loses 35 to gain 18.

## The 2130 is not one population: 70% of it is head placement (2026-09-07)

**Re-derived at `class=2718 differing=159` on `c68dacae`, the build-wide census
reads 18341 candidate positions, 350 not `cuttable`, 27 to the backward-`nail`
reach filter, 142 to the monotone floor, 17387 reaching `emit`, 3550 fired,
11654 same-line no-ops and 2183 genuinely lost** -- the same population at a
different base, with the filter columns counted at the removal site rather than
at the position.

**Split by what blocked them, over a 962-class slice decompiled single-threaded
so the dump's offsets index its own text** -- everything but `cloiure/core`,
`cloiure/pprint`, `cloiure/lang` and `cloiure/asm`, 853 blocks and 6321 cuts:

| the cut that blocked it | lost cuts | share |
| --- | ---: | ---: |
| **no cut at all -- the cursor was already past it when `emit` began** | **1180** | **69.9%** |
| a `hard` (exact) cut earlier in the same pass | 299 | 17.7% |
| a soft cut earlier in the same pass | 208 | 12.3% |

`CloiureWriter.Fn.write` enters `emit` with `out.line` at `max(previous,
arityLine)`, so a cut wanting a line below the arity's own recorded line is lost
before a character of the body is written. **The arbitration question is 507 of
the 1687**, which is what the eleven discriminators above were scored over; the
1180 are `arityLine`, `bodyLine` and `topLine`, not anything in `cuts()`. Line
gaps of the 1687: 395 at 1, 380 at 2, 140 at 3, 78 at 4, 38 at 5, and 59 at 452
from one `def`-path block. `doc/tables/2026-09-07-lines-arbitration-2183.md` has
the rest, including the two stages of `cuts()` that are closed --
`settled` cannot return empty for a non-empty input, and 348 of the 370
positions `cuttable` refuses are offset 0.

**The arbitration half of it is bounded, and the bound is small (2026-09-07).**
An `emit` call is exactly a choice of an increasing subsequence of the cut lines
above the entry line -- `Lines` is a cursor over an append-only buffer and
within a call it moves only through `to()` -- so the best any rule inside `emit`
could do is computable. A DP over the cuts with the cursor line as its state,
run over a whole-module instrumented decompile at `class=2718 differing=156`,
gives **15780 honoured against greedy's 15284: +496 of the 2156 lost, over 102
blocks of 2064, and 247 of the 496 in one block** -- `gvec.clj`'s
`(deftype Vec …)` at entry 169. Outside that block the oracle gains 2.5 cuts per
block. Two implementable families were scored against it and both are below
greedy rather than merely below the optimum, the maximum-cardinality selection
excepted at +115. `doc/tables/2026-09-07-lines-monotone-floor.md` has the census,
the ceiling table and the `DEFDIRECTIVES` price of 16 gained against 19 lost.

**Breaking lines would not dissolve this, and would make it worse.** The 2130
are cuts wanting a line *above* text already emitted; `preferred-line-length`
changes how many characters sit on a line, not the order the emitter walks the
text. What it would dissolve is the `:column` tax. What it would *create* is
work: the 10308 free no-ops are free precisely because a nested sub-form shares
its parent's line, and under an emitter that broke lines every one of them would
become a decision. The line-width default is load-bearing in the placement
machinery's favour.

## `RECURDUP` and `SLOTS` are one question seen twice, and the dead block is 5% of it (2026-09-05)

**Measured at `e38c134c`, `class=2720 differing=514`, over the 511 classes both
builds name and differ on.** `test/classify/mass.py` puts 19 classes and 1894
instructions in `RECURDUP` and 18 classes and 810 in `SLOTS`. Partitioning each
class's two-way opcode delta by what the instructions *are* says the two
families are the same defect:

| | classes | delta | loads and stores | `nop`+`athrow` | `aconst_null` | other |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `RECURDUP` | 19 | 1894 | **1495 (79%)** | 99 (5%) | 63 (3%) | 237 (13%) |
| `SLOTS` | 18 | 810 | **810 (100%)** | 0 | 0 | 0 |

**`nop nop athrow` is the marker and not the cost.** ASM's
`MethodWriter.computeAllFrames` spends three instructions on an unreachable
block, so a duplicated continuation shows up as three instructions of dead code
and as *every later local shifting a slot* -- and the shift is twenty times the
size of the mark. `RECURDUP`'s largest member says it outright:
`cloiure/core$generate_class` is **992 of the 1894** and its delta is **935
loads and stores against 12 `nop`/`athrow`**, on 54 dead blocks in the reference
against 62 in ours. `mass.py` tests `RECURDUP` before `SLOTS`, so any class
carrying a slot shift *and* one extra dead block is filed under the mark rather
than under the mass; `generate_class`, `refer` (126 of 153) and
`pprint$pprint_ns_reference$fn__1` (53 of 68) are all in that position. **17 of
the 19 are majority loads and stores.**

**`core$refer` is the `or` expansion and it is the recorded sink.** The source
is `(let [ns (or (find-ns ns-sym) (throw …)) fs … ] …)`, where the `or`
expansion's `or__1__auto__` lives *inside* `ns`'s initialiser and gives its slot
back; we emit `(let [or__1__auto__ (find-ns ns-sym)] (do (if or__1__auto__ nil
(throw …)) (let [ns or__1__auto__ fs …] …)))`, so `or__1__auto__` stays live and
every binding after it is one slot higher. That is `doc/DEAD-ENDS.md`, "The
mirror of the `let` hoist does not sink", reached from a third side.

**And the `ifCore` seam that both landed rules operate on is never entered with
both arms falling.** A `getenv`-gated print at the `String cut = null` block,
printing whenever `thenFalls && elseFalls`, produced **0 lines over a whole-module
decompile**. The duplication is created earlier: `breakDest` requires an arm to
be *empty*, so `armRest` hands the continuation to the empty arm through
`fallInto` and sets `thenFalls = false`, while the other arm reaches `armTail`.
`cut` is therefore always one arm's rendering and `splitRecur` only ever
compares it against the other arm's. Anything that wants the continuation
rendered **once** has to act before that, not at the `cut` block.

**That paragraph's account of *where* the fold happens is wrong, measured on
2026-09-06.** A `getenv`-gated print inside `armRest` over a decompile of the
1513 classes of the `cloiure.core` group records it returning non-null at **4
call sites in 2 classes** -- `core/server$resolve_fn` twice and `core$cond`
twice -- and at **0** in any member of the `RECURDUP`/`SLOTS`/`RECURSHARE`
population. A rule built on the `armRest` explanation is inert; see
`doc/DEAD-ENDS.md`, "Suppressing `armRest` so the guard cut can see the arm
fall". The `thenFalls && elseFalls` census above still holds; what is not
established is which of the four sites that can build an arm does the folding.
`doc/tables/2026-09-06-recurdup-slots-38-reopened.md` reopens the population
with `cloiure/core$refer` at `delta 0` under a hand patch.

## What `SLOTS` is now, and what the peel refuses (2026-09-05)

**The `RANGE` peel and its `shorterInTail` clause subsumed 6 of the 17 the
ours-higher note left open, and that was unmeasured until now.** `test$fn__7`
and `pprint$fn__6` are byte-identical; `pprint$start_block$fn__1`,
`pprint$fn__5$fn__1`, `stacktrace$print_trace_element` and `pprint$emit_nl`
still differ but at **mass 0** -- their instructions are identical and only the
lines and the tables move. 11 of the 17 remain, and the family also carries the
5 "a load with no counterpart" classes it always did.

**Per class, by the first `LocalVariableTable` entry that differs and by what
the peel decided for that binding**, measured at `e38c134c`:

| class | mass | first differing entry | peel |
| --- | ---: | --- | --- |
| `core$generate_proxy` | 492 | `m` 927+95 against 927+203 | `notdo` |
| `stacktrace$print_stack_trace` | 62 | `temp__1__auto__1` against `e` | no site |
| `pprint$pprint_ns$fn__1` | 44 | `format_in__2__auto__1` 26+46 against 26+35 | `notdo` |
| `pprint$pprint_defn$fn__1` | 34 | the same pair | `notdo` |
| `core$vector_of` | 28 | `am__1__auto__1` against `am` | no site |
| `core/server$accept_connection` | 26 | `lockee__1__auto__1` against `accept_fn` | no site |
| `pprint$write` | 22 | `pred__1` against `base_writer__1__auto__1` | `notdo` |
| `pprint$pprint_ns_reference$fn__1$fn__3` | 18 | `format_in__2__auto__1` against `__2` | `notdo` |
| `pprint$pprint_let$fn__1` | 18 | `format_in__2__auto__1` 72+46 against 150+73 | `notdo` |
| `core$Throwable__GT_map$base__1` | 16 | `msg` 61+19 against 70+21 | `notdo` |
| `test$run_test` | 8 | no `LocalVariableTable` difference at all | -- |
| `pprint$pprint` | 8 | `base_writer__1__auto__1` 4+208 against 16+46 | no site |
| `pprint$unzip_map` | 6 | `iter__1__auto__1` 11+12 against 8+49 | `notdo` |
| `pprint$fn__5` | 6 | `temp__2__auto__1` against `lb` | no site |
| `main$repl$read_eval_print__1$fn__1` | 6 | `e` 106+16 against 106+19 | no site |
| `main$renumbering_read` | 6 | `G__1` against `re_reader` | `notdo`, `readsname` |
| `java/browse$browse_url` | 6 | `G__1` against `pb` | `readsname` |
| `pprint$compile_directive` | 4 | `and__1__auto__1` 462+71 against 371+68 | no site |

**`notdo` is the whole story and it names the wall exactly.** A
`getenv`-gated print at the peel's call site over the whole module records
**60189 `let` emissions, of which 1041 peel**:

| refusal | sites |
| --- | ---: |
| `notdo` -- the continuation is not a `(do A B)` | 37843 |
| `atlast` -- the binding's scope runs to the method's end | 15406 |
| `readsname` -- the tail mentions the name | 3501 |
| `shorter` -- the tail mentions a local closing no later | 1620 |
| `strands` -- the tail strands a `recur` | 732 |
| peeled | 1041 |

And the `notdo` continuations are two shapes, not many:

| head of the continuation | sites |
| --- | ---: |
| `(let [` | 21016 |
| `(if ` | 14354 |
| `(recur ` | 1272 |
| `(loop [` | 759 |
| anything else | 442 |

**So `SLOTS`' remainder is `RECURDUP`'s wall from the other side.** The `let`
half is a binding whose continuation opens another binding, which the rule
recorded in `doc/RULES.md` for this date reaches by descending the chain; the
`if` half is a continuation folded into an arm, which nothing can peel because
the statement it would cut before does not exist as a sibling. `core$refer`,
`core$generate_class` and `pprint$write` are all in the second half.

## `core$generate_class`'s 992, taken apart (2026-09-05)

**The class-file slot number is not Clojure's local index. It is ASM's, assigned
in order of first store.** `Compiler` allocates `LocalBinding.idx` from
`NEXT_LOCAL_NUM` and hands it to `GeneratorAdapter`, which
**extends `LocalVariablesSorter`**; `remap(varIndex, type)` keys a fresh
class-file slot on `2 * idx + size - 1` and allocates it the first time that
`(idx, size)` pair reaches a `visitVarInsn` or a `visitLocalVariable`. So two
sibling `let`s that Clojure gives the same idx do share a slot -- which is what
makes the nesting readable -- but the numbering is the order the *instructions*
first touch each index, and a binding whose value is popped rather than stored
gets its number at the end of the method. That is why `cloiure/core$generate_class`'s
own `pkg_name` and `class_type` sit at slots **95 and 96** between `cname` at 26
and `impl_pkg_name` at 27: both are unused bindings, both are `pop`ped, and their
only `visitLocalVariable` runs when the `let` closes.

**`cloiure/core$generate_class` is 992 of `RECURDUP`'s 1894 and it partitions
into five, measured at `c1efafac` against a round reporting
`class=2720 differing=504`:**

| part | delta | what it is |
| --- | ---: | --- |
| loads and stores | **935** (+475 / -460) | the slot numbering, below |
| `aconst_null` | 24 (reference only) | locals the reference clears and we do not |
| `nop`/`athrow` | 12 (ours only) | 4 dead blocks, ASM's mark for the duplication |
| `pop` | 9 (reference only) | unused bindings the reference emits and we drop |
| `lconst_0/1`, `ladd`, `invokestatic` | 12 | 4 `dotimes` counters, `unchecked-inc` inlined against a call |

**The 935 is one shift with a single origin, and the `LocalVariableTable` names
it exactly.** Sorted by start offset the two tables agree entry for entry for
their first 79 rows -- the whole 54-binding top-level `let` -- and then the
reference's first constructor-`doseq` local is `seq_3` at slot **55** where ours
is at **56**. Slot 55 is the reference's static-initialiser `gen`
(`1605+535`), which closes at 2140 and hands the slot back; ours never closes,
because the emitted `(let [gen (GeneratorAdapter. ...)] ...)` swallows the entire
rest of the method. From there our numbering runs to 100 against the reference's
96 and every load and store above the boundary differs.

**Three hand patches priced it, each compiled by substituting the one emitted
`.clj` into an otherwise-original tree and comparing that class against the
reference build.** The harness is `cljsubst.sh`'s, minus its `rm -rf "$d/out"`,
and it reproduces the round's 992 exactly, so a per-class experiment costs two
minutes rather than a round.

| patch | delta |
| --- | ---: |
| the round's own emission | 992 |
| close `(let [gen …])` after `(.endMethod gen)` and put the constructor `doseq` after it | **854** |
| and hoist the three `dotimes` loop-exit continuations out of their `loop`s | **788** |

The first patch puts the constructor `doseq` on the reference's slots 55, 56, 57
and 59 exactly; the second takes the suppressed clears from 24 to 14, which is
`LocalBindingExpr.shouldClear` refusing a clear for a local whose last read the
emitted source moved inside a `loop`. **So it is not one peel**, and the
remaining 788 is a chain: after both patches the next divergence is the
reference's `_` at slot 87 -- the source's `_ (add-annotations gen
constructor-annotations)`, an unused binding we render as a bare statement.

**That is a third family and it is separable from the peel.** `pkg_name`,
`class_type` and `_` are all bindings whose value is never read, which the
reference emits as a `pop` with a `LocalVariableTable` entry and no store at all.
The evidence for reconstructing them is in the class file -- an LVT entry naming
an index no instruction touches inside its own range, opening immediately after a
`pop` -- and nothing reads it today. Censused build-wide it is **82 expansions in
50 classes**, and it splits by what is popped: 44 sites where the value is a call
or `nil`, which reach `oneExprent`'s statement branch and cost only the local
index, and **38 sites in 22 classes where it is a bare or cleared local read**,
which cost an instruction each and are gone before anything renders.
`doc/OPEN-THREADS.md` has the split, the `cloiure/zip$up` hand patch that takes
one of them from `delta 2` to `delta 0`, and the measured column tax of zero for
it.
## `BEHIND-k` and `AHEAD+k`, all 94, with a count and a cause (2026-09-05)

**Measured at `c1efafac`, `class=2720 differing=504`, over the whole `MIXED`
block rather than its LINES-tier subset** -- `test/classify/mixed.py`, the same
partition `doc/FRONT.md` "`MIXED` in the LINES tier" describes, applied to all
214 `MIXED` classes instead of the 154 whose only difference is the lines. So
`BEHIND` is 59 here against that reading's 55 and `AHEAD` 35 against 24; the
extra 15 differ in the instructions or the table as well and belong to whoever
owns those.

| shape | classes | wrong entries |
| --- | ---: | ---: |
| `BEHIND-1` | 28 | 72 |
| `BEHIND-2` | 14 | 18 |
| `BEHIND-3` | 9 | 13 |
| `BEHIND-4` | 6 | 11 |
| `BEHIND-6`, `-20` | 2 | 7 |
| `AHEAD+1` | 20 | 36 |
| `AHEAD+2` | 7 | 14 |
| `AHEAD+4`, `+5`, `+6`, `+10`, `+13` | 8 | 11 |

**The cause, joined to the shipped sources rather than to a placement dump.**
For each class, take the reference line its first wrong entry wants, and compare
the first token of the **original**'s line of that number against the first
token of **our** emitted line of the same number. 87 of the 94 join (7 carry no
`SourceDebugExtension` file). The join needs no instrument: the emitted `.clj`
and the shipped `.clj` are both on disk.

| | classes |
| --- | ---: |
| our line of that number is **blank** -- nothing was emitted there at all | **62** |
| our line opens with a different form | 24 |
| our line opens with the same form and the entry still differs | 1 |

**62 of 87 want a line the emitter never occupied.** For `BEHIND` (38 of those
62) the cursor stopped short of it; for `AHEAD` (24) it padded past. Only 8 of
the 87 have the original's head token at the start of our line either way, so
these are inner-expression entries and not whole forms displaced -- which is the
same reading the `MIXED` cause table took and it holds here.

**37 of the 87 want a line the original opens with a head `CloiureSugar`
constructs** -- `with-open` 11, `when-let` 8, `let` 5, `if-let` 5, `doseq` 3,
`or` 2, and one each of `when`, `dotimes` and `with-lock`. They split 15 into
the different-form cell and 22 into the blank cell, so the constructed head is
as often a line the emitter never reached as a line it filled with the wrong
form. That is the family the constructed-head rule reaches, and
`doc/RULES.md`, "A fold's constructed head inherits the earliest piece it
consumed", closes 4 of them at 0 losses. `:inline` accounts for 7 more, all in
the blank cell, and is the `__inliner__` family already priced shut; the
remaining 42 open with an ordinary call or interop form.

**After the rule, `differing=500` and the block is `BEHIND` 57, `AHEAD` 35,
`DRIFT-` 14** -- 210 `MIXED` against 214. The blank cell is the bulk of what is
left, and half of it is not a head-token question at all: no text is emitted on
the line, so there is no form to have named wrongly, and 33 of the 62 want a
line the original opens with an ordinary call. Those are lost or never-made
cuts, and the 2130 genuinely lost cuts build-wide -- arbitrated 81.9% right with
no discriminator beating the baseline -- are where they have already been
priced. The 22 blank rows whose original head is a sugar-constructed macro are
the half the rule could still reach: it adds a key for such a head only when the
fold left an unvetoed earliest piece, and 176 forms build-wide get one.
reference emits as `<init>; pop` with a `LocalVariableTable` entry and no store
at all, and which we drop entirely. The evidence for reconstructing them is in
the class file -- an LVT entry naming an index that no instruction touches,
opening immediately after a `pop` -- and nothing reads it today. It is worth 9
`pop` and 17 single-count `astore` differences in this class alone.
## The class's own line is wrong in 107 classes, not 19 (2026-09-05)

**Measured at `12dc112a`, `class=2720 differing=504`.** `OWNLINE` was named as
19 -- the `MIXED` members of the LINES tier whose own opening
`LineNumberTable` entry is wrong. Asking that question of every differing class
instead, independently of tier and of the table's shape, gives **107**; the 19
are the corner of it that is both `MIXED` and LINES, and the other 88 fall in
another tier or another `LineNumberTable` shape.

**It is a per-class failure and not inherited drift.** 91 of the 107 have an
enclosing class whose own line is right -- 47 differ elsewhere with their
opening entry correct and 44 are byte-identical -- so nothing moved their
parent.

**Joined on `place(StructClass, String)`**, the one site that knows both the
generated class and the text placed for it, over a 97171-row instrumented
decompile whose emitted tree is `diff -rq`-identical to the round's:

| pipeline cause | classes |
| ---: | --- |
| the pinned key is never seen by `hits()` at all | **72** |
| `place(StructClass, …)` is never called for the class | 17 |
| the key does not occur in the emitted text | 7 |
| the key occurs more than once and has no second line | 6 |
| the cut was dropped by the monotone floor | 2 |
| `emit` skipped it, the cursor was already past | 2 |
| the position merged into another cut and the smaller line won | 1 |

**The 72 are a writer-path gap and not an ordering question.** Four paths emit a
top-level form and **two of them compute no cuts at all**:

| path | forms | cuts |
| --- | ---: | --- |
| `closed()`, a non-`def` form | 320 | yes, from `top.places` |
| `Fn.write` -> `body()`, a `def` bound to a fn | 1605 arities | yes, per arity |
| the plain `(def name value)` branch of `write()` | -- | **none** |
| `writeBootstrap`'s `top.def == null` branch | 60 | **none** |

Attributing each of the 107 to the form its round line falls in: **55 sit inside
a plain `(def name value)`**, 6 in a bootstrap non-`def` form, 2 in a placed
`closed()` form, and 44 land mid-form -- the attribution matches the class's
round line against the top-level lines the dump records, so a line that two
namespaces share could be filed twice, and the 55 is a ceiling. Crossed with the
pipeline cause, the
largest single cell is **41 classes in a plain `def` value whose key `hits()`
never sees**, which is what "no cuts computed" looks like from the other end.

**`SCATTER` is `BEHIND-k` happening more than once in one class, and the drift
families are not.** Counting maximal runs of consecutive wrong entries carrying
one delta:

| family | classes | wrong entries | runs | runs/class | classes whose runs share one delta |
| --- | ---: | ---: | ---: | ---: | ---: |
| `BEHIND-k` | 56 | 116 | 56 | 1.0 | 56 |
| `AHEAD+k` | 25 | 43 | 25 | 1.0 | 25 |
| `SCATTER` | 17 | 116 | 48 | 2.8 | **17** |
| `DRIFT-` | 14 | 53 | 35 | 2.5 | 0 |
| `BOTH` | 11 | 66 | 32 | 2.9 | 0 |
| `DRIFT+` | 10 | 33 | 23 | 2.3 | 0 |
| `OWNLINE` | 19 | 103 | 62 | 3.3 | 5 |
| `DEFDIRECTIVES` | 19 | 152 | 78 | 4.1 | 3 |

All 17 `SCATTER` classes carry the same delta in every run -- `core$print_throwable`
is six runs of `-1`, `pprint$format_ordinal_english` six of `+1` -- so it is one
lost decision repeated with the cursor resynchronising between runs, and it
belongs with the two uniform families rather than beside the drift ones.
`DRIFT-`, `DRIFT+` and `BOTH` are **35 classes, 152 wrong entries and 90 runs
with no class carrying a single delta**: several independent losses stacked, at
2.6 runs a class and 1.7 entries a run. That reading is superseded below, at
`differing=488`: partitioned per run they are two named filters, and the earlier
"121 wrong entries" here was an arithmetic slip for 152.

**`DEFDIRECTIVES` is 29 classes at this build and it is still unreachable, which
an independent attempt confirmed rather than overturned.** Every wrong entry
reads **1327** where the reference reads **1367 to 1591**, so the cursor wanting
to move *forward* looks at first like the direction a monotone cursor moves. It
is not, and `doc/DEAD-ENDS.md`, "The outermost cut of a `def` value", has why:
the class's *own* line is 1327 and correct, only its body entries are 1367+, and
`emit` pads forward, so a cut that puts one directive's body on 1367 puts the
next directive's own `(fn` -- which the reference reads at 1327 -- on 1367 or
below. Turning the `def` branch's cuts on reproduces that signature exactly:
**19 losses, every one in `cloiure/pprint`**, against the 19 the closure-interior
filter lost a day earlier.

## The 500 split by whether the instructions moved or only their order (2026-09-05)

**196 of the 500 differ in the instructions; 16 emit the reference's own
instructions in a different order; 288 emit them in the same order.** The
comparison is `javap -p -c -constants` with pool indices, `const__N` numbering
and jump targets normalised away -- the `mass.py` convention -- so
"same sequence" here means the class differs only in the `LineNumberTable`, the
debug tables, the pool, or a branch offset, and the 288 is the placement front
by another route. The 16 are the reordering front and they have no counterpart
in the existing partition, because a reordering is a `CODE` class whose
two-way multiset delta is zero:

```
core$emit_defrecord$ilookup__1   core$generate_class$to_types__1
core$generate_proxy$to_types__1  core$iteration$reify__1$next__1
core$iteration                   core$load_all$fn__1
core$rsubseq                     core$send_via
core$subseq                      pprint$column_writer$fn__3
pprint$fn__7                     pprint$inc_s
pprint$init_cap_writer           reflect/AsmReflector$fn__6
test/junit$message_el            test/tap$print_diagnostics
```

**The 16 split twice, and both splits decide what a rule against them is
worth.** Four first diverge in `<clinit>` -- `generate_class$to_types__1`,
`generate_proxy$to_types__1`, `pprint$column_writer$fn__3` and `pprint$inc_s` --
where the question is the order the emitted source first mentions each constant,
and twelve in a body, where it is a sub-expression hoisted out of the call that
consumes it. And **eight of the 16 have a `LineNumberTable` identical to the
reference's**, so for those the reordering is the whole remaining delta:
`core$emit_defrecord$ilookup__1`, `core$generate_class$to_types__1`,
`core$generate_proxy$to_types__1`, `core$load_all$fn__1`, `core$send_via`,
`pprint$init_cap_writer`, `test/junit$message_el` and
`test/tap$print_diagnostics`. The other eight, `AsmReflector$fn__6` among them,
need a line fix as well, so **8 is the population a hoist rule closes and 16 is
not**.

**Every one of the 16 costs only the emission order, which reaches the class
file as the `const__N` field numbering and the pool.** `AsmReflector$fn__6` is
the worked case and the whole of its byte delta is `const__2/3/5` against
`const__8/9/11`: the reference runs `anewarray` at 49 and an `if` chain at
70..142 inside the array build, and the round runs the chain at 39..111 and the
`anewarray` at 182, having hoisted the conditional out of the argument into a
preceding binding. `doc/OPEN-THREADS.md`, "The `if` in argument position is 10
sites and not a tier", has the census behind that, and "The hoist: 16 classes, 8
of them one fix from closing" carries the verified hand patch: moving that `let`
back into `swap!`'s last argument reproduces the reference's offsets exactly and
`javap -p -c -constants` goes identical, with the namespace unmoved at
`same=70 differ=15`, leaving one already-wrong `LineNumberTable` entry.
## The plain-`def` half of the writer-path gap, closed (2026-09-05)

**`class=2720 differing=500 -> 496`, 4 gains and 0 losses**, measured against
`b10d0b38` and confirmed twice, by `iterate.sh` directly and by `verify.sh`'s own
round. The rule is in `doc/RULES.md`; what is worth carrying here is the shape of
what it refuses.

The 55 classes inside a plain `(def name value)` are not one population. Over the
**92** `def`s with a value the branch touches, **44 produce cuts and 7 of those
do not rise** -- their cut lines fall as the text advances, which `emit` cannot
serve because it pads the cursor forward. Every class the change gains lives in a
rising `def`; every class it would lose lives in `cl_format.clj`'s
`directive-table`, whose 433 placements put **151 on the `def`'s own line 1327**
and whose 92 cuts step backwards 62 times.

**The 19 losses are the same 19 twice, from two directions.** The
closure-interior filter of 2026-09-04 lost `pprint$fn__27` through `$fn__53` and
so did all three bounds tried on 2026-09-05, 636, 574 and 518. That is not a
tuning failure and no bound reaches it; the predicate that does is the one that
names `emit`'s arithmetic rather than the form's size.

**What is left of the writer-path gap is the bootstrap half**, 6 classes:
`writeBootstrap`'s `top.def == null` branch still appends
`bootstrapped(unit, top.form, avail)` with no cuts, over 60 forms whose
`top.places` is non-empty. `doc/OPEN-THREADS.md` has the shape it wants.
## The zero-mass front, a cause per sub-family (2026-09-05)

**Measured at `9adc8169`, `class=2720 differing=498`.** The zero-mass
population -- the classes whose two-way normalised opcode multiset is empty, so
`mass.py` cannot rank them and only `differing=` counts them -- is **74 of the
498**, and it partitions into three families that fail for entirely different
reasons:

| family | classes | what differs |
| --- | ---: | --- |
| `ATTR` | 32 | the `LocalVariableTable`, the pool, or both; the instructions do not |
| `CODE-other` | 26 | the `Code` **text** -- a field or class name -- with the normalised opcode stream identical |
| `ORDER` | 16 | the same instructions in a different order |

`ORDER` is priced elsewhere. The other 58 are below, and **54 of them are a
scope or an ordering question and 4 are a naming one** -- which is the answer to
whether this front wants a namer. It does not.

### `ATTR`, 32 classes

Partitioned by comparing the two tables entry for entry: equal as multisets is
`ORDER`, the same ranges with different names `NAME`, the same names with
different ranges `RANGE`, anything else `MIXED`.

| sub-family | n | cause |
| --- | ---: | --- |
| RANGE | 22 | where the emitter closes a `let` against where the source did |
| ORDER | 6 | a `let` we nest that the source wrote as one |
| NAME | 3 | two gensym counters, both downstream of something else |
| LVT-same | 1 | `cloiure/core/Eduction`, which differs in the pool alone |

**`RANGE` splits 11 ours-longer against 11 ours-shorter**, and the split it had
at `differing=617` -- 10 too late, 6 too early -- has inverted twice since,
because the peel and the sink both shorten. The eleven that close too late:

- **The `formatter-out` expansion, 3 classes and 10 entries.**
  `pprint$single_defn` (`cf__2__auto__1/2/3` and `format_in__2__auto__1/2/3`,
  each 7 to 11 long), `pprint$multi_defn` and `pprint$pprint_anon_func` (2 each).
  One macro, `(formatter-out "…")`, whose `(let [format-in# … cf# …] …)` we close
  after the continuation rather than before it.
- **`test$test_vars`**, `each_fixture_fn` and `once_fixture_fn` both +19 at two
  scopes each.
- **Singletons**: `core$fn__30` (`c` and `e`, +9), `core$keep$fn__2` and
  `core$keep_indexed$keepi__1$fn__1` (`x` +9, the same shape twice),
  `core$print_throwable` (+12), `core$the_array_class` (+6).

The eleven that close too early are the sink, and **five of them are the
one-byte pprint cluster already recorded**: `pprint$pprint_ns_reference` (9
entries each exactly 1 short), `pprint$pprint_map`, `pprint$pprint_let`,
`pprint$pprint_defn` and `pprint$pprint_ns`. `core$asm_type` (−22),
`core$the_class` (−6) and `core$fn` (−9 twice) are the same fact with a bigger
number. `main$stack_element_str` and `repl$stack_element_str` are **one function
compiled into two namespaces**, −50 on both of their entries.
`core$drop_while$fn__1$fn__1` (−46), `pprint$get_sub_section$fn__1` (−5) and
`pprint$fixed_float` are singletons.

**`NAME` is 3 and none of them is a naming rule.**
`pprint$iterate_list_of_sublists` and `$iterate_main_sublists` give one `vec__1`
two ranges where the reference gives `vec__1` and `vec__2`, which is a
destructuring temp merged rather than misnamed; `main$repl_opt$fn__1` is the
`p1__N#` two low that `main.clj`'s two `#_`-discarded `#(dissoc % :in)` forms
make permanently unreachable.

### `CODE-other`, 26 classes

| sub-family | n | cause |
| --- | ---: | --- |
| `const__N` renumbering | 21 | the same hoisted constants at different indices |
| a closure's field order | 2 | `core$iteration$reify__1` (`vf`/`kf` swapped), `pprint$init_cap_writer$fn__3` (`writer`/`capped`) |
| `locals=` alone | 2 | `core$generate_proxy$gen_method__1` 15 against 14, `core/server$validate_opts` 16 against 14 |
| a generated class name | 1 | `cloiure/core/reducers$monoid` news `monoid$m__1` where we name `monoid$fn__1` |

**The `const__N` 21 are an effect and not a family.** `core$load_one` is the
shape in one line: one hoisted `Var` field either way, `const__0` in the
reference and `const__1` in the round, so our `ObjExpr` registered one constant
before it that gets no field of its own. The index is a position in the fn's
constant vector, so **anything the emitted text mentions in a different order
renumbers every constant after it**, and the fix is always in whatever put the
extra mention there. The largest are `core$emit_defrecord$imap__1` at 42
differing lines of 2354 and `core$build_positional_factory` at 28 of 550.

**The two `locals=` classes are the `SLOTS` question with the instructions
already agreeing**, so they are the cheapest instance of it in the build: a
binding we inline that the source bound, costing two slots in
`server$validate_opts` and one in `generate_proxy$gen_method__1` and nothing
else at all.

### What `zip$up` was, and what it was not

**`cloiure/zip$up` is not in this population.** It carries `mass 2` -- the
`aload 4; pop` of the `:as path` binding nothing reads -- so it belongs to the
`CODE` tier. Its second difference, the source's `(let [pnode …] (with-meta …))`
against our `(with-meta (let [pnode …] …) …)`, **is** the `RANGE` question, and
that generalises to 22 of the 32 `ATTR` classes; the `with-meta` wrapper itself
does not recur anywhere else. Taking `zip$up` needs both, which is what
`doc/OPEN-THREADS.md` already says about it being the most favourable case in
its own family and still not closing.
## The bootstrap half of the writer-path gap, closed (2026-09-05)

**`class=2720 differing=494 -> 488`, 6 gains and 0 losses**, against a baseline
round taken at `8721b501` with the change stashed. Both paths that computed no
cuts now compute them, so **all four top-level emission paths place their lines**.

**`rising` is what makes it safe and it refuses 22 of the 54.** 55 bootstrap
form tops reach the pass and 54 produce cuts; 32 rise and are placed. Among the
22 refused is `core.clj:8130`'s `(defonce tap-loop …)`, whose four generated
classes -- `core$fn__88` and its three nested fns, wanting 8131, 8133 and 8137 --
all read 8130 and are untouched by this. **The family that named this work is not
the family the rule closes**; the 6 gains are `core$fn__77`, `$fn__78`,
`$fn__80$fn__1`, `$fn__81`, `$fn__84` and `$fn__85`.

**So the residue of the writer-path gap is now a shape rather than a path**: a
form whose cuts do not rise, 22 of 54 in `writeBootstrap` and 7 of 44 in the
`def` branch. Placing those needs `emit` to stop being a forward-only cursor, or
the emitter to break lines, and `doc/DEAD-ENDS.md` prices both.
## `DRIFT-`, `DRIFT+` and `BOTH` are two filters, not 90 independent facts (2026-09-05)

**Measured at `class=2720 differing=488`: 35 classes, 90 maximal runs of
consecutive wrong entries carrying one delta, 154 wrong entries.** The family was
described as the least tractable shape on the front because **no class carries a
single delta** and it averages 2.6 runs a class. Partitioned per *run* rather
than per class it is two named filters and a residue.

**The join is per form and per line.** A `LineNumberTable` entry names a pc, not
a character range, so a run cannot be joined to a text position; it can be joined
to the *line* it wants inside the one form that rendered the class. The class is
joined to its form by `place(StructClass, String)` where that key reaches a form,
and otherwise by the narrowest `body` form whose `[start, end]` span contains the
class's own line -- 1 by the pin, 30 by the span, and **4 classes carrying 11
runs could not be joined and are reported rather than guessed**. Scoping to the
form matters: over the whole *file* 54 of the 90 reference lines carry more than
one `emit` verdict, so a file-scoped lookup answers 60% of them ambiguously.

| cause | runs | classes | `DRIFT-` | `DRIFT+` | `BOTH` |
| --- | ---: | ---: | ---: | ---: | ---: |
| the cut was dropped by the monotone floor | **22** | 14 | 17 | 0 | 5 |
| the cut was behind the cursor | **22** | 14 | 2 | 12 | 8 |
| a cut fired at that line and the entry still differs | 19 | 14 | 7 | 6 | 6 |
| the form could not be identified | 11 | 4 | 6 | 2 | 3 |
| the line is never placed in that form | 11 | 5 | 2 | 3 | 6 |
| the key is placed and rejected | 4 | 2 | 0 | 0 | 4 |
| the key hit and no cut followed | 1 | 1 | 1 | 0 | 0 |

**The two filters are the two signs, and that is the finding.** Crossing the
cause with the sign of the run's delta:

| cause | behind | ahead |
| --- | ---: | ---: |
| dropped by the monotone floor | **22** | **0** |
| the cut was behind the cursor | 2 | **20** |
| fired and still wrong | 8 | 11 |
| never placed in that form | 5 | 6 |

The floor filter is **100% sign-coherent** -- it drops a soft cut whose line
exceeds the smallest line of the hard cuts after it, and dropping it is exactly
what leaves the entry short. The cursor filter is 91% the other way. So
`DRIFT-` is very nearly "the monotone floor" and `DRIFT+` is very nearly "the
cursor was already past", and the family name is an alias for which filter fired.

**What that closes and what it does not.** It closes the reading that these are
90 unrelated losses: **44 of the 90 are two filters**, each already named in the
pipeline, each already scored build-wide -- 913 cuts to the floor and 2130
genuinely lost to the cursor. It does not make either actionable here, because
both were scored at the whole-build level and neither has a discriminator: the
floor protects a hard cut that would otherwise be stranded, and the cursor cannot
go back. The 19 `fired and still wrong` are the ones no instrument in this
project reaches -- the cut is at the right *line* and the wrong *position*, and
the class file records which pc, never which characters.
## `RANGE` after the hoist: 18 classes, and the sink was never the cause (2026-09-05)

**Measured at `60606773`, `class=2720 differing=490`.** `ATTR` is 28 of the 490
and its `RANGE` half is **18**, from 22 at 498. The hoist closed
`core$the_class`, `pprint$get_sub_section$fn__1`,
`main$stack_element_str` and `repl$stack_element_str`.

**The correction first, because it was in this file.** "*Too early* is the same
`let` sunk into an argument" named `CloiureBody.sunk` as the mechanism, and it is
not. An `ALLIIN_SINK`-gated print at `sunk`'s decision -- 30856 records over one
whole-module decompile, the tree `diff -rq`-identical to the round's -- reports
`start=0` at every site of every class in that half: `the-class`, `asm-type`,
`stack-element-str`, `pprint-ns-reference`, `pprint-map`, `pprint-defn`,
`get-sub-section`, `drop-while`. The sink declines everywhere. The `let` was
never moved; the call was built around where it already was, which is why the
fix is a hoist on the assembled call text rather than anything in the sink.

### The 18, by cause

| sub-family | classes | entries | direction | cause |
| --- | ---: | ---: | --- | --- |
| the `formatter-out` expansion | 3 | 10 | +7 to +11 | the `let` belongs **inside** the call, wrapping the `fn` |
| the one-byte `pprint` nest | 5 | 15 | −1 | not established |
| `test$test_vars` | 1 | 4 | +19 | a `let` around each fixture wrapper |
| `core$asm_type`, `core$fn` | 2 | 3 | −9 to −22 | a hoist the exact gate declines |
| singletons | 7 | 9 | both | below |

**`formatter-out` is the largest and it is one macro.** `pprint$single_defn`
(`cf__2__auto__1/2/3` and `format_in__2__auto__1/2/3`), `pprint$multi_defn` and
`pprint$pprint_anon_func`. `(formatter-out "…")` is `(let [format-in# … cf# (if
(string? format-in#) …)] (fn [& args#] …))` and the whole `let` is the
**operator** of the call around it: the reference writes `((let [format-in# … cf#
…] (fn …)))` and closes `cf#` after 10 bytes -- the `new`, the loads and the
`invokespecial` -- where we write `(let [… ] ((fn …)))` and close it after 19,
having taken the `invokeinterface` in as well. This is the sink's job and `sunk`
declines for a stated reason: `covering` descends to the smallest sub-form
holding every occurrence of `cf#`, that is the `(fn …)`, and `fn` is in `UNSUNK`
because sinking a binding *inside* a `fn` would make it per-invocation. What the
site wants is to stop the descent **at** the `fn` rather than inside it, and the
`LocalVariableTable` says exactly where to stop; nothing has tried it.

**The one-byte cluster is 5 classes and the cause is not established.**
`pprint$pprint_ns_reference` (9 entries), `pprint$pprint_map`,
`pprint$pprint_let`, `pprint$pprint_defn` and `pprint$pprint_ns` are each
exactly 1 short on every entry, and in `pprint_ns_reference` all nine end at 203
in the reference and 202 in the round -- the whole nest one byte, and the byte
is the method's own last instruction. **They are not hoist candidates**: none of
the five has a `(let [` in any call's first or second operand, so whatever ends
their scopes early is neither the sink nor argument position.

**The singletons.** `core$drop_while$fn__1$fn__1` (−46),
`core$fn__30` (`c` and `e`, +9), `core$keep$fn__2` and
`core$keep_indexed$keepi__1$fn__1` (`x` +9, the same shape twice),
`core$print_throwable` (+12), `core$the_array_class` (+6) and
`pprint$fixed_float` (`RANGE` and `ORDER` in one class).

**`core$asm_type` at −22 and `core$fn` at −9 are the hoist's own near misses.**
Both have the `let` in a call operand and both fail the exact gate:
`asm-type`'s `strx` ends at 191 against a `.replace` ending at 184, and it is the
second operand rather than the first, so hoisting it would reorder. `core$fn`'s
`sigs` **does** hoist -- three nested times through `with-meta` -- and the class
still differs for other reasons.
## The uniform-delta family re-derived at 494, and 13 of it closed (2026-09-05)

**`BEHIND-k` 58, `AHEAD+k` 35 and `SCATTER` 18 -- 111 classes at
`class=2720 differing=494`**, over the whole `MIXED` block rather than its
LINES-tier subset, by `test/classify/mixed.py`. `SCATTER` belongs with the other
two and is counted with them here: all of its classes carry one delta in every
run, which the partition at 504 established. The family was 94 at 504 and is
larger at 494 because four rules closed classes outside it.

**The cause, joined to the shipped sources.** For each class take the reference
line its first wrong entry wants and compare the first token of the original's
line of that number against the first token of *our* emitted line of the same
number; 104 of the 111 join.

| | classes |
| --- | ---: |
| our line of that number is **blank** | **77** |
| our line opens with a different form | 25 |
| same form, entry still differs | 2 |

and crossed with what the original's line opens with:

| | blank | different | same |
| --- | ---: | ---: | ---: |
| a head `CloiureSugar` constructs | 32 | 15 | 1 |
| `:inline` -- the `__inliner__` family, closed | 7 | 0 | 0 |
| an ordinary call or interop form | 38 | 10 | 1 |

**`with-open` is 10 of the 32 sugar-headed blank rows and it was not a placement
question at all.** The `with-open` head *had* the right line available and the
arity opened below it, because `bodyLine` read the body's first instruction
rather than its smallest line -- `doc/RULES.md`, "The arity's line is the
smallest line in its body". That closes 13 and the `shut` witness one more:
**`494 -> 481`, 0 lost**, and the family goes `BEHIND` 58 -> 57, `AHEAD` 35 ->
24, `SCATTER` 18 -> 16, 111 -> 97. `mass.py` is unchanged at 24273, which is
what a line-only close must report.

**What is left of the family is the 38 blank rows whose original head is an
ordinary call**, and they are not a head-token question: nothing is emitted on
the line at all, so there is no form to have named wrongly. Those are the lost
or never-made cuts already priced at 2130 build-wide, arbitrated 81.9% right
with no discriminator beating the baseline.
## The 196 that differ in the instructions, partitioned by cause (2026-09-05)

**Measured at `43b257a0`, `class=2720 differing=494`.** Splitting the 494 by the
normalised instruction sequence -- `javap -p -c -constants` with pool indices,
`const__N` numbering and jump operands collapsed, the `mass.py` convention --
gives **196 differing in the multiset, 16 emitting the same instructions in a
different order, and 282 emitting the same sequence**. The 282 are the placement
front by another route and the 16 are priced above; this partitions the 196,
which is the only block on the front that had never been asked what it actually
emits differently.

**The instrument is `test/classify/insn.py` and `test/classify/insnfam.py`.**
`insn.py` aligns the two instruction streams **per method** with `difflib` and
writes one row per edit hunk, keeping javap's resolved `//` comment on each
opcode -- a `Numbers.add` against a `Numbers.addP` is a cause where a bare
`invokestatic` against an `invokestatic` is not. Two normalisations are what
make the rows readable: **slot numbers and `ldc`/`ldc_w` width are taken out
before the alignment**, because a class whose whole delta is which local ASM
picked otherwise produces a phantom insert and delete at every single use, and
that noise is what made the earlier whole-class multiset signature give 82
distinct values over 112 classes. `insnfam.py` gives each hunk one family and
each class the set of its hunks' families.

**Two counts are worth stating before the table.** **10 of the 196 have no hunk
at all** once slots are normalised: their entire instruction delta *is* the slot
number ASM handed out, which is a scope question wearing a code tier's clothes.
And the other 186 carry **3445 hunks and 2.4 families a class** -- 70 classes
have one family, 60 have two, 33 have three and 23 have four or more. **A class
closes only when every one of its families does**, so the solo column is the
population a rule against that family can actually close and the any column is
not.

| family | solo | any | hunks | insns | what it is |
| --- | ---: | ---: | ---: | ---: | --- |
| `OTHER` | 11 | 78 | 1366 | 14680 | the tail: 401 distinct signatures |
| `CLINIT` | 20 | 58 | 225 | 1502 | the constant pool the `<clinit>` builds |
| `CLEAR` | 8 | 54 | 127 | 365 | a locals-clearing `aconst_null; astore` |
| `NILPOP` | 18 | 45 | 53 | 102 | the arm-continuation `aconst_null; pop` |
| `BINDPOP` | 3 | 34 | 58 | 78 | an `astore` against a `pop` |
| `DIRECTCALL` | 1 | 21 | 39 | 381 | a direct-linked static call one side makes |
| `IDENTICAL` | 0 | 18 | 44 | 675 | `if_acmpne` against `Util.identical` + `ifeq` |
| `INTLIT` | 3 | 18 | 1125 | 2264 | one integer operand, no opcode moved |
| `THROWARM` | 5 | 17 | 40 | 815 | a `switch` or a thrown `IllegalArgumentException` |
| `PRIM` | 1 | 15 | 33 | 351 | primitive arithmetic against boxed |
| `RECURDUP` | 0 | 13 | 20 | 198 | ours writes a recur the reference shares |
| `CLASSCONST` | 0 | 9 | 70 | 488 | a `Class` inline against lifted |
| `SYNTAXQUOTE` | 0 | 9 | 131 | 2011 | one extra `Symbol` constant |
| `META` | 0 | 5 | 81 | 909 | a reader `:line`/`:column` on a literal |
| `VARLIFT` | 0 | 2 | 30 | 350 | an `RT.var` lookup one side lifts |
| `NUMBOX` | 0 | 1 | 1 | 3 | `Integer.valueOf` against `Long.valueOf` |
| `RECURSHARE` | 0 | 1 | 2 | 30 | |
| total | 70 | 186 | 3445 | 25202 | |

**The single largest thing in the 196 is one question with three symptoms, and
it is worth 52 classes.** `CLEAR`, `NILPOP` and `BINDPOP` are all *where a
binding begins and ends*: `NILPOP` is the discarded `nil` of an arm
continuation, `BINDPOP` is a value the source bound and we discard (or the
reverse), and `CLEAR` is Clojure nulling a local at what it takes to be its last
use, which moves the moment either of the other two does. They co-occur
accordingly -- `CLEAR` with `NILPOP` 22 times and with `BINDPOP` 17 -- and
**52 of the 186 carry nothing else**, against 20 for the next largest block.
Adding `CLINIT` takes it to 73; every other family adds at most 5. That is the
answer to "what is the largest reachable family" and it is uncomfortable,
because `NILPOP` and `BINDPOP` have each been priced *alone* and written off --
the arm-continuation seam at 0 usable discriminators over 4928 sites, the
unused-binding family at 82 expansions whose most favourable case goes from
differing to differing -- and neither write-off was measured against the 52
that need all three together.

**By mass the 196 is one class.** `cloiure/core__init` carries **18131 of the
25202** aligned instructions, 72%, and it is the known `META` head; the next six
are `core$derive` 550, `main$ex_triage` 411, `repl__init` 259, `java/io$fn__46`
194, `core$vector_of` 176 and `template$apply_template` 175, and the rest is
flat. By class count it is two files: `cloiure/core` 88 and `cloiure/pprint` 32
of the 186, with 42 namespaces sharing the other 66.

### Two constructs the emitter did not reconstruct at all, and both are now fixed

**`case` is reconstructed since 2026-09-05, and it was worth 4 classes rather
than the 18 the family count suggested.** The paragraph that stood here said the
missing `case*` was "the whole of the `IDENTICAL` family and most of
`THROWARM`", and that was wrong -- it inferred the population from the symptom
rather than counting it. The count is a `javap -c` over both builds asking which
classes carry a `tableswitch` or `lookupswitch`: the reference has **9** and the
round had **3**, so exactly **6** classes lost a switch, and the other three --
`cloiure/reflect/Constructor`, `Field` and `Method` -- already reproduced theirs
through `defrecord`'s macro body. Of the 18 `IDENTICAL` classes only **5** are
among the six and of the 17 `THROWARM` only **5**; the rest are a `Util.identical`
we emit where the reference does not and a binding-vector `IllegalArgumentException`,
which is the same thing the six `core$cond`/`if-let`/`if-some`/`when-first`/
`when-let`/`when-some` classes carry.

`doc/RULES.md` has the rule. It closes `core$parse_boolean`,
`core/server$repl_read`, `java/process$start$to_redirect__1` and
`test$do_report` outright -- `454` from `458`, 0 lost -- and **every one of
those four was carrying `CLINIT`, `DIRECTCALL` or `OTHER` besides, all of it
downstream**: a `case*` interns its constants in minhash order and never calls
`Util.identical`, so the `<clinit>` comes back with the switch. The two left are
`main$ex_str`, whose instructions are now identical and which is down to five
`LineNumberTable` entries and the `LocalVariableTable` order, and
`main$ex_triage`, down from 3389 javap-diff lines to 626 and left with one
constant index and two local slots -- its grouped clause
`(:compile-syntax-check :compilation :macro-syntax-check :macroexpansion)`,
one arm for four tests in the source and four copies in ours. Grouping is the
only thing left in the family and it is worth one class.

**A `let` that binds a name to itself is a `loop`, and that one is now fixed.**
`for`'s expansion opens `(loop [~gxs ~gxs] …)`, a `loop` with no reachable
`recur` has no back edge, and the decompiler rendered the slot copy as
`(let [s__1 s__1] …)`. Clojure suppresses local clearing across a `loop`
boundary, so the `let` rendering nulls the closed-over field at what it takes to
be the last use and the round emits a `putfield` the reference has not. The
shipped sources hold **16 self-binding `loop`s and 3 self-binding `let`s, all
three carrying a type hint**. `doc/RULES.md` has the rule; it converts 8 sites,
closes 3 classes, `494 -> 491`, 0 losses.

**Its second guard is worth the paragraph, because the number said the opposite
of the source.** Without it the rule also converts `cloiure/gvec.clj`'s
`(let [node ^cloiure.core.VecNode node] …)` and `(let [parent ^… parent] …)`,
where the source wrote a `let` and the emitter dropped the hint from the binding
and re-attached it at each use. Those three conversions take `clears.py` from
14674 to **14669** against the reference's 14627 -- five clearing stores *closer*
-- and close no class. The five are a real surplus in our `let` rendering of
those bindings and the `loop` spelling only masks them, so the guard keeps them
visible and gives back the five.

### What the partition says about the other families

- **`CLINIT`, 58 classes and 20 of them solo, is a location and not a cause.**
  A fn class's `<clinit>` interns the symbols, keywords, vars and lifted
  collections its body mentions, so a `<clinit>` difference is downstream of the
  body text -- except for the 20 whose bodies are identical. Those 20 are two
  things: an extra `Symbol.intern(nil, "quote")` or `"var"` constant, which is
  the `SYNTAXQUOTE` write-off, and three `loading__auto__` classes whose whole
  delta is one integer, `bipush 12` against `bipush 9` -- a `:column`, and so
  reachable only by placing the form at the reference's exact column.
- **`INTLIT` is 1125 hunks over 18 classes and 1147 of its 1125 hunks' 2264
  instructions are in `__init` classes.** It is the same `:line`/`:column` fact
  as `META`, seen as a bare operand rather than as a `withMeta` call.
- **`CLASSCONST` is three `__init` classes.** The reference emits
  `ldc "…"; RT.classForNameNonLoading` inline where we lift the `Class` into a
  `const__N` initialised with `RT.classForName`, 8 sites in `core__init` and 7
  in `core_print__init`.
- **`PRIM` is 15 classes and one of them is worth naming.** `cloiure/core`'s
  bootstrap `dotimes` writes `(cloiure.lang.RT/longCast ~n)`, which Clojure's
  `Intrinsics` table turns into a bare `i2l`; we render that `i2l` as
  `(long size)`, and at line 2815 of the emitted `core.clj` the var `long` does
  not get its `:inline` until line 3490, so it compiles to
  `cloiure/core$long.invokeStatic` and every comparison below it boxes. It is
  **2 hunks**, so the family is not the coercion; the rest of `PRIM` is
  elsewhere.
## The binding-scope block of the 196, partitioned by the table (2026-09-05)

**Measured at `e36b667d`, `class=2720 differing=468.**` The three-way split of
the 468 is **193 differing in the instruction multiset, 16 reordering, 259 same
sequence**; of the 193, 10 differ only in which local slot ASM handed out and
183 carry hunks. `CLEAR`, `NILPOP` and `BINDPOP` -- the three symptoms of *where
a binding begins and ends* -- are **49 of the 183 with nothing else**, against
20 for the next largest block, and that is the population this partitions.

**The instrument is `test/classify/lvtname.py`**, which compares the two
`LocalVariableTable` name multisets per class. It splits the 49 three ways, and
the three want entirely different things:

| sub-family | classes | what the table says |
| --- | ---: | --- |
| a binding dropped outright | **11** | the reference names a local we do not, and we name nothing extra |
| a gensym renumbering | 12 | `-seq__3 +seq__1`, `-temp__2__auto__1 +temp__1__auto__1`: the same bindings, one index apart |
| no name difference at all | 26 | the same bindings; only the clearing and the discarded `nil` move |

**The 11 are one fact and it is now fixed**: Clojure emits `pop` rather than
`astore` for a binding nothing reads and writes the table entry anyway, so the
decompiler sees a discarded value and drops the binding. `doc/RULES.md` has the
rule; it closes 5 of the 468 with 0 losses. The names are
`sep`, `_`, `_`, `opts`, `opts`, `sep`, `at`, `path`, `compile_effect`, `_` and
`_` -- a destructuring position nothing uses, an `:as`, an `if-let`'s inner
binding.

**The 12 gensym renumberings are an effect, not a cause.** `-temp__2__auto__1
+temp__1__auto__1` in `core$generate_interface`, `core$parse_opts_PLUS_specs`,
`java/shell$aconcat` and `pprint$write_tokens` says we consume one fewer
`if-let`/`when-let` gensym somewhere above; `-first__3,seq__3,vec__3
+first__1,seq__1,vec__1` in eight more says the same of a destructuring. Nothing
in these classes is wrong on its own.

**The 26 with no name difference are the residue and they are the hard half.**
Same bindings, same names, same instructions except an `aconst_null; astore`
that moves or a discarded `nil` -- so the emitted text differs in where a scope
*ends*, not in what it binds, and neither the table nor the opcode stream names
a discriminator.

### The two write-offs this re-opens, and the one it does not

**`NILPOP` and `BINDPOP` were each priced alone and neither write-off was scored
against the composition.** The arm-continuation seam is 0 usable discriminators
over 4928 sites and the unused-binding family's most favourable case goes from
differing to differing -- both true, both about the family in isolation, and
**52 classes at 494 (49 at 468) need all three together**. What the partition
adds is that the composition is not one question either: 11 of the 49 are a
dropped binding, which is a *naming* fact the table carries, and 26 are a
scope-end fact it does not.

**`clears.py`'s two totals are the wrong arbiter for this front and
`cdelta.py` is the right one.** The rule takes the round from **14674 to
14696** against the reference's 14627 -- *away* from it -- and it is a strict
improvement: `cdelta.py` goes from **60 classes, extra 114, missing 67** to
**48 classes, extra 114, missing 45**. The round's total is
`reference + extra - missing`, so supplying 22 clearing stores the reference has
and we lacked raises it by 22 while making the two agree at 22 more sites and
inventing none. Read `extra` and `missing` separately; the totals conflate two
opposite errors and a fix to either moves them in the same direction.
## `RANGE` at 469: 15 classes, 33 entries, a cause each (2026-09-05)

**Measured at `774136ba`, `class=2720 differing=469`.** The `ATTR` tier -- the
classes whose `LocalVariableTable` differs and whose instructions do not -- is
28: `RANGE` 15, `ORDER` 8, `NAME` 3, `MIXED` 2. `RANGE` was 18 before the
operator sink and the three `formatter-out` classes are all out of it:
`pprint$multi_defn` and `pprint$pprint_anon_func` are byte identical and
`pprint$single_defn` is `LINES` only.

| sub-family | classes | entries | direction | cause |
| --- | ---: | ---: | --- | --- |
| the arm's trailing value outside the `let` | 5 | 17 | −1 | the `aconst_null` an `if` arm returns |
| a `recur` rendered inside the `let` | 4 | 8 | +9 to +19 | `peeled` declines on `strandsRecur` |
| `peeled` over-cut | 2 | 3 | −5, −46 | the source's `let` lexically covers the tail |
| the hoist's near misses | 2 | 3 | −22, −9 | `asm_type`, `core$fn`, unchanged |
| a `let` in an argument | 1 | 1 | +6 | `the_array_class` |
| the next statement inside the body | 1 | 1 | +12 | `print_throwable` |

**The one-byte `pprint` nest is explained, and it is not the sink and not
`peeled`.** `pprint$pprint_ns_reference` (9 entries), `pprint$pprint_map`,
`pprint$pprint_let`, `pprint$pprint_defn` (3) and `pprint$pprint_ns` (3) each
end every entry exactly 1 short. In `pprint_ns_reference` the reference ends all
nine at 203 and we end them at 202, and 202 is an `aconst_null` -- the value the
`if`'s then-arm returns, after the `pop` at 201. The source is `(let [[start
end] … [keyw & args] …] (pprint-logical-block …))`, whose value is nil, and
`Compiler.LetExpr.emit` writes the end label after the body, so that
`aconst_null` is **inside** the `let`. We emit `(do (let [… ] BODY) nil)` --
the arm's `nil` continuation appended at the statement level, after the `let` has
already been closed around `BODY` alone. `pprint_map`'s `prefix`,
`pprint_let`'s `base_sym` and the three-binding groups of `pprint_defn` and
`pprint_ns` are the same fact. Three of the five are `LocalVariableTable`-only
and would close; `pprint_defn` and `pprint_ns` also carry `LineNumberTable`
entries at 275/274 against 273 and 224/223 against 222.

**It is not `peeled`, which was the obvious reading and is measurable.**
Declining the peel when the tail is exactly `nil` changes one emitted file --
`cloiure/pprint/pprint_base.clj`, not `dispatch.clj` -- and costs a class,
`469 -> 470`. The `(do <let> nil)` of these five is built by whatever appends the
arm's continuation, not by the peel.

**The `recur` group is one gate.** `core$fn__30` (`c`, `e`, +9),
`core$keep$fn__2` and `core$keep_indexed$keepi__1$fn__1` (`x`, +9) and
`test$test_vars` (two `once-fixture-fn`/`each-fixture-fn` pairs, +19) all render
the enclosing loop's own `recur` inside the `let` that precedes it. `keep`'s
emitted arm is `(let [x (f (.nth ^cloiure.lang.Indexed c i))] (do (if (nil? x)
nil (chunk-append b x)) (recur (unchecked-inc i))))` against a source whose
`let` is the whole of a `dotimes` body; the +9 is the `lload/lconst_1/ladd/
lstore` and the back `goto`. `peeled` is the machinery that would cut it and
`strandsRecur(rest)` is the clause that declines, which is correct as written --
the tail is the loop's continuation and moving the `let` out of it is not a
suffix cut. **`test$test_vars` is the same shape one size up and the operator
sink does not reach it**: its `(once-fixture-fn (fn [] …))` puts the `fn` in
*argument* position, the reference's `once-fixture-fn` closes at 213 after the
`invokeinterface` and the `pop`, and the 19 bytes we add are the `doseq`'s
`lload/ladd/lstore/astore/astore/goto`.

**`peeled` over-cuts in two.** `core$drop_while$fn__1$fn__1` closes `drop?` at
47 against 93 -- our body stops at the `and`'s merge where the source's `(let
[drop? @dv] (if (and drop? (pred input)) …))` covers the whole `if` -- and
`pprint$fixed_float` closes `fixed-repr` and `prepend-zero` at 1473 against
1478, cutting the `aload 7; aconst_null; astore 7` that reads and clears the
returned `navigator`. Both tails are texts `contAt` cannot key distinctively:
`nil` in the first family, `navigator` here.

**The two singletons.** `core$the_array_class` is `(RT/classForName (let [cn
(namespace sym)] (buildArrayClassDescriptor …)))` in the source -- the `let` is
the call's *argument* -- and we hoist it out, so `cn` runs to 97 rather than 91.
`sunk`'s descent walks past the level the reference wants: `covering` finds the
`buildArrayClassDescriptor` form, descends again to the `(if …)`, and the final
gate declines there. **The LVT names the level exactly**, 91 being the end of the
`buildArrayClassDescriptor` call, which is the same evidence the operator sink
spends. `core$print_throwable` closes `temp__2__auto__4` at 931 against 919,
taking the following `(.write ^java.io.Writer *out* "]")` into the `when-let`'s
body; it is a `peeled` near miss with an ordinary statement rather than a
`recur` in the tail.
### `RANGE` at 466 after the arm's `nil`: 10 classes, 16 entries (2026-09-05)

`nilInside` closed the five-class one-byte nest above. `ATTR` is 23 -- `RANGE`
10, `ORDER` 8, `NAME` 3, `MIXED` 2 -- and the table becomes:

| sub-family | classes | entries | direction | cause |
| --- | ---: | ---: | --- | --- |
| a `recur` rendered inside the `let` | 4 | 8 | +9 to +19 | `peeled` declines on `strandsRecur` |
| `peeled` over-cut | 2 | 3 | −5, −46 | the source's `let` lexically covers the tail |
| the hoist's near misses | 2 | 3 | −22, −9 | `asm_type`, `core$fn`, unchanged |
| a `let` in an argument | 1 | 1 | +6 | `the_array_class` |
| the next statement inside the body | 1 | 1 | +12 | `print_throwable` |

`pprint$pprint_defn` and `pprint$pprint_ns` leave `RANGE` for `LINES`;
`pprint$pprint_let`, `pprint$pprint_map` and `pprint$pprint_ns_reference` leave
the front entirely.
## `CLINIT`, all 24 solo classes with a count and a cause (2026-09-05)

**Re-derived at `325098e5` and the population is 24, not 20.** `insn.py` over
the 454 the round-1 tree reports, minus the 3 round-only class names it counts
as differing because `cmp` has nothing to compare them with, gives 178 classes
carrying hunks and 77 of them solo; `CLINIT` is 24 of the 77 against 59
carrying it at all. The earlier note that the 24 are "two things, the
`SYNTAXQUOTE` write-off and three `loading__auto__` columns" was wrong on the
first half: **the extra `Symbol.intern(nil, "quote")` is not the syntax quote's
own symbol and it is not unreachable.**

**It is one fact with three faces.** `Compiler.registerConstant` keys an
`IdentityHashMap` and `LispReader` expands `'`, `#'` and `@` through the static
finals `QUOTE`, `THE_VAR` and `DEREF`, so N occurrences of a reader macro in one
class share one constant and N written-out long forms mint N. 17 of the 24 are
that, in three groups; `doc/RULES.md` has the rule that closes the first.

| class | cause | |
| --- | --- | --- |
| `core$assert` | `(pr-str '~x)` in each of two arities, one `quote` const against two | closed |
| `core$ns` | five `'` sites, four surplus consts | closed |
| `core$emit_protocol` | `'~(map :name (vals sigs))` and `'~sigs` | closed |
| `core$emit_protocol$fn__5` | `'~(:name s)` and `'~s` | closed |
| `pprint$formatter` | `'cloiure.pprint` and `'~'cached-compile` | closed |
| `pprint$getf` | `@@~'this`, one `cloiure.core/deref` const against two | closed |
| `test$assert_any` | `'~form` | closed |
| `test$assert_predicate` | `'~form`, `'~pred` | closed |
| `test$fn__16` `$fn__17` `$fn__18` | `'~form` in `is`/`are`/`testing` | closed |
| `repl$doc` | six `#'` sites, one `var` const against six | closed in this family, class still differs |
| `pprint$pprint_logical_block` | five `#'` sites | closed |
| `pprint$formatter_out` | two `#'` sites | closed |
| `core$with_loading_context` | `^Object loading#` emitted `~(with-meta 'loading__1__auto__ …)` | closed |
| `core$emit_method_builder` | `^AFunction f#` | closed in this family, class still differs |
| `pprint$write_to_base` | `^Writer w#` | closed |
| `core$generate_class$to_types__1` | `(pos? (count cs))` as `(> … 0)`, one `0L` const one place earlier | priced |
| `core$generate_proxy$to_types__1` | the same fn, the same line | priced |
| `pprint$inc_s` | `(neg? i)` as `(< i 0)` | priced |
| `pprint$column_writer$fn__3` | effect of `(neg? nl)`, the `:base` keyword const moves with it | priced |
| `java/javadoc$loading__1__auto____1` | one integer, `bipush 12` against `bipush 9` | a `:column` |
| `java/shell$loading__1__auto____1` | `bipush 14` against `bipush 10` | a `:column` |
| `pprint$loading__1__auto____1` | `bipush 30` against `bipush 28` | a `:column` |

**The gensym three are the same identity fact seen through the reader's other
sharing rule.** Within one syntax quote `LispReader` maps every `x#` to one
gensym object, and `syntaxQuote` strips the meta off the symbol and re-attaches
it around the *shared* symbol, so `^Writer w#` and the bare `w#` beside it are
one constant. The emitter renders the hinted occurrence as
`~(with-meta 'w__1__auto__ ...)` with a syntax-quoted meta map, an unquote that reads a
fresh symbol, and the class comes back one constant long. There are exactly
**3** such sites in the emitted tree, one per class, and a hand patch writing
`^{:tag java.io.Writer} w#` in their place closes `core$with_loading_context`
and `pprint$write_to_base` outright and closes `core$emit_method_builder`'s
`<clinit>` -- `443 -> 441` measured on top of the quote rule, 0 lost, with
`emit_method_builder` left differing in the line and local tiers only. What it
costs in the decompiler is `CloiureSugar.element` recognising
`(with-meta 'GENSYM META)` and rendering the gensym atom with `pre` set to the
literal meta map, which is only sound when the meta form has no unquote in it.

**The last seven are already priced elsewhere and no rule here reaches them.**
The four `(pos? x)`/`(neg? x)` classes are `doc/OPEN-THREADS.md`, "`ORDER`, all
22 classes with a count and a cause" -- the two spellings compile to the same
instructions and differ only in that `NumberExpr`'s constructor registers the
literal whether or not it is emitted. The three `loading__auto__` classes are a
single `bipush`, the reader's `:column` on the `ns` form's own list, reachable
only by placing the form at the reference's exact column.

**What the rule moved in the partition.** Re-running `insn.py` and `insnfam.py`
over the 438 named classes left of the 441: the instruction-differing population
goes **178 -> 161** and the solo column **77 -> 65**, with `CLINIT` **24 -> 13**
solo, **59 -> 45** any, 220 -> 194 hunks and 1443 -> 1258 instructions. No other
family moves by more than one class, which is what a rule confined to the
`<clinit>` constant order has to report.

## The reader-macro family closed at `439 -> 435` (2026-09-05)

**Both remaining thirds are rules now and neither needed the owning class
plumbed into `CloiureSugar`.** `#'` gained `pprint$formatter_out` and
`pprint$pprint_logical_block`, `^tag gensym#` gained `core$with_loading_context`
and `pprint$write_to_base`, 4 gained and 0 lost against a fresh round-1 decompile
of `1e5a10fa`. `repl$doc` and `core$emit_method_builder` lose their `CLINIT`
hunk and stay differing in other families.

**The discriminator for `#'` is in the emitted text, not in the class file.**
Every long-form `(var …)` this corpus writes inside a syntax quote writes it as
`(var ~x)` -- `core_deftype.clj` five times, `test.clj` three, `core.clj` three,
`repl.clj` once -- against `core_deftype.clj:231`'s single `((var imap-cons) …)`.
So `CloiureSugar.reader` rewrites `(var X)` to `#'X` only when `X` is a plain
unmarked atom, which leaves every `~`-payload alone and needs no field-count at
all. That is why the earlier "data-position only" candidate measured exactly
neutral at `+2 / -2`: it rewrote `emit_protocol`'s four `(var ~name)` into
`#'~name`, collapsing four `var` constants into the one `THE_VAR` shares.
`repl$doc` is the case that proves the fact is per site and not per class --
it carries seven `#'` and one written `(var ~name)`, so its class has two `var`
constants and a class-level test would decline it.

**The gensym rule has to be gated on the gensym, and the reason is
`Compiler.resolveSymbol`.** `syntaxQuote` rebuilds an auto-gensym through
`Symbol.intern(null, stem + "__" + unitID + "__auto__")` and a bare symbol
through `resolveSymbol`, and both drop the reader's metadata off the symbol
before `(quote sym)` becomes a constant -- the meta comes back as a runtime
`with-meta` around it. A symbol that is **already namespace-qualified** takes
neither path: it arrives at `(quote sym)` still carrying the `:tag`, and the
constant is emitted `Symbol.intern(…).withMeta(RT.map(…))`, 18 instructions the
reference does not have. Rendering `^java.io.Writer cloiure.core/*out*` for
`~(with-meta 'cloiure.core/*out* …)` therefore **lost 3** --
`pprint$pprint_logical_block`, `pprint$print_length_loop` and
`pprint$with_pretty_writer`, the first of them a class the `#'` rule had just
closed -- while gaining the same 2. `CloiureSugar.tagged` requires `stemOf` to
name an auto-gensym, and the loss goes to 0.

**`^java.io.Writer w#` is emitted rather than the `^{:tag java.io.Writer} w#`
the hand patch used.** `LispReader.MetaReader` maps a `Symbol` meta to
`RT.map(TAG_KEY, meta)`, so the two read identically, and the shorter one moves
fewer columns. `grew` had to learn about it: the reconstructed form is verified
by `same(expand(d), f)`, and an atom carrying a `pre` expands back through the
original `with-meta` subtree held in `inner` rather than through `'atom`.
Without that the whole syntax quote fails its own check and unwinds to
`(seq (concat …))` -- which is what the first version of the rule did to four
files.

## `OTHER` is one class by mass and eight causes by reach (2026-09-05)

**Re-derived at `325098e5`, `class=2720 differing=454`**, which is what
`cljhalf.sh` reports on that build's own decompile and what the gate's
`iterate.sh` reported the same evening. Every family count in the tables above
predates the `case*` reconstruction and none of them should be trusted without
re-running `insn.py` and `insnfam.py`; the partition at 454 is:

| family | solo | any | hunks | insns |
| --- | ---: | ---: | ---: | ---: |
| `OTHER` | 18 | 85 | 1383 | 14719 |
| `CLINIT` | 24 | 59 | 220 | 1443 |
| `NILPOP` | 18 | 45 | 53 | 102 |
| `CLEAR` | 3 | 37 | 96 | 213 |
| `DIRECTCALL` | 4 | 20 | 35 | 356 |
| `BINDPOP` | 1 | 19 | 42 | 44 |
| `INTLIT` | 3 | 18 | 1125 | 2264 |
| `PRIM` | 1 | 15 | 33 | 351 |
| `RECURDUP` | 0 | 13 | 20 | 198 |
| `IDENTICAL` | 0 | 13 | 21 | 268 |
| `THROWARM` | 5 | 12 | 35 | 745 |
| `CLASSCONST` | 0 | 9 | 70 | 488 |
| `SYNTAXQUOTE` | 0 | 9 | 131 | 2011 |
| `META` | 0 | 5 | 81 | 909 |
| `VARLIFT` | 0 | 2 | 30 | 350 |
| `NUMBOX` | 0 | 1 | 1 | 3 |
| `RECURSHARE` | 0 | 1 | 2 | 30 |
| total | 77 | 178 | 3378 | 24494 |

`OTHER` is the largest family on every column, and **the mass ranking and the
reachable ranking name entirely different things**. By mass it is one class:
`cloiure/core__init` carries **1093 of the 1383 hunks and 12895 of the 14719
instructions, 79% and 88%**, and it carries eight families besides, so no rule
against any of them closes it. What is left over is **290 hunks and 1824
instructions across 84 classes**, and the classes whose *whole* delta is
`OTHER` -- the population a rule here can actually close -- are **18, carrying
48 hunks and 345 instructions between them**. Sixty-six of the 85 are top-level
`cloiure/*`, 6 `cloiure/core`, 4 `cloiure/pprint`, 4 `cloiure/java`.

### `core__init` is the `META` head seen without a `withMeta` in the hunk

`insnfam.py` calls a hunk `META` when the 400-character hunk text mentions
`withMeta`, and a `__init0` hunk is almost always cut before it reaches one.
Pooling every `__initN` into one method -- the split between them is a constant
*index* boundary and moves the moment either side emits one constant more --
the net multiset delta is **ours +17522 against the reference, −125 the other
way**, and it is one thing:

```
+2542 dup            +592 ldc // String line     +517 IObj.withMeta
+2542 aastore        +592 ldc // String column   +587 RT.map
+1271 RT.keyword     +1184 Integer.valueOf       +587 anewarray Object
```

517 lifted collection constants carry a reader `{:line N :column M}` map the
reference's do not. That is the `META` write-off -- the reader attaches
`:line`/`:column` to every non-empty list, the data-position sites are taken and
the rest are right as emitted -- and it accounts for essentially all of
`core__init`'s share of `OTHER` and of `INTLIT`'s 1125 hunks with it.

**Two smaller facts in the same class are not that**, and both are visible only
in the pooled delta. Ours emits **70 more `Var.setMeta`** calls in `load()`, each
with a lifted `const__N:AFn` -- a `PersistentArrayMap` -- holding `:file
"cloiure/core.clj"` and a line and column; and **22 more `Var.setDynamic(true)`**
with the matching `:dynamic true` in the map. Both are `def` metadata our
emission supplies where the shipped `core.clj` supplies none. Neither was
probed further.

### The 18 solo classes, with a cause each

| class | hunks | cause |
| --- | ---: | --- |
| `core$assert_valid_fdecl` | 4 | the forward-declaration stub given the real body |
| `instant$validated$fn__1` | 10 | nine `assert`-style guards nested rather than left as statements |
| `core$iteration$reify__1` | 6 | the closed-over field order, `vf`/`kf` |
| `core/server$remote_prepl$fn__1` | 4 | the one remaining placeholder, plus a moved `getfield` |
| `core$generate_proxy` | 2 | `PersistentArrayMap.EMPTY` evaluated at a different point |
| `core$load_all$fn__1` | 2 | a whole sub-expression at a different point |
| `pprint$fn__7` | 2 | `astore` before `Var.getRawRoot` rather than after |
| `pprint$pprint` | 2 | the two-element argument array built at a different point |
| `test/tap$print_diagnostics` | 2 | `ldc "actual:"` at a different point |
| `core$max_key` | 2 | the `Numbers.gte` arm and its local clears dropped |
| `core$min_key` | 2 | the same with `Numbers.lte` |
| `core$Throwable__GT_map` | 1 | a dropped `^Throwable` hint: `getStackTrace` goes reflective |
| `core$generate_proxy$abstract_QMARK___1` | 1 | `invokeNoArgInstanceMember` where the reference has `invokeInstanceMethod` |
| `core/reducers$monoid` | 2 | the source's `(fn m …)` emitted unnamed |
| `pprint$init_cap_writer$fn__3` | 2 | the closed-over field order, `writer`/`capped` |
| `repl/deps$add_libs` | 2 | one `assert`-style guard nested rather than left as a statement |
| `main$repl` | 1 | `pop; aconst_null` against a dead `nop; nop; athrow` tail |
| `tools/deps/interop__init` | 1 | a reader `:line`/`:column` map, the `META` write-off again |

**Eight causes over eighteen classes and the largest holds six.** The six are
*evaluation order*: the same instructions in both builds at a different point in
the stream, which `insn.py` reports as a delete and an insert of identical text.
`othersub.py` detects them by matching the two halves exactly and finds 8
classes carrying one and 4 whose whole delta is one; by hand the count is 6,
because `remote_prepl$fn__1` and `pprint$fn__7` each carry a second hunk beside
the move. **Neither `cljone.sh` nor `mass.py` can see any of them** -- the first
prints the opcode multiset and the second normalises jump targets -- so this
family reads as `delta 0` on both instruments and is only visible to `cmp` and
`javap -p -c -constants`.

### Two of the eighteen closed, `454 -> 450`

`(fn m …)` in `cloiure/core/reducers` was the only one of **162** nested classes
with a named stem that the emitter did not reproduce, and it was the seventeenth
name in the gate's reference-only list -- the other sixteen are the
`core$eval5NN` that `definline` mints and no class file records.
`doc/RULES.md` has the rule. It closes `reducers$monoid` and
`reducers$monoid$fn__1`, and takes the name lines to **16 reference-only and 2
round-only**, the two being `core$assert_valid_fdecl$fn__3` and `$fn__4` -- the
stub row of the table above, which is now the whole of that column.

The rule had to be made **before** the closure's body is laid out rather than
after, and the two shapes that do it afterwards are in `doc/DEAD-ENDS.md` with
what each cost: naming unconditionally is `+7 −73`, and stripping the redundant
name at the binding site leaves the newlines the longer prefix had already
placed and breaks the AOT besides.

`core$iteration$reify__1` and `$next__1` closed with it and **not by the naming
rule**: computing the binding's name before its initialiser is rendered calls
`slotName` on every binding rather than only on the ones that survive as
bindings, and `slotName` marks `usedSelf`. The two `let` sinks that moved are
both toward the source -- `cloiure/core_print`'s `Throwable->map` now has its
`(let [st (.getStackTrace t)] …)` as the fourth argument of the `merge`, where
the shipped source has it.

### What is left, by sub-family

Over all 1383 `OTHER` hunks, with `core__init`'s share in brackets:

| sub-family | classes | hunks | insns | what it is |
| --- | ---: | ---: | ---: | --- |
| `REST` | 68 | 969 [775] | 8639 | no single signature |
| `LINECOL` | 8 | 314 [297] | 5644 | a reader `:line`/`:column` map |
| `OPERAND` | 4 | 38 | 76 | the same opcodes, one operand apart |
| `MOVE` | 8 | 32 | 156 | the same text at a different point |
| `ASSERTARM` | 2 | 12 | 146 | a guard nested rather than left a statement |
| `FIELDORDER` | 4 | 10 | 20 | the closed-over field order |
| `GENNAME` | 2 | 5 | 16 | a generated class name |
| `REFLECT` | 3 | 3 | 22 | a reflective call one side makes |

**`REST` outside `core__init` is 194 hunks over 67 classes and three of its
blocks have a name.** `cloiure/core_proxy__init` 16 and `cloiure/gvec__init` 6,
with 5 more in `core__init`, are all one shape: our `load()` emits `getstatic
const__N:Ljava/lang/Object; checkcast cloiure/lang/Var` where the reference
emits a `const__N` already typed `Var` -- 27 sites, three classes, and the
constant's declared type is what separates a var the compiler registered as one
from a plain lifted constant. `cloiure/core$generate_class` is 7 hunks of `ref:
RT.intCast:(J)I; GeneratorAdapter.push:(I)V` against `our: push:(J)V` -- the
source's `(. gen push (int 0))` in `genclass.clj` with the `(int …)` erased, so
overload resolution picks `push(long)`; the same delta is in `core/Vec` 5,
`core/VecSeq` 2, `core$vector_of` 2 and `core$to_array_2d` 1, **16 hunks over 5
classes, every one of them multi-family**. And `pprint/pprint_base__init`'s ten
`ref: iconst_1 / our: sipush 247` rows are `LINECOL` through a misalignment: a
`:column 1` aligned against a `:line 247` in the same metadata map.

**The rest of `REST` is a tail.** 436 distinct opcode-delta signatures over 1383
hunks, and the largest that is not `core__init`'s own metadata block holds 12.
That is the same verdict `CODE-insn` got at 112 classes and 82 signatures, and
it should stop anyone ranking `OTHER` by mass again: the 14680-instruction
headline is one class's reader metadata, and what a rule can reach is 345
instructions in eighteen classes.

## The three named blocks of `REST`, with a count and a cause each (2026-09-05)

Re-derived at `1e5a10fa` on a fresh decompile: `cljhalf.sh` reports
`class=2720 differing=439 caused=0`, which is the figure the round reports.
The three blocks the `OTHER` partition named inside `REST` are three different
kinds of thing, and only two of them were facts about the emitter.

**The dropped `(int …)` is a wrong emission and it breaks `gen-class`.** The
seven hunks in `cloiure/core$generate_class` are `(. gen push (int 0))`,
`(int i)` and `(int 1)` in `genclass.clj` emitted as `(.push gen 0)`, which
resolves to `GeneratorAdapter.push(long)`. A `:gen-class` namespace with `:init`
and `:state` then generates a constructor that pushes a `long` where
`RT.nth(Object,int)` wants an `int`: `VerifyError: Type long_2nd is not
assignable to integer`. It compiles, `cljsubst.sh` passes it, `cljround.sh`
never sees the file and `behave.sh` had one `genclass` probe, on
`macroexpand-1` of the `gen-class` macro, which does not reach
`generate-class` at all. `doc/RULES.md` has the rule and the discriminator;
`doc/INSTRUMENTS.md` has the probe that now sees it.

**The other four classes the partition put in that block are not that family,
and calling the first three harmless was wrong.** `core/Vec`, `core/VecSeq` and
`core$vector_of` have no `push`; their dropped `intCast:(J)I` is the pair
`emitTypedArgs` inserts for `(unchecked-multiply-int 31 hash)`, whose two
arguments are `long` loop locals and whose intrinsic is `imul`. Ours emitted the
long-width function and got `lmul; ladd` for the reference's `intCast; intCast;
imul; i2l` -- an intrinsic naming question, not a cast one, **and a hash
computed at the wrong width**. It does not merely differ: `Vec.hashCode` and
`VecSeq.hashCode` accumulate at 64 bits and narrow once at the `^int` return
through `RT.intCast(long)`, which throws rather than truncating, so
`(.hashCode (vector-of :int 1 2 3 4 5 6 7 8))` answered `ArithmeticException:
integer overflow` where the reference answers `1800099717`. `CloiureBody.intWidth`
names the width now; `doc/RULES.md` has the rule and the three values.
`core$to_array_2d`'s single hunk is the reflective `RT.aset` arm: ours boxes the
index with `Numbers.num(J)` where the reference boxes `RT.intCast(J)I` with
`Integer.valueOf`. That one is harmless and was checked rather than assumed --
`Reflector.boxArg` narrows the `Long` for the `int` parameter and
`(to-array-2d [[1 2] [3 4]])` answers alike on both -- and it is not closed here.

**The 27 `checkcast cloiure/lang/Var` are an unreconstructed `import*`**, and
they close. See `doc/RULES.md`. `cloiure/core_proxy__init` drops from 165 javap
hunks to 0, `cloiure/gvec__init` from 83 to 45, and `core__init`'s
`checkcast Var` rows from 664 to 597; `mass.py`'s total falls 23464 -> 23151 and
`OTHER` 1940 -> 1709. No class closes, because all three also carry the reader
metadata.

**The ten `:column 1` rows have no cause of their own.** In
`cloiure/pprint/pprint_base__init` they are `Integer.valueOf` arguments at odd
indices of a `def`'s metadata array, paired with a `:line` row at the index
two below: the reference has `:line 45 :column 1` and ours `:line 37 :column
247`. Our emitted file puts several top-level `def` forms on one line, so a
`def` that is not first on its line gets a `:column` other than 1. That is the
position-keyed `META` write-off seen from the `:column` side rather than a
second fact, and fixing the `:column` half alone buys nothing: the `:line` in
the same map is unreproducible, and a class closes only when every one of its
families does.
## The `LocalVariableTable` name partition re-derived at 435 (2026-09-05)

**Measured at `f6f8d12d`, `class=2720 differing=435`.** `lvtname.py` over the
whole 435 -- not over the binding-scope block it was written for -- reports **41
classes with a name difference**, and they are four causes rather than the three
the 468 partition named:

| sub-family | classes | what the table says |
| --- | ---: | --- |
| a `when-let` rendered as `if-let` | 7 | `-temp__2__auto__1 +temp__1__auto__1` |
| a destructuring gensym renumbering | 15 | `-vec__3,seq__3,first__3 +vec__1,seq__1,first__1` |
| a binding the reference names and we do not | 18 | `-sym_type`, `-compile_effect`, `-accept,name` |
| a name only we carry | 11 | `+threaded`, `+clj__23_0`, `+b__GT_k` |
| a reader gensym renumbering | 3 | `-p1__6_SHARP_ +p1__4_SHARP_`, `+p1__95_SHARP_` |

A class can be in more than one: 11 carry a reference-only name and nothing
else, 10 a gensym renumbering and nothing else, 6 a `temp__N__auto__` and
nothing else, 4 an extra name and nothing else, and `cloiure/core$generate_class`
carries four of the five at once.
**The 7 are one cause and it is now a rule** -- `doc/RULES.md`, "A `when-let`
whose `nil` arm was filled with the continuation". `when-let` and `if-let`
compile identically and the `temp__N__auto__` row is the only thing that says
which was written; the continuation folded into the arm made the else non-`nil`,
so the resugarer read `if-let` at 9 sites. 7 close, 2 are `RECURDUP`.

**The 15 are the `loop` macro's discarded test-`destructure`, and that is a cause
rather than "an effect of something above".** `cloiure/core.clj:4728` is
`(let [db (destructure bindings)] (if (= db bindings) …))` -- the macro
destructures its whole binding vector once merely to find out whether it needs
to, throws the result away, and only then mints `(gensym)` for each destructured
binding and expands into an outer `let`, a `loop*` and an inner `let` that each
destructure again. So the original consumes **three** `vec__/seq__/first__` sets
and keeps the third; the emitter writes that expansion out verbatim -- for
`cloiure/core$distinct_QMARK_` character for character, `(let [s #{x y} G__1 more
[x & etc :as xs] G__1] (loop [s s G__1 G__1] (let [s s [x & etc :as xs] G__1]
…)))` -- which consumes **two** and keeps the second. The reference's `vec__`
stem is `vec__2, vec__3` against our `vec__1, vec__2`, and the `G__1` matches
because `gensym`'s own stem counter is separate. **Six of the 15 are
instruction-identical**: `distinct_QMARK_`, `fn__58`, `parse_opts`,
`print_sequential`, `seque$fill__1` and `main$main` differ in nothing but these
names. Reaching them means emitting `(loop [s #{x y} [x & etc :as xs] more] …)`
where the expansion stands, which is a resugar of a five-part shape and pays the
column tax of a shorter text. **Done on 2026-09-06** -- see "The `loop`
destructuring family is closed" at the end of this file, which also corrects the
15: the `loop` macro's own share of that column is 7 sites, and four of the six
named here close.

**The 29 with no name difference are `cdelta.py`'s population minus the 15 that
have one**, and the partition is causal:

| family | classes | net | what it is |
| --- | ---: | ---: | --- |
| `RECURDUP` | 9 | +36 | we write a `recur` in each arm; the reference shares one |
| `DISCARD` | 9 | +6 | a `nil` the reference binds and clears |
| `OTHER` | 5 | −8 | |
| `RECURSHARE` | 4 | −8 | the reference writes a `recur` we share |
| `STMTIF` | 2 | +2 | `core$if_let` and `core$if_some`, whose mass is `SYNTAXQUOTE` |

`RECURDUP` and `RECURSHARE` are the same seam seen from both sides -- 13 of the
29 -- and both are `ifCore`'s arm continuation. That leaves `DISCARD`'s 9 and
`OTHER`'s 5 as the only part of this block that is not already priced.
## The `loop` destructuring family is closed, and it was 7 sites and not 15 (2026-09-06)

**`class=2720 differing=434 -> 430`, 4 gains and 0 losses, radius 4 files.**
`cloiure/core$distinct_QMARK_`, `core$parse_opts`, `core$seque$fill__1` and
`main$main` close; `core$print_sequential` and `core$fn__58` are left with one
`LineNumberTable` row each. The rule is `CloiureSugar.loopBind` and
`doc/RULES.md` has it.

**The population was 7 sites, not the 15 the previous entry gave.** The 15 was
`lvtname.py`'s whole destructuring-gensym-renumbering column, which lumps every
cause that shifts a `vec__/seq__/first__` number; the `loop` macro's own is 6 of
them plus `core$fn__58`, whose delta the previous partition put in another
column. Scanning the emitted tree for the expansion's shape -- an all-self-binding
`loop` head whose body is a `let` binding each `bi` to its own `gi` -- finds
**8 sites in 4 files and nothing else in the other 41**, so the family was
enumerable before any decompiler change was written and should have been
enumerated. `lvtname.py` over the whole differing list goes from 36 classes with
a name difference to 30, and `seq__3`, `first__3` and `vec__3` leave the
reference-only column entirely.

**The eighth site is `core_print$lift_ns` and it is declined by a `_`.** Its
outer copy of the binding form prints `[[_ _ :as entry] & entries]` where the
inner prints `[[k v :as entry] & entries]`, because the outer `k` and `v` are
bound and never read; the rule requires the two copies to print identically and
refuses. The class also carries `-k,-v` in `lvtname.py`'s reference-only column,
so a wildcard match that kept the named copy would close both halves at once. Not
measured.

**The two that did not close are the placement family and predate this.**
`core$print_sequential` wants `line 54: 198` and gets 53, because the emitted
text puts `(.write w begin)` and `(when-let [xs (seq sequence)])` on one line;
`core$fn__58` wants `line 416: 249` and gets 415. Both rows are in the base
build's javap diff as well. `fn__58` went from three renumbered gensym sets plus
that row to the row alone, so the class is one placement away rather than two
families away.

## The 16 clearing-residue classes that are not the arm seam, a cause each (2026-09-06)

**Fourteen of the sixteen are one marker and two are another.** Over
`DISCARD`'s 9, `OTHER`'s 5 and `STMTIF`'s 2 -- the part of `cdelta.py`'s 29
with no `LocalVariableTable` name difference that is not `RECURDUP` or
`RECURSHARE` -- counting `aconst_null` immediately followed by `pop` in both
builds says:

| class | net | ref nil-pop | round nil-pop | cause |
| --- | ---: | ---: | ---: | --- |
| `core$load_data_reader_file$fn__1` | +3 | 2 | 0 | throw arm |
| `core$_cache_protocol_fn` | +2 | 1 | 0 | throw arm |
| `core$emit_protocol$fn__2` | +2 | 2 | 0 | throw arm |
| `core$extend` | +2 | 4 | 2 | throw arm |
| `core$load_data_reader_file` | +1 | 1 | 0 | throw arm |
| `core$derive` | +4 | 7 | 2 | throw arm (`assert`) |
| `core$if_let` | +1 | 4 | 1 | throw arm (`assert-args`) |
| `core$if_some` | +1 | 4 | 1 | throw arm (`assert-args`) |
| `core$to_array_2d` | −1 | 1 | 0 | loop exit |
| `pprint$fn__33$fn__1` | −1 | 1 | 0 | loop exit |
| `pprint$fn__34$fn__1` | −1 | 2 | 1 | loop exit |
| `pprint$fn__35$fn__1` | −1 | 1 | 0 | loop exit |
| `repl$source_fn` | −1 | 1 | 0 | loop exit |
| `core$generate_class$emit_forwarding_method__1` | −13 | 6 | 5 | loop exit |
| `core.server$start_server` | +1 | 0 | 0 | `doto`'s trailing read |
| `core.server$remote_prepl` | +1 | 0 | 0 | `doto`'s trailing read |

**The clearing delta is a consequence and the nil-pop is the cause.** Where the
reference has `aconst_null; pop` and we do not, the reference's `if` had a `nil`
arm in statement position and the continuation stood after it; ours folded the
continuation into the arm, which moves every local's last read and so moves
every clearing store. Sixteen sites, eight `throw` arms and six loop exits, are
one question asked twice.

**The six loop exits were reachable and are closed** -- `doc/RULES.md`, "A
loop's exit continuation is hoisted out of the `(loop [` wrapper at two more
blockers". Missing clearing stores fall 40 to 15 over the whole build.
`repl$source_fn` is left: its continuation starts with `(`, so neither new
guard reaches it, and the class differs far more widely than this.

**The eight `throw` arms are `ifCore`'s `keptThrows` rule at line 3599 and it is
already written.** It rewrites `(if c (throw …) REST)` into
`(do (if c (throw …) nil) REST)` and demands `nilPop(then) + nilPop(els) > 0`
and `!nilBetween(is, fallTo)`. The two are close to mutually exclusive by
construction: `nilOffsets` collects every `aconst_null; pop` in the method and
`nilBetween` refuses when one lies between the head block's end and the fall-to
statement's start, which is exactly where the `nil` arm's own pop sits. Whatever
the intended reading, the evidence the first condition wants is the evidence the
second rejects.

**`doto` in statement position is the two that carry no nil-pop at all, and it
is a fact about the *absence* of a clearing store.** `(doto x (.a) (.b))` is
`(let [g x] (.a g) (.b g) g)`, and the trailing `g` in statement context emits
nothing at all -- `LocalBindingExpr.emit` returns without a load -- while still
registering as a clear site during analysis and cancelling the clearing store of
the read before it. So the reference's last *emitted* read of that local has no
`aconst_null; astore`, ours does, and the missing store is the only trace the
trailing read leaves. `core/server.clj`'s `thread` macro is a `doto`; adding
`G__1` back by hand to both sites takes `start_server` from 21 clearing stores
to the reference's 20 and `remote_prepl` from 26 to 25, with `differing=` and
the differing list unmoved. Not implemented: neither class closes -- `start_server`
is left one local slot out and `remote_prepl` one lifted constant short -- and
the decompiler-side test would have to separate a suppressed statement read from
an unclearable binding and from a read under a foreign clear root.

## The 90 classes with "no placement pass" were four writer paths and an artefact (2026-09-06)

**"No placement pass over the class" was an attribution failure of the join, not
a statement about the writer.** The dump it was built from tags `Fn.body`,
`writeBootstrap`'s `TOP` and its `BOOTDEF` and nothing else, and the join walked
`$`-prefixes to find an owning `Fn`. `closed()` and the plain-`def` branch print
nothing, and a class named `ns$fn__N` or `ns$reify__N` has no `$`-parent that is
an `Fn`, so every class either of those two paths emits came out unattributed.
`closed()` places 320 forms and the plain-`def` branch 92; between them they are
the bulk of the family.

**Re-derived with the dump keyed on the unit path rather than on the class**, at
`class=2720 differing=426` with 836 rows over 211 classes differing in the
`LineNumberTable` alone. The instrumented tree was `diff -rq`-identical to the
round's, and the four paths compute 15683 cuts between them:

| | rows | classes |
| --- | ---: | ---: |
| the line was never asked for by any cut in that file | 374 | 110 |
| a `PLAINDEF` cut asked for it and never fired | 158 | 22 |
| an `FNBODY` cut fired for it and the row is still wrong | 125 | 43 |
| an `FNBODY` cut asked for it and never fired | 96 | 36 |
| a `BOOTTOP`/`FNBODY` cut asked for it and never fired | 32 | 8 |
| a `CLOSED` cut fired for it and the row is still wrong | 30 | 13 |
| the class is an `__init`, which carries no `SourceFile` | 13 | 7 |
| a `CLOSED` cut asked for it and never fired | 8 | 3 |

A class appears in more than one row where its own rows split; the rows sum to
836.

**Per path the fire rate is the whole story.** `FNBODY` fires 2934 of 14248,
`CLOSED` 344 of 1925, `BOOTTOP` 12 of 168 and **`PLAINDEF` 4 of 255**. The last
one is not a filter question: the cursor is past every cut before a character is
written, because Clojure's reader binds `LINE` *after* it has read a form, so a
`def` is recorded at the line where its form **ends**. That is closed, above.

**The old family's 90 classes land in six of those eight rows** -- 55 in
`line-never-a-cut`, 12 in `cut-never-fired:PLAINDEF`, 8 in
`cut-never-fired:BOOTTOP,FNBODY`, 8 and 1 in the two `CLOSED` rows, and 7 in the
`__init` row. The 12 are closed at `426 -> 414`. The rest has four causes and
each is a different piece of work.

**The `__init` row is a reader-line question, not a placement one**, 13 rows over
7 classes. `cloiure/template__init` wants 44 where our emission gives 54:
`defmacro` expands to a `do` whose `(. (var name) (setMacro))` sub-form is built
by the macro and carries no `:line`, so it inherits the `defmacro` form's own
line, while our emission writes it as a separate form after the `defn` closes. It
cannot reach 44 unless the whole form is on one line.

**The two `CLOSED` rows were `CloiureForms.specs` recording no placement, and
the six `$fn__N` beside them were a different rule entirely.** Both are closed,
`414 -> 404` over ten classes with none lost -- see "The proxy form's line is
its `^tag`'s line, and `rekey` orphaned the key (2026-09-06)" below.

**The `BOOTTOP,FNBODY` row is `definline`'s `:inline` fn**, the same 8 classes --
`core$booleans__1` and the seven other array coercions -- wanting the
`(definline` line and getting the line the `alter-meta!` is written on. **Closed
on 2026-09-06, 8 gained and 0 lost**, and not by the two placement changes it
was priced at: the line is the reader form's `LINE`, the `SourceDebugExtension`
span was wrong beside it, and writing the def and the `alter-meta!` as one
`(do ...)` form is what gives both -- `doc/NOTES.md`, "The `definline` family was
a reader-form question, not a placement one".

**The `line-never-a-cut` row is 55 classes of the 90 and 25 of them are
`DEFDIRECTIVES`**, already priced unreachable: `cl_format.clj`'s
`directive-table` opens at 1327 and a cut at 1367 pushes everything after it
forward, which a monotone cursor cannot undo.

## The proxy form's line is its `^tag`'s line, and `rekey` orphaned the key (2026-09-06)

**`414 -> 404`, ten classes gained and none lost, and the ten split two ways.**
`cloiure/reflect/AsmReflector` and its six `$fn__N` were the named target, and
only one of the seven came from `CloiureForms.specs`.

**What the seven wanted, read off `AsmReflector.do_reflect`'s own
`LineNumberTable`.** The reference has `line 208: 0`, `211: 0`, `211: 36`,
`217: 135`, `215: 292`, `211: 311`, `211: 325`; the round gave `211` at 135 and
292 and `208` at 311 and 325. Three source forms carry those rows -- the
`(with-open ...)` body at 211, the `(.accept ...)` call at 215 and the
`(proxy ...)` at 217 -- and the six `$fn__N` are the proxy's method fns, whose
class-level line is the proxy form's. `emit` pads forward only and the cursor
sat at 211, so all three were reachable.

**Priced by hand patch before any decompiler change, three variants of one
emitted `java.clj`, each `diff`-normalised to the same text.** Moving all three
forms onto their own lines closed 7 of the 15 classes the file carries -- but
only when the `^cloiure.asm.ClassVisitor ` tag moved with the `(proxy`: with
`(proxy` on 217 and its tag left on 215 the six fns came back **215**, not 217.
Clojure's `MetaReader` records the line of the `^` and assigns it to the form it
decorates, so the tag is where the form is. Moving the tag and the proxy alone,
leaving `with-open` and `.accept` where they were, closed the six fns --
`414 -> 408` -- and `AsmReflector.class` itself needed the other two.

**So the placement belongs on the proxy form and `specs` is the smaller half.**
`CloiureBody.proxyText` now `pin`s the form it built at
`CloiureWriter.formLine` of its method fn classes, taken only when every one of
them agrees; those classes are minted by the `proxy` macro from forms carrying
no `:line` of their own, so each records the line of the `proxy` form, which is
exactly the line wanted. `CloiureForms.specs` passes
`CloiureBody.placements()` to `CloiureSugar.arity` in place of the fresh
`HashMap` it used to hand it, and `pin`s each method body at
`CloiureWriter.bodyLine(mt)`.

**The third change is what made the first two visible, and it is general.**
`CloiureSugar`'s reader puts a form's `^tag` inside the form's own span --
`read()` sets `start` before consuming the `^` and stores the prefix in `pre` --
so `rekey`'s `f.src.substring(f.start, f.end)` is `^Tag (proxy ...)` where the
placement key is the bare `(proxy ...)`. `places.get(was)` missed, and every
placement on a tagged form was dropped the moment the sugar rewrote anything
inside it. `rekey` now retries with `pre` stripped from both the old key and
`print()`. With it, `(.accept ...)` -- placed by `expr` all along and lost to
the same orphaning -- came back too.

**What the ten are.** Six `AsmReflector$fn__N` and `repl$source_fn$fn__1` from
the proxy placement; `AsmReflector.class`, `core/Vec$fn__1` and `$fn__2` from
the `specs` pin. The emitted `.clj` changed in six files -- `core`, `genclass`,
`gvec`, `java/process`, `repl`, `reflect/java` -- and every one of the six is
**whitespace only**: normalised on both sides the text is identical, so the
column tax is the only exposure and nothing paid it. `AsmReflector$fn__6` is
left and is not a line class: it differs in the constant pool ordering and the
instructions.

**Instruction mass is unchanged at 22823**, which is the check that says these
were line rows and nothing else.

## `SLOTS` at 244, and the twelve that are a macro temporary scoped one `let` too wide (2026-09-07)

**18 classes and 706 instructions of the front's 4038**, against `META`'s 5 and
1579, `RECURDUP`'s 10 and 1277, `RECURSHARE`'s 4 and 96, and 380 spread over the
other 207. The whole family is one fact in the `LocalVariableTable`: over the
sorted `(start, length, slot, name)` rows with the method's own arguments
dropped, the first row the two builds disagree on is a **length** on ten of the
eighteen and a **slot** on two more, and the reference's row is the shorter or
the lower in every one of those twelve.

`Compiler.LetExpr.parse` saves and restores `NEXT_LOCAL_NUM`, so this is not a
numbering defect but a scope one read through the number: a binding written
*inside* another binding's initialiser hands its slot back, one written beside it
does not. Four macros scope a temporary to exactly one initialiser --
`formatter-out`'s `format-in#`/`cf#`, `doto`'s `G__N`, `with-out-str`'s `s#`,
`condp`'s `pred__`/`expr__` -- and eight of the eighteen are one of those four.

`doc/tables/2026-09-07-slots-18.md` is the per-class table with the cause behind
each. Two rules landed against it -- `sunkOperator` through the first form of a
`(do …)` and onto an operator that is already a `let`, and `aliasSunk` -- taking
the front's instruction mass **4038 -> 3796** and `SLOTS` **706 over 18 classes
-> 492 over 12**, with `differing=` flat at 244: `browse$browse_url` and
`main$renumbering_read` gained byte identity, `pprint$pprint_ns_reference
$fn__1$fn__3$fn__3` and `$fn__1$fn__4` lost it in `LineNumberTable` alone, and
five more reached instruction identity without byte identity.

## The constant-pool tier is the `LocalVariableTable` tier (2026-09-07)

**There is no irreducible constant-pool front on the clj half.** Over the 200 of
`class=2718 differing=200` at `2ec107e4`, the three-way `javap -p -c -constants`
partition -- indices stripped, `const__\d+` additionally stripped, raw -- is
**CODE 55, ATTR 123, POOLIDX 12, CONSTN 10**. The 12 POOLIDX are the pool tier
proper: the disassembly is identical and only the indices differ. **All 12 have a
differing `LocalVariableTable`, and in 12 of 12 the first pool entry at which the
two sides diverge is a local-variable name `Utf8`** -- never a `const__N`, so the
two populations are disjoint. 7 are pure pool order and 5 pool content, the
content difference always being one local name the reference has and we do not.

The mechanism is `Compiler.java`. `LetExpr.emit` calls `gen.visitLocalVariable`
immediately after emitting its own body, **inline with code generation**, so ASM
interns the local's name at the point the `let` closes. A binding whose scope
ends later in our emission has its name interned later and every entry the
intervening code mints shifts. Pool order is evidence of where a binding's scope
ends, which is the same front `CLEAR`, `NILPOP` and `BINDPOP` name.

**The proof is constructive.** `cloiure/core$the_array_class` is four lines of
`javap -v` diff: `Utf8 cn` at `#69` against `#77`, nine entries shifted,
`checkcast`/`invokestatic` at `#71`/`#77` against `#70`/`#76`, and
`LocalVariableTable` `5 86 1 cn` against `5 92 1 cn`. The source writes
`(RT/classForName (let [cn (namespace sym)] …))` and we write
`(let [cn (namespace sym)] (RT/classForName …))`. Moving the `let` back inside
the argument in the emitted `genclass.clj` and recompiling with `cljone.sh`
makes the class **byte-identical**. `cljone.sh` reads `delta 0 plus 0 minus 0`
before and after, which is what it must: the opcode multiset never moved.

The 123 ATTR are **106 `LineNumberTable` only, 10 `SourceDebugExtension` only
and 7 an LVT difference that does not reach a code-referenced index**, and 116
of the 123 have a byte-identical constant pool. **116 of 116 classes whose LVT
name sequence agrees have an identical pool**, and no class in the 200 has a
pool difference without an LVT, `const__N` or instruction difference to account
for it.

The `CONSTN` 10 are **localised registration shifts and not the column tax**:
each moves by a small constant at one point in its `const__N` sequence rather
than by a global offset. `main$ex_triage` is `… 16 17 19 …` against
`… 16 18 19 …` and was localised by hand to an unresugared
`{:cloiure.error/keys [source] :as top-data}` written out as its expansion,
which registers one constant the destructuring form does not.

`doc/tables/2026-09-07-pool-tier-12.md` has the per-class table and the four
instruments.

## The `SourceDebugExtension` family is closed, and it was 10 (2026-09-07)

Master `af487576`, base re-derived in the worktree at `class=2718
differing=190` where the banner read 192. `doc/tables/2026-09-07-pool-tier-12.md`
split the 123 raw-identical classes into 106 `LineNumberTable` only, **10
`SourceDebugExtension` only** and 7 an LVT difference; the 10 are now byte
identical and the population was exactly 10.

**A raw parse of the attribute over all 2734 reference AOT classes against the
round's own build reports 26 differing rows, 16 of them the known-absent
`core$eval529`-`eval536` and 10 of them these.** 2708 of the 2718 present
classes already carried a byte-identical SMAP. That is the measurement that
closes the family rather than reducing it, and it is the one the earlier
"SDE-only 11" row of the 2026-09-05 partition never had -- that row counted a
symptom, and the eleventh member of it, `pprint$base_str$fn__1`, is not in this
population at all.

The cause is one fact: the SMAP is `LINE_BEFORE#1,(LINE_AFTER+1-LINE_BEFORE)
:LINE_BEFORE` and `Compiler.compile`'s read loop binds those around each
**reader** form, so a macro expansion the emitter cannot name comes back as
several top-level forms and every one after the first gets its `LINE_BEFORE`
from the form beside it. `CloiureWriter.grouped` wraps such a run in `(do ...)`;
`doc/RULES.md` has the rule and `doc/NOTES.md` the per-class table.

Gate: `class=2718 differing=180`, gained 10, lost 0, `total=2155
differing_class=0 differing_java=0`, reference-only=16 round-only=0, reflective
sites 37/37, `cljround.sh` 115 of 117 byte identical and 116 instruction
identical, four sweeps `0 regressed`, `== all clean`. `pretty_writer__init` was
differing before and after and moved **6738 -> 6702** normalised `javap` lines
from the reference, so it absorbed no regression.
