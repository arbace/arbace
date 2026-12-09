# Instruments

**An `-only=` verdict of IDENTICAL must be confirmed against a whole-corpus
decompile before it is believed.** The recorded `-only=` blindness is always
described as producing spurious *errors*; it also produces spurious *successes*.
A single-class decompile of `java/util/concurrent/ConcurrentHashMap` under the
parked `eliminate-loops-merge` rule reported IDENTICAL, and the whole-corpus
decompile of the same build reported two differing methods -- `-only=` leaves
every other class out of `getMapRootClasses()`, so what the class gets right can
depend on machinery that is inert in the small run. A `DOES NOT COMPILE` from
`test/probe.sh` is not evidence; neither is an IDENTICAL.

**`test/probe.sh` can report a spurious `DOES NOT COMPILE`.** With a superclass
absent from the decompiled subset we shorten a nested type's name and add an
import, and an inherited nested type of the same name shadows it --
`java/text/DecimalFormat` fails under `test/probe.sh` and compiles in the roundtrip.
Three more fail the same way with `no suitable constructor found`, all fixed by
adding the superclass to the subset. **A `test/probe.sh` compile error on a class
naming a nested class of another corpus class is not evidence.**

**`test/probe.sh` is blind to anything that needs a sibling class.** `-only=` leaves
every other class out of `getMapRootClasses()`, so the qualified-anonymous-new
machinery and the synthetic-parameter masks are inert and the *correct*
`this.infer.new GraphSolver(this, warn)` reports as an error: probing
`com/sun/tools/javac/comp/Attr` that way gives six spurious
`an enclosing instance is required`. A class that instantiates an inner class of
another corpus class has to be measured with `test/bulk.sh` over a whole-corpus
decompile. This is on top of the recorded superclass case below.

`./test/probe.sh <class>...` asks the roundtrip's question of a single class in two
seconds: it decompiles that class out of a corpus with the whole jar as context,
recompiles it into its **own** patched module -- `test/corpus/modmap` says which, and
one class is in one module, which is why a single `--patch-module` still serves
here where a whole-corpus build needs a module source path -- and diffs the
`javap` against the reference build with the constant-pool indices normalised
the same way
`test/roundtrip.sh` does. IDENTICAL there means the class would leave the differing
set here. `-c rt` reads the other corpus, `-s` prints the source as well. This is
the inner loop; the corpus runs are for confirming a batch.

`./test/bulk.sh <decdir> <listfile> <workdir>` asks the same question of a whole file
list at once, which is what to reach for when a change's blast radius is too
wide to probe but a verdict is needed before paying for a roundtrip. It copies
those files out of a decompile, splits the list by owning module, compiles each
group in one javac against that patched module, and javap-compares every class
against the reference build, reusing both of `test/roundtrip.sh`'s caches. Most lists
are one module and cost one javac; a list spanning all seven costs seven. **700 files cost 84 seconds cold and 18 warm,
against roughly 45 minutes of `test/probe.sh` one at a time**, and it is what
produced the 0-gained-against-52-lost number that killed the `reorderIf`
else-lift. It prints `compiled= errfiles= diff= noref= javapfail=` and leaves
per-class verdicts in `$WORK/verdict.txt`.

`ALLIIN_TRACE=<substring>` prints one line per pass whose statement tree changed, for
the methods whose `owner.name+descriptor` contains the substring (`*` for all).
The shape is types, loop kinds and exprent counts --
`DO[INFINITE](SEQUENCE(IF(BASIC_BLOCK:0) SWITCH(...)))` -- and printing only on
change keeps it to about five lines for a method that passes forty recorded
points. It is what answers "which pass did this", which is the expensive half of
every structural fix. This is the one deliberate `getenv` in the tree.

Two rankings answer different questions and both are worth running. Bucketing
every differing class by which opcodes appear on one side only says what kind of
difference a class has; ranking *hunk signatures* -- the exact `+`/`-` opcode
lines of each diff hunk, comments stripped -- says which single difference many
classes share, which is what a fix is. Measure the diff after normalising, never
before: stripping the offset column and rewriting branch targets to a
placeholder, so that one inserted instruction does not make a whole method
differ, halves the classes that read as too large to classify.

The tools live in `test/classify/` at the repo root, and all of them take the work
directory a `KEEP=1 ./test/roundtrip.sh` leaves behind. They read the javap caches
the roundtrip already fills -- `$WORK/bytediff.h` for the probe hashes,
`test/corpus/.roundtrip-cache/javap` for the reference -- so a ranking costs three
seconds and needs no cache of its own. They used to live inside
`test/corpus/.roundtrip-cache/`, which `test/roundtrip.sh` deletes whole whenever its
cache key changes, and arriving on a machine with a different javac or `src.zip`
destroyed them:

- `lib.py` holds the normalisation and is what the rest import: it strips the
  offset column, rewrites every branch target and every switch table entry to a
  placeholder, and diffs the two sides. **The switch half did not work until
  2026-08-27**: `OFF` was tried first and matches a `tableswitch` entry line
  (`5: 955`) as if the case value were an offset, so every entry kept its raw
  target and a switch whose table shifted by one goto read as dozens of hunks.
  `com/sun/tools/javac/parser/JavacParser` ranked **29** and is **9**;
  `jvm/Code$State` 3 and is 1, `code/Types` 2 and is 1. Read any hunk count
  recorded before that date with the correction in mind. The probe side is keyed on the content
  hash of the class file, so it cannot go stale; the reference side is keyed on
  the class name, and that build never changes.
- `opcodes.py $WORK` counts, for each opcode, how many classes have more of it
  on one side than the other. This is the cheapest way to see what is left and
  the one to reach for first. The 303-class `goto` imbalance it once reported
  is gone with the corpus it was measured on: re-run 2026-08-28 over the whole
  `rtg` set, **nothing is above 2** -- `ldc` more in 2, `iload` and `istore` in
  2, `goto` more in 1 and fewer in 1. On `rt` it is still the instrument that
  ranks the front.
- `smallest.py $WORK <opcode> more|fewer <n>` lists the classes with that
  imbalance, smallest normalised diff first, with the diff. A cluster shows up
  as the same two or three lines repeating down the list.
- `show.py $WORK <class>...` prints one class's normalised diff with context.
  `raw.py $WORK <class>...` is the same without the branch-target
  normalisation, which is what to reach for when a class lands in the
  `layout only` bucket -- that bucket is classes differing in a jump target
  and nothing else.
- `equiv.py $WORK [-v]` says how many of the differing classes are provably
  semantics-preserving -- a consistent bijection of local slots and the
  `ldc`/`ldc_w` width, and nothing else -- and buckets the rest by why not.
  `-v` lists them. A class it names is owed no fix. **Branch targets need their
  own check and now have one**: `lib.norm` rewrites every target to a
  placeholder before the slot comparison sees it, so two sides whose
  instructions match line for line could still jump somewhere else and be
  cleared. `targets_agree` resolves each branch on both sides through any chain
  of unconditional gotos -- a goto has no effect of its own -- and requires the
  two to land on the same instruction. 8 of the 25 classes it clears do differ
  in a branch target and all 8 are chains, so the count did not move; the check
  is there for the next one that is not. `FutureTask.finishCompletion` was a
  wrong program of exactly that shape, `18: ifeq 0` against `18: ifeq 61`,
  until the shared-loop-head cut landed.
  **The `branch target` bucket is a wrong-program detector and should be read as
  one.** A class `sem.py` reports with **no code hunks** that `equiv.py` still
  refuses is a class whose only difference is a jump landing somewhere else,
  which is a different program by definition. It found
  `com/sun/tools/javac/main/Arguments`, where decompiled javac rejected every
  valid command-line option. Check the bucket after every round: it is one line
  of output, and neither sweep can see what it names.
- `audit.py $WORK` checks `equiv.py`'s clearances against the class files. Its
  argument is that a class differing only in slot numbering, `ldc` width or a
  goto chain that resolves to the same instruction is the same program, and two
  parts of that were argued rather than checked -- in particular "identical
  instructions in the same order give identical offsets and therefore an
  identical exception table" does **not** cover the goto-chain clearances, since
  a chain that resolves away is not the same instruction sequence. `audit.py`
  compares the method set and every method's exception table for every cleared
  class. First run, 2026-08-27: **49 cleared, 0 with a difference the clearance
  does not cover**, **61 cleared, 0 bad** after the fourteenth round, and
  **60 cleared, 0 bad** on 2026-08-28. Run it whenever `equiv.py` is loosened; a clearance that
  survives it is sound as far as anything short of running the code can say.
- `noexit.py <out>` lists every `while (true)` in a decompiled tree that has no
  exit **of its own** -- a loop the structuring dropped the exit from, which
  compiles and which neither sweep can see. It takes a source tree rather than a
  work directory. A `return`, `throw` or `yield` leaves wherever it sits and a
  labelled `break` names its target, so both count anywhere in the body; a bare
  `break` or `continue` counts only at the loop's own level, because inside a
  nested loop or switch it leaves *that* one. Getting that distinction wrong in
  either direction makes the tool useless: counting a nested bare `break` missed
  three real infinite loops, and discarding nested `return`s reported 41.
  **Five** are expected today, all genuine daemon loops, on either corpus and on
  all seven modules; anything above five is a dropped exit. It was eight until
  `exitInsideLoop` landed, and the six modules added on 2026-08-26 contributed
  none.
  The five are all genuine daemon loops -- `Poller.pollerLoop`,
  `VirtualThread.unblockVirtualThreads`, `Finalizer`, `Reference`,
  `BufferCleaner` -- and the same five on `rt`. Anything else is new damage. It
  is the detector for the shape the bare-`;` grep only catches when the lost exit
  happens to render as a bare `;`.
- `pins.py $WORK [-v]` counts, per side, the scope-end pins a class carries --
  a `goto` some other jump targets and nothing falls into, which is what
  `Code.endScopes`' `curCP()` leaves behind and what a collapsed chain does
  not. A disagreement is a declaration in a block the source did not put one
  in, or missing from one it did. It was 37 classes, 21 inventing a pin and 16
  missing one, on the `java.base`-only set; re-run 2026-08-28 on `rtg` it is
  **3** -- `JavaCompiler` missing one, `JavacParser` and
  `ObjectInputStream$HandleTable` inventing one.
- `hunks.py $WORK [n]` ranks diff hunk signatures -- the exact `+`/`-` opcode
  lines, comments stripped -- by how many classes carry each. The buckets say
  what kind of difference a class has; the signatures say which single
  difference many classes share, which is what a fix is.
- `codehunks.py $WORK [n]` ranks the differing classes by how many *code* hunks
  each has, slot hunks not counted, using `split.py`'s own test. It answers the
  question `only.py` cannot -- which classes are one fix away whatever the
  signature -- and it is the one to read when no signature has more than two
  carriers. 12 classes have none, and `equiv.py` clears **every one of them**,
  which is why `sem.py` and not this is what a round should be briefed from.
  That was true when it was written and is still true, re-checked 2026-08-28:
  the 12 at the top of `codehunks.py` on `rtg` are all cleared.
- `sem.py $WORK [n]` is `codehunks.py` over the classes `equiv.py` does **not**
  clear -- the 4 the goal actually names, ranked by code hunks. Read this one
  when choosing a target. The distinction is not academic: all 12 of the classes
  with no code hunk at all are cleared, so the cheapest-looking rows in
  `codehunks.py` are exactly the ones that cannot move the number, and three
  targets briefed off it in one round turned out to be owed no fix. It has since
  caught a second agent, and the position is now absolute: **all 14 classes
  `codehunks.py` calls one code hunk away are cleared by `equiv.py`**, which is
  why `only.py` tops out at a single carrier. The "4 the goal actually names" in
  the line above was the reading on 2026-08-27 and it moves with every fix; it
  is whatever `test/corpus/rtg.semantic` holds, and `sem.py` prints the count.
- `only.py $WORK` ranks the same signatures by how many classes carry that
  signature *and no other code hunk*. Those are the classes one fix would
  finish, which is what `hunks.py` does not say, and it is the one to read
  when choosing a target. **On `rtg` it is now exhausted**: re-run 2026-08-28 it
  reports two signatures with one carrier each and both are `-ldc_w ; +ldc` or
  its mirror, so nothing it names is a code fix at all. `hunks.py` at the same
  build tops out at **3 carriers** for `-goto L` and 2 for a handful of slot
  shifts. On `rt` both still rank a real front.
- `sig.py $WORK '<signature>'` lists the classes carrying one signature,
  smallest diff first. Signatures are whitespace-collapsed, so copy them from
  `hunks.py`'s output as printed.
- `ctx.py $WORK '<signature>'` prints the opcode either side of each
  occurrence, and `ctx2.py $WORK` does the same for every single deleted
  `goto`. This is what splits the two large goto buckets into shapes; neither
  bucket is one cause.
- `gotonext.py $WORK` counts, per class, the gotos whose target is the
  following instruction, and lists the classes where the two sides disagree.
  javac compacts such a goto away unless something registered an entry point at
  that pc, so a difference here is a difference in what the source said. It was
  52 of 537 on the old set; re-run 2026-08-28 on `rtg` it is **3** --
  `JavacParser`, `ConcurrentSkipListMap` and `FutureTask`, all three with the
  reference carrying more.
- `split.py $WORK` counts hunks as slot-numbering, code, or neither, and
  reports how many classes are blocked on each. On `rtg`, 2026-08-28: **188 slot
  hunks against 90 code hunks, 16 classes slots-only, 15 both, 5 code-only**.
  `slots.py $WORK` classifies the slot hunks by how far the slot moved -- a
  single uniform shift across a class is one extra or missing local somewhere
  earlier, and is a different problem from a swap. `slotlist.py $WORK [delta]`
  lists the classes carrying one shift, `+1` by default.
- `tiny.py $WORK [n]` lists the differing classes whose whole normalised diff is
  at most `n` lines, smallest first, with each one's signatures. It is the
  triage to run before `sem.py` when the set is small enough that the cheapest
  classes are worth reading whole.
- `pool.py $WORK [-v]` and `frames.py $WORK [-v] [-m]` are the two instruments
  that read **literal byte identity** against `refflat`, which everything else
  here normalises away. `pool.py` splits the classes that are not byte-identical
  into constant-pool order, `StackMapTable`, and the attribute differences
  underneath, and runs the `putClass` simulation of `NOTES.md` "The last 1348"
  over the pool half. `frames.py` takes the `StackMapTable` half -- 183 classes
  whose pool is identical entry for entry and whose bytecode is byte-identical,
  so `test/roundtrip.sh`, both sweeps, `test/bulk.sh`, `test/probe.sh` and `strict.py` all call
  them IDENTICAL -- parses both tables into absolute-offset frames with the
  locals vector resolved, and reports per class, method and pc which side
  carries the extra local and what its type is. `Code.newLocal` and
  `Code.endScopes` maintain `lvar[]` whatever the `-g` setting, so **a frame
  carries a local's declared scope even at `-g:none`**: `we keep` is a
  declaration whose scope we opened wider than the source did, `ref keeps` is
  one we closed early, and `frametype` at a pc where the locals agree is the
  *closing* of a scope opened wrongly at an earlier pc, not a cause of its own.
  First run, 2026-08-29: 415 sites, **281 `we keep` in 138 classes** against 58
  `ref keeps` in 47. Both read a `test/bulk.sh` work directory as well as a roundtrip
  one, and the verdict a fix on this front needs is `cmp` against
  `test/corpus/.roundtrip-cache/refflat`, not `test/bulk.sh`'s own `diff=`.

**`Statement.getOffset` throws at `Initial`.** Exprents do not exist at that
stage, so it walks into a null and the decompiler catches the
`NullPointerException` per method and emits a `$AL` comment -- an instrument
added there reads as **inert** rather than broken. Use the basic block's own
`getBlock().getInstruction(0).startOffset` for any rule or probe keyed before
`ProcessStatement`.

**An `errfiles` failure can produce an *attractive* number, not an obviously
broken one.** javac writes no class files for a module when any input fails, so
the classes that would have been compared silently leave the comparison -- and
they leave the *new* side, where they were going to be counted as differing. A
`$AL` marker in one file took a run to 311 of 506 compared and it read as **7
gained**, including four of the classes most wanted; the valid comparison was 0
gained and 11 lost. Read `errfiles=` and `compiled=` on both sides before reading
`diff=`, and if they disagree the run says nothing. Three distinct occurrences
are now recorded and two of them inflated.

**A fix touching a class that is already differing must be checked per method,
not per class.** The class-level verdict is a single bit, so a class already in
the differing set absorbs a real regression invisibly: an early version of
`bodyInitHole` took `ForkJoinPool.spinLockRunState` from **byte-identical to 6
diff lines** and the comparison reported **no loss**, because `ForkJoinPool`
differs for unrelated reasons and the bit did not flip. That is not a corner
case -- the more classes get closed, the larger the share of what remains is
exactly this kind of absorber, so the hole widens as the work succeeds.

Check it by splitting both javaps into methods and comparing them one at a time.
`lib.javap` gives the two sides; a method header matches
`^  [a-zA-Z<].*[(;]` with a `(` in it, and everything up to the next header is
that method's body:

```python
import sys, os, re, difflib
sys.path.insert(0, 'classify'); import lib
def methods(t):
    out, cur = {}, None
    for l in (t or '').split('\n'):
        if re.match(r'^  [a-zA-Z<].*[(;]', l) and '(' in l: cur = l.strip(); out[cur] = []
        elif cur is not None: out[cur].append(l)
    return out
a = methods(lib.javap(os.path.join(lib.CACHE, 'refflat', cls)))
b = methods(lib.javap(os.path.join(work, 'probeflat', cls)))
for k in a:
    if k in b and a[k] != b[k]: print('METHOD', k)
```

Run it over every class in the blast radius that was already differing, on both
the base and the new build, and compare the per-method sets. A method that was
identical and is not any more is a loss whatever the class verdict says.

**The reference javap cache can answer for a build that no longer exists.** It
is keyed on class **name**, and the cache key is `src.zip`'s size and mtime plus
the javac version -- nothing in it notices a change of *compile flags*. Both
`test/roundtrip.sh` and `test/bulk.sh` pipe `javap ... | tail -n +2` to strip javac's
`Compiled from "X.java"` header, and a class built `-g:none` has no `SourceFile`
attribute and therefore no such header, so `tail -n +2` eats the class
declaration instead. Harmless while both sides agree -- and 123 reference
entries survived from before the reference build dropped `SourceFile`, against
122 matching probe entries, so exactly one class showed as a false DIFF:
`jdk/internal/util/OSVersion`, whose two class files are **byte-identical**. All
245 were deleted on 2026-08-28 and the count went 60/3 to 59/2. The probe cache
is content-hashed and self-heals; the reference cache is the only part of the
instrument that cannot. A correct entry's first line is indented and a stale
one's is not:

```sh
find test/corpus/.roundtrip-cache/javap -name '*.txt' -print0 |
  xargs -0 -P $(nproc) -n 300 sh -c 'for f; do head -1 "$f" | grep -qE "^[^ ]" && echo "$f"; done' _
```

**A `differing.u` written without the `.class` suffix silently blanks the
reference side.** `equiv.py`, `gotonext.py` and the rest build the reference
path as `os.path.join(CACHE, 'refflat', cls)`, so an entry missing the suffix
names a file that does not exist, `lib.javap` returns nothing, and every class
is compared against an empty side. The same `test/bulk.sh` work directory reported
**0 of 62 provably equivalent** that way and **59 of 62** with the suffix, and
`gotonext.py` gave `ref=0` for twenty classes where the truth was three. When
hand-building the index from a `test/bulk.sh` verdict, keep the `.class` that
`verdict.txt` already prints.

**The javap caches have now been stale in both directions, and the probe half
still is.** The reference cache was rebuilt centrally when the pipeline changed
to `sed "1{/^Compiled from /d}"`, so it keeps the class-header line; the probe
cache under `test/corpus/.roundtrip-cache/javap-probe` still holds entries written
the old way with that line stripped, and it is keyed on the **content hash**, so
every class that recompiles to bytes it has seen before reuses an old-format
entry and is compared one line out of step. Measured at master head `10ea339`:
`test/bulk.sh` over the whole `rtg` decompile reads **336 differing**, and comparing
those same 336 directly against `refflat` gives **56 differing and 280
IDENTICAL**. The repair is `rm -rf test/corpus/.roundtrip-cache/javap-probe`, a pure
memo that costs one recompute.

Read the direction, because it flipped with the format. In the old format a
stale entry could **only hide a gain**: an unchanged class reused a probe entry
stale in the same way and compared correctly, so only a class a fix had *touched*
read wrongly, which is how `CSV` closing looked like a non-gain. In the new
format it **invents regressions** on classes nothing touched. Either way
`test/classify/lib.sides` reads the same caches, so `equiv.py`, `raw.py` and `show.py`
inherit it. Take a verdict cache-free while any of this is in doubt:
`scratch/directcmp.sh` in worktree 2 javaps both sides itself, and
`ROUNDTRIP_CACHE` pointed at a directory holding only a `refflat` symlink makes
every `classify` tool recompute.

**A vanished class reads as a gain.** javac writes no class files for a module
when any input fails, so one compile error takes every class of that module in
the group with it, and a comparison that greps only `^DIFF` counts each of them
as newly identical. Disabling one conjunct of `pinExplainedInside` looked like
**4 gained against 1 lost** and was **3 `MISSING` plus a compile error**:
`SimpleDateFormat` failed with `cannot find symbol` and took `GregorianCalendar`
and `ClassPrinterImpl` out of `java.base`'s output with it. Read `errfiles` from
every `test/bulk.sh` line and count `MISSING` rather than filtering it.

**`test/classify/equiv.py` reads `$WORK/probeflat`, which `test/bulk.sh` does not create** --
its output is `$WORK/probe`, already flat. Without `ln -s probe probeflat` every
class lands in the `branch target` bucket, which is the wrong-program bucket, for
no reason at all. It has cost two separate scares.

**A batched `javap` split on `Compiled from ` merges every class that has no
`SourceFile` into its predecessor.** javap prints that line only for a class that
carries the attribute, so splitting a 120-class invocation on it silently
concatenates the tables of the classes without one -- and their `(method, pc)`
keys then collide, so two classes with an `invoke()` at one offset read as one
offset carrying two line rows. That inflated the doubled-pc denominator from
**432 to 447** on 2026-09-09 and the error is invisible in the output: the run
prints a plausible number and no warning. Split on the class **declaration**
instead -- `^[a-z ]*(class|interface|enum) ` -- and carry the last `Compiled
from` forward as that class's source file. And note that `javap -l` alone prints
`Warning: bad combination of options: -l without -c` and **no tables at all**;
line numbers need `-c -l` together, which is a second way to measure zero and
believe it.

**Compare `LineNumberTable` rows as a multiset per method, never through a map
keyed on pc.** A pc can carry two rows -- an enclosing form's line and a
sub-form's -- and `{pc: line}` keeps one of them, so every doubled pc where the
two builds agree reads as a mismatch. On 2026-09-09 that reported **21 classes
missing a `pc 0` row, 45 rows**, where the multiset comparison says **6 and 11**;
`pprint$convert_ratio` carries `line 652: 0` and `line 653: 0` on both sides byte
for byte and the map kept only the 653. `collections.Counter` over the
`(pc, line)` pairs, differenced both ways, is the comparison.

`javap -cp test/corpus/.roundtrip-cache/refflat java.text.DecimalFormat` silently reads
the **platform** class rather than the reference build -- `java.text` is a
platform package and `-cp` cannot override it. Always give `javap` the file
path.

Read the diff direction: `-` is the reference and `+` is the probe.

**A `KEEP=1` work directory's `dec/` is not a blast-radius baseline** unless you
know it was taken at the build you are comparing to. `diff -rq` between one and a
fresh decompile of the *same committed build* reported **382 of 3388 files
differing** -- nested-class ordering -- and using it as the base turned a 7-file
radius into 385 files and 80118 changed lines. Decompile the base build
yourself; it is 52 seconds.

**The blast radius of a change is a decompile away, and a probe sample is not.**
Diff against a decompile made by the **committed** build you are comparing to,
not an intermediate one: comparing against a decompile taken before a
round-trip re-render was adopted said one file had changed when the real answer
was three, and the two it hid were compile errors.
Decompile the whole of `rtg` with the new jar into a scratch directory and
`diff -rq` it against the decompile a `KEEP=1 ./test/roundtrip.sh` left behind; the
files that differ are every class the change can possibly move, usually a
dozen. Probe exactly those, with the new jar and with `git checkout <base> --
decompiler` rebuilt, and the gain and the loss are both exact for the cost of
one 24g decompile and about a minute of probes. A ten-class sample chosen by
signature showed 2 gains and no losses for a change that was 2 gains against 4
losses and a compile error, and the corpus diff found the four in one step.

Three more habits. `grep -rln 'var10000' <out>` over a decompiled corpus lists
the methods where a compiler temporary survived. It was 24 files on `java.base`,
then 12, then **1** -- `HostnameChecker`, not in the differing set -- and the
seven-module corpus added 4 more, all `jdk.compiler`: `JavacParser`,
`ArgumentAttr`, `LazyDocCommentTable` and `JavacTrees`. Three of those four have
since closed: measured 2026-08-28 it is **2 files on `rtg`**, `JavacParser` and
`HostnameChecker`, and 17 on `rt` before `slotNeverLoaded` and 10 after it (see
that entry, which also warns that what is left on `rt` is a different shape and
must not be counted with the rest). `ForkJoinPool` was the
last `java.base` one to go, and the note blaming `foldLeadingTemps`' outer test
was wrong: the test matched fine and what stopped the fold was a bare
declaration between the temp and its use. The claim that every one is in the
roundtrip's differing set was true when it was 24 and is not now, so the index
is a list of separate causes rather than a way of finding differing classes.

Run `grep -rn '^\s*;$' <out>` over a decompiled corpus: a
bare `;` statement is an exit the structuring dropped, it compiles, and
neither sweep can see it. **One** is expected today -- `SeedGenerator`'s
genuinely empty `synchronized (this) { }` -- and anything else is a wrong
program. `ThreadPerTaskExecutor.invokeAny` was the second until the for-each
in its `finally` was recovered.

Run `grep -rh '\$AL:' <out> | sort | uniq -c` over a decompile
after any change that walks types or offsets -- a method the decompiler gives up
on is emitted as a comment and still compiles, so neither sweep can see it, and
three nulls found that way cost eight method bodies and 220 errors between them.
Neither corpus emits a marker of any kind today -- confirmed on all 4122 files
of the seven-module decompile, not just on `java.base` -- so any output is a
regression.
And `grep -rn 'getenv(' decompiler` before committing: a debug print gated on an
environment variable is inert on every ordinary run and the round-trip
reproduces it happily, so it survives indefinitely -- one lived in
`MethodProcessor` for four commits and another in `IntersectionCastProcessor`
for five. `DecompileRecord`'s `ALLIIN_TRACE` is the one that belongs there; anything
else the grep finds is an accident.

`Exprent.replaceExprent` replaces a **direct operand only**, so replacing a
read nested two levels down silently does nothing. A fold that removes the
definition on the strength of a replacement it never made produces a method
referring to a variable that no longer exists -- `ForkJoinPool` stopped
compiling exactly that way. Keep the parent of the node you are replacing and
call it on that, then assert the old node is gone before deleting anything.

**`SynchronizedStatement` does not override `hasBasicSuccEdge`**, so
`cleanUpUnreachableBlocks` will delete a statement lifted out after one -- a
method then falls out of an `if` with no return at all, and it compiles. Caught
once while moving a shared exit out of a `synchronized`; check for it whenever a
statement is moved past one.

**Printing an `Exprent` while debugging changes the answer.** `toString` reaches
`toJava`, which adjusts a constant's type, so a fold that declines without the
instrumentation succeeds with it. Log the fields you need, never the exprent.

**A `-g:none` repro can be actively misleading for an LVT-keyed rule**: with no
LocalVariableTable the predicate returns false on line 1 and the rule looks
inert. `sinkReturnIntoSynchronized` cost a session that way; recompiling the
same repro with `-g` reproduced the corpus and the fix followed in minutes.

**`removeGotos` removes a goto from `BasicBlock.getSeq()` but not from
`instrOldOffsets`**, and `ExprProcessor` reads `getOldOffset(i)` by instruction
index. So every exprent built after a deleted goto inside a merged block carries
**the goto's offset instead of its own**. `SwitchExpressionHelper.splitStackJoin`
now depends on that deliberately -- a merged block's offset list being longer
than its instruction list is what identifies the dropped goto -- but it is
latent damage for any other offset-keyed rule, and it is a second instance of
the same hazard as the merged step block, where attribution slips by one
instruction.

When a rule keys on bytecode offsets, check both sides of every boundary. Half a
dozen rules here have needed correcting because a statement's range sometimes
claims its own trailing jump and sometimes does not, and because
`Statement.getStartEndRange()` is cached on first call and never recomputed, so
a statement whose branches have since moved reports a stale end.

**`Statement.getOffset` can stop short of the statement's own last instruction**,
which is a different failure from claiming a trailing jump and is easy to read as
"the range contains something it should not". `DocCommentParser$Markdown`'s
`case QUOTE` ends in `this.blockId++`, whose exprent records 547, 548, 549, 552
and 553 -- the `iadd` -- and **not** the `putfield` at 554, so `last + 1` is that
putfield rather than the goto after the group and `markPinnedBreaks` declined for
a year. Do not patch it by skipping instructions: skipping up to two non-jump
instructions past the range is **1 gained against 1 lost** on `rtg`, because a
blind skip walks into the next group. Take the bound from the structure instead
-- `IfHelper.lastBeforeNextGroup` uses the next case group's first offset -- and
there is nothing to tune.

- **A cached reference build keyed on a version string goes stale the moment the
  compiler is one of ours.** `roundtrip.sh` caches the build of the original
  sources and keyed it on `javac -version`, which is sound for the platform's
  javac and worthless for `alliin.recompiler`: that one changes on every build of
  this project and always reports the same two words. The key now carries a
  content hash of `build/modules/alliin.recompiler` -- 1612 class files, under
  50 ms, stable across a rebuild producing identical classes. Without it a
  compiler change leaves the previous reference build in place and every class
  is compared against the wrong ground truth, with nothing in the output saying
  so. The module list has been in that key for the same reason since the corpus
  grew; the compiler now belongs there too.

- **`sweep.sh`'s "top categories" normalises digits, so class names with digits
  come out mangled.** The summary runs `sed 's/[0-9][0-9]*/N/g'` over the error
  text so that counts group, which is right for `expected N` but turns
  `Http3ExchangeImpl` into `HttpNExchangeImpl`. That name exists nowhere in the
  JDK, and searching for it finds nothing, which reads exactly like the
  decompiler having invented a class. It had not. Read the raw `err.txt`, not
  the summary, before chasing a symbol that appears in no source.

## The five-agent round (2026-09-01)

- **The decompiler's output is not deterministic under memory pressure, and
  that is a defect and not only a measurement trap.**
  `sun/text/resources/cldr/ext/FormatData_*` differ between **two runs of the
  same unpatched decompiler on the same chunk** -- 6 files in one pairing and a
  different subset of 18 in another, with `FormatData_th.java` coming out
  **33 KB in one run and 195 KB in the other**. The literal-hoisting bails out
  when the heap is tight, so the same class decompiles to two different sources
  depending on what else is running. Any radius over those packages is noise,
  and any *fix* measured there is unmeasurable until the bailout is made
  deterministic. See `doc/OPEN-THREADS.md`.
- **`Mode.java` is nondeterministic for a second, unrelated reason.**
  `com/sun/org/apache/xalan/internal/xsltc/compiler/Mode.java` carries a
  `$AL: Couldn't be decompiled` whose `StackOverflowError` trace depth varies
  per run, so the give-up comment differs textually between runs. Every radius
  measurement over java.xml will show this file; it is never the patch.
- **Never baseline against the shared `build/modules` while other agents run.**
  A radius came back **148 files** against a build another agent had left stale;
  rebuilt from the same sources into scratch it was **1**. The source tree moves
  too -- `/root/alliin/src` diverged in 108 files during one session. Build the
  baseline and the candidate from the same **named commit**, never from `HEAD`:
  HEAD moved four times in this round, and `git archive HEAD` taken at two
  different moments gave two different trees, which made a committed fix look
  like a regression for one tool call.
- **Read the `N java files` line before any sweep verdict.** An `rt` run
  reported about 40 regressions from a decompile the OOM killer had truncated;
  re-run with headroom it was clean. A partial decompile does not announce
  itself in the error count -- it announces itself in the file count. Three
  `-Xmx24g` sweeps were killed outright while other agents held 37 GB;
  `ALLIIN_HEAP=20g` and waiting for 30 GB free is what got a verdict.
- **A parse-only javac is the cheap instrument for the syntax question.**
  `javac -XDshould-stop.ifNoError=PARSE -XDshould-stop.ifError=PARSE` with no
  classpath reports every syntax error and nothing else, at about **4 s per
  module** against minutes for a real compile, so all 53 decompilable modules of
  the complement can be swept for malformed output in a few minutes. It is what
  established that the complement had 31 syntax errors and not the 17 the stale
  baseline implied.
- **A `getenv`-gated stack trace in a constructor answers "which pass built
  this node".** `BasicBlockStatement.create()` printing its caller named
  `prettifyIfs` -> `pairExitIf` -> `blockPrefix` in a single run, after two
  instrumented builds had failed to find the strand by reading the passes that
  looked responsible. The same trick applies to any node type whose origin is in
  doubt.
- **A stale baseline file costs more than a wrong measurement: it costs the
  brief.** `test/corpus/rtg.full.baseline` held the 474-error state while eight
  fixes had already landed, and three of five agent briefs drawn from it aimed
  at clusters that no longer existed -- one whole family of four was fixed
  before its agent started. Re-baseline before dividing work from a file.

- **A per-module compile inflates its own error count, and the absolute number
  means nothing.** `javac --system=none --module-source-path <tree> -m <module>`
  on one module of the complement, without the other 58 staged as context,
  produces a long tail of `package X does not exist` and everything that follows
  from it. java.xml reads **137** that way and **79** in `sweep.sh`, which
  compiles against `corpus/context.full`. One file was reported as the
  complement's largest remaining problem at 99 errors on that basis and has **0**
  in both the sweep and a context-complete compile. The tail is roughly constant
  across a change, so a *delta* measured module-alone is usable and a *total* is
  not -- never carry one into a baseline, a brief, or a ranking.

- **`until ! pgrep -f '<pattern>'` can never exit, and it has stranded waiters in
  three separate sessions.** `pgrep -f` matches full command lines, and the
  waiting shell's own `bash -c ...` line contains the pattern string, so the loop
  always sees at least one match -- itself -- and the negation is never true.
  Twenty-one accumulated once and none could exit. The remedies, in order of
  preference: capture the PID and `wait` on it; bracket a character so the
  pattern cannot match itself, `pgrep -f '[C]onsoleDecompiler'`; poll for the
  artifact plus `kill -0 $P`; or simply run the thing in the foreground and read
  its exit status. A background agent that spawns one of these will hang after
  its real work finishes, which reads like a slow job rather than a stuck one.
  **`pkill -f <pattern>` has the same defect and is destructive rather than
  merely stuck**: run inside a tool call it matches that call's own `bash -c`
  line and kills the shell it is running in. Kill by PID, or bracket the
  pattern.

- **`sweep.sh`'s work directory has a `src/` that is NOT the original sources.**
  It is package-rooted decompiled output, essentially a second copy of `base/`,
  and it carries no copyright headers. Three agent briefs in one round named it
  as ground truth, and one agent came within a step of "confirming" that a
  broken `super(Plotter.this)` is what javac's own source says -- it would have
  been comparing the decompiler's output against itself. The originals are
  module-rooted and come from the zip:
  `unzip -p /usr/lib/jvm/default-jvm/lib/src.zip 'jdk.jconsole/sun/tools/jconsole/Plotter.java'`.
  The distinguishing marks are the copyright header and the module-name top
  directory.

- **An instrumented twin that prints an exprent via `toString()` is not a
  faithful twin.** A firing census built that way moved **8 of 4156 rtg files**
  on its own, because `Exprent.toJava()` has surviving side effects -- the same
  trap `doc/DEAD-ENDS.md` records for `getInferredExprType`, arriving through the
  instrument rather than through a rule. Print indices, offsets or names; never
  render. Verify the twin by `diff -rq` against the clean build before trusting
  a single number it reports.

## The two Cloiure instruments (2026-09-03)

`iterate.sh`'s clj half is one bit -- `class=0`, the library does not
AOT-compile -- and `cljround.sh` covers four namespaces of 45. These two fill
the gap between them, and neither needs a corpus.

**`./test/cljsubst.sh <emitted-src-root>` is the substitution probe.** For each
of the 45 emitted `.clj` it puts that one file in front of an otherwise-original
tree and AOT-compiles the whole library. The round-trip needs all 45 right at
once and reports one bit; this reports 45 and isolates each failure to the file
that caused it. **22 of 45 at `c909c355`, 24 after `defprotocol`.** It says
nothing about the class files that come back -- only that the source loads and
compiles -- so it is not a round-trip and `cljround.sh` is still what compares
bytecode.

The classpath is `out:one:src` and the order is the whole trick: `out` holds the
module's Java half and starts with **no AOT classes**, or `RT.load` would prefer
a shipped class to the source beside it; `one` holds the single substituted file
at its own path; `src` is the original tree behind it. So a probe costs one file
copy rather than a tree copy, and 45 of them run ten at a time in a few minutes.

**`./test/cljcause.sh <emitted-src-root>` is `iterate.sh`'s clj half asked as a
question rather than as a bit.** It puts the whole emitted tree in front of the
module's Java classes, AOT-compiles it, and reports the failure as its cause
chain -- class, message, `IExceptionInfo` data entry by entry, and the first
eight frames of each link. The culprit is normally frame 0 of cause 0 and the
`CompilerException` above it carries the file, line and column.

**The log `iterate.sh` keeps cannot say that, and the reason is `RT`.**
`cloiure.lang.Compile` prints the exception with `toString()`, and
`ExceptionInfo.toString()` renders its data map through `RT`, whose `<clinit>`
is what has just failed when the failure is in `cloiure/core.clj`; so the log
carries `alliin: undecompiled body` and names neither the placeholder that threw
nor the form that reached it. `test/CljCause.java` invokes `Compile`
reflectively and walks `getCause()` itself, guarding every `getMessage` and
`toString` it calls. It found three consecutive blockers in seconds on the round
it was written for. There is no fallback to `src/alliin.cloiure` behind the
emitted tree, so the first failure is the first blocker.

**`./test/behave.sh <emitted-src-root>` is the behavioural battery, and it is
the only instrument here that sees a wrong emission that compiles.**
`battery/behave.clj` prints 2108 lines in two halves. **590 are calls** -- into
every namespace a value can be got out of, directly or by effect -- each printed
as one `label => value` line, an exception as `!<class>` and an `ExceptionInfo`
as `!<class> <message> <ex-data>`, which is what makes a placeholder name the
class, method and reason that produced it. **1518 are the `meta/` pass**, which
walks `ns-interns` of each of the 32 loadable namespaces and prints `[macro?
private? dynamic? arglists]` for every var. That pass needs no call, so it
reaches the namespaces no call can exercise, and **it is what catches a
`defmacro` emitted as a `defn`** -- 53 of those were invisible to every other
measure in the project. The battery runs once against the original sources and
once per substituted namespace, and the streams are compared line for line.

**It covers all 45 emitted `.clj`**, where it used to name 13 by hand.
Directly, by call: `string`, `set`, `walk`, `zip`, `data`, `core.protocols`,
`core.reducers`, `core.server`, `datafy`, `edn`, `instant`, `uuid`, `template`,
`math`, `pprint`, `stacktrace`, `repl`, `repl.deps`, `main`, `test`, `test.tap`,
`test.junit`, `java.io`, `java.basis`, `java.basis.impl`, `java.javadoc`,
`java.process`, `java.shell`, `reflect`. By effect, through `cloiure.core`:
`core_deftype` (`defrecord`, `deftype`, `defprotocol`, `reify`, `extend`,
`definterface`), `core_proxy` (`proxy`, `get-proxy-class`, `update-proxy`,
`proxy-mappings`), `core_print` (18 `pr-str` probes across `*print-dup*`,
`*print-length*`, `*print-level*`, `*print-meta*`), `genclass`
(`gen-interface` through `definterface`, and `gen-class`'s expansion), `gvec`
(13 `vector-of` probes), `pprint`'s seven loaded files, and `reflect/java`.
`cloiure.core` itself gets 90 calls chosen for the shapes the emitter has
historically got wrong: destructuring in five forms, `loop`/`recur`, `condp`
including the `:>>` and no-match arms, `cond` with `:else`, `if-let`/`when-let`/
`if-some`/`when-first`, varargs and `&` rest args, multimethods and hierarchies,
chunked laziness, transducers and `reduced`, `#()`, and type hints.

**Three namespaces are covered only by `meta/`, and each says so on a line of
its own** rather than silently: `cloiure.java.browse` launches a browser,
`cloiure.tools.deps.interop`'s `invoke-tool` shells out to the external
`clojure` CLI, and `cloiure.core.server`'s `start-server` and `remote-prepl`
open sockets. `cloiure.repl/source-fn` is skipped for a different reason worth
knowing: it reads the `.clj` off the classpath, so under substitution it would
return the emitted text and report a difference that is not one.

**Every differing line is classified**, which is the point of the report:
`ph=` the new side is the emitter's `alliin: undecompiled body` placeholder -- a
problem parked, not a defect in a rendering rule; `meta=` a var changed
macro-ness, privacy, dynamism or arglists; `val=` a call returned a different
value or threw where the original did not, **and that column must stay at 0**.

**Two normalisations keep it deterministic, and both were needed.** `denum`
rewrites `_<digits>` to `_N` and `eval<digits>` to `evalN`, because a gensym
minted at runtime and the name of an eval class both fall back to
`RT.nextID()`, whose value is a function of how many classes the run generated
rather than of the emission: without it `core/macroexpand-doseq` reported
`seq_895` against `seq_894` on every file. And `test/is-thrown-with-msg-fail`
elides `:trace` from the printed exception, because the report carries live
`cloiure.main` frames whose *line numbers* move when `main.clj` is the
substituted file -- a difference in the harness's own scaffolding, not in the
emission. Two full runs of the whole harness produce byte-identical results.

Reflection warnings are counted separately and are not failures -- a dropped
type hint usually still computes the right answer, slowly, so `warn` is a
leading indicator of the family rather than a defect.

**Every run is bounded by `timeout`, default 300s.** A substituted file that
sends one call into an unterminated loop otherwise hangs the harness, which is
how the battery's own first draft was caught handing `core.server/prepl` a
plain `StringReader`: it never saw EOF and pinned the machine until
`OutOfMemoryError`. The 45 files run ten at a time, `BEHAVE_JOBS`, in about 80
seconds.

**It is the instrument that caught the six `cloiure.string` functions throwing
`IllegalArgumentException` on every character argument**, which `cljround.sh`
had been reporting as "instruction differing", indistinguishable from a line
number moving, and which `cljsubst.sh` reports as OK because the file does
compile. **Widening it to 45 found two more the same day**, both `val=`, both
invisible to `cljround.sh`, `cljsubst.sh` and all four sweeps:
`cloiure.repl/pst` throws `ClassCastException: Long cannot be cast to Boolean`
because `Reflector/invokeNoArgInstanceMember` is emitted with `0` where its
third parameter is a `boolean` -- seven sites, six of them in
`core_deftype.clj` -- and `cloiure.tools.deps.interop/invoke-tool` throws
`ClassCastException: io_task$reify cannot be cast to IFn` because `#()` was
resugared to `fn` inside a scope that binds a **local named `fn`**, so
`(fn [] ...)` reads as a call to that local. Neither is a placeholder and
neither raises a reflection warning; the only thing that saw them was a call.

At this build the battery is **456 calls + 1518 var shapes, 28 of 45
substituted namespaces differing, 50 differing lines: ph=33, meta=14, val=3**.
Of the 45, **17 are OK, 12 DIFF and 16 LOAD** -- a `LOAD` being a file that
throws as it loads: for **eleven** that is a placeholder reached at the top
level, and the other five fail before any placeholder -- `genclass.clj` on
`Syntax error compiling recur`, and four of `pprint`'s loaded files on an NPE
that `cloiure.main`'s own error reporting then swallows. It was 105 calls over 13 files, 4 differing and 1 differing line, before
the widening -- the same emission, measured against a battery that could not see
the other two.

**The 14 `meta=` lines are four facts and no `defmacro` among them**, which is
worth stating because it is the pass's headline case. Ten are **parameter
destructuring lost from `:arglists`** -- `([{:keys [tool-name tool-alias fn
args preserve-envelope] :as opts}])` comes back `([p__N])`, because the
destructuring is resugared into the body and the parameter list keeps the
generated name. Two are **arity order**: `pprint/print-table` is `([ks rows]
[rows])` and comes back `([rows] [ks rows])`, `repl.deps/add-lib` the same.
One is an **explicit `:arglists` on a macro dropped**: `pprint/pprint-logical-
block` carries `^{:arglists '[[options* body]]}` in its source and comes back
with its real parameter list, `([& args])`. And two are a **var that is not
interned at all** -- `cloiure.pprint.proxy$java.io.Writer$IDeref$56f9e49f` and
`cloiure.repl.proxy$java.io.PushbackReader$ff19274a`, the vars `proxy` interns
for its generated class, absent from the emitted `pprint_base.clj` and
`repl.clj`. None of the four changes what any call returns; all four are
introspection the emission loses, and none of them was visible to anything
before.

## cljround.sh's noise floor fires despite the hash flags (2026-09-03)

`cljround.sh` passes `-XX:+UnlockExperimentalVMOptions -XX:hashCode=2` so that
identity hashes are constant and map iteration order is stable, and CLAUDE.md
records a "2% noise floor that fires on about one run in seven" *without* it.
**It still fires with them.** On 2026-09-03, three runs of one unchanged build
gave 10, 12 and 10 instruction-differing of 115, and the 12 was the run whose
`--save` wrote the baseline -- two classes recorded as differing that two later
runs both call identical.

So the hash flags narrow the floor rather than removing it, and the discipline
CLAUDE.md already states covers it: **read the number before saving it, and if a
`--save` disagrees with the run that preceded it, re-measure before believing
either.** A baseline two entries too large reports a spurious "2 now match" on
the next round, which is the direction that flatters a change rather than
catching it.

## A decompile depends on the module path it was run from (2026-09-03)

**Two runs of byte-identical `alliin.decompiler` classes over the same input
produce different `.clj` for 8 of the 45 files, and the only thing that differs
is `-p`.** `-p build/modules`, where `alliin.recompiler` and `alliin.cloiure`
also sit unresolved, renders `*ns*` as `(.deref ^cloiure.lang.Var
cloiure.lang.RT/CURRENT_NS)`; `-p` a directory holding only `alliin.decompiler`
inlines the field's own initialiser instead, `(.deref (.setDynamic (Var/intern
(Namespace/findOrCreate 'cloiure.core) '*ns* ...)))`. Each is **reproducible**:
two runs on the same module path are byte-identical, and the classes were
verified identical with `diff -rq` before the comparison, so this is not
scheduling noise and not a stale build.

It matters because building only the decompiler is 5 seconds against a full
`make.sh`, which is what makes an instrumented round affordable at all. The rule
is to **compare only decompiles made from the same module path**: a base
decompiled with `build/modules` against a probe decompiled with a
decompiler-only directory reports 8 files of pure noise. The placeholder census
is unaffected -- 220 either way, family for family -- so the census can be
carried across, and the file radius cannot.

The cause is not yet found and was not chased. It is somewhere in whether
`cloiure/lang/RT`'s `<clinit>` has been read by the time a namespace that
mentions `*ns*` renders, which is a cross-class order dependency rather than a
rule.

## One Cloiure class alone renders nothing (2026-09-03)

`-only=` and a one-class input directory are the standard 2-second probe for a
Java rule and they are useless for the Cloiure emitter, which cost two runs
before it was noticed. `CloiureWriter` reconstructs one top-level form per
exprent of `<ns>__init.load()`, so a directory holding
`cloiure/core$ancestors.class` and `cloiure/core$ancestors$fn__1.class` with
`-e=build/modules/alliin.cloiure` emits `(ns cloiure.core)` and two bare
`(def ...)` and no body at all -- there is nothing to say the fn belongs to
`ancestors`. Put **`<ns>__init.class`** in the input directory beside the
classes being probed and the whole namespace renders, the missing siblings
degrading to `(def name)` stubs: `core__init` plus the two `ancestors` classes
is **3.5 seconds** against two minutes for the module, and the placeholder under
test comes out with its reason.

`ALLIIN_DUMP=<prefix>` at `CloiureBody.fail` is the decision print for that
probe -- it fires on the first failure whose reason starts with the prefix and
dumps the statement tree the render gave up on. It is a temporary edit, not a
committed instrument; `grep -rn 'getenv(' src/alliin.decompiler` must come back
with only `DecompileRecord`'s `ALLIIN_TRACE`.

## `clears.py` -- the clearing store as a second witness (2026-09-04)

**Cloiure clears a local at its last read and never clears a primitive**, so an
`aconst_null; astore` pair is a mark in the bytecode saying where a binding
stops being live. That is the same fact a slot index witnesses from the other
side, which makes it an independent check on any rule that changes how the
emitted `.clj` nests its `let`s.

```sh
python3 test/classify/clears.py build/modules/alliin.cloiure \
    build/rounds/1/build/modules/alliin.cloiure
```

It counts the pair over the classes both builds name, skipping the Java half
by `build/alliin.cloiure.stage1`, and takes 22 seconds for 2717 classes on each
side because it batches 200 classes per `javap`. Today the reference emits
**14627** and the round **14662**, a standing **+35**.

**Read it the way the reflective call-site count is read.** These are
`CODE`-tier classes that already differ, so a regression inside one is absorbed
invisibly by a per-class verdict; the count sees it. The number rising means the
round invented a point at which a local stops being live, falling below the
reference means it lost one, and a rule that only re-nests should move it by
**0** -- `hoisted` does exactly that, 14662 with the rule and 14662 with it gated
off while `differing` goes 600 to 592.


## `shape.sh` -- does a decompiler source come back in the shape it was written

`./test/shape.sh decompiler/main/cloiure/CloiureWriter` compiles
`alliin.decompiler`, decompiles that one class with the module as `-e` context
and diffs the result against the source. Three seconds; the question it answers
is the one that has cost four rounds across three agents -- a helper written in a
shape the decompiler does not emit makes the next round report
`differing_java=1` on the file the change is in, and nothing cheaper than a
twenty-minute round says so.

**It lies in exactly one direction and the normalisation is what stops it.** An
isolated decompile has no outer classes in its unit, so a nested type comes back
fully qualified -- `decompiler.modules.decompiler.exps.MonitorExprent.Type.ENTER`
where the source has a statically imported `ENTER` -- and the import list follows.
Both sides get the nested-type prefix removed (`Outer.` before a capital), then
the package prefix (a run of lowercase segments before a capital), then `^import`
lines dropped. **A statically imported constant needs both rules and the package
rule needs the wider lookahead**: written to fire only before an all-caps name it
never sees past `MonitorExprent`, and the file reports two differences that are
artefacts of isolation. With the lookahead at any capital either order works.
Anything that survives is real.

It takes several names and reports one line per file, `shape ok` or
`SHAPE DIFFERS`, exiting non-zero if any differs. It says nothing about
behaviour -- only about whether the round will reproduce the file.
## `cdelta.py` -- which classes carry the clearing-store gap (2026-09-04)

`clears.py` gives the two totals; **`cdelta.py` says which classes carry the
difference and what each one's `javap` delta shows**, which is what turned the
standing `+35` into 79 classes in seven named groups.

```sh
python3 test/classify/cdelta.py build/modules/alliin.cloiure \
    build/rounds/1/build/modules/alliin.cloiure
```

It counts `aconst_null; astore` per class on both sides, keeps the classes whose
counts differ, and groups each by a marker read off the two-way opcode
difference: `RECURDUP` and `RECURSHARE` from `nop`/`athrow`, which is ASM's fill
for a basic block nothing reaches -- `MethodWriter.computeAllFrames` writes
zeroes over it and terminates it with `-65`, which is `ATHROW`, so `Compiler`
cannot have emitted the sequence; `PRIM` from `istore` against `lstore`;
`STMTIF` from `+astore_0 -aconst_null -pop`; `DISCARD` from a `pop` the
reference has. About four minutes for 2717 classes on each side, because the
grouping needs one `javap` per differing class rather than a batch.

**Read the group net, not the class list.** A `+78` with zero missing is one
fact firing 15 times; a group whose extra and missing are both large is two
facts sharing a marker, which is what `DISCARD`'s `14` against `19` is.

**Count the closure-field clear separately when the question is `^:once`.**
`aconst_null; putfield` is gated purely by the `:once` metadata on the `fn*`,
where `aconst_null; astore` is gated by the clear-path analysis, so the two
answer different questions. The field clear is 298 in the reference against 299
in the round, which is what said the whole `+35` is local clearing.

## `dsize.py` -- the measure that sees a fix inside a class that already differs

**`differing=` is one bit per class, so a change that moves 14 classes closer
without closing any of them reports as nothing at all.** `dsize.py` sums the
two-way multiset difference of `javap -p -c -constants` over a list of classes,
with pool indices and `const__N` normalised and jump operands collapsed, and
prints one number per build:

```sh
python3 test/classify/dsize.py build/modules/alliin.cloiure \
    <build-a> <build-b> .tmp/differing.txt
```

The `(long ...)` rule of 2026-09-04 is what it was written for: `differing` was
557 before and after with a **byte-identical differing set**, the clearing count
was 14662 both ways, and the only thing that moved was this -- **29197 -> 29027**
over the whole front, **1906 -> 1768** over the 14 classes the rule touched.

**It is a ranking measure and not a gate.** It falls when output gets closer and
it also falls when output gets shorter, so a rule that drops a construct
entirely scores well on it; pair it with `behave.sh` or with a reading of the
emitted text before believing a drop. What it is good for is the case
`differing=` cannot see at all, which is every fix landing inside a class that
is already differing for some other reason.

### `test/cljhalf.sh`, `test/classify/shift.py` and `test/classify/countpc.py` (2026-09-05)

**`cljhalf.sh <emitted-clj-tree> <out>` is `iterate.sh`'s clj half with its Java
half left out.** It copies the stage-one classes of
`build/modules/alliin.cloiure` into a scratch module, AOT-compiles the emitted
tree against them and `cmp`s every generated class, printing `class=`,
`differing=` and a `Caused by` count, and writing the differing list. **One
decompile and one AOT rather than a full round**, and it reproduces the round's
two numbers exactly -- `class=2720 differing=550` on master, matching the round.
The per-class gain and loss between two variants is a `sort` and a `comm` over
two of its lists, which is what separates "35 gained, 0 lost" from a net.

It reads `build/alliin.cloiure.stage1` and the reference build, so **it is only
as fresh as the last `make.sh`**; and the decompiler it measures is the one you
name on `-p`, not `build/modules`, which is what lets a baseline come from a
clean master build while the working tree is being edited.

**Its `cmp` loop became `test/cljcmp.py` on 2026-09-13, and the output line
grew two fields.** The loop was 2718 `cmp` subprocesses plus a `find | sed |
sort | grep -v -x -F -f` pipeline over the stage-one list; one Python pass does
the same work and also reports the two class-name counts the round gate
previously had to derive with a separate `find`. Timed on the shipped sources in
one worktree, back to back: **9.1 s before, 5.1 s after**, of which the AOT
itself is 4.5 s. The previous round's note that "a full clj-half measurement is
five seconds against the three to forty minutes every previous round paid" is
right about `iterate.sh` and wrong about `cljhalf.sh`, which was already 9 s;
what the rewrite bought is 4 s and the round-only/reference-only line.

The new output is

```
class=2734 differing=0 round-only=0 reference-only=0 caused=0
```

and **that is the control floor**: AOT-compiling the *shipped* `.clj` sources
through it reads all four zeros, which is what says the harness and the
reference build agree before any emitted tree is measured. Take that reading
whenever the reference build moves; it is the one line that separates a harness
fault from an emitter defect, and it read `differing=1` for as long as
`--limit-modules java.base` was missing.

**`shift.py <ref-root> <probe-root> <differing-list> [out.json]` partitions a
differing set by how the two `LineNumberTable`s compare** -- SAME when they
agree, `SHIFT<delta>` when every entry is off by one constant delta with the pcs
equal, MIXED when the deltas differ, COUNT when the number of entries differs
and PC when the pcs do. Batched `javap -v`, 150 classes to a call: **ten
seconds over the whole set** against seven minutes for the per-class form it
replaced. `MISSING` counts probe-only names, which the differing list carries
and the reference build does not.

**`countpc.py <ref-root> <probe-root> <part.json>` sub-partitions the COUNT and
PC tiers by whether the instructions agree**, which is the question that says
whether a member is a line problem at all. It is what established that PC is 73
of 74 and COUNT 86 of 101 an instruction difference; `doc/FRONT.md` has the
table.

**`mixed.py <ref-root> <probe-root> <differing-list> [out.json]` sub-partitions
`shift.py`'s MIXED by the delta's shape** -- `BEHIND-k` and `AHEAD+k` for one
uniform delta over a contiguous run, `SCATTER` for a uniform delta on
non-contiguous entries, `OWNLINE` when the class's own first entry is wrong,
`DEFDIRECTIVES` when every wrong entry reads 1327, and `DRIFT`/`BOTH` for the
rest. It takes a plain class-name list, so strip the root off `cdiff.N` before
passing it. The optional JSON carries, per class, the family, the distinct
deltas, the count of wrong entries and the pc and the two lines of the **first**
wrong one -- which is what joins a class to a source line without a placement
dump.

**The trap in all four is the reference.** `cljhalf.sh` compares against
`build/modules/alliin.cloiure`, so a stale `make.sh` makes every number wrong in
the same direction and nothing in the output says so. Rebuild before a baseline,
and never while editing `src/`.
## `behave.sh` cannot see a defect behind an inlined var (2026-09-04)

**Its `with-redefs` probe is `(with-redefs [+ -] (+ 5 3))` and `+` carries
`:inline`, so the call compiles to `Numbers.add` and never reads the Var.**
Both sides print `core/with-redefs => [8 8]`, and they print it whether
`with-redefs-fn` restores the roots or not.

That is what let an erased `.getRawRoot` stand. `with-redefs-fn`'s
`#(.getRawRoot ^Var %)` came back as `(fn [p1__97#] p1__97#)`, so `old-vals`
mapped each Var to itself and the restoring `root-bind` would call
`(.bindRoot v v)` -- every var the form rebinds left holding the Var object.
`differ=20 ph=0 meta=20 val=0` before the fix and the same after it.

**The lesson generalises past this one probe.** A battery call whose var is
`:inline`d, direct-linked, or otherwise resolved at compile time is not
exercising the emitted definition at all; it is exercising the inline
expansion. When a probe is written to cover a specific function, check that the
function is actually on the call path -- `(with-redefs [some-plain-fn ...])`
would have seen this in one line.
## `mass.py` -- the front ranked by instructions rather than by classes

**`differing=` counts classes and every class counts one, so it ranks the front
in almost the opposite order to the work.** `mass.py` sums the two-way `javap`
multiset difference over a list of classes and partitions it by marker:

```sh
python3 test/classify/mass.py build/modules/alliin.cloiure \
    build/rounds/1/build/modules/alliin.cloiure .tmp/differing.txt
```

It prints the total, a family table with each family's share, and the twelve
largest classes with the family each fell in. On 2026-09-05 it said the 547
differing classes hold 28971 instructions of difference, that **18 of them hold
79.5%** and that 463 of them hold 7.3% between them -- `cloiure/core__init`
alone is 71.1%.

The markers are read off the delta, one class to one family: `META` when the
round emits more `IObj.withMeta` calls, `RECURDUP`/`RECURSHARE` from ASM's
`nop`/`athrow` unreachable-block fill, `SYNTAXQUOTE` from the exact five-opcode
signature, `SLOTS` when nothing but loads and stores differ. Adding a family is
one `elif`; the discipline is that a class must fall in exactly one, so a new
marker goes above the ones it would otherwise steal from.

**Use it to choose a target and `dsize.py` to score the fix.** `mass.py` costs
one `javap` per class per side -- about four minutes for 547 -- and `dsize.py`
takes the same list and reports one number per build, which is what says whether
a change that closes no class moved anything.

## `cljone.sh` and `classify/clsdelta.py`: one class, two minutes (2026-09-05)

**`./test/cljone.sh <emitted-src-root> <ns-file> <class-path> [work]` is the
round's verdict for one class without the round.** It does what `cljsubst.sh`
does -- put one emitted `.clj` in front of an otherwise-original tree and
AOT-compile the library -- and then keeps the output instead of deleting it, so
the class can be compared against `build/modules/alliin.cloiure`. On
`cloiure/core$generate_class` at `c1efafac` it reports **exactly the 992 the
round reports**, in two minutes rather than forty.

What it is for is pricing a hand patch. Edit the emitted `.clj` by hand into the
shape the original has, run it, and read the delta; that is how the static-init
`let` in `generate_class` was priced at 138 and the three `dotimes` loop-exit
continuations at a further 66, before any decompiler change was written. The
same loop with no edit is the baseline.

**`classify/clsdelta.py <ref-root> <our-root> <class-path>` is what it prints.**
It partitions one class's two-way opcode multiset difference the way `mass.py`
partitions a family -- loads and stores, `aconst_null`, `nop`/`athrow`, then per
opcode -- and follows it with the per-slot table for the loads and stores.

**Read the slot table knowing whose numbers those are.** They are ASM's, not
Clojure's: `GeneratorAdapter` extends `LocalVariablesSorter`, and `remap` gives
an `(index, size)` pair a class-file slot the first time an instruction touches
it. So a block of reference-only slots sitting below a block of ours-only slots
is a scope that failed to close, and the boundary between the two names where.
A binding whose value is popped rather than stored -- an unused `let` binding --
gets its number from its `visitLocalVariable` at the end of the method, which is
why `generate_class`'s `pkg_name` and `class_type` are slots 95 and 96 in the
middle of a chain numbered 26, 27, 28.

**Two ways it can mislead.** The tree it compiles is 44 original files and one
emitted, so a defect that only appears when *every* file is emitted is invisible
to it -- take the round's number before believing a close. And it needs
`build/alliin.cloiure.stage1`, so it measures whatever `build/modules` currently
holds; rebuild before comparing two decompiler builds with it.

## `ifarg.py` -- where an expression sits on the operand stack (2026-09-05)

**Nothing in this project counted operand-stack depth until this, and the fact
turned out to be free.** The open thread that asked for it proposed walking every
method's instruction sequence with `InstructionImpact`'s per-opcode stack effect.
That is not necessary: the compiler already writes the depth at every branch
target into the `StackMapTable`, because the verifier reads it, so the census is
a parse of `javap -p -c -v` and nothing more. **3546 classes in 17 seconds.**

```bash
python3 test/classify/ifarg.py build/modules/alliin.cloiure
python3 test/classify/ifarg.py build/modules/alliin.cloiure \
        build/rounds/1/build/modules/alliin.cloiure
```

One module prints `classes= with_sites= sites=`, then a `SITES` line per class
and a `SITE` line per site with its method, target pc and depth. Two modules
compare them **per method**, reference first, printing `LOST` and `GAIN`.

**A conditional branch whose target frame carries a non-empty stack is an `if` in
argument position** -- its value is being built onto a stack the enclosing
expression owns. Exception handlers are excluded for free, because the walk keys
on conditional-branch targets and a handler is reached by neither.
`lookupswitch` and `tableswitch` targets are counted the same way and reported as
`switch`, which is what caught `cloiure/test$do_report` emitting an `if` where
the reference has a `case*`.

**Four ways it can mislead, and the third one bit inside the first run.**

- **A `pop` at the target is skipped.** Clojure's `IfExpr` emits `dup; ifnull T;
  getstatic FALSE; if_acmpeq T+1` with a `pop` at `T`, so both targets of one
  source `if` are branch targets and `T`'s depth is one higher than the pending
  operands -- the dup is the test's own. Skipping the `pop` target counts the
  site once and at the right depth. A genuine site whose false arm opens with a
  `pop` is missed; none was seen.
- **A class with no `StackMapTable` reports no sites.** Everything here is major
  61 and the whole census would silently read 0 on a major-49 corpus.
- **Per-class counts cancel.** `cloiure/test$do_report` is +1 in one arity and
  -1 in another, so its per-class delta is 0 and its per-method delta is 2. The
  first comparison written was per class and reported 9 classes where the truth
  is 10. **Compare per method.**
- **Counting the sites is not counting the classes.** 1072 sites live in 387
  classes, and 207 of those 387 are already byte-identical -- which is the number
  that prices a rule, not the site count.

**The frame arithmetic is the only part that can be quietly wrong.** javap prints
`offset_delta` for the extended frame types and leaves it implicit in
`frame_type` for the two compact ones (`same` is 0-63, `same_locals_1_stack_item`
is 64-127 with depth 1), and the running pc is `prev + delta + 1` after the
first. It was checked by hand against `cloiure/core$cond`, whose frames come out
`51:4 52:3 68:4 96:1 97:0 98:1` and match the disassembly.

## `cljone.sh` is blind to a pure reordering (2026-09-05)

**It prints the two-way opcode *multiset* delta, so a class that emits the
reference's own instructions in a different order reports `delta 0 plus 0
minus 0` -- before a fix and after one.** All 16 of the reordering classes in
`doc/FRONT.md`, "The 500 split by whether the instructions moved or only their
order", read 0 through it. On `cloiure/reflect/AsmReflector$fn__6` that is the
verdict both for the round's own emission, which differs, and for the hand patch
that makes it byte-identical apart from one line entry.

**Use its work directory rather than its verdict for this family.** It keeps the
compiled output at `<work>/out`, so `cmp` against `build/modules/alliin.cloiure`
answers the question the delta cannot, and `javap -p -c -constants` on the two
says whether the order is now the reference's. The same caveat applies to
`mass.py`, which normalises jump targets to `L` for the same reason and
therefore scores a reordering at zero.

## `insn.py` and `insnfam.py` -- the instruction front, hunk by hunk (2026-09-05)

```sh
python3 test/classify/insn.py <ref-root> <our-root> <class-list> hunks.tsv
python3 test/classify/insnfam.py hunks.tsv
python3 test/classify/insnfam.py hunks.tsv --list CLEAR solo
```

**`mass.py` asks how far a class is from identical and `clsdelta.py` asks of
what; this asks where.** `insn.py` aligns the two normalised instruction streams
**per method** with `difflib` and writes one row per edit hunk: class, method,
hunk index, the reference's instructions, ours. A class with three independent
losses contributes three rows, which is why hunks cluster where whole-class
opcode multisets do not -- the same 112 classes were 82 distinct multiset
signatures and are 17 hunk families. 3445 hunks over the 196 instruction-
differing classes of `class=2720 differing=494`, about seven minutes.

**The token it keeps is rich and that is the point.** javap's resolved `//`
comment stays on the opcode with pool indices and `const__N` numbering
normalised, so a `Numbers.add` against a `Numbers.addP` reads as a cause where a
bare `invokestatic` against an `invokestatic` does not, and a
`cloiure/core$long.invokeStatic` in place of an `i2l` names itself.

**Two normalisations go in before the alignment and both were learned the hard
way.** Slot numbers (`astore_2` to `astore`) and `ldc`/`ldc_w` width are
stripped, because a class whose whole delta is which local ASM handed out
otherwise produces a phantom insert and a phantom delete at *every* use --
`core$Throwable__GT_map$base__1` read as an invented `.getStackTrace` call
before that, and it is a slot shift. With them out, **10 of the 196 produce no
row at all**, which is the honest reading: their entire instruction delta is the
slot number.

**And `<clinit>` has to be recognised as a method or it corrupts every count.**
`javap -p -c` writes its header as `public static {};`, which has no `(` in it,
so a header test looking for a parameter list silently appends 225 `<clinit>`
rows to whatever method came before. That put `SYNTAXQUOTE` at 17 solo classes
when the truth is 0 -- their `<clinit>`s differ and their bodies do not.

`insnfam.py` gives each hunk one family and each class the set of its hunks'
families, and prints solo, any, hunks and instructions per family. **Read the
solo column**: a class closes only when every one of its families does, so solo
is the population a rule against that family can close and any is not.

## `clears.py`'s totals conflate two opposite errors (2026-09-05)

**`clears.py` prints one number per build and the round's is
`reference + extra - missing`, so a fix that supplies a clearing store the
reference has moves it *away* from the reference's.** On 2026-09-05 the
dropped-binding rule took the round from 14674 to **14696** against a reference
of 14627 while `cdelta.py` went from **60 classes, extra 114, missing 67** to
**48 classes, extra 114, missing 45** -- 22 stores the reference has and we
lacked, and not one invented. Read as a distance from 14627 that is a
regression; read as `extra` and `missing` it is a strict improvement, and the
byte verdict agrees at 5 gains and 0 losses.

**So `cdelta.py` is the arbiter for anything touching binding scope and
`clears.py` is the smoke test.** Its totals still say when *something* moved,
which is what they are for; they cannot say in which direction.

## `behave.sh` had one `genclass` probe and it exercised the macro (2026-09-05)

`(probe "genclass/gen-class" (take 2 (macroexpand-1 '(cloiure.core/gen-class
:name behave.Zed))))` reads `gen-class` the macro and stops there.
`cloiure.core/generate-class` -- the 500 lines of `genclass.clj` that emit the
bytecode -- runs only while a `:gen-class` namespace is being AOT-compiled,
which the battery never does, so the whole file was covered by a macroexpansion
and nothing else. A dropped `(int …)` made every `gen-class` constructor
unverifiable and the report stayed at `differ=20 ph=0 meta=20 val=0`.

The probe that sees it calls `generate-class` and measures the bytes:

```clojure
(probe "genclass/generate-class"
  (let [[cn bs] ((resolve 'cloiure.core/generate-class)
                 {:name 'behave.Gen :init 'init :state 'state
                  :constructors {[String] []}})]
    [cn (alength bs) (reduce + (map long bs))]))
```

`resolve` because the var is private. The reference answers
`["behave/Gen" 1881 88538]`; the emission with the cast dropped answers
`["behave/Gen" 1887 88585]`, six bytes longer -- three `push` sites, each
`LDC2_W` for an `ICONST_*`. Substituting the pre-fix `cloiure/genclass.clj`
alone reports `differ=1 ph=0 meta=0 val=1`, and the fixed one `val=0`.
The battery is 460 calls with it.

**The same hole shaped the four `gvec` probes added on 2026-09-05.** The block
had thirteen calls into `vector-of` and not one of them called `.hashCode`:
`gvec/equality` asked `(= (hash (vector-of :int 1 2)) (hash [1 2]))`, and `hash`
is `hasheq`, which `Vec` and `VecSeq` answer with `Murmur3/hashOrdered` in a
method the emitter gets right. The Java `hashCode` beside it -- the one every
`HashMap` keyed on a gvec calls -- was emitted at `long` width and threw
`ArithmeticException: integer overflow` for any vector of more than about seven
elements. **A probe that exercises the Clojure-side hash does not exercise the
Java-side one, however alike they read.** Two elements is also too few to
overflow anything, which is the second half of the miss: the probe has to be
long enough to leave `int` range.

```clojure
(probe "gvec/hash-code" (.hashCode (vector-of :int 1 2 3 4 5 6 7 8)))
(probe "gvec/hash-code-long" (.hashCode (into (vector-of :long) (range 40))))
(probe "gvec/seq-hash-code" (.hashCode (seq (vector-of :int 1 2 3 4 5 6 7 8))))
(probe "gvec/hash-code-list" (= (.hashCode (into (vector-of :int) (range 40))) (.hashCode (vec (range 40)))))
```

Substituting the pre-fix `cloiure/gvec.clj` alone reports `differ=4 ph=0 meta=0
val=4`, and the fixed one `val=0`. The battery is 464 calls with them.

**A byte count is a weak probe and it is the right one here.** The value a
`gen-class` class computes cannot be reached without a class loader and an
`-init` var, and the defect is in the bytes rather than in any value the
generator returns; the length and the byte sum are what a wrong opcode width
moves. Prefer a real value wherever one exists.

## The line-row scorer's unit join, and the four classes with no `SourceFile` (2026-09-06)

The placement scorer used by the `LINES` front (`lr/score.py` in an agent's
work directory, instrumented decompile in `lr/instr.py`) classifies a differing
`LineNumberTable` row by finding the writer `emit` block whose `[E-start,
E-end]` covers the row's *our* line and asking which stage of the pipeline lost
it. The join from class to block ran through the class's `SourceFile` string,
read with `javap -v`.

**Four `__init` classes carry no `SourceFile` attribute** --
`cloiure/genclass__init`, `cloiure/pprint/dispatch__init`,
`cloiure/reflect/java__init` and `cloiure/test/junit__init` -- so `src.get(cls)`
returned nothing, the join found no unit, and all 14 of their rows reported as
`NOBLOCK`, the bucket that means "no writer path claims this line". They are
`PLAINDEF` rows: 12 `NOEMIT` and 2 `FIRED-WRONG`. The class name is the join
that always works -- strip everything from the first `$`, strip a trailing
`__init`, take the basename and append `.clj` -- and it agrees with the
`SourceFile` string on every class that has one, because a class emitted for a
sub-file loaded with `in-ns` is named after the *namespace* while its unit is
the `__init` of the file, and the writer's `UNIT` record carries the file. Use
the attribute when it is there and the name when it is not.

The lesson is the general one for this scorer: `NOBLOCK` is not a cause, it is
the absence of a join, and an absent join and a genuinely unclaimed line look
identical in the tally. Check the bucket's membership against the `LINES` list
before reading a size off it.

## `javap -l` without `-c` prints no line table at all (2026-09-07)

**It prints a warning and the member signatures, and nothing else.** `javap -l
-p -cp <dir> <class> | grep -c 'line '` is **0** on every class, and the warning
-- `bad combination of options: -l without -c, line number and local variable
tables will not be printed` -- goes to stdout with the rest, so a script that
compares two `-l` outputs compares two identical stubs and calls every class
line-identical.

That is not hypothetical. On 2026-09-07 a partition of the 190 differing clj
classes built on `javap -l` reported **115 of 190 as pure constant pool** with
the `LineNumberTable` front down to 28 -- a re-read of the whole front that
would have redirected several agents. Re-run with `-c -l -constants` the same
190 are **63 CODE, 104 LINESONLY, 12 POOLIDX and 10 POOLONLY**: the line front is
the largest family, not the smallest.

The flags that answer the three questions are `-c -constants` for the
instructions, `-c -l -constants` for the instructions plus the two debug tables,
and `-v` for everything including the pool. A class whose `-c -l` differs and
whose `-c` does not is a line or `LocalVariableTable` question and nothing else.

## The line-row scorer closed a body's block at its first `E-end` (2026-09-07)

**`NOBLOCK` was 11 rows of the `core` line population and 10 of them were the
scorer's own bug.** `lr/score.py` sets `S['block'] = None` when it reads an
`E-end`, so only the *first* `emit` of a fn body was in scope: every `P`, `H`,
`F`, `C` and `E` record a later arity produced was dropped on the floor, and
every differing row those arities carried fell outside `find_block`'s
`[E-start, E-end]` interval. `CloiureWriter.Fn.write` calls `emit` once per
arity, so this hit every multi-arity `defn` in the population.

Keeping the block open until the next `CTX`, with `start` the first `E-start` and
`end` the last `E-end`, moves the whole population's tally from
`NOHIT-SECONDS 33 / SKIPPED 31 / FIRED-WRONG 27 / NOEMIT 13 / NOBLOCK 11 /
ROWCOUNT 6 / FILTERED 6 / MERGED 4 / ABSENT 2 / NOKEY 2` to
`NOHIT-SECONDS 33 / FIRED-WRONG 33 / SKIPPED 33 / NOEMIT 13 / ROWCOUNT 6 /
FILTERED 6 / ABSENT 4 / MERGED 4 / NOKEY 2 / NOBLOCK 1`. `core$add_annotations`
alone moves 6 rows from `NOBLOCK` to `FIRED-WRONG` 4 and `ABSENT` 2, which is a
different surface from the one the 179-era table assigned it.

This is the second time `NOBLOCK` has been an absent join rather than a cause,
after the `SourceFile` note above. **Read `NOBLOCK`'s membership before reading
its size**, and check the fix against a class you can trace by hand: a
`FNBODY` block whose `E` list is empty while the class has differing rows is
the signature.

## `core$array_map`'s only differing row is an emission, not a placement

Worth recording because it reads as a line defect in every partition and is not.
`array_map`'s zero-arity body is `(. cloiure.lang.PersistentArrayMap EMPTY)` in
the shipped source -- a `StaticFieldExpr`, which writes a `LineNumberTable` row
-- and we emit `{}`, an empty map literal, which is a `ConstantExpr` and writes
none. The reference table for `invokeStatic` therefore carries `line 4391: 0`
beside the method-entry row at the same pc and ours carries only the entry row.
No cut can supply it; the emission would have to change, and CLAUDE.md prices
the reverse change (`{}` for a `getstatic`) at ten classes of `cljround.sh`.

## `cljhalf.sh` on a decompile that has not finished (2026-09-08)

45 `.clj` present in the output tree is **not** 45 `.clj` finished, and the
verdict line does not say so. `cljhalf.sh` run against a base decompile at that
point reported `class=2718 differing=141 caused=0` -- the right count and the
right list -- while the `cloiure/repl__init.class` it wrote was byte-identical
to the one a *later*, differently-built decompile produces, so a rule that moves
exactly that class read as inert. The tell is a timestamp: the tree's newest
`.clj` was five minutes after the run's own `aot.log`. Wait for the decompile's
own completion line, and when a per-class verdict surprises you, compile the one
emitted `.clj` in isolation the way `cljone.sh` does and compare that -- it is
two minutes and it does not depend on which files the harness happened to see.

## Which vars the battery never calls, measured rather than guessed (2026-09-08)

Wrapping every var of the watched namespaces with a counter, running
`behave/-main`, and printing the ones that were never entered is a real coverage
instrument -- **and it has three false-positive classes that make its raw output
useless until they are filtered.**

- **`:inline` fns never go through the var.** All 40 of `cloiure.math` read
  UNCALLED while nineteen probes call them, because the compiler inlines the
  call site. Filter on `(:inline (meta v))`.
- **A fn captured by value before the wrapping is invisible.** A multimethod
  holds the fn `use-method` handed it, so `pprint-set`, `pprint-cond`,
  `pprint-let` and the rest of the dispatch table read UNCALLED however often
  they run. Re-`addMethod` a wrapper for each `(methods multi)` entry and the
  dispatch *values* become visible -- which is what showed `nil`,
  `IPersistentSet`, `PersistentQueue`, `Var` and `IDeref` genuinely unreached on
  both `simple-dispatch` and `code-dispatch`. The same trick does not reach
  `pprint`'s `*code-table*`, which is a plain map of symbol to fn.
- **A helper the reader or the macroexpander calls runs before arming.**
  `cloiure.core.reducers/do-curried` and `do-rfn` are compile-time helpers of
  `defcurried`/`defrfn`; they execute while the namespace loads and read
  UNCALLED afterwards.

After filtering, 439 of 623 named fns and dispatch methods were entered. The
raw list is at `.tmp/cov/out` while it lasts; the reading it supports is
in `doc/NOTES.md`.

**And a stack trace in a probe's value is a `LineNumberTable` reading, not a
behavioural one.** Three new probes printed `run-tests` output verbatim and
reported `val=4` on `cloiure/main.clj` and `cloiure/test.clj` -- the whole of it
`main.clj:490` against `:489` and `test.clj:719` against `:715` inside a frame
of the trace. `behave.sh`'s `val=` column must not carry what `differing=`
already counts, so those probes elide `\.(clj|java):\d+` before printing.

## The drop census, and the hook that could not see a third of it (2026-09-08)

Counting the source spans a rewrite discards is what turned "widen `rekey`'s
guard" into "`derecur` has four `return built('(', kids)` sites, none carrying
`f`". There are two ways to take it and only one of them is complete.

**The `folded` hook is partial.** `CloiureSugar.folded(was, now)` is reached
only from `rewrite`'s nineteen matchers, so a stage called directly from `top`
or `arity` -- `quotes`, `merged`, `onceOrMulti`, `lift`, `sunkScope`,
`pushTags`, `conditions` -- drops spans it never sees. Measured, those seven are
**7660 of 20703 spans, 37%**, with `quotes` alone at 5113. Worse than missing
them, it **mis-attributes** them: the syntax-quote orphans of
`core$for$emit_bind__1` and `core$doseq$step__1` came out as `destructure` and
`assertArgs`, matchers that merely ran later on trees that already held the
backquote forms. **It names the last matcher to touch a span, not the one that
dropped its provenance.**

**The stage hook is complete.** A `stage(form, tag)` at every pipeline boundary
in `arity` and `top`, holding the previous stage's span set in a thread-local
and printing the difference, cannot miss a stage by construction. Over 45
per-unit decompiles at `differing=124`: `rewrite` 13043, `quotes` 5113, `merged`
1847, `onceOrMulti` 612, `lift` 68, `sunkScope` 11, `pushTags` 7, `conditions`
2.

**And the two disagree on `rewrite` itself, 16317 against 13043.** `folded`
fires once per fold *event*, so a span dropped at a nested fold and again at its
parent is counted twice; the stage difference is the net. Use the stage census
for any population count and the `folded` census only for ranking *within*
`rewrite`, where its per-matcher breakdown is still the only one there is.
