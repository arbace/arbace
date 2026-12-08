# `bin/repr-java check --suite` without the JVM — design note

Status: decided by the user 2026-12-01 (RJS1 A, RJS2 (a), RJS3 the interpreter) and built (§5); first a note for the user's decision, 2026-11-30 (item 3 of the JVM-free gate; branch `suite-note-1130`, at
`mac/post-gate-1130` 947b26b1d). The precedents are `jvm-free-1130` (the oracle's runner on stage 0, the JVM run the
oracle tier's `oracle-go-jvm`; doc/go/ORACLE.md, "As built: the runner on stage 0") and `j2g-edge-own-1130` /
`javac-edge-own-1130` (the edges answered from the platform's class files, the JVM records the oracle tier's). Nothing
here is built; the measurements are the pass store's (`.tmp/gate-pass/repr-java/`) and the logs'.

## 1. As built

`bin/repr-java check [--suite]` is `bin/lib/repr-java/check` (`bin/repr-java` line 129). Its steps:

1. **The baseline converted** (lines 80-94): the frozen `clojure/` (upstream Clojure at 98d735fa and its ASM, 183 Java
   files, extracted from the freeze tag by `bin/lib/tools.bash`'s `frozen_clojure`: git, no JVM) read by repr/java with
   `--check` on javac's tool executable (`bin/repr-java read`, lines 68-75); 189 files of Java forms, their SHA-256
   against `test/repr/java/expected/baseline.sha256`. 58.6 s of conversion in the latest pass.
2. **The samples** (lines 112-116): `test/repr/java/java` (20 files) and `module` (4) converted, byte for byte against
   `test/repr/java/expected/{java,module}/`.
3. **With `--suite`, the run** (lines 120-131), the JVM's part:
   - **compiled** by the frozen jar's own Java forms compiler: `frozen_java test -Xss64m -Xmx24g -- -m repr.java.build`
     (line 124; `bin/lib/frozen.bash` lines 41-43, 73-100, Java 26 by `bin/lib/java26.bash`). `test/repr/java/build.ae`
     lines 18-34 eval each file's imports and hand its `defclass` forms to the jar's `arbace.classes.compiler/compile-forms`,
     the bytecode back end main left at S4 (O2 (a)): 189 files, 812 class files.
   - **run**: `bin/clojure-tests` with `CLOJURE_SRC` the 812 classes before the frozen tree's `.clj` files and
     `CLOJURE_TESTS_RUN=converted` (lines 126-130), on the JDK: Clojure's core namespaces AOT-compiled by Clojure's own
     compiler, emitting bytecode with the converted ASM (`bin/clojure-tests` line 846); the fixtures by the JDK's javac
     (line 863); each of the 83 test namespaces in its own JVM, 16 at once (line 889, `--run-one`, line 497); the
     test.generative specs (line 912).
   - **judged** by the runner on the JVM (line 937) against `test/baseline-results.edn` (the unconverted baseline's run on
     OpenJDK 26.0.2.1: 83 namespaces, 809 tests, 20,750 assertions, 27 specs): no regression, and the negative control
     (`test/clojure/controls.edn`) failing as it must.

**The gate step** (`test/gate/steps.edn` lines 1247-1250): `repr-java`, `:phase :full`, chain `java`, `:heavy true`,
`:mem-gib 16`, `:hosts [:javac :frozen :stage0 :jdk]`, after `javac-tool`; not in the essential gate. Measured (the store's
ten passes, 2026-11-05 to 2026-11-20): 178-443 s wall, 5,000-6,800 CPU s, peak 12.0-16.1 GiB (the compiling JVM at
`-Xmx24g`, then 16 test JVMs). Steps 1-2 alone are bounded by the baseline round trip's read (`repr-java-roundtrip.baseline`:
2.4 GiB peak for read, print, read again and two javac runs): about 1.5 minutes and under 3 GiB.

**What the JVM contributes**, four things: the frozen v4 Java forms compiler (the only back end that turns the converted
forms into class files directly), the JDK's javac (the fixtures), HotSpot (it runs upstream Clojure, whose compiler
generates every `fn` as bytecode at run time, and the runner). **What the check would lose without it**: the one run of
the converted forms by a back end other than repr/java's own printer and javac, at the scale of a real program, a
compiler (Clojure's) and a bytecode library (ASM) among them, judged by 20,750 assertions. What stays without it:
- the forms pinned (step 1's hashes): a change to the baseline's forms never goes unnoticed, it needs `--update`;
- the round trip's classes level (`repr-java-roundtrip.baseline`, `:full`, `[:javac-prog :stage0]`): the forms printed
  back to Java and compiled by javac on Arbace give byte for byte the original's class files for 145 of the 183 files;
  the other 38 are in `test/repr/java/roundtrip/baseline-known.edn` as "the constant pool's order or an attribute (the same
  code)", a reason judged by the host's `javap` at `--record` time only (`arbace/repr/java/roundtrip.ae` lines 183-194,
  347): each run the gate checks that their classes level stays known, not that their code is still the same;
- the forms' meaning on Arbace's own executors, from other programs: Java's conformance check runs the converted jtreg
  tests on the Java forms' interpreter (`interp`, 3,256 of 3,325 pass) and through j2g (`compiled`, 3,272), against the
  JDK's recorded runs.

A fact for the decision: the store's newest `repr-java` pass is 2026-11-20 (42494a700); `baseline.sha256` changed since,
on 2026-11-29 (9b5edc401, train-14's `--update`, 26 files), so no suite run on the current forms is in the store. The
suite's outcome is a function of the converted forms (pinned by that hash), the frozen jar and the JDK (pinned), and the
suite and its reference: it changed three times since 2026-10-20 (4836664f3, fd7c2b261, 9b5edc401) while the step ran at
every `--full` (nine passes in November).

## 2. Options

**A. The run to the oracle tier, its verdict a record the gate checks.** The full step keeps steps 1-2 (`bin/repr-java
check`, `:hosts [:javac :stage0]`, about 3 GiB, not heavy); a new oracle-tier step `repr-java-suite-jvm` runs `check --suite`
as today (`:phase :oracle`, chain `java-oracle`, `:hosts [:javac :frozen :stage0 :jdk]`, by hand at a tag, absent without
the jar's identity), and on a pass writes `test/repr/java/suite-jvm.edn`: the SHA-256 of `baseline.sha256` it ran on, the
frozen jar's pin, the JDK's version, the totals. The full step then requires that record's hash to be the current
`baseline.sha256`'s, as oracle-go judges against the frozen jar's expected files.
- Still proves: every gate, the forms are the ones the JVM's run last passed on, so the semantic verdict holds for exactly
  the forms the gate sees; a change to them fails the gate (or warns, RJS2) until the oracle tier runs.
- No longer proves at every gate: nothing the record does not already fix (the run's outcome cannot change while the hash,
  the jar and the JDK do not); the run itself moves to by hand.
- Work: half a day (the step's split, the record and its check in `bin/lib/repr-java/check`, the oracle step,
  `test/gate/frozen-env-test.bash`'s classifier, `bin/lib/frozen.bash`'s header and CLAUDE.md's JVM sentence).
- Memory and time: the full step about 1.5 minutes and 3 GiB in place of 3-7 minutes and 16 GiB; the oracle step as today.
- Risks: a re-record of the forms (`--update`) owes a JVM run; with RJS2 (a) that blocks the full gate until it is run.

**A+. A, and the round trip's "same code" judged by Arbace every run.** The 38 files' reason is checked each run by an own
class-file comparison in place of `javap` (the instructions with constant pool indices resolved, by
`arbace.lang.BytecodeFile`'s parser, in every executable since java-bytecode-1122, or `jrt.classfile`): the classes level
gets a `:same-code` verdict, the known file's reason becomes a check.
- Adds: every gate proves that javac compiles the forms' Java to the original's code for all 183 files, not 145; the
  `javap` of the record path (the host's default JDK, `/usr/bin/javap`) goes too.
- Work: about a day. Memory and time: seconds beside the round trip's 411 s, 2.4 GiB. Risk: an attribute difference that is
  not code (a `Signature`, an `InnerClasses` order) needs its own masked rule, each named.

**B. Upstream Clojure on Arbace.** The converted forms loaded into the executable's Java forms interpreter (as java-check's
`interp` loads a test, `test/java/run.ae`), Clojure's generated bytecode defined through `DynamicClassLoader` (a subclass
of `URLClassLoader`, on `arbace.j2g.model/class-supers` since java-design-1122) by jrt's `defineClass` into
`arbace.lang.Bytecode` (doc/classes/BYTECODE-SURVEY.md: loader, verifier, interpreter, `LambdaMetafactory`, which Clojure
1.12's compiler emits, `Compiler.java` line 1800); the fixtures compiled by javac on Arbace and defined the same way;
judged by the same runner and reference. Variant **B'**: the converted classes translated by j2g into a program
(`bin/j2g --program`, as java-check's `compiled`), only the generated code interpreted.
- Still proves: the converted forms run Clojure's suite with no regression, on Arbace's own back ends; more than today in
  one way (the checkout's interpreter or j2g, and the bytecode loader, exercised by a real compiler's output).
- No longer proves: an independent back end. The forms' reader (repr/java) and their executor are both the checkout's, so
  a meaning the two share wrongly hides itself; the oracle-tier JVM run guards it, as `oracle-go-jvm` guards stage 0.
- Work: a probe first (half a day: the 189 files loaded, `clojure.core` loaded from source, one test namespace; time and
  peak), then at least one to two weeks of faults the probe will name (resources through the loader, Clojure's `Reflector`
  over world classes, `Class.forName` through `DynamicClassLoader`, the verifier on every `fn` class); B' adds a whole-program
  j2g build (java-compiled's shards: 24 GiB, 1,665 s), rebuilt at every j2g or jrt change.
- Memory and time: not measured. On HotSpot each namespace's process takes about 60-80 CPU s (the step's 5,000-6,800 over
  83 processes), most of it loading Clojure and every test namespace; under two interpreters (the Java forms' for
  `clojure.lang`, Bytecode's for the generated code) a large multiple of that is likely, so the whole suite per namespace
  process is out of reach; one process for a fixed subset (as `suite-aot-essential`'s list) in the weekly tier is the
  realistic shape.
- Risks: speed (unknown until the probe); B' and §7 of BYTECODE-SURVEY: bytecode calling a world method the program's
  reachability left out answers `NoSuchMethodError`.

**C. The frozen compiler without the JVM** (the v4 back end and ASM vendored back as forms and run on stage 0) is not an
option: its class files still need a JVM or B's loader to run, and it brings back what S4 removed.

## 3. Recommendation

**A now, with A+ when the record path is next touched; B only as a probe, its decision after it.** A drops the JVM from the
full gate at the cost of half a day and makes the step 13 GiB lighter, while the verdict the JVM gives stays tied to the
exact forms the gate checks, the shape the oracle and the edges took on `jvm-free-1130` and `j2g-edge-own-1130`: the JVM
records, the gate judges against the record. `check --suite` stays as the oracle tier's `repr-java-suite-jvm`. B is a
capability (upstream Clojure running on Arbace) more than a gate check; it is worth a half-day probe for its speed, not a
plan before it.

## 4. Open questions

- **RJS1**: A (recommended), A with A+, or B after a probe?
- **RJS2**: when `baseline.sha256` changes without a JVM run on it (a `--update`), does the full gate (a) fail until the
  oracle tier's `repr-java-suite-jvm` records the new hash, or (b) pass with a warning, the run owed to the next tag?
  (a) keeps the guarantee; (b) keeps a re-record from blocking a night. Today's forms are such a case (9b5edc401).
- **RJS3**: for B, the interpreter (the executable, light builds) or j2g's program (B', faster runs, a heavy build)?

## 5. As built: option A (2026-12-01)

The user's decisions of 2026-12-01: **RJS1 A** (A+ not now, B not now); **RJS2 (a)**: a `baseline.sha256` without a JVM run on
it fails the full gate until the oracle tier records it; **RJS3**: if B is ever probed, on the interpreter (not j2g's program).
Branch `suite-jvm-1201`, at `mac/next` 7ee3e80f4.

- `bin/lib/repr-java/check`: step 4 (`--suite`) as before, its build's and suite's output kept (`build.log`, `suite.log` in the
  work directory); on a pass of steps 1-4 it writes **`test/repr/java/suite-jvm.edn`**: `:baseline-sha256` (the SHA-256 of
  `test/repr/java/expected/baseline.sha256` it ran on), `:frozen-jar` (the jar's pin line, `frozen_jar`'s), `:jdk` and
  `:jdk-source` (the JDK image's `release`: `JAVA_RUNTIME_VERSION`, `SOURCE`), `:reference-sha256` (`test/baseline-results.edn`),
  `:build` (files, classes), `:totals` (namespaces, load errors, skipped, tests, assertions, pass, fail, error, the generative
  specs) and `:date`; a record that differs only by its date is left as it is; a failing run writes nothing. A new **step 5**,
  run by the plain `check` (not `--suite`, not `--update`): the record's `:baseline-sha256` must be the current
  `baseline.sha256`'s, else the check fails naming the oracle step to run (RJS2 (a)); a record of another jar pin or reference is
  reported as a warning. `--update` says when the record no longer names the forms it wrote.
- `test/gate/steps.edn`: the full step **`repr-java`** is `bin/repr-java check` on javac's tool, `:hosts [:javac :stage0]`, not
  heavy, `:mem-gib 3` (measured by hand: 70 s, 1.7 GiB peak), no frozen `:env`, its inputs `[:tools :repr-java
  "test/baseline-results.edn" "test/oracle/frozen-jar.sha256"]` (`:suite` gone: nothing of the suite runs). The new oracle step
  **`repr-java-suite-jvm`** (`:phase :oracle`, chain `java-oracle`, heavy, `:hosts [:javac :frozen :stage0 :jdk]`, the frozen
  variables and `REPR_JAVA_JVM_OPTS` in `:env`) runs `bin/repr-java check --suite` on the javac tool of the checkout's key the
  last `--full` built (absent without one), `bin/gate --oracle`.
- `test/gate/frozen-env-test.bash`: `bin/repr-java check --suite` is a frozen path, plain `check` and `check --jdk` are not
  (the classifier and its self-test); 4 steps use the frozen JVM: j2g-edge-jvm, javac-edge-jvm, oracle-go-jvm,
  repr-java-suite-jvm. `bin/lib/frozen.bash`'s header unchanged (it names `check --suite` as the jar's back end, still true; a
  change to it would move `gate_key`). CLAUDE.md's JVM sentence and `--full`'s list, `bin/gate`'s header, the Makefile's
  `repr-java-check` and a new `repr-java-suite-jvm` target.
- The first record, the run owed on the forms of 9b5edc401 (train-14's `--update`, 2026-11-29), 2026-12-01 by hand under
  `bin/heavy-lock` (`HEAVY_MEM_GIB=16`; javac's tool at main's key, `javac-3cd222edc473b33e161d`; the frozen v4 jar; 12 test
  JVMs): **passed**, no regression against `test/baseline-results.edn`, the negative control failing as it must. `baseline.sha256`
  SHA-256 `c6cfee70...6862`; 189 files compiled, 812 classes; 83 namespaces (0 failed to load, 2 skipped), 809 tests, 20,750
  assertions (20,718 pass, 32 fail, 0 error: the baseline's own), 27 generative specs, 0 failures; JDK
  `26.0.2.1-internal-adhoc.root.jdk26u` (`.:git:baf63fbe42b8+`). 205 s wall, 5,337 CPU s, the tree's peak 13.4 GiB (largest
  process 5.3 GiB). The same totals as the store's 11-20 pass on the forms before 9b5edc401. The plain check with it: 70 s,
  1.7 GiB, passed; with the record's hash altered it fails naming the oracle step.
