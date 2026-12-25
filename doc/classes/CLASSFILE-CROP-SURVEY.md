# The JVM's class files as a crop: survey and plan

Status: survey and plan, 2026-12-02, at the user's request: the JVM's `.class` format as a new crop, read, eval, AOT and print. This
is a design document only. No code under `arbace/`, `go/`, `bin/`, `tools/`, `jdk/` or `test/` changed. The only files written are
this one, a journal entry and one AGENDA line. Nothing here is adopted: the decisions are the user's, as proposals JVS1-JVS20
(§16). The milestones are JV0-JV9 (§15), with four optional ones.

The user's words (2026-12-01): "The one more is JVM .class format. We already have javac, while ../alliin/ has its reverse, just look
at it." And: "all these go behind /goal and ghidra for sure." §13 and JVS20 keep that order.

Base: branch `class-survey-1202` from `mac/next` `a8b0a0073`. The work was reading and four light probes:

- this repo's doc/classes/BYTECODE-SURVEY.md (JD3, the class-file loader, interpreter and verifier, with its "As built" sections),
  doc/classes/JAVA-FRONTEND-SURVEY.md (javac on Arbace, the own platform), doc/classes/JAVA-CONFORMANCE-SURVEY.md, doc/go/BUILD.md
  (java-project), doc/CROPS-SCORE.md, `test/crops/{crops,independence}.edn`, `test/reap/cells.edn`, `arbace/lang/Bytecode*.ae`,
  `test/jrt/classfile.ae`, `arbace/repr/java/classfile.ae`, `test/bytecode/`, `bin/bytecode-check`, `bin/javac-vendor`,
  `jdk/javac/platform.sha256`, LICENSE.md, and the surveys this one follows (doc/asm/RISCV64-SURVEY.md, doc/mlir/MLIR-SURVEY.md,
  doc/js/JS-SURVEY.md);
- the frozen branch at `arbace-for-java-26-v4`, read with `git show` (its `arbace/classes/emit.clj` and `arbace/asm/`), and the
  frozen v4 jar (`.tmp/oracle-frozen/arbace-for-java-26-v4.jar`, pinned by `test/oracle/frozen-jar.sha256`), listed;
- `/root/alliin` at `6b82f937bb728f197f90b6e16c66774d126f4c80` (2026-09-21), **read only**: README.md, CLAUDE.md (1,919 lines),
  LICENSE, doc/CORPUS.md, doc/DIALECT.md, the decompiler's sources (counted), `test/` (listed), `test/corpus/` (listed);
- the own platform's class files in the main checkout's gate store (`.tmp/gate-exe/platform-f78bf8a60472ee97bef0/modules`), counted;
- jdk26u at `baf63fbe4` read in place: `src/java.base/share/classes/java/lang/classfile`, `test/jdk/jdk/classfile`, the `.jasm`
  and `.jcod` files of `test/`;
- `/root/clojure/clojure.jar` (a local build), listed;
- four probes of seconds each (§4.5, Appendix A): alliin's decompiler module **copied** into the worktree's `.tmp/probe/` and run
  there on jdk26u's own Java 26 image, `-Xmx1g`, peak 476 MB.

No Arbace executable was built or run, no Go program was built, no lock was taken, nothing was installed, cloned or downloaded, and
nothing was written, built or run inside `/root/alliin`. A count from a heuristic is marked **approximate**. A fact read from memory
and not from a file or the host is marked **to verify**.

Words used throughout:

- **JVM forms**: a class file as Arbace forms, in two layers (§6): `:full` (every byte's decision kept: the constant pool and its
  order, indices, attribute order, offsets) and the symbolic layer (labels, symbolic references, the pool implied). Not "class
  forms": that is the old name of Java forms (CLAUDE.md, "The tools' names").
- **repr/jvm**: the proposed bridge, `arbace.repr.jvm` and `bin/repr-jvm read|print|roundtrip` (the name is JVS14's; `repr/class` is
  unusable, §16).
- **The loader**: what is built already, `arbace.lang.Bytecode` with `BytecodeFile`, `BytecodeCode` and `BytecodeVerifier`
  (doc/classes/BYTECODE-SURVEY.md): class files defined into the Java forms interpreter's world, verified and interpreted.
- **The decompiler**: alliin's `alliin.decompiler`, a reduced Vineflower derivative; on Arbace, `javad` (alliin's own launcher name).
- **b2j**: the proposed bytecode lifter, class files to Java forms whose method bodies are the bytecode's control flow made explicit
  (§8.2), for what the decompiler does not reproduce.
- **Same code**: two class files whose symbolic forms are equal with the debug attributes set aside (alliin's `roundtrip.sh`
  measure: `javap -p -c -constants` with pool indices normalised).
- **Own verdict**: a test's verdict that no toolchain made (the user's ruling of 2026-11-07): a stated byte string, a stated
  output, jtreg's status, javac on Arbace's acceptance, a recompilation's equality.
- **The own platform**: jdk26u's 68 modules compiled by javac on Arbace (JOP1-JOP8 (a)), pinned by content
  (`jdk/javac/platform.sha256`, `# kind: own`).

Contents: Summary · 1 The four cells and what the crop proves · 2 The class file, precisely · 3 What Arbace already has · 4 alliin ·
5 The routes weighed · 6 Read and print · 7 eval · 8 AOT · 9 The corpora and the judges · 10 Independence and the oracle tier ·
11 Relations to the rest of Arbace · 12 Layout, keys, row, gate and budget · 13 The standing goal and when the crop enters the scores
· 14 What the effort buys · 15 Plan (JV0-JV9) · 16 Proposals (JVS1-JVS20) · 17 What to decide first · 18 Risks · 19 Sources ·
Appendix A: the probes.

## Summary

- **Arbace is already most of the way to a `.class` crop, by other names.** It writes class files (javac on Arbace, byte for byte
  the JDK's: the own platform is 27,734 of them), reads them four times over (`jrt.classfile`, 269 lines, the code's references;
  `arbace.repr.java.classfile`, 469, the declarations; `arbace.lang.BytecodeFile`, 721, the whole format with JVMS 4.8's checks;
  and jdk26u's `java.lang.classfile`, in the world since F26, 2026-11-08), and it **runs** them: the loader, verifier and
  interpreter of JD3 (`arbace/lang/Bytecode*.ae`, 4,033 lines, 2026-11-22) define classes from bytes into the Java forms
  interpreter's world and pass every program, verifier case and 900 mutants of `bin/bytecode-check` as HotSpot judges them. What is
  missing is the crop's frame: forms of the format that print back byte for byte, an AOT route, the corpora as records, a row.
- **alliin closes the loop the other way.** Its decompiler turns javac's class files back into Java that javac compiles to the
  same code: over nine JDK modules, **9,862 of 9,862 classes same code, 9,499 byte-identical** (96.32%; the 363 others are 307
  constant-pool orders, 55 `StackMapTable`s alone and one `NestMembers` order), and the decompiler and its recompiler reproduce
  their own 2,155 class files and 753 sources byte for byte. Its recompiler is javac from `/root/jdk26slim`, which descends from
  jdk26u at `baf63fbe4`, **the same commit Arbace's own platform is built from**: javac on Arbace is the same compiler. The
  decompiler is Apache-2.0 (Vineflower's, from JetBrains' Fernflower), 281 files, 119,477 lines, and needs `java.base` alone.
- **Recommended shape** (JVS1, JVS3): one crop `:jvm` ("JVM .class"), its own REAP row, **both routes**:
  - **read and print at the format's level**, repr/jvm's JVM forms, `:full` printed back byte for byte, the symbolic layer at
    same code (byte identity a reported sub-level);
  - **eval on the loader that exists**, the class files run by `arbace.lang.Bytecode`, judged by the tests' own verdicts;
  - **AOT through decompilation first**: alliin's decompiler vendored as Java forms (as javac is in `jdk/javac/`) and built as an
    Arbace program, its Java proved by javac on Arbace to compile to the same code, then repr/java, j2g and Go, as Java's compiled
    level; **b2j**, a lifter of bytecode to Java forms, for the classes the decompiler does not reproduce (Clojure's AOT output,
    Arbace's own frozen emitter's, hand-made bytecode).
- **alliin's role** (JVS4): vendored as Java forms, not ported to `.ae` (95,000 lines of decompiler, months) and not reference-only
  (its fixpoint is the asset). Its scripts and measures are reproduced as Arbace's checks, not copied. On the JDK it stays the oracle
  tier's: the vendored decompiler's output on Arbace byte for byte alliin's on the JVM.
- **The corpora state their verdicts or are judged by equality** (§9): the own platform's 27,734 class files (read, print, the
  decompiler's same code), javac on Arbace's corpora (`bin/javac-vendor classes`), the class files of Java's conformance check
  (3,325 jtreg tests and JLS programs run with jtreg's status or reviewed golden files: `test/java/verdicts.edn`), the frozen v4
  jar's 5,781 classes (Arbace's own Clojure compiler and Java forms emitter of 2026-10, pinned), `bin/bytecode-check`'s programs and
  mutants. Later: jdk26u's 374 `.jasm`/`.jcod` files and the jtreg tests that build classes from them (skipped by `bin/java-check`
  today), Clojure's AOT output. **No host JDK at check time**: javac on Arbace, the vendored decompiler and the loader are all
  Arbace's.
- **What the crop proves** (§1.2): Arbace reads, writes, runs and compiles the JVM's binary format exactly and with no JVM; with
  javac on Arbace and the decompiler on Arbace, Java and class files are closed under both directions on Arbace, each judging the
  other, which is alliin's fixpoint moved onto Arbace. It does not prove HotSpot's unspecified behaviour (§9.3).
- **Plan: JV0-JV9, about 35 to 65 working days** to a full row (§15); read and print alone (JV0-JV3) about 11-19 of them, light,
  no key moved, no heavy lock. Optional: the `.jasm`/`.jcod` assembler (JV10, 4-8), Clojure's AOT output to `.clj` (JV11, 6-12),
  one class-file reader for the tools (JV12, 2-4), the oracle tier's records (JV13, 1-2). arm64's calibration (40-66 days estimated,
  AR1-AR10 built in two calendar days by parallel agents) applies to the light half; the decompiler's program build and the
  loader's fixes are heavy and key-moving, and pace the rest (§12.2).
- **When**: after the goal and the Ghidra demo, as the user ordered (JVS20 (a)); JV0-JV3 is the cheap first step when the user wants
  it. The crop enters `cells.edn` and `crops.edn` only at JV9, scored apart before (JVS2 (a), MLS2 (a)'s and RVS2 (a)'s precedent).

## 1. The four cells and what the crop proves

### 1.1 The cells

The rule of the other crops: the subject is the language's text (here a binary), any producer's; the reference is what the format's
specification and the tests state, and where they state nothing, an equality Arbace can check on its own.

| cell | in Arbace (proposed) | corpus | own verdict | oracle tier (by hand, records) |
|---|---|---|---|---|
| **read** | repr/jvm `read`: class file to JVM forms, `:full` and symbolic; JVMS 4.8's format checks with HotSpot's message texts | every class file of §9 | the forms read again from their print equal; the symbolic forms assembled again give the same code; a malformed file refused with its stated reason; the forms equal to `java.lang.classfile`'s model of the file on Arbace (N-version) | `javap -v` and HotSpot's `ClassFormatError` on the same files |
| **eval** | the class files defined by `arbace.lang.Bytecode` into the Java forms world, verified and interpreted; `main` run | java-check's class files, bytecode-check's programs, the frozen jar's namespaces | jtreg's status, the reviewed golden files, the programs' stated outputs; the decompiled sources' interp run equal (a differential) | HotSpot's runs of the same class files |
| **AOT** | class files to Java forms (the decompiler, its output proved same code by javac on Arbace; else b2j), j2g, Go, run | the eval cases | the same verdicts as eval | HotSpot's runs |
| **print** | repr/jvm `print`: JVM forms to a class file | every read corpus | `:full`: byte for byte the original; symbolic: same code (byte identity reported beside) | none needed |

The source level, **class to Java to class** (the decompiler and javac on Arbace), is the AOT pipeline's first step and is reported
beside read as a sub-level (JVS7), as Java's print cell reports its class-file sub-level (JCV11 (b)): a class whose decompiled Java
javac on Arbace compiles to the same code.

### 1.2 What it proves, and what it does not

- **Exactness of the format.** Every class file of the corpora read into forms and printed back byte for byte, from javac (the own
  platform, the tests), from Clojure's and Arbace's own frozen compilers, from hand-made bytecode (the mutants, later the `.jasm`
  tests). That is the claim the asm crops make of their encodings.
- **Execution without a JVM.** The loader already defines, links, verifies (JVMS 4.10: type checking and inference) and interprets
  class files; the crop puts it in front of corpora that state their verdicts, and adds the compiled route.
- **The pair closed on Arbace.** javac on Arbace writes class files from Java; the decompiler on Arbace writes Java from class files;
  javac on Arbace compiling the decompiler's output to the same code is a judge neither half can fool alone. alliin proved it on the
  JVM over nine modules. The crop proves it on Arbace, and over the own platform's 68.
- **Not proved**: HotSpot's behaviour where the JVMS leaves it open or where tests read it (JIT, class unloading, identity hash
  codes, timing, `-Xlog` texts); class files from producers that are in no corpus (ECJ, Kotlin, Scala, obfuscators); the
  decompiler's readability (only its recompilation is judged); speed parity with HotSpot.

## 2. The class file, precisely

- **Versions.** Major 45 (JDK 1.0.2) to 70 (Java 26: `ClassFile.JAVA_26_VERSION = 70`, jdk26u's `ClassFile.java:1039`); minor
  65535 for preview features. The loader accepts up to 70 (`UnsupportedClassVersionError` beyond); repr/jvm reads and prints every
  version (JVMS 4.1).
- **The constant pool**: 17 tags (Utf8 in modified UTF-8, Integer, Float, Long, Double, Class, String, Fieldref, Methodref,
  InterfaceMethodref, NameAndType, MethodHandle, MethodType, Dynamic, InvokeDynamic, Module, Package), the 8-byte entries taking two
  indices. Its **order is the producer's** and nothing in the format fixes it: it is the main cause of byte differences between two
  compilations of equal code (alliin's 307 of 363, §4.3).
- **Attributes**: jdk26u's `java.lang.classfile.Attributes` knows 36 (JVMS's 30 and the JDK's own: `CharacterRangeTable`,
  `CompilationID`, `ModuleHashes`, `ModuleResolution`, `ModuleTarget`, `SourceID`); an unknown attribute is skipped by a JVM and must
  be kept as bytes by a printer. Their order is the producer's.
- **Code**: 202 opcodes (JVMS 6.5), `wide`, padded `tableswitch`/`lookupswitch`, `jsr`/`ret` before version 51, the exception table,
  `StackMapTable` (version 50 on; JVMS 4.7.4, compressed frames whose choice, same frame or full frame, is the producer's: alliin's
  55 differing classes are this alone), `LineNumberTable`, `LocalVariableTable` and `LocalVariableTypeTable`.
- **What reaches the class file and what does not** (alliin's doc/DIALECT.md, "The ambiguity inventory", 29 probes): 19 pairs of
  source forms leave no trace (`while` against `for (;;)`, a redundant block, `final` on a local, ...), one only in a `-g` build, 9
  change the code. So decompiled Java is one representative of a class of sources, and **the class file, not the source, is the
  ground truth** (alliin's rule, and the crop's).
- **Debug information**: javac with no flag is `-g:source,lines`; the JDK build compiles with `-g` (the own platform: probe P1 found
  `LineNumberTable` and `LocalVariableTable` in 298 of java.lang's 313 classes, `StackMapTable` in 178); `bin/javac-vendor classes`
  and the round trip's classes level use `-g:none`. alliin's byte-identity corpus is `-g:vars` (`rtg.jar`) and `-g:none` (`rt.jar`)
  because line numbers of a decompiled file cannot be the original's (probe P2: 7 of 7 classes same code, 0 of 7 byte-identical
  from the `-g` platform).

## 3. What Arbace already has

| piece | where | what it gives the crop |
|---|---|---|
| javac on Arbace | `jdk/javac/`, the tool `arbace-javac` (`bin/arbace-go --build-java`), `bin/javac-vendor classes` | class files byte for byte the JDK's javac's (baseline, samples, `jdk`, java.base); the own platform, 68 modules, 27,734 class files (226 MB), pinned by content; the recompiler of the decompiler's output |
| the loader | `arbace/lang/BytecodeFile.ae` (721 lines: the 17 tags, members, attributes, JVMS 4.8's checks with HotSpot's `ClassFormatError` texts), `Bytecode.ae` (727: define, layout, vtable, reflection data), `BytecodeCode.ae` (1,533: every instruction, resolution, the bootstraps of lambdas, string concatenation, records and switches), `BytecodeVerifier.ae` (1,052: type checking and inference, jsr/ret) | eval, nearly whole; doc/classes/BYTECODE-SURVEY.md §7 lists what it does not do (MethodHandle calls beyond its bootstraps, a world method the closed world left out) |
| `bin/bytecode-check` | `test/bytecode/` | 4 programs (records, sealed types, pattern switches, lambdas, inner classes, a version 49 class, jsr/ret), the verifier rows, 900 mutants, against HotSpot's verdicts recorded by `--record-jdk`; **not a gate step**, and its class files are not committed (`.gitignore`'s `*.class`; `check.ae` reads `test/bytecode/classes`) |
| `jrt.classfile` | `test/jrt/classfile.ae` (269) | the code's references (JN7), for `jrt.jrt-edge` and `jrt.java-surface` |
| `arbace.repr.java.classfile` | 469 lines | the declarations and signatures (JN9a), for the native attribution |
| `java.lang.classfile` | `jdk/forms/java/lang/classfile/` and `jdk/internal/classfile/` (242 forms; 260 sources, 58,652 lines; F26) | jdk26u's own reader and writer, with its verifier, on Arbace: a second implementation to compare with (JVS6); its JUnit suite `test/jdk/jdk/classfile` (57 entries, `CorpusTest` round-tripping the platform's classes) is in no corpus |
| the frozen back end | `arbace-for-java-26-v4`: `arbace/classes/emit.clj` (2,176 lines, Java forms to bytecode with ASM) and ASM as Java forms (44 files, 14,708 lines); the frozen v4 jar | prior art for a writer (history only: ASM left main at S4, LICENSE.md); the jar is a corpus of two non-javac producers (§9) |
| Java's conformance check | `bin/java-check`, levels `classes` (javac on Arbace's class files, javac's acceptance), `interp`, `compiled` | the eval corpus's tests and their verdicts (`test/java/verdicts.edn`: 3,122 `:status`, 182 `:golden`, 21 `:stdout`) |
| java-project | `bin/java-project`, doc/go/BUILD.md ("A user's program") | a program's binary jars are class path only (`:artifacts`, declarations; A8b's "outside" declarations); the AOT route would let a binary-only jar be built (§14) |

Three readers grew for three needs; the crop's reader can become the one they share (JV12, optional; JVS17).

## 4. alliin

### 4.1 What it is

`/root/alliin` (github `arbace/alliin`, the user's project) at `6b82f937` builds three named modules the way the JDK builds its own
(exploded modules, a jlink image, no jar), each needing `java.base` alone:

- `alliin.decompiler`: 281 `.java`, 119,477 lines, a reduced Vineflower derivative (Vineflower descends from Quiltflower and JetBrains'
  Fernflower). `decompiler/modules/decompiler` is the core (control-flow structuring, expressions, statements, variables, about
  34,000 lines in its top directory alone, **approximate**); `decompiler/main/cloiure` (23,949 lines) emits `.clj` for Clojure's AOT
  output; `decompiler/struct` reads the class file. Entry `decompiler.main.decompiler.ConsoleDecompiler`; launcher `bin/javad`.
- `alliin.recompiler`: javac (`jdk.compiler` with `java.compiler`), packages renamed `recompiler.*`, 472 files, copied from
  `/root/jdk26slim` on 2026-08-31. `jdk26slim`'s history contains jdk26u's `baf63fbe4`, the commit Arbace's platform is built from.
  `equiv.sh`: the same compiler as javac, 12,829 of 12,829 class files identical.
- `alliin.cloiure`: Clojure 1.13.0 renamed Cloiure (EPL), with its ASM.

The project's pitch (doc/DIALECT.md, 2026-08-31): a decompiler whose output is a dialect "with Clojure's EDN and s-expressions as
the model", where round-trip equality is correctness because the dialect has one form per bytecode shape. Arbace's Java forms are
such a representation already; the crop is where the two meet.

### 4.2 What it proves, and how

- **The self-decompilation fixpoint** (`test/iterate.sh`): a round decompiles the exploded modules and compiles the result with the
  previous round's recompiler, comparing class files and sources byte for byte: `total=2155 differing_class=0 differing_java=0`
  (the decompiler's 445 classes and 281 sources, the recompiler's 1,710 and 472); `alliin.cloiure`'s Java half 812 classes and 183
  sources, 0 differing; its Clojure half 2,718 AOT classes, 0 differing (the 45 `.clj` differ only in comments and headers). **The
  sources under `src/` are the decompiler's own output.**
- **The JDK corpus** (`test/roundtrip.sh`, `test/sweep.sh`): nine modules (java.base, java.compiler, jdk.compiler,
  jdk.internal.opt, jdk.jartool, jdk.jdeps, jdk.jlink, jdk.unsupported, jdk.zipfs), 9,862 classes from 4,194 sources, built from
  `src.zip` twice, `-g:none` (`rt.jar`) and `-g:vars` (`rtg.jar`): both decompile and recompile with 0 errors; **same code 9,862 of
  9,862** (`javap -p -c -constants`, pool indices normalised); **byte-identical 9,499 of 9,862 (96.32%)**.
- **Clojure** (`cljround.sh`, `cljsubst.sh`, `behave.sh`): 117 of 117 classes instruction- and byte-identical; 45 of 45 namespaces
  where one emitted `.clj` stands in for its original; 626 calls and 1,518 var shapes over the 45 namespaces with no difference.
- **What its measures cannot see**, written down by alliin itself (CLAUDE.md, "The three numbers"): a file that does not compile
  leaves the comparison (a fix can raise `differing`); a class already differing absorbs a regression; a wrong change can pass `cmp`
  and both sweeps while inventing a construct the source never had (doc/DIALECT.md). The crop inherits these and answers them with
  per-class records (a class that leaves the comparison is a non-pass, not an absence).

### 4.3 Its limits for Arbace

- **javac's shapes.** The rules are tuned to javac's register allocator and code shapes (e.g. `hoistOverSlotOrder`: "javac's
  register allocator is a bump allocator"). Probe P4: Arbace's frozen Java forms emitter's `Keyword.intern` decompiles to a
  `while (...) { ...; break; }` where the source had an `if`: correct, but not the source, and not reproducible by javac. b2j
  exists for such classes (§8.2).
- **Clojure's names.** The Cloiure emitter canonicalises `clojure` and `cloiure` prefixes (`CloiureNames.canon`); Arbace's `arbace`
  prefix is unknown to it. Probe P3: the frozen jar's `arbace.string` came out as a `string__init.java` and a `string.clj` of raw
  `arbace.core$re_matcher/invokeStatic` calls. Teaching it a third prefix is JV11's.
- **Debug lines.** With `-g` (the own platform), byte identity is out of reach by construction (§2); same code is the measure, and a
  `-g:vars` build of the platform would be needed for byte identity (JVS12).
- **Its harness** is Python, shell and javap on a JDK: none of it runs on Arbace. The crop's checks are Arbace's own, measuring the
  same things.

### 4.4 Licences

- `alliin.decompiler`: Apache-2.0 (alliin's `LICENSE`, first half), with the attribution its second half keeps because the sources,
  being decompiler output, carry no per-file notice: "Copyright 2000-2021 JetBrains s.r.o.", "Copyright the Vineflower
  contributors" (Apache-2.0 section 4(c)); the 181 files' original notices are in alliin's history at `8a6f8da`. Arbace's LICENSE.md
  already holds the Apache License 2.0's text (in "Murmur3 (Guava)"); vendoring adds a section naming the decompiler's files and that
  attribution, and the origin goes to the journal and doc/ARBACE.md (CLAUDE.md's rule). **Compatible.**
- `alliin.recompiler`: javac, GPLv2 with the Classpath Exception: not needed (javac on Arbace is the same compiler, already vendored).
- `alliin.cloiure`: Clojure's EPL 1.0, ASM's BSD-3, Guava's Apache-2.0: not needed.
- Other prior art, **reference only** unless decided: Vineflower and Fernflower upstream (Apache-2.0); CFR (MIT, **to verify**) and
  Procyon (Apache-2.0, **to verify**), decompilers; Krakatau (GPLv3, **to verify**: an assembler and disassembler whose stated aim is
  an exact round trip); OpenJDK's asmtools (`jasm`, `jcod`; GPLv2, **to verify** whether with the Classpath Exception: its formats
  read from jdk26u's test files and its documentation, its code not read, JVS10); Jasmin (**to verify**); javap (jdk26u's
  `jdk.jdeps`, GPLv2+CE, already under LICENSE.md's jdk26u section, not in javac's world).

### 4.5 The probes (Appendix A for the commands)

| probe | what | result |
|---|---|---|
| P1 | decompile `java/util/ArrayList*.class` (7 classes) of the own platform, with and without `-g` | 11.5 s, 471 MB; 1,438 lines of Java; with `-g` the parameters' names (`initialCapacity`) from the `LocalVariableTable` |
| P2 | recompile P1's `ArrayList.java` by jdk26u's javac with the JDK build's options (`--patch-module java.base`, `-g -XDstringConcat=inline ...`), compare | **7 of 7 same code** (javap, `#n` removed: 0 lines differ); **0 of 7 byte-identical** (sizes within 23 bytes; the expected cause, line numbers, not isolated) |
| P3 | decompile the frozen jar's `arbace/string*` (Clojure AOT by Arbace's frozen compiler, 28 classes) | `string__init.java` (236 lines) and `string.clj` (376 lines) with the `arbace` prefix unrecognised: raw static calls, blank runs |
| P4 | decompile the frozen jar's `arbace/lang/Keyword.class` and `Symbol.class` (Arbace's frozen Java forms emitter, SourceFile `.clj`, major 70) | Java that compiles in shape, with a `while ... break` for an `if` (§4.3) |

## 5. The routes weighed

Three routes, and alliin's place in each.

- **(A) The format's level.** JVM forms mirror JVMS 4's structures: read and print exact, eval by an interpreter over the forms or
  bytes, AOT by lifting bytecode to Java forms (b2j). Every producer's class files, nothing guessed, nothing javac-specific. The cost:
  b2j's Java forms are control flow made explicit, not idiomatic Java; Go from them is correct but large. alliin: a reference only.
- **(B) Decompilation.** Class files to Java (the decompiler), Java to Java forms (repr/java on javac's tool), then everything the
  Java crop has: the forms interpreter (eval), j2g (AOT), and javac on Arbace as the judge. The crop's read would be "class to Java
  forms" and its print "Java forms to class by javac". The cost: print is never byte for byte for every class (alliin's best is
  96.32% at `-g:vars`, 0% at `-g`), only javac's shapes reproduce, and the format itself (unknown attributes, pool, frames) has no
  forms at all. alliin: the route's engine, vendored or ported.
- **(C) Both.** (A) for read and print (the format exactly) and for eval (the loader exists); (B) as the AOT route for javac's class
  files and as the source level that proves the decompiler; (A)'s b2j for what (B) does not reproduce. alliin: vendored as Java
  forms, its fixpoint reproduced on Arbace.

| | (A) format | (B) decompilation | (C) both |
|---|---|---|---|
| read and print byte for byte | yes, every producer | no (javac's subset, same code at best) | yes |
| eval | the loader (exists) | the forms interpreter over decompiled Java | the loader; the decompiled run a differential |
| AOT | b2j (new, universal) | decompiler, repr/java, j2g (vendoring) | decompiler first, b2j for the rest |
| non-javac producers (Clojure, Arbace's frozen emitter, mutants, `.jasm`) | yes | poorly (P3, P4) | yes |
| idiomatic Java and readable Go | no | yes | yes where javac made the class |
| javac on Arbace as a judge | no | yes | yes |
| the user's "alliin has its reverse" | unused | central | central |
| new code, approximate | reader/writer 3-5k lines `.ae`, b2j 3-6k | the decompiler's 281 files as forms (vendored), the glue | both |

*Recommended: (C)* (JVS3). (A) alone wastes the asset the user pointed at and leaves the AOT route's Go unreadable for every class;
(B) alone cannot meet a print cell, the asm crops' and every crop's standard, and is blind to the format.

alliin's role inside (C), the options (JVS4):

- **vendored as Java forms**: its 281 sources read by repr/java (on javac's tool) into Java forms under a crop path (`jvm/alliin/`),
  pinned to `6b82f937`, built as an Arbace program by `bin/arbace-go --build-program` (its `:main-class` ConsoleDecompiler), as javac
  is vendored in `jdk/javac/` and built as a tool. Cheap (a conversion, a build, glue), exact (its fixpoint is its behaviour), and
  independent (it runs on Arbace). *Recommended.*
- **ported to `.ae`**: 95,000 lines of structuring heuristics rewritten in Arbace's Clojure: months, and the port would have to
  re-earn the fixpoint.
- **reference only**: a decompiler of Arbace's own, clean-room. The same months, without the fixpoint.
- **run on the host JDK**: the decompiler on HotSpot as a live helper at check time: independence 0 for the stage, the pattern
  every crop has left. Only as the oracle tier's cross-check (JV13).

## 6. Read and print

### 6.1 The forms (to settle in a spec, `doc/jvm/SPEC.md`, at JV0)

Two layers, as the asm crops' `:full` and canonical forms:

- **`:full`**: a class file as data, in JVMS 4's names and order: `(jvm/class {:magic ... :minor 0 :major 70} (jvm/pool [1
  (jvm/utf8 "java/lang/Object")] [2 (jvm/class-ref 1)] ...) {:flags #{:public :super} :this 7 :super 2 :interfaces [...]} (jvm/fields
  ...) (jvm/methods (jvm/method {:flags ... :name 12 :desc 13} (jvm/code {:max-stack 2 :max-locals 1} [0 (aload_0)] [1 (invokespecial
  9)] ... (jvm/exceptions ...) (jvm/attributes ...)))) (jvm/attributes ...))`, pool indices as numbers, offsets as numbers, every
  attribute in its order, an unknown attribute as its bytes, `StackMapTable` as its frames with their kinds, the switches' padding
  implied by offsets, `wide` explicit. Printing it gives the bytes: **byte for byte by construction**, and the check is that it does.
- **Symbolic**: the pool implied (references as `[:method "java/lang/Object" "<init>" "()V"]`), labels for offsets, frames as
  locals and stack types, debug attributes as data on the instructions they describe. Printing it chooses the pool order, the frame
  kinds and the branch widths; the producer's choices are kept as optional data (`^{:pool-order ...}`), so a print from the symbolic
  layer is same code always and byte for byte when the data is kept or javac's order is emulated (JVS7).

The forms read with the Clojure reader (CLAUDE.md), print through repr's `.ae` layout, and name instructions by JVMS 6.5's
mnemonics. `java.lang.classfile`'s element model (`ClassModel`, `CodeElement`) and asmtools' JASM (symbolic) and JCOD (structural)
are the prior art for the two layers' boundaries (JVS5).

### 6.2 The reader and writer

New `.ae` namespaces `arbace.repr.jvm` (`read`, `print`, `symbolic`, `assemble`), on stage 0, in `arbace_crop_paths` (no key
moves, JVS15). Their size, **approximate**: 1,500-2,500 lines for both layers (the existing readers are 269-721 lines each; the
writer is the reader's mirror; the symbolic assembler's branch and frame choices are the hard part). `BytecodeFile.ae`'s format
checks and HotSpot's texts are shared as data, not duplicated.

### 6.3 The judges

- read: the `:full` forms printed and read again equal; the symbolic forms assembled and read again same code; the forms equal to
  `java.lang.classfile`'s model of the same bytes (its `ClassModel` walked on Arbace into the same data: an N-version check, both
  Arbace-hosted); a malformed file refused with its stated reason (bytecode-check's mutants: HotSpot's recorded verdicts, the judge's
  0.5 until JVMS-derived mutants with stated violations replace them, JVS13).
- print: `:full`'s bytes equal to the file's, every file; the symbolic print same code, its byte identity a reported sub-level.
- The source sub-level (JVS7): the decompiler's Java compiled by javac on Arbace with the class's recorded options, same code as
  the original; byte-identical where the corpus has no line numbers.

## 7. eval

### 7.1 The engine (JVS8)

**The loader as it is**: a test's class files defined by `Bytecode.define` through a class loader of the test's own (jrt's
`defineClass`; `java.*` refused, as the JVM refuses it), its `main` run by reflection, its output and status taken as
`bin/java-check`'s run takes them. What the loader does not do is its survey's §7: `MethodHandle` calls beyond the bootstraps it
knows, a world method a compiled program's reachability left out, JIT, unloading, redefinition. Those cases are classed
(`:method-handles`, `:closed-world`), not failed.

A fix to the loader is a change to `arbace/lang`, embedded in every executable: it moves `gate_key` and the runtime key (two
Go-hosted builds, about 99 minutes at the last essential gate, and the next re-seed). JVS8 (a) batches them; (b) would keep the crop's
eval in a light driver of its own (as x86i is) at the cost of a second interpreter.

### 7.2 The differential

The same tests run three ways inside Arbace: their Java forms interpreted (Java's `interp`), their class files interpreted (this
cell), their decompiled Java's forms interpreted. All three are judged by the same own verdicts; disagreements are a check of their
own (the "three ways" report), with no new reference.

### 7.3 Breadth, in order

bytecode-check's programs (4) and verifier cases; the essential subset of java-check's tests (428) by their class files; all 3,325;
the frozen jar's namespaces (their `__init` classes loaded and their tests run: the frozen `arbace.test` suite, **to verify** what
of it runs without the frozen runtime's JVM-only parts); later the `.jasm` tests (JV10) and upstream Clojure (JV11).

## 8. AOT

### 8.1 Through the decompiler

class files → `javad` on Arbace → `.java` → javac on Arbace (the source level's check: same code, else the class goes to b2j) →
repr/java (the read on javac's tool) → Java forms → j2g with the program's other forms → Go → `go build` → run. This is
`bin/java-check`'s compiled level fed by decompiled sources instead of the tests' own, and `bin/arbace-go --build-program` taking a
directory of class files or a jar (JVS9). A class proved same code is as trustworthy as its class file: from there the pipeline is
the Java crop's, already judged.

### 8.2 b2j, the lifter

For a class the decompiler does not reproduce: each method's bytecode lifted to Java forms that state its control flow explicitly,
with no structuring heuristics:

- the method body a loop over a `switch` on a block number (basic blocks from the branch targets and handlers), each case the
  block's instructions as Java forms statements over typed locals;
- the operand stack and the locals as typed variables per slot and type, the types from the verifier's frames (`BytecodeVerifier`'s
  inference, or the `StackMapTable`);
- exceptions by a `try` around the dispatch whose handler finds the exception table's entry for the block and continues there, else
  rethrows; monitors by the world's `monitorEnter`/`monitorExit`; `jsr`/`ret` as block numbers kept in a local;
- `invokedynamic` and dynamic constants by the bootstraps the loader knows (the same list), else a refusal classed.

Java forms can express all of it (Java has labelled loops, switches and `try`). j2g's Go is a `for`/`switch` per method; Go's own
`goto` would be tighter but needs a j2g form of its own (JVS9 (c), later). Size, **approximate**: 3,000-6,000 lines `.ae`, the type
inference reused. Judged as §8.1, on the frozen jar's classes, the mutants that verify, and every class of the corpora as a second
route (b2j's run equal to the decompiler route's: another differential).

## 9. The corpora and the judges

### 9.1 The corpora

| corpus | count | producer | pin | cells | verdict |
|---|---:|---|---|---|---|
| the own platform, 68 modules | 27,734 class files (java.base 7,434, java.desktop 5,367, java.xml 2,210, jdk.compiler 1,609) | javac on Arbace, `-g` | `jdk/javac/platform.sha256` (`# kind: own`), built on a miss by `javac-tool` | read, print, the source level | equality (print), same code (source) |
| the platform at `-g:vars` (JVS12 (b)) | the same | javac on Arbace | by key | the source level's byte identity | equality |
| javac on Arbace's corpora | baseline 812 classes, java.base's closure 2,224 (JF3), samples, `jdk` | javac on Arbace, `-g:none` | by key (`bin/javac-vendor classes`) | read, print, source | equality |
| java-check's class files | 3,325 tests (the count of class files to measure at JV0) | javac on Arbace (the `classes` level) | `test/java/sources.edn`'s source sets, jdk26u in place | all four | jtreg's status, golden files, `:stdout` (21 tests, the JDK's record: 0.5) |
| the frozen v4 jar | 5,781 class files: `arbace/classes` 1,461, `arbace/lang` 774, `arbace/spec` 484, `arbace/core` 225, ... (65 `__init`) | Arbace's frozen Clojure compiler (with ASM) and its Java forms emitter (`emit.clj`), 2026-10 | `test/oracle/frozen-jar.sha256` | read, print, eval, AOT (b2j) | equality; its namespaces' own tests (to verify) |
| bytecode-check | 4 programs, the verifier rows, 900 mutants | javac, jdk26u's verifier tests' bytes, GenJsr | **none: not committed** (JVS12) | read (format), eval | stated outputs; HotSpot's recorded verdicts (0.5) |
| jdk26u's `.jasm`/`.jcod` (JV10) | 204 `.jasm`, 170 `.jcod` (135 `.jasm` in hotspot/jtreg/runtime); the jtreg tests that `@compile` them, skipped by `bin/java-check` today (37 at the hotspot run corpora, 8 at diagnostics; 72 with other causes at the run levels) | hand-written | jdk26u's pin, read in place | read, eval | jtreg's status |
| Clojure's AOT output (JV11) | 3,362 AOT classes beside 807 javac-built (a local `clojure.jar`, Build-Jdk-Spec 25, unpinned) | Clojure's compiler | a release jar by SHA-256 (a fetch, the user's go-ahead) | read, print, eval, AOT | behaviour (alliin's `behave.sh` measure on Arbace) |

Every corpus but the last two is on the host and pinned or made by Arbace. **No `.class` file is committed anywhere in the tree**
(`.gitignore`'s first two lines are `*.jar` and `*.class`): the crop's records name files by corpus and path, its small fixtures go in
as forms or as a pinned pack (`test/jvm/packs/*.tar.xz`, LLS27 (a)'s precedent), or are rebuilt from committed sources by javac on
Arbace (JVS12).

### 9.2 What the judges prove

- **Equality** (print, read's re-reads): the bytes; nothing to interpret.
- **Same code by recompilation**: javac on Arbace, Arbace's own, at the platform's pin, judges the decompiler. The equality is of
  JVM forms with the debug attributes set aside, Arbace's own comparison (no javap).
- **The tests' own verdicts** (eval, AOT): jtreg's status (no uncaught exception, exit 0) and the reviewed golden files, the Java
  crop's judge (JCV1, JCV2, JCS361 (a)), the same records.
- **N-version agreements**: repr/jvm against `java.lang.classfile` (read), the loader against the Java forms interpreter and the
  decompiled run (eval), the decompiler route against b2j (AOT).

### 9.3 What no judge here proves

HotSpot's behaviour where unspecified; the verifier's verdicts where only HotSpot's record states them (the mutants, until JVS13's
own); the decompiler's Java as a human would write it; class files from producers outside §9.1.

## 10. Independence and the oracle tier

Stage by stage, as `test/crops/independence.edn` would state it at JV9:

| stage | tool | host toolchain at check time | records of one consumed | score |
|---|---|---|---|---|
| read | repr/jvm on stage 0 | none | the inputs: javac on Arbace's (own), the frozen jar (pinned, exempt), jdk26u's `.jasm` text (pinned) | 1 |
| eval | the loader on the gate's executable | none | none | 1 |
| AOT | `javad` (vendored, on Arbace), javac on Arbace, repr/java, j2g, TamaGo's go | none | none | 1 |
| print | repr/jvm | none | none | 1 |
| judge | the tests' own verdicts, equality, same code by javac on Arbace | none | the 21 `:stdout` tests' JDK record and bytecode-check's HotSpot verdicts (0.5 each, case-weighted) until moved | about 0.999, then 1 |

The JDK (`:jdk`) runs nowhere at check time: not javac (javac on Arbace), not javap (repr/jvm's comparison), not the decompiler's JVM
(the vendored build), not HotSpot (the loader). The oracle tier (`:phase :oracle`, by hand at a tag, JV13): alliin on jdk26u's JVM
decompiling the same classes (its output byte for byte the vendored decompiler's), HotSpot running the eval cases and verifying the
mutants (`bin/bytecode-check --record-jdk`'s role), `javap -v` against repr/jvm's symbolic print.

## 11. Relations to the rest of Arbace

- **repr/java.** The AOT route's reader of the decompiled Java (on javac's tool, the native front end or javac's trees). The
  decompiler's 281 sources are themselves read by repr/java when vendored, as javac's are (`bin/javac-vendor convert`), with their
  provenance file. `arbace.repr.java.classfile` (the declarations reader) is one of the readers JV12 could rebase on repr/jvm; it is
  repr/java's, embedded in javac's tool, so that move is a javac-key change, optional.
- **javac on Arbace.** The producer of most of the corpora and the judge of the source level. Nothing of javac changes. Its
  `-g:vars` build of the platform (JVS12 (b)) is one more `bin/javac-vendor` mode over the own platform's sources, cached by key.
- **jrt.classfile.** The code-references reader of `jrt.jrt-edge` (tools' host). Unchanged; JV12 may make it a view over repr/jvm.
  Since 2026-11-30 j2g's edge and javac's are answered from the platform's class files without the JVM (`test/j2g/edge_own.ae`,
  "As built: the own recorder"): the crop's reader would serve that recorder too.
- **j2g.** The AOT route's translator, unchanged for the decompiler route: decompiled Java is ordinary Java forms. b2j's forms are
  ordinary too, but larger methods than javac's Java gives (one `switch` per method): j2g's and Go's limits on method size are
  JV8's to measure. A Go `goto` form (JVS9 (c)) would be a j2g change (`gate_key`).
- **The loader** (`arbace.lang.Bytecode*`). The eval engine. Its gaps found by the corpora are fixed in batches (JVS8), each a
  runtime-key change.
- **`java.lang.classfile`.** In the world since F26; the read cell's second implementation, and with its JUnit suite (not in any
  corpus) a candidate for the Java crop's conformance, not this crop's.
- **The Java crop.** Disjoint cells over overlapping cases: Java's cells take Java text; this crop's take class files, many of them
  javac on Arbace's output of the same tests. The scores do not double-count: each crop's cells count their own pipeline's passes.
- **java-project and the Ghidra demo.** Binary-only jars on a program's class path are declarations today (A8b, A11). With the AOT
  route, `--build-program` could build a jar with no sources jar (§14), Ghidra's dependencies among the candidates; not before the
  Ghidra demo needs it (the user's order).
- **The jdk26u-optional survey** (written today beside this one). The crop adds no use of the jdk26u checkout at check time but the
  `.jasm` files read in place (JV10, as `bin/java-check` reads the jtreg tests), and the own platform's sources, already a pinned
  input.

## 12. Layout, keys, row, gate and budget

### 12.1 Layout

- `arbace/repr/jvm{.ae,/}`: repr/jvm; `arbace/jvm/`: b2j and the eval driver's namespaces.
- `jvm/alliin/`: the decompiler's Java forms, with `jvm/alliin/provenance.edn` (alliin's commit, repr/java's reader hash, the tool);
  `jvm/programs/javad/program.edn` (its `:main-class`).
- `bin/repr-jvm`, `bin/jvmi` (eval: `run`, `check`), `bin/javad` (the decompiler: `decompile`, `roundtrip`, `vendor convert|verify`),
  `bin/b2j`; `test/jvm/` (corpora, records, divergence classes, controls); `doc/jvm/SPEC.md`; the gate fragment
  `test/gate/crops/jvm.edn`; Makefile targets.

### 12.2 Keys

Every new path in `arbace_crop_paths` (JVS15): no key moves for read, print, b2j or the vendored decompiler. What moves keys: the
loader's fixes (`arbace/lang`: `gate_key` and the runtime key, batched, JVS8) and a j2g change if b2j needs one (`gate_key`). The
decompiler's program build is cached by its program key, as every `--build-program` is; it is heavy (a whole-program j2g run and
print over the world: the peak **to measure**; the java-project sample `outside` with F26's world peaked at 46 GB in repr/go's print
before its fix), so it runs under the heavy lock, at night.

### 12.3 The row (at JV9; §13)

`test/reap/cells.edn`'s `:jvm` row: read (repr/jvm's read records over §9.1's corpora, reader `:jvm`), eval (`bin/jvmi check`'s
records), AOT (the compiled records), print (repr/jvm's print records); classes in `test/jvm/divergences{,-read,-aot,-print}.edn`;
`test/crops/crops.edn` and `independence.edn` entries; the controls (a case's bytes judged against another case's, a test's run
against another test's verdict).

### 12.4 Gate steps (`test/gate/crops/jvm.edn`)

- essential (crops tier, run when the crop's paths change): `jvm-essential`: repr/jvm's read and print of a fixed list (a few hundred
  classes across the producers), the loader on bytecode-check and a java-check subset, a decompiler round trip of a short list; with
  its controls; minutes, under 3 GiB.
- `--full`: `jvm-read` and `jvm-print` (the own platform, a part a module group), `jvm-source` (the decompiler's same code over the
  platform, rotated by GT8.4's rule), `jvmi-check`, `jvm-aot` (the decompiler route and b2j); `--weekly`: the whole source level and
  the decompiler's program build.
- `bin/bytecode-check` becomes a step (it is not one today).

### 12.5 The budget

Read and print of 27,734 classes on stage 0: **to measure** at JV1 (the asm crops' read of comparable byte volumes runs in minutes).
The decompiler on Arbace over the platform: alliin's JVM decompiles a module in tens of seconds (P1: 7 classes in 11.5 s, most of it
start-up), compiled Go **to measure**. javac on Arbace recompiling the platform's decompiled sources: like `platform-own`'s build.
JVS18 proposes half a crop's share.

## 13. The standing goal and when the crop enters the scores

The goal (100% completeness and independence on every crop) is measured over `crops.edn`. A new row with zero cells would lower
every mean the goal watches. So, as MLS2 (a) and RVS2 (a) propose: the crop is scored apart on its branch line
(`bin/crops-score --ref`) until JV9, and enters `cells.edn` and `crops.edn` in one commit, with its four cells checked and none
failing (JVS2). Before that, nothing of it touches the goal's numbers. And the user's order stands: the work starts after the goal
and the Ghidra demo (JVS20).

## 14. What the effort buys

1. **The JVM's format, owned.** Read, written, verified, run and compiled by Arbace with no JVM: the last JVM artefact Arbace consumes
   without a representation of its own.
2. **javac's inverse on Arbace.** The user's "javac ... alliin has its reverse": both directions on Arbace, each the other's judge, over
   the own platform's 68 modules where alliin measured 9.
3. **Binary jars as programs.** `--build-program` from a jar with no sources: a third-party library shipped as class files, built into
   the static Go executable (§11).
4. **Java's skipped tests.** The `.jasm`/`.jcod` tests (JV10) enter Java's conformance check, which skips them today.
5. **One reader.** The three partial class-file readers rebased on one (JV12).
6. **A forms dialect for decompiled Java.** alliin's DIALECT.md asks for "an AST-level formalism, with Clojure's EDN and s-expressions
   as the model"; Arbace's Java forms are one, and the crop is where alliin's decompiler output becomes them.

## 15. Plan (JV0-JV9)

Working days, as the other surveys give them. Each milestone ends with its check green and its records written. JV0-JV3 light (under
3 GiB, stage 0, no lock, no key moved); JV4 on the gate's executable; JV5-JV8 with heavy builds under the lock at night.

| milestone | content | exit criteria (measurable) | days |
|---|---|---|---:|
| **JV0** spec and corpora | `doc/jvm/SPEC.md` (the two layers); `test/jvm/corpora.edn` (§9.1, by pin and key); bytecode-check's class files made reproducible (JVS12); the counts measured | `bin/repr-jvm corpus list` lists every corpus with its count; bytecode-check's inputs rebuilt from committed sources equal to its expected | 1-2 |
| **JV1** `:full` read and print | repr/jvm's `:full` layer, every attribute, unknown ones as bytes | **every class file of the own platform, the javac corpora and the frozen jar printed byte for byte and read again equal** | 3-5 |
| **JV2** the symbolic layer | labels, symbolic references, frames as types; the assembler (pool, branch widths, frame kinds; javac's pool order emulated) | **every class symbolic-printed to the same code**; byte identity counted per producer; repr/jvm's forms equal to `java.lang.classfile`'s model on Arbace over the platform | 4-7 |
| **JV3** format checks | JVMS 4.8's checks with HotSpot's texts (`BytecodeFile.ae`'s, as data); JVMS-stated mutants generated beside bytecode-check's 900 | every mutant's verdict as stated (own) or as HotSpot's record (0.5, by class); the controls | 3-5 |
| **JV4** eval | `bin/jvmi` over the loader: bytecode-check, java-check's class files, the frozen jar's namespaces; the three-ways differential; the loader's gaps classed, fixes batched (JVS8) | **every eval case passes or is classed**; the three ways agree or their differences are classed | 4-8 |
| **JV5** the decompiler vendored | alliin's 281 sources read by repr/java into `jvm/alliin/` (provenance, LICENSE.md, doc/ARBACE.md, journal); built as an Arbace program | **its output on Arbace byte for byte alliin's on the JVM** over P1's classes and its own (oracle tier, once by hand); its self-decompilation fixpoint on Arbace: its class files (javac on Arbace) decompiled and recompiled identical | 4-7 |
| **JV6** the source level | the decompiler over the own platform; javac on Arbace recompiling module by module with the build's options; same code by repr/jvm; the `-g:vars` platform for byte identity (JVS12 (b)) | **alliin's nine modules: 9,862 of 9,862 same code**, byte identity at its 9,499 or better; the other 59 modules each passing or classed | 5-10 |
| **JV7** AOT by decompilation | `--build-program` from class files; the eval cases' decompiled forms through j2g | **every eval case's AOT run with eval's verdict**, or classed | 3-6 |
| **JV8** b2j | the lifter (§8.2) for the classes the decompiler route does not pass; the frozen jar's namespaces; b2j over every case as the second route | **every AOT case passes by one route or is classed**; b2j's runs equal to the decompiler route's where both run | 6-12 |
| **JV9** the row | `cells.edn`, `crops.edn`, `independence.edn`, classes, controls, the fragment spliced, Makefile, the budget measured, AGENDA | `bin/reap`: four cells checked, none failing; `bin/crops-score --crop jvm` 100/100/100 | 2-3 |
| *JV10* (optional) `.jasm` and `.jcod` | the two text formats read into JVM forms (clean-room, JVS10); java-check's `@compile` of them | the 374 files assembled; the skipped tests run in java-check by their verdicts | 4-8 |
| *JV11* (optional) Clojure's AOT to `.clj` | the Cloiure emitter taught the `arbace` prefix; `.clj` through repr/clojure into `.ae`; upstream's release jar pinned (a fetch) | the frozen jar's namespaces and upstream's 45 by behaviour (calls and var shapes, `behave.sh`'s measure on Arbace) | 6-12 |
| *JV12* (optional) one reader | `jrt.classfile` and `arbace.repr.java.classfile` as views over repr/jvm | their outputs unchanged (`jrt.jrt-edge`'s edge, the native attribution's facts) | 2-4 |
| *JV13* (optional) the oracle tier | alliin on the JDK, HotSpot's runs and verdicts, javap's text, recorded by hand | the records written; differences classed | 1-2 |

**Total JV0-JV9: about 35 to 65 working days**; read and print (JV0-JV3) about 11-19 of them, needing nothing heavy. With the
options, about 48 to 91. The least known: JV2 (the symbolic assembler's byte identity), JV4 (how far the loader's closed-world and
MethodHandle limits reach into the tests), JV6 (the 59 modules alliin never measured: java.desktop's 5,367 classes first), JV8
(b2j's Go size). arm64's calibration (40-66 days estimated, AR1-AR10 built in about two calendar days by parallel agents) applies to
JV0-JV3 and JV8's code; JV4-JV7 are paced by builds: a decompiler program build, two Go-hosted builds per batch of loader fixes,
javac's platform rebuild, each hours under the lock at night. Re-estimate at JV2's end. Sonnet for JV0, JV1's attribute tables, JV9;
Opus for JV2's assembler, JV4's loader fixes, JV6's classing, JV8.

## 16. Proposals (JVS1-JVS20)

Each with options, the recommended one named.

- **JVS1 The crop.** (a) its own crop `:jvm` ("JVM .class"), its own REAP row; (b) levels added to the Java row (its cells' corpora
  mixing two subjects: Java text and class files); (c) no row, repr/jvm a tool beside the Java crop. *Recommended: (a)*.
- **JVS2 When it enters `cells.edn` and `crops.edn`.** (a) at JV9, in one commit, scored apart on its branch line before (MLS2 (a),
  RVS2 (a)); (b) at JV1, eval and AOT 0 until JV9; (c) a `:status :building` outside the goal's mean. *Recommended: (a)*.
- **JVS3 The route.** (a) both (§5 (C)); (b) the format's level alone, alliin a reference; (c) decompilation alone, no byte-level
  forms. *Recommended: (a)*.
- **JVS4 alliin's role.** (a) vendored as Java forms at `6b82f937`, built as an Arbace program, Apache-2.0 with its JetBrains and
  Vineflower attribution in LICENSE.md, its measures reproduced as Arbace's checks; (b) ported to `.ae`; (c) a reference only, a
  decompiler of Arbace's own; (d) run on the host JDK at check time. *Recommended: (a)*; (d) only at the oracle tier.
- **JVS5 The forms.** (a) two layers in JVMS 4's names (`:full` exact, symbolic with labels and the pool implied), spec'd at JV0;
  (b) `java.lang.classfile`'s model as the forms; (c) asmtools' JASM and JCOD as the text. *Recommended: (a)*, with JASM and JCOD
  readable as inputs (JVS10).
- **JVS6 The reader's implementation.** (a) new `.ae` namespaces `arbace.repr.jvm` (crop paths, not embedded), `BytecodeFile`'s
  checks shared as data, `java.lang.classfile` on Arbace the cross-check; (b) `java.lang.classfile` as the reader and writer, forms
  derived from its model; (c) `BytecodeFile.ae` extended (embedded: every change moves the keys). *Recommended: (a)*.
- **JVS7 What print and the source level count.** (a) print's pass `:full` byte for byte; the symbolic print's same code required and
  its byte identity reported; the source level (decompiled, recompiled) reported beside read, not counted in a cell; (b) the source
  level counted in read; (c) print's pass the symbolic layer's byte identity. *Recommended: (a)*: the cells stay about the format;
  the decompiler is judged where it is used, in AOT.
- **JVS8 eval's engine.** (a) `arbace.lang.Bytecode` as it is, its gaps classed, its fixes batched into runtime-key windows; (b) a
  light interpreter of the crop's own, keys untouched, a second implementation to keep; (c) eval through decompilation into the forms
  interpreter only. *Recommended: (a)*, (c) as the differential.
- **JVS9 AOT's route.** (a) the decompiler first, b2j for the rest (§8); (b) b2j alone; (c) (a) and a Go `goto` form in j2g for
  b2j's bodies. *Recommended: (a)*; (c) if JV8 measures b2j's Go as too large.
- **JVS10 `.jasm` and `.jcod`.** (a) after the row (JV10), clean-room from jdk26u's 374 files and asmtools' documentation, its code
  not read until its licence is checked; (b) in the row; (c) never. *Recommended: (a)*.
- **JVS11 Clojure's AOT output.** (a) in the row as class files (read, print, eval, AOT by b2j), its `.clj` emission after (JV11),
  upstream's release jar fetched by pin with the user's go-ahead; (b) all of it in the row; (c) never. *Recommended: (a)*.
- **JVS12 The corpora's pins.** (a) the own platform by its pin, the javac corpora and java-check's class files by key, the frozen jar
  by its pin, bytecode-check's inputs rebuilt from committed sources by javac on Arbace (its two jdk26u verifier classes and GenJsr's
  as a pinned pack); no fetch; (b) (a) and a `-g:vars` build of the platform by javac on Arbace for the source level's byte identity;
  (c) (a) and third-party jars (Ghidra's dependencies). *Recommended: (b)*; (c) when java-project wants it.
- **JVS13 The format checks' judge.** (a) HotSpot's recorded verdicts kept at 0.5 (moved to the oracle tier), JVMS-stated mutants
  generated as own verdicts beside them, the recorded ones retired as the own cover them; (b) own only, bytecode-check's 900 dropped
  from the crop. *Recommended: (a)*.
- **JVS14 Names.** (a) crop `:jvm` ("JVM .class"), `repr/jvm` (`bin/repr-jvm`), `bin/jvmi`, `b2j`, `bin/javad` (alliin's launcher
  name); (b) `:class` and `repr/class`: `class` is a Java keyword, unusable as a package segment of c2j's packages; (c) `:bytecode`.
  *Recommended: (a)*.
- **JVS15 The keys.** (a) every new path in `arbace_crop_paths`, only the loader's fixes moving keys; (b) repr/jvm embedded for the
  REPL. *Recommended: (a)*.
- **JVS16 The decompiler's host.** (a) built as an Arbace program (`--build-program`, heavy, cached by key, at night); (b) its forms
  interpreted on stage 0 (light, slow: for short lists); (c) embedded in javac's tool (`--build-java`), one tool for both directions
  (moves the javac key). *Recommended: (a)*, (b) for the essential step's short list.
- **JVS17 One reader.** (a) after the row (JV12); (b) never; (c) at JV1. *Recommended: (a)*.
- **JVS18 The budget.** (a) half a crop's share; (b) a full share. *Recommended: (a)*.
- **JVS19 The oracle tier.** (a) alliin on the JDK, HotSpot and javap, by hand at a tag (JV13); (b) none. *Recommended: (a)*.
- **JVS20 Whether and when to start.** (a) parked, design only, until the goal and the Ghidra demo are done and the user unparks it;
  (b) JV0-JV3 only (read and print: light, no key moved, about 11-19 days, 1-2 calendar days by parallel agents) on a branch line as
  capacity allows, scored apart; (c) the whole plan now. *Recommended: (a)*, the user's order, with (b) as the first step when the
  user wants it.

## 17. What to decide first

JVS20 (when), then JVS3 and JVS4 (the route and alliin's role), which fix the rest's shape. JVS1, JVS2 and JVS14 follow from the
precedents. JVS7 and JVS13 can wait for JV2 and JV3. JVS11's and JVS12 (c)'s fetches need the user's go-ahead when reached.

## 18. Risks

- **The loader's closed world.** A test's class files can call world methods no executable keeps (J2G-SPEC §4.1): eval cases classed
  `:closed-world` may be many. JV4 measures it on the essential subset first.
- **Key churn.** Every loader fix moves the runtime key; unbatched, eval's progress would cost a gate build each. JVS8 (a) batches.
- **The decompiler's build.** A 281-class program over the shipped world through j2g and repr/go's print: peak unknown, possibly near
  the big lock's slots. Measured once at JV5 before anything depends on it; JVS16 (b) is the fallback for short lists.
- **javac's version drift.** alliin's numbers hold for javac at `baf63fbe4`. A jdk26u sync (none due: the tier-1 check of 11-30 found
  no drift) would move the platform, the corpora and javac at once, and the source level must be re-measured.
- **b2j's size.** One `switch` per method makes Go functions large; Go's compile time and j2g's memory on the platform's biggest
  methods are JV8's to measure, JVS9 (c) the remedy.
- **Double counting with Java.** The same tests feed two crops; §11 keeps the cells disjoint by pipeline.
- **alliin moving.** Vendored at a commit; later alliin work comes in by re-vendoring (`bin/javad vendor convert`), recorded.

## 19. Sources

- `/root/alliin` at `6b82f937bb728f197f90b6e16c66774d126f4c80` (github `arbace/alliin`, 2026-09-21): README.md; CLAUDE.md ("The
  round-trip property", "The corpora", the measures' table, "Where the front is"); LICENSE (Apache-2.0 and the attribution half);
  doc/CORPUS.md; doc/DIALECT.md; `src/alliin.decompiler/share/classes` (281 files, 119,477 lines); `test/` and `test/corpus/`
  (listed); `build/modules/alliin.decompiler` (copied for the probes).
- `/root/jdk26slim` (its branch `slim` at `84ab1b86f`, whose history contains jdk26u `baf63fbe4`).
- jdk26u at `baf63fbe4`: `src/java.base/share/classes/java/lang/classfile/{ClassFile,Attributes}.java`; `test/jdk/jdk/classfile/`
  (57 entries, `CorpusTest.java`); the `.jasm` (204) and `.jcod` (170) files of `test/`; `build/linux-x86_64-server-release/images/jdk`
  (Java 26, the probes' JVM and javac).
- This repo at `a8b0a0073`: doc/classes/BYTECODE-SURVEY.md; doc/classes/JAVA-FRONTEND-SURVEY.md (JF3, JN7, JN9a, "Own platform");
  doc/classes/JAVA-CONFORMANCE-SURVEY.md (the skipped `.jasm`/`.jcod` tests); doc/go/BUILD.md (java-project); doc/CROPS-SCORE.md;
  doc/JOURNAL.md (F26, 2026-11-08; the user's decisions of 2026-12-01; the day plan of 2026-12-02); `arbace/lang/Bytecode*.ae`;
  `test/jrt/classfile.ae`; `arbace/repr/java/classfile.ae`; `test/bytecode/`; `bin/bytecode-check`; `bin/javac-vendor`;
  `jdk/javac/platform.sha256`; `test/crops/{crops,independence}.edn`; `test/reap/cells.edn`; LICENSE.md; `.gitignore`.
- The frozen branch at `arbace-for-java-26-v4`: `arbace/classes/emit.clj`, `arbace/asm/`; the v4 jar (5,781 class files).
- `/root/clojure/clojure.jar` (4,169 class files; a local build, `Build-Jdk-Spec: 25`).
- The model surveys: doc/asm/RISCV64-SURVEY.md, doc/mlir/MLIR-SURVEY.md, doc/js/JS-SURVEY.md.

## Appendix A: the probes

In the worktree's `.tmp/probe/`, `TMPDIR` the worktree's `.tmp/tmp`, `J` jdk26u's image's `bin/java`, `JC` its `javac`, `JP` its
`javap`, `P` the own platform's `modules/java.base`:

```
cp -r /root/alliin/build/modules/alliin.decompiler .            # class files of major 70
mkdir -p in1/java/util && cp $P/java/util/ArrayList*.class in1/java/util/
$J -Xmx1g -p alliin.decompiler -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler in1 out1       # P1, 11.5 s, 471 MB
$J -Xmx1g -p alliin.decompiler -m .../ConsoleDecompiler -g in1 out1g                                             # P1 with -g
$JC -J-Xmx1g --patch-module java.base=out1g -g -source 26 -target 26 -implicit:none -XDignore.symbol.file=true \
    -XDstringConcat=inline -nowarn -d cls1 out1g/java/util/ArrayList.java                                         # P2, 5.4 s, 137 MB
cmp in1/java/util/X.class cls1/java/util/X.class                                                                  # 0 of 7 equal
$JP -p -c -constants F | sed 's/#[0-9]*//g'                                                                       # 7 of 7: no line differs
(cd in2 && unzip $FROZEN_JAR 'arbace/string*' arbace/lang/Keyword.class arbace/lang/Symbol.class)                # 30 classes
$J -Xmx1g -p alliin.decompiler -m .../ConsoleDecompiler -g in2 out2                                              # P3, P4, 7.8 s, 476 MB
```

## As built: JV0, JV1 (2026-12-02)

The user started the crop on 2026-12-02: JV0-JV3 now, with JVS1-JVS19 as recommended and JVS20's first step unparked (doc/JOURNAL.md,
"Three more light lines"). Built on branch `jvm-jv01-1202` from `778bf316a`. All of it ran light: stage 0 (the seed's, `ARBACE_HOST_EXE`),
every process under 1 GB but one (below), no lock, no re-seed, no Go build.

**JV0, the spec and the corpora.**

- `doc/jvm/SPEC.md`: the two layers (JVS5 (a)). `:full` is specified whole (§2-§6): the class file, the constant pool's 17 tags, the 36
  attributes `java.lang.classfile.Attributes` names, Code with JVMS 6.5's 202 mnemonics, the StackMapTable frames, annotations and
  type annotations, Module, Record, the `.ae` text and the round trip's classes. The symbolic layer (§7) and the format checks (§8) are
  reserved and shaped for JV2 and JV3.
- `test/jvm/corpora.edn`: nine corpora by pin or key, and one deferred. `bin/repr-jvm corpus list` prints each with its kind, its count
  recorded and on this host, its pin's state and where it is. `corpus check` checks each against its pin: the own platform's 68
  module hashes against `jdk/javac/platform.sha256`, the javac corpora's listing digests, the jar's SHA-256 and the made corpora's
  files. Both run in about 5 s.

  | corpus | kind | class files | bytes | producer |
  |---|---|---:|---:|---|
  | `platform` | the own pin (`ARBACE_GATE_EXES/platform-PIN20/modules`) | 27,598 | 136,325,976 | javac on Arbace, `-g`, jdk26u's 68 modules |
  | `javac-baseline` | `bin/javac-vendor classes`' output, by digest | 812 | 1,409,046 | javac on Arbace, `-g:none` |
  | `javac-samples-java` | likewise | 45 | 44,203 | likewise |
  | `javac-samples-module` | likewise | 4 | 882 | likewise |
  | `javac-jdk` | likewise | 2,318 | 6,856,292 | likewise, `--enable-preview` |
  | `javac-java.base` | likewise | 7,434 | 29,290,236 | javac on Arbace, the JDK build's options |
  | `frozen-jar` | `test/oracle/frozen-jar.sha256`, read in place (ZIP!ENTRY) | 5,781 | 11,897,263 | Arbace's frozen Clojure compiler and Java forms emitter |
  | `bytecode-check` | made, `test/jvm/bytecode-classes.sha256` | 24 | 24,221 | see JVS12 below |
  | `java-jls` | made by key (`bin/repr-jvm corpus make java-jls`) | 127 | 133,646 | javac on Arbace, `bin/java-check`'s classes options, test/java/jls's 15 programs |
  | `java-check` | deferred | (3,325 tests) | | `bin/java-check`'s classes level |

  §9.1's platform count is corrected: the pin holds 27,598 class files (its `listing.tsv` too), not 27,734. The 136 MB are the
  class files' own bytes (`du` counts 146 MB). The `java-check` corpus is declared, not made. `bin/java-check`'s classes level
  removes each test's class files once it has their digest, and keeping them would change `bin/java-check`, an input of its steps.
  That is left to JV4, whose eval needs them. The JLS programs stand in until then.
- **JVS12: bytecode-check's inputs made reproducible.** `bin/repr-jvm corpus make bytecode-check` (`test/jvm/bytecode.ae`) writes
  `test/bytecode/classes` and checks it against `test/jvm/bytecode-classes.sha256`. `bin/bytecode-check` calls it when the directory is
  absent. The 24 class files come from four sources:
  - **Hello and T2's 14 classes:** javac on Arbace with javac's default options. They are byte for byte the JDK javac's, compared by
    hand.
  - **Plain49:** javac on Arbace's `Plain.class` with its version set to 49.0 in its JVM forms. This is the first edit made through
    the forms.
  - **The verifier rows' A, B, AA, B49, C50, I and C:** the bytes jdk26u's three tests spell out, read in place under `$JDK` at the
    platform's pin. Each is built as its test builds it: the long arrays less EXTRA, B.B's version byte, C.C's renaming bytes.
  - **J:** its JVM forms are committed in `test/jvm/fixtures/J.ae`. They were recorded by hand from GenJsr's output on the JDK, the
    oracle, because GenJsr itself runs on the JDK's `java.lang.classfile`.

  **The proof, by hand on jdk26u's JDK (the oracle tier's, never a check):**
  - HotSpot's `-Xverify:all` verdicts of the 900 mutants `test/bytecode/check.ae mutants` writes from the rebuilt classes equal
    `test/bytecode/expected.edn`'s 900: hello 300 of 300, t2 300 of 300, plain49 300 of 300.
  - The four programs' outputs equal its record.
  - The verifier classes' verdicts are check.ae's for 6 of 7. For C, the hand harness's two loaders made an IllegalAccessError;
    its bytes are the test's array.

  The original files were never committed and are on no disk, so these equalities are the evidence of reproduction.
- **Not run: `bin/bytecode-check` on an Arbace executable.** On the gate store's `cf7c396288186d1a505b/amd64/arbace`, its `hello`
  program passed. Its `t2` program then grew to 38 GB RSS and the host's memory guard stopped it. That is the loader's behaviour on
  that build, not repr/jvm's, and a finding for JV4. The rebuilt classes are byte for byte the JDK javac's, so the inputs are not the
  cause.

**JV1, the `:full` read and print.**

- **The code:**
  - `arbace/repr/jvm/full.ae` (551 lines): the decoder and encoder.
  - `arbace/repr/jvm/ops.ae` (67): the 202 instructions.
  - `arbace/repr/jvm.ae` (147): the `.ae` text, its reading back, the one-file judge `roundtrip` and `-main`.
  - `bin/repr-jvm`: read, print, unit, corpus list|check|make|lists, roundtrip.
  - `test/jvm/{roundtrip,judge,unit,bytecode}.ae`.

  The reader follows `jrt.classfile`'s byte and modified UTF-8 readers but is new code: JVS6 (a). The two existing readers and
  `BytecodeFile.ae` are embedded, and any change to them would move keys; JV12 may rebase them on this one. `BytecodeFile.ae`'s checks
  are JV3's.
- **How the decoder stays exact:** each attribute is decoded into its structure and encoded again on the spot. One whose structure
  does not give its bytes back is kept as `(attr N (hex ...))` and counted apart as `:raw-attribute`. The same holds for a Utf8 entry
  that is not canonical modified UTF-8, a code array that is no instruction sequence, and trailing bytes. So the print is byte for
  byte by construction, and the round trip checks that it is.
- **The round trip** (`bin/repr-jvm roundtrip`, 6 processes):
  - **44,143 of 44,143 class files** printed back byte for byte, with their `.ae` text read back to the same forms.
  - Every corpus at 100%: the own platform 27,598, the javac corpora 10,613, the frozen jar 5,781, bytecode-check 24, java-jls 127.
  - It took 255 s. Each process peaked at about 0.85 GB.
  - No non-pass, so `test/jvm/divergences-read.edn` is empty. No known attribute was kept as bytes.
  - The records are `test/jvm/roundtrip-results.edn`: per corpus, its files, passes and bytes, the digest of the passing names, and
    its non-passes.
  - The judge fails on any difference from the record, checked by hand with a count changed. It also fails on an unclassed non-pass
    or a negative control that passes.
- **The attributes:** 30 of the 36 occur in the corpora. The other six (CharacterRangeTable, CompilationID, ModuleHashes,
  RuntimeInvisibleParameterAnnotations, SourceID, Synthetic) are exercised by `bin/repr-jvm unit` (`test/jvm/unit.ae`, 10 checks, all
  passing). Its forms, written by hand, hold:
  - `wide`, both switches at every padding, `goto_w` and `jsr_w`;
  - every constant pool tag, a NUL, a supplementary character and a lone surrogate in a Utf8, a non-canonical Utf8, a NaN payload;
  - every frame kind and verification type, type annotation targets and paths, every element value tag;
  - another magic, and trailing bytes.

  It also covers the two fallbacks: a switch's padding not zero, and a known attribute that is not its structure.
- **The negative controls** (88 at the full run, the first 5 files of each corpus) all fail as they must. Each file's forms are
  judged against the next file's bytes, and with one operand changed against their own bytes.
- **The keys:** the crop's paths are in `arbace_crop_paths` (`arbace/repr/jvm.ae`, `arbace/repr/jvm/*`, `arbace/jvm/*`), mirrored in
  `arbace/j2g/embed.ae`'s excluded list and the audit's `crop-rules`. `test/gate/gate-key-crops-test.bash` passes (388 checks), so no
  file under these paths moves a key. The lists' own bytes move `gate_key` and the javac key once, as WA1's and AX1's did. With the
  lists, `bin/arbace-go --gate-key` is `2b11bb26...`. The branch merges in a key window or with the next change that moves them.
- **The Makefile:** `repr-jvm-unit`, `repr-jvm-corpus-list`, `repr-jvm-corpus-check`, `repr-jvm-corpus-make`, `repr-jvm-roundtrip` and
  `repr-jvm-record`. There is no gate step yet: the fragment `test/gate/crops/jvm.edn` is JV9's.

**What JV2 and JV3 need.**

- **JV2, the symbolic layer:**
  - `arbace.repr.jvm.symbolic`, `:full` to symbolic: references resolved through the pool, labels from branch targets, handlers
    and the debug tables' offsets, frames as types at labels.
  - `arbace.repr.jvm.assemble`, back again: the pool's order, `ldc`/`ldc_w` and the branch widths, frame kinds, emulating javac's
    pool order.
  - The `:full` forms already give every datum. The PCs are explicit, and frames keep their kinds, so "the producer's choices" are
    the `:full` forms' redundancies.
  - Its judge is same code over the same nine corpora; byte identity is counted per producer (javac's 38,353, the frozen jar's
    two producers).
  - The N-version check against `java.lang.classfile`'s model on Arbace needs an executable that runs it: javac's tool holds the
    model.
- **JV3, the format checks:**
  - `BytecodeFile.ae`'s JVMS 4.8 checks with HotSpot's texts, as data over the `:full` forms and the `:unreadable` reasons.
  - JVMS-stated mutants beside bytecode-check's 900, now reproducible: the 900 can be regenerated from the rebuilt classes.
  - An executable whose loader runs `t2` within bounds, or bytecode-check's programs left out, before bytecode-check's verdicts can
    be a check.

## As built: JV2 (2026-12-02)

Built on branch `jvm-jv2-1202` from `jvm-jv01-1202` (`427b6340f`), beside JV3's line (`jvm-jv3-1202`), which was left alone. All of
it ran light: stage 0 (the seed's, `ARBACE_HOST_EXE`), every process under 1 GB, no lock, no Go build, no JVM in any check.
javap was run once by hand as the oracle, on one enum class.

**The symbolic layer and the assembler** (doc/jvm/SPEC.md §7):

- `arbace/repr/jvm/symbolic.ae`, `arbace.repr.jvm.symbolic`, lifts `:full` forms:
  - the pool implied, every reference its data, `[:method "java/lang/Object" "<init>" "()V"]`;
  - labels for every offset something refers to;
  - each frame its locals and stack in full, expanded from the implicit first frame;
  - `bare` and `code-view` set the producer's choices aside, and the debug attributes too.
- `arbace/repr/jvm/assemble.ae`, `arbace.repr.jvm.assemble`, assembles them back. It emulates javac's `PoolWriter`,
  `ClassWriter` and `Gen` (jdk26u at `baf63fbe4`, read, no code copied):
  - **The pool's breadth-first order.** An entry, then the entries it refers to.
  - **Code first, in Gen's order.** The catch classes come before their handlers. Then the class file in byte order, with
    bootstrap arguments before their handles.
  - **Widths.** `ldc` up to index 255, `wide` past local 255, and javac's fatcode past 32 KB.
  - **Frames.** The shortest frame kind.
- `arbace.repr.jvm/symbolic` learns what the assembler would not choose, from the file itself:
  - the methods' order;
  - pins, an entry at its index;
  - the entries nothing refers to.

  The widths and frame kinds stay in the forms. So the kept forms print the file byte for byte by construction, and the check
  is that they do.
- `bin/repr-jvm read --symbolic|--bare`, and `print` of a `jvm/class` form.
- `bin/repr-jvm unit` has 14 more checks, written by hand, all passing:
  - wide, ldc_w past entry 255, fatcode, every frame kind;
  - a duplicate member reference, unreferenced entries;
  - stated choices kept.

**What emulating javac taught**, each now the assembler's rule:

- javac keys its pool by symbol, not by data, so a class can hold two entries of one member reference or one call site.
  Examples: VarHandle's signature-polymorphic calls, `getClass` through an interface, two `invokedynamic`s in `Collectors`. The
  later entry carries an ordinal, `[:method C N D 1]`.
- Gen's method order is not the file's:
  - an enum's `$values()` comes first;
  - the synthetic `access$N` methods come first, the last made first;
  - in a record, the canonical constructor comes first, and the bridges come before the generated `toString`, `hashCode` and
    `equals`.

  A wrong guess here costs byte identity, never the same class: the inferred order is kept as a choice when it needs fewer
  pins.
- An `ldc`'s width follows its index, and the offsets and frame deltas follow from it. So `:widths` and `:frames` count as causes
  only where the pool's order explains nothing. In the corpora, none remains.

**The judges, over the nine corpora** (`bin/repr-jvm symbolic`, `test/jvm/symbolic-results.edn`; about 20 minutes at 6 processes):

| corpus | producer | class files | same class | byte-identical bare | identical or only class refs |
|---|---|---:|---:|---:|---:|
| `platform` | the platform's javac (on Arbace, `-g`; module-info by the JDK's ModuleInfoWriter) | 27,598 | 27,598 | 22,462 (81.39%) | 27,525 (99.74%) |
| `javac-java.base` | javac on Arbace, the JDK build's options | 7,434 | 7,434 | 6,272 (84.37%) | 7,434 (100%) |
| `javac-jdk` | javac on Arbace, `-g:none` | 2,318 | 2,318 | 1,924 (83.00%) | 2,318 (100%) |
| `javac-baseline` | javac on Arbace, `-g:none` | 812 | 812 | 763 (93.97%) | 812 (100%) |
| `javac-samples-java`, `-module` | javac on Arbace, `-g:none` | 49 | 49 | 48 | 49 |
| `java-jls` | javac on Arbace, java-check's options | 127 | 127 | 123 (96.85%) | 127 (100%) |
| `frozen-jar` | the frozen Clojure compiler and Java forms emitter (ASM) | 5,781 | 5,781 | 0 | 0 |
| `bytecode-check` | javac (14) and hand-made bytes (8 of jdk26u's verifier tests, J) | 24 | 24 | 14 | 16 |

- **Same class: 44,143 of 44,143.** Every class file's kept symbolic forms assemble to its bytes, their `.ae` text reads back,
  and its bare forms assemble and read again to the same forms.
- Byte identity of the bare print is 31,606 of 44,143. For javac on Arbace alone it is 9,130 of 10,740 (85.0%), and 22,462 of
  27,598 on the platform.
- **The causes**, per class file not identical:
  - `:class-refs`, 6,675. These are javac's Class entries for constant expressions (`Opcodes.ACC_PUBLIC`, `Long.MAX_VALUE`), put
    where the constant is used (Gen's `ClassReferenceVisitor`). No class file states where. Every javac-on-Arbace class that is
    not identical differs by these alone.
  - `:pool`, 68 on the platform: its 68 `module-info.class` files, which another producer rewrote (the image's descriptors).
    Also all 5,781 of the frozen jar, whose ASM orders its pool children first, and the 8 hand-made bytecode-check classes.
    ASM's order is not emulated.
  - `:order`, 5 on the platform and 6 in the frozen jar: a Gen order the rules above do not reach.
- **The negative controls** fail as they must, 176 of 176. Each checks one of:
  - another file's bytes;
  - another file's code;
  - one reference renamed, against its bytes;
  - one reference renamed, against its code.
- **No non-pass, so no class.** `test/jvm/divergences-symbolic.edn` is empty.

**Against java.lang.classfile** (`bin/repr-jvm classfile-check`, `test/jvm/classfile.ae`, `test/jvm/classfile-results.edn`; 409 s
at 4 processes):

- Stage 0 holds jdk26u's `java.lang.classfile` compiled (F26's world), so no tool build was needed.
- Each class file is read by both. The `ClassModel` and repr/jvm's forms go into one view:
  - every pool entry by index;
  - the members;
  - each Code attribute's instructions, operands, targets, exception table, line and local tables, and frames (type, offset,
    locals and stack expanded);
  - a dozen attributes.
- **44,143 of 44,143 agree**, over every corpus, the platform's 27,598 included. The 88 controls fail as they must (another
  file's model, an instruction changed).
- Not compared: annotations' element values, type annotations' targets, Module's and ModuleHashes' items.

**Keys.** `arbace/repr/jvm/symbolic.ae` and `assemble.ae` are under `arbace_crop_paths`' `arbace/repr/jvm/*`. The key test now names
both, and passes with 390 checks. No key moves.

**Not done:**
- ASM's pool order (the frozen jar's) is not emulated.
- The class references of constant expressions cannot be placed from a class file.
- The java-check corpus is still JV4's.
- No gate fragment: that is JV9's.
## As built: JV3 (2026-12-02)

The format checks and the mutants, on branch `jvm-jv3-1202` from `jvm-jv01-1202` (`427b6340f`), beside JV2 (another agent's
`jvm-jv2-1202`; nothing of it used). All of it ran light: stage 0 (`ARBACE_HOST_EXE`), every process under 1 GB, no lock, no
key moved, no Go build. The JDK ran by hand, as the oracle, never in a check.

**The checks** (`arbace/repr/jvm/checks.ae`, `arbace.repr.jvm.checks`; doc/jvm/SPEC.md §8).

- 83 checks as data, `table`: each its id, its error (ClassFormatError, UnsupportedClassVersionError, NoClassDefFoundError, or
  VerifyError for the verifier's scan), its level, the JVMS clause, its text, the text's source and the loader's method that
  holds it. They are the loader's checks: BytecodeFile.ae's parse (the constant pool, the class, the members, every attribute
  it reads), Bytecode.ae's define (an interface's superclass) and, at `:link`, BytecodeVerifier.ae's checks before its type
  checking (the instruction scan, the exception table's offsets, the StackMapTable's frames). The loader stays unchanged
  (embedded: JVS6 (a), JVS15 (a)).
- **HotSpot's texts.** 45 texts are the loader's as they are (BytecodeFile.ae's that are HotSpot's, Bytecode.ae's, and
  BytecodeVerifier.ae's, whose VerifyError texts are the loader's own form). For 38 the loader has its own words
  (its version message, `<Unknown>` where HotSpot names the class asked for, one text where HotSpot has several: the attribute
  lengths, the constant pool's references, a method handle's kind and reference, a reference field's ConstantValue): those
  checks carry HotSpot's text from jdk26u's `classFileParser.cpp`, read for its messages only, with the loader's beside it
  (`:loader-text`). `texts` proves both: every literal part of the loader's texts found in `arbace/lang/`, of HotSpot's in
  `classFileParser.cpp` read in place at the platform's pin (when it is there). The class name in a text is HotSpot's: the
  name asked for (`check`'s third argument, as `defineClass` names it), else `<Unknown>`, until this_class is read, then
  this_class's in internal form; the hex of flags upper case.
- **Over the forms.** The checks read the `:full` forms: the pool's entries (a Utf8 kept as bytes read as the loader reads
  modified UTF-8), the members, each attribute's payload (encoded from its forms, or its kept bytes) and each Code's code. A
  file the forms cannot hold (`:unreadable`) is judged by the reason its decoding stopped: the header, then the constant pool
  read alone (an unknown tag, a bad Utf8, truncated), else truncated.
- **Where it departs from the loader**, it follows HotSpot and the JVMS; each is a fix the loader may take in a batch (JVS8):
  the access flags (ACC_MODULE, then the modifiers, of the bits HotSpot recognizes) right after the constant pool, before
  this_class (a module-info.class: NoClassDefFoundError, not the loader's "Invalid superclass index 0"); the name asked for
  compared with this_class right after it is read; a ConstantValue of a field that is not static ignored (JVMS 4.7.2; the
  loader checks its length); a StackMapTable in a class file before version 50 not one (the loader refuses two). The last two
  were found by the oracle (below).
- `bin/repr-jvm check FILE.class [--link] [--name NAME]` prints one verdict.

**The mutants** (`arbace/repr/jvm/mutants.ae`, `arbace.repr.jvm.mutants`).

- 82 classes, each one change made through the `:full` forms (or the bytes where the forms cannot say it: the pool's count, a
  tag, truncation, a Long in the last slot), applied to each of bytecode-check's 24 class files it fits: **1,342 mutants**. Each
  class names the JVMS clause that states its verdict and the checks that may give it. 69 classes are refused (1,114 mutants):
  the file (magic, truncation, extra bytes, the versions), the constant pool (count, tags, a tag before its version, bad modified
  UTF-8, a Long in the last slot, references of the wrong kind or out of range, method handles), the class (flags, ACC_MODULE,
  this_class, the name asked for, super_class, interfaces, an interface's superclass), fields and methods (flags, names,
  descriptors, duplicates, too many arguments, Code absent, twice, in a native method, empty), exception tables, attributes'
  lengths and indices and their multiples. 13 classes stay well-formed by the JVMS (228 mutants): unknown attributes on the
  class, a field, a method and a Code (4.7.1), unused constant pool entries, members reversed, unassigned flag bits, a lower
  major version, a Deprecated added, a static field's ConstantValue of its type, and a ConstantValue on a field that is not
  static (4.7.2).

**The judge** (`bin/repr-jvm checks`, `test/jvm/checks.ae`; about 40 s, 0.82 GB).

| part | cases | judged by | score | result |
|---|---:|---|---|---|
| the table's texts | 83 checks | their sources | | every literal part found |
| the bases | 24 | well-formed at both levels | | 24 of 24 |
| own mutants | 1,342 | the verdict the JVMS states, the check one its class names | 1 a case | **1,342 of 1,342** |
| bytecode-check's 900 | 900 | HotSpot's recorded verdicts at `:link` (a ClassFormatError where HotSpot's is one, a VerifyError only where it is one) | 0.5 a case | **900 of 900** |

- The 900 by class of the change: an opcode's byte 422, an operand's 335, max_locals 65, max_stack 54, none (the byte drawn
  equal) 24. HotSpot's 38 ClassFormatErrors are all max_locals' and max_stack's ("Arguments can't fit into locals", the
  StackMapTable's sizes); of the opcode and operand changes' VerifyErrors the checker's scan and the frames' offsets find 91
  before the type checking, the rest are the type checking's (no ClassFormatError among them: agreeing).
- The judge's case-weighted score is (1,342 + 0.5 x 900) / 2,242 = 0.799.
- Records: `test/jvm/checks-results.edn`, per class: its clause, verdict, cases, passes, the checks that fired, the digest of
  its rows (name, verdict, check, message). A changed message fails as a changed verdict does (checked by hand with a count
  changed). The classes, `test/jvm/divergences-checks.edn`: empty.
- **The negative controls** (2,999, all failing as they must): each own mutant judged against the next class's stated verdict
  (one that differs), each base against each error class's (1,656), and hello's 900-set verdicts against t2's record.

**The corpora** (`bin/repr-jvm checks --corpora`, `test/jvm/checks_corpus.ae`, against `test/jvm/checks-corpora.edn`).

- **44,143 of 44,143 class files** of the ten corpora on this host checked at `:link` in 190 s (4 processes): 44,073
  well-formed and 70 module descriptors refused as the JVMS states (NoClassDefFoundError, ACC_MODULE: the platform's 68,
  java.base's and a sample's), no non-pass: the checks refuse nothing a JVM loads. Per corpus its files, the well-formed, the
  module descriptors, the digest of its rows and its non-passes.

**The oracle, by hand** (`bin/repr-jvm checks-oracle`; `test/jvm/HotSpotFormat.java` on jdk26u's JDK at `-Xverify:all`, each
mutant defined as its base's class; `test/jvm/checks_oracle.ae`; recorded in `test/jvm/checks-oracle.edn`).

- **1,342 of 1,342 mutants have HotSpot's verdict the one the JVMS states**, and **1,114 of 1,114 error messages are
  HotSpot's**, character for character. The bases' own errors in the harness (package access and sealed classes across its two
  loaders, a missing `A/A`) are the same for every mutant of a base and are set aside.
- The first run found what the loader's data alone would have got wrong: 9 ConstantValue mutants on fields that are not static,
  which HotSpot accepts (JVMS 4.7.2: ignored), and two StackMapTables in a version 49 class file, which HotSpot accepts (not an
  attribute before version 50). Both rules were taken, the first class split in two (`constant-value-length` on static fields,
  `constant-value-instance` well-formed). With the loader's texts alone, 669 of 1,099 messages were HotSpot's; the 38 texts and
  the naming above made it all of them.

**Not done.**

- No gate step: the fragment `test/gate/crops/jvm.edn` is JV9's (`bin/repr-jvm checks` is its essential candidate: under a minute).
- bytecode-check's 900 stay judged by HotSpot's record (0.5); JVS13 (a)'s retiring them as the own cover them is not decided:
  the own mutants cover the format, the 900 mostly the verifier's type checking (JV4's).
- The loader's departures above are not fixed in the loader (a runtime-key change, JVS8's batch).
- Checks the loader does not make are not made: most of HotSpot's other attribute rules (Deprecated's and the class's Synthetic
  length, the Record, NestMembers, PermittedSubclasses and Module attributes' structure, LocalVariableTable's ranges,
  annotations' parsing), and the checks that need other classes.
- The mutants are of bytecode-check's 24 class files only; the corpora are checked (above), not mutated.

## As built: JV4 (2026-12-09)

The eval level, on branch `jv4-1209` from mac/next (`30ed9abef`). The runs were on the gate's build at mac/next's key
(`7ba746101d6c14baf188`), stage 0 the tools' host (`ARBACE_HOST_EXE`); every run light (2 jobs of at most 3 GiB, or one of 6), no lock.
**The loader batch (below) was not built**: its Go-hosted build waited in the heavy lock's queue behind six jobs (two and a half hours
at the head without memory to run) and was withdrawn; the cases it fixes are recorded as they fail today, in the class `:pending
:batch-unbuilt`, and are re-recorded on its build.

**The driver** (`bin/jvmi`, `arbace.jvm.run`; out of every key, `arbace_crop_paths`).

- `bin/jvmi run [-cp CP] [-D...] MAIN ARG...`: `java -cp CP MAIN` on the executable's own loader. `arbace.jvm.run` defines the class
  files through a `ClassLoader` of its own (jrt's `defineClass`, `Bytecode.define`), one class at a time under the loader's lock, an
  array class `[L...;` by its element from the same loader; `--child-first` takes the jar's classes before the executable's but
  `java.*` and the runtime's `arbace.lang.*`; `--init NS PRE...` loads a namespace's `__init` (and PRE's first) with
  `Compiler/LOADER` bound to it and counts the namespace's fns whose class is the jar's.
- `bin/jvmi make java`: java-check's 3,326 tests planned by `java.check` (their source sets, options, main actions, verdicts), each put in
  its package and compiled by javac on Arbace into `.tmp/jvmi/corpora/java/ID`, kept by key: **3,326 of 3,326 compile**.
- `bin/jvmi check [--corpus bytecode,format,java,frozen] [--list FILE] [--jobs N] [--record] [--save DIR]`, `judge`, `run-java`,
  `three-ways`; `make jvmi-make`, `jvmi-check`, `jvmi-three-ways`.

**The corpora and the judges** (`test/jvm/eval.ae`, the record `test/jvm/check-eval.edn`, the classes `test/jvm/divergences-eval.edn`).

| corpus | cases | judge | pass | pending (the batch) | deferred | score |
|---|---:|---|---:|---:|---:|---:|
| bytecode | 911: the 4 programs, the 7 verifier cases, the 900 mutants (0.5 a case) | the stated outputs; HotSpot's recorded verdicts | 910 | 1 (t2) | 0 | 0.998 |
| format | 1,342: arbace.repr.jvm.mutants (JV3) | the verdict the JVMS states; HotSpot's message a sub-level (526 pass with another) | 1,252 | 90 | 0 | 0.933 |
| frozen | 50 namespaces of the v4 jar's 65 `__init` (15 are files a namespace loads, `(in-ns 'OWNER)`, run inside it) | its initializer returns and its fns are the class files' | 34 | 10 | 6 | 0.680 |
| java | 428: java-check's essential subset | jtreg's status, the golden files, `:stdout` (java-check's judges, taken from `bin/java-check`) | 425 | 3 | 0 | 0.993 |
| **all** | **2,731** | | **2,621** | **104** | **6** | |

None fails; none is unclassed. On the batch's build the 104 pending are expected to pass (each traced to its fix below); the
deferred six are `:frozen-core` (arbace.core's own initializer, out of memory), `:frozen-shadowed` (arbace.classes.native's aliases
meet the executable's newer arbace.classes), `:load-class-files` (arbace.instant's `(load "instant_timestamp")`: RT.load reads no
class file) and `:world-gap` three times (`ModuleLayer.boot`: arbace.inspector, arbace.xml, arbace.java.browse-ui).

**The whole java corpus, measured, not recorded.** Its first 369 tests by id (jdk/java/io 235, jdk/java/lang 134) ran before the
batch (at 2 jobs the corpus would take some 40 hours: jdk/java/lang's exhaustive tests run minutes each, interpreted): 314 pass, 55
not; of those, 37 are expected fixed by the batch (serialization: 22 "no valid constructor" and 11 whose own checks fail on it,
an array name, the frames twice, the loader's lock: traced to their causes, not run on the batch), 16 classed
(`:world-gap` 9, one of them `invokeExact`'s, t04612, the batch's too; `:declared-classes` 3, `:world-override` 1, `:gc-reachability` 1, and 2 `:as-forms`: failing from their forms with
the same result) and 2 stopped by hand (t04620, t04656). JVS26 below.

**The negative controls.** Java's (test/java/controls.edn's three, c00001, c00003, c00004: each subject's run judged against another
test's verdict) fail as they must; the frozen corpus's (`control/frozen/arbace.string`: the namespace loaded parent-first, its 21 fns
the executable's, none the class files') fails as it must; format's 1,252 (each passing case's verdict against another class's) all
fail; bytecode's (each mutant's verdict against the next mutant's HotSpot verdict) fails 227 times of 900. The record's own check: a
recorded pass made a failure by hand is named (`FAIL java t03209 now fail ... (recorded a pass)`). Two of Java's controls fail on
the pooled frames' cycle (out of memory), the batch's t2; on its build they fail on their verdicts.

**The differential** (`test/jvm/three_ways.ae`, classes `test/jvm/divergences-three-ways.edn`). The class files' verdicts against the
forms' (Java's interp record): over the essential subset 425 of 428 agree, the 3 the batch's (`:batch-unbuilt`, pending); over the
369 measured, 317 agree, of the 52 that differ the class files never pass alone. The decompiled way waits for JV5 (`--decompiled DIR`).
Its negative control (each test's class files' result against the next test's forms') disagrees 3 times over the essential
subset, 59 over the 369: weak where nearly everything passes both ways, a stronger one (each test against a test of another
verdict) JV6's.
Since window2-1210 (2026-12-11) the control rests on the routes' outputs, not on failures. On the line's build every essential
test passes both ways (428 of 428), and the old control found no disagreement and failed ("the comparison cannot tell"). Where
some test fails, it passes whatever the judge does. Now Java's output controls (`test/java/controls.edn`: c00001 and c00004, a
subject's run judged as a reference whose stdout differs), run by `bin/jvmi check` on the route, are compared with the forms'
verdict of their reference. Every such pair must disagree, and a run with none fails. b2j's column gets the same control, against
the class files' verdict of each reference. The old pairing is printed for information. `test/jvm/three-ways-control-test.bash`
(fabricated rows, in `jvm-essential`) shows the old control passing on a judge that passes every run, and the new one failing it.

**The loader batch (JVS8)**, every commit `arbace/lang` or `go/arbace/jrt` or `jdk/`, moving `gate_key` (mac/next's
`7ba746101d6c...` to `49ae3566195c...`; with the rulings' JVS24 and JVS27 below, `a3ebf456a8dc...`). None built or run (above); each made against the failure it fixes:

- `41e9c3fdd` the shadow stack's top back at the catching frame (a handler's frame given back to the pool made a cycle: t2, t03208,
  out of memory);
- `9e8f8d690`, `7ff443323` JV3's departures taken and HotSpot's texts (the access flags before this_class, the name asked for at once,
  a ConstantValue of a field that is not static ignored, a StackMapTable before version 50 not one, the version check's
  UnsupportedClassVersionError), each loader error its own class (NoSuchFieldError, BootstrapMethodError, ClassCircularityError,
  UnsupportedClassVersionError); `arbace.repr.jvm.checks`' `:loader-text` gone (`d3514d831`): the 90 format cases;
- `0a539db9b`, `387441f06` jrt: UnsupportedClassVersionError, NoSuchFieldError, ClassCircularityError, BootstrapMethodError in the
  world, ClassFormatError and MatchException translated (jdk26u's sources, `jdk/sources.txt`, `jdk/provenance.edn`); **not checked by
  `bin/jrt-convert verify`** (a heavy run): the first gate build of the batch does;
- `f83733a39` Object.clone by invokevirtual on an interpreted object; `910b69de8` an interface's Object methods (`getClass`,
  `hashCode`) resolved through Object; `5bd223004` a world interface's default method on an interpreted object (t06392);
- `13e7f0710` the frozen compiler's call sites: `KeywordInvokeSite.bootstrap` (775 classes: `RT.get`) and `ReflectorCallSite.bootstrap`
  (30: the reflector's five kinds): the 10 frozen namespaces;
- `de68b0af6` a class defined from bytes deserializable (the forms' `serialPlan`/`serialNew` hooks); `6dc7341dd` an array class of a
  class defined from bytes by its name (jrt's weak registry); `050209e0c` the class files' interpreter's frames the interpreter's own
  (stack traces, StackWalker, caller-sensitive methods); `089468e1d` MethodHandle.invokeExact and invoke, signature polymorphic.

**What JV7 and JV8 need from JV4.** JV7 (the AOT level through the decompiler) takes the java corpus's class files as `bin/jvmi make
java` keeps them, and the eval verdicts as the reference its runs must match (a class file's run is the behaviour the decompiled and
recompiled program must keep). JV8 (b2j) takes the loader's verifier frames (`BytecodeVerifier`'s inference) and the bootstraps the
loader resolves (the lambdas, string concatenation, records, switches, the frozen compiler's two), and the eval rows as its
differential's second way. Both want the whole java corpus recorded at eval first (JVS26) and the batch built.

**Proposals** (the user's rulings):

- **JVS21 The frozen corpus's scope.** (a) as built: each namespace loaded into the running executable, judged by its initializer and
  its fns' origin; (b) per-loader namespaces in jrt and the runtime (a frozen namespace alone, as the JVM loaded it), a design change
  of `Namespace`; (c) the frozen corpus n/a at eval (its classes stay read and print cases). **Recommended (a).**
- **JVS22 `:interpreted-speed`.** HotSpot's compiler tests that loop to reach C1/C2 time out interpreted. (a) a budget class; (b)
  deferred to AOT (JV7/JV8 run them compiled); (c) longer limits for the class-file level (twice java-check's), then (a) for what still
  times out. **Recommended (c) then (a).**
- **JVS23 `:frozen-shadowed` and `:frozen-core` by design.** Both follow from loading a frozen namespace into a running executable
  whose namespaces of the same name moved on (or are the core it runs on). (a) by design; (b) deferred until JVS21 (b). **Recommended
  (a)**, with JVS21 (a).
- **JVS24 The system class loader** (`:system-class-path`, t03295). (a) jrt's `ClassLoader.getSystemClassLoader` answering jvmi's
  loader when one is installed (`-Djava.system.class.loader`'s way), a world change for a batch; (b) n/a. **Recommended (a).**
- **JVS25 The differential's third way.** (a) `three-ways` passes on two ways until JV5's `bin/javad` gives the decompiled run; (b)
  JV4 held open until then. **Recommended (a).**
- **JVS26 The java corpus's breadth.** (a) the record holds the essential subset (as built); the whole corpus recorded once on the
  batch's build under the heavy lock at 6 jobs (`HEAVY_MEM_GIB=18`, some 15 hours, a night), then a rotated subset nightly (GT8.4's
  rule, `bin/gate-subsets`); (b) the whole corpus every week; (c) the essential subset only. **Recommended (a).**
- **JVS27 `:gc-reachability`** (t04389: a local's slot keeps the loop's last object). (a) the interpreter clears a slot the verifier's
  liveness shows dead at a safepoint (a loader change for a batch); (b) by design (HotSpot's liveness is a compiler's, not the
  JVMS's). **Recommended (b)**: the JVMS does not require it, and (a) costs every frame.

**The user's rulings (2026-12-09, asked by the coordinator), and what they made.**

- **JVS21 (a)**: the frozen corpus as built, each namespace loaded into the running executable.
- **JVS22 (c) then (a)**: `bin/jvmi`'s runs at twice java-check's limits (`193f1b79f`: `test_limit`'s scale, `JVMI_TMO_SCALE`, default
  2; ExhaustingTests' 1,255 s becomes 2,510 s); what still times out is `:interpreted-speed`, now `:kind :budget`.
- **JVS23**: ruled after the batch's build; `:frozen-core` and `:frozen-shadowed` stay deferred until then, and whatever of the frozen
  corpus still fails on the build goes back to the user.
- **JVS24 (a)**, in the batch: `dfa006ebc` jrt's `ClassLoader.getSystemClassLoader` honors `java.system.class.loader` as jdk26u's
  `initSystemClassLoader` does (the named class's public `(ClassLoader)` constructor, the application loader its parent, made once;
  `IllegalStateException` for a call while it is made), and `ClassLoader()` takes it as its parent; `b112d0339` `arbace.jvm.run` sets
  `java.class.path` and the property for a java run and takes the system loader as the run's (`Loader(ClassLoader)` reads the class
  path; `Loader.getResource` the parent's, else the class path's). On an executable before the batch the property is ignored and the
  run keeps a Loader of its own (checked on mac/next's: 38 of 40 essential tests pass, the 2 the batch's). The frozen corpus keeps its
  own loader. `:system-class-path` (t03295) `:pending`.
- **JVS25 (a)**: `three-ways` passes on two ways until JV5's `bin/javad`.
- **JVS26 (a)**: `c0cfd446e`. `bin/jvmi night whole [--record]` (`make jvmi-night-whole`): `make java` and every test run on
  `JVMI_EXE` under `bin/heavy-lock` (`HEAVY_MEM_GIB=18`, 6 jobs of `ARBACE_MEM_GIB=3`), judged by `test/jvm/eval.ae`, `--record`
  writing the java entry; once, at night, on the batch's build. Then `bin/jvmi night rotate [K]` (`make jvmi-night`) each night: the
  subset of `test/jvm/subsets.edn` and slice K of the rest (gate.plan's `slice-of`; default the day's), judged `--partial` (the run's
  ids against the record, no count of cases). The subsets by the gate's one rule (`test/jvm/subsets.ae` over `gate.subsets`, GD2),
  per part of java-check's interp level: the controls' subjects, the ids the classes name, the ever-failed (`failed-ever.tsv`'s
  `jvmi-java.PART`), one per `:match` class of the record's java non-passes and the essential list, each area filled to a fifth by
  SHA-256 (`bin/jvmi subsets [--check]`): 828 of 3,326 tests, a night's list about 1,195 (some 5.5 hours at the whole run's pace).
  Rerun `bin/jvmi subsets` after the whole run's record (its non-passes' representatives join K). Written, not run.
- **JVS27 (a)**, in the batch: `c68f1be7f` the verifier's liveness (`BytecodeVerifier.deadSlots`: a backward fixpoint over the
  reference locals, a load a use and any store a definition, handlers' live sets joined; none for a method with jsr/ret or no
  invocation), computed once per method and kept with its code (`BytecodeCode.dead`), clears each invocation's dead reference locals
  and the operand stack above its top before the call. Checked on a renamed copy through the forms' interpreter: t04389's slot 4 dead
  at `System.gc` and live at `writeObject`; 401 methods of 60 java tests and 4,142 of the frozen jar with no liveness error.
  `:gc-reachability` (t04389) `:pending`.

**JVMS facts from b2j's fixtures** (JV8's, mac/jv8-fixtures 19b6a18d6, merged), in the batch, each its own commit:
`764a10fd6` putfield and putstatic of a boolean field narrow by `& 1` (JVMS 6.5, SE 9 onward, every class version, as HotSpot;
the loader's own `boxField`, `Compiler$CF$Rt/box` untouched); `0e4323b77` ireturn narrows by the method's return type (`& 1`,
i2b, i2c, i2s: `BytecodeCode.rt`, `retNarrow`); `a00c56cd0` invokeinterface on a receiver that does not implement the interface
throws IncompatibleClassChangeError before selection (HotSpot's "Class X does not implement the requested interface I"; a
receiver checkcast's host takes is one); `191ae16ed` jsr and ret under type checking in HotSpot's words ("Bad instruction: a8").
Returning with a monitor held stays as built (fixture monitor-held, `:unspecified`): JVMS 2.11.10 makes structured locking
optional; HotSpot's IllegalMonitorStateException at the return would need each frame's count of monitors entered, kept on every
monitorenter and monitorexit and checked at every return and unwind: not cheap enough for this batch, a note (built since,
2026-12-23, jvm-left-1223: only a method with a monitor instruction pays, doc/jvm/B2J.md §2, JVL-1). The record's
corpus `b2j` (`test/jvm/eval_fixtures_b2j.ae`): each fixture judged by expected.edn's JVMS expectation, never its `:loader-differs`,
with negative controls (18); 20 of 24 pass on mac/next's executable, the 4 the batch's (`:batch-unbuilt`).

With them the batch moves `gate_key` to `a3ebf456a8dc...` (`a3ebf456a8dccbcb3e5e5048ea7d794a520de4327e59f250eec4296b4a1ef7e3`), and with the JVMS facts to `e1b2f8d66f4e...` (`e1b2f8d66f4e887be05508de4f130a0f348c045847fa1df18af7a63c44ee001b`). Still
unbuilt: the batch joins the next key window, where `bin/jrt-convert verify`, the gate build, the re-record (`bin/jvmi check --record`)
and the night's whole run are the coordinator's.

**Estimate.** JV4 took about 1.5 days of a planned 4-8 without its build; its batch's build and re-record are a day of queue. JV6
5-10, JV7 3-6, JV8 6-12, JV9 2-3 days, unchanged: the builds pace them (each loader batch two Go-hosted builds, about 3.5 hours at
the queue's head).

## As built: JV5 (in progress, 2026-12-09)

On branch `jv5-1209` from `mac/next` `8297c190a`. alliin's decompiler (`jvm/alliin/`, harvested 2026-12-08: github.com/arbace/alliin
at `6b82f937`, `src/alliin.decompiler/share/classes`, 281 files) read into Java forms, its JVM oracle recorded once by hand, javac on
Arbace proved to build it as the JDK's javac does, and the program and the checks of the exit written. No key moved (`gate_key`
`7ba74610` as next's, runtime `1f8fd557`, the compiled namespaces' `b063f31c` as next's: `env -u ARBACE_HOST_EXE bin/arbace-go
--gate-key`, `bin/lib/version.bash`'s `arbace_aot_key`, in this worktree and in next's); no file under `arbace/`, `go/`, `overlay/`, `jdk/` or `bin/lib/` changed. Nothing of /root/alliin or /root/jdk26slim was
read or run: everything came from the harvest in the repo; jdk26u's image was run read-only, as the oracle.

**The tools.** `bin/javad` (JVS14's name, alliin's launcher's):

- `vendor convert [OUT]`: the archive extracted into `.tmp/javad/src` and every member checked by its `.sha256`; each file's header
  names alliin's path (`--origins`); the vendoring tools' read (`repr_java_vendor_read`: `--no-javac`, a file that meets what only
  javac answers read again by javac), on javac's tool executable. In chunks of whole packages (`JAVAD_READ_CHUNKS`, default 8; the
  packages by their bytes, each to the lightest chunk), each chunk under `bin/heavy-lock` by itself (`JAVAD_CHUNK_GIB`, default 5),
  a chunk read before by the same reader, options and archive taken again (`.tmp/javad/convert/chunk-I.ok`): one process over the 281
  files passed a 12 GiB cap (the whole read accumulates); a package's namespace file lists the classes read with it, so a package is
  never split. module-info's form (`defmodule`, a no-op in Arbace) goes to `jvm/alliin/module-info.ae`, beside the program's `java/`:
  the program is built on the class path, as `bin/java-project` leaves module-info out. The provenance `jvm/alliin/forms.edn`.
- `vendor verify`: the read again into `.tmp/javad/verify`, compared byte for byte, the provenance but its `:host` line.
- `build`: `bin/arbace-go --build-program jvm/alliin` under the big lock (`HEAVY_MEM_GIB` 40 by default: the samples' program
  builds peaked at 30 GB a process, 42-52 GB a tree, in the gate's passes of 2026-11-20). `jvm/alliin/program.edn`: `:main-class
  decompiler.main.decompiler.ConsoleDecompiler`, `:name "javad"`. The program directory is `jvm/alliin/` itself (§12.1 named
  `jvm/programs/javad/`): a program's key hashes its directory's files (`find -type f`), so a `java/` linked from elsewhere would
  leave the forms out of the key.
- `check [p1] [self]`: the exit, against the oracle's record (below).
- The Makefile's `javad-convert`, `javad-verify`, `javad-build`, `javad-check`; the cache row `.tmp/javad` (`test/gate/caches.edn`).

**The oracle, by hand** (`test/jvm/alliin/oracle-jv5.edn`; the oracle tier's, JVS19 (a), never a check). jdk26u's image at
`baf63fbe4` (26.0.2.1-internal), read only:

- Built from the vendored text as alliin's `make/make.sh:40` builds it (`javac -g --module-version 0.1 --module-source-path
  'src/*/share/classes'`, the module alone): 445 class files in 11.9 s. The harvest's caveat (`results.edn`: alliin's last build was
  one commit stale) is answered: this build is of `6b82f937`'s text.
- **The JVM's fixpoint holds at the harvest**: the 445 classes decompiled with `-g` give the 281 vendored sources byte for byte
  (manifest `984a0d23...`), 23.3 s, 4.3 GB peak.
- **The library matters.** alliin's console default `--include-runtime=current` reads the running JVM's classes through the `jrt:/`
  file system; Arbace's world has no jrt provider (`FileSystems.newFileSystem` throws `ProviderNotFoundException`, which `JrtFinder`
  does not catch: the default cannot run on Arbace). Without a library 207 of the 281 sources differ (raw iterators, erased
  diamonds). So both sides name it: `--include-runtime= -e=PLATFORM/java.base`, the own platform's java.base (javac on Arbace's,
  `jdk/javac/platform.sha256`), which on the JVM gives the default's bytes for every run recorded (`:same-as-default`).
- P1 (§4.5): the own platform's 7 `java/util/ArrayList*.class` give one `ArrayList.java`, plain 1,438 lines (`3ae17012...`) and `-g`
  1,434 lines (`e1380b6f...`).
- Without `--module-version` only `module-info.class` differs (manifest `34801a3b...`), and its self-decompilation is the same 281
  sources: the build `bin/javad check` makes on Arbace (below).

**javac on Arbace builds the decompiler as the JDK's javac does.** `bin/repr-java javac -g --module-source-path ... FILES` (javac's
tool `0c58be88`, `REPR_JAVA_STALE_OK=1`): 445 class files, **byte for byte the JDK javac's** (manifest `34801a3b...`), 14.2 s, 1.3 GB.
Two limits of the tool found: its launcher (`jdk.internal.jrt.javac.Main`) takes no `-m` ("--module requires an argument", then no
source files: the files are named instead), and `--module-version` fails (`Option$35.process`: `j2g: class java.lang.module.ModuleDescriptor$Version is
not in the closed world`). Both are javac's world's (`overlay/jdk/javac/`, `jdk/javac/`: the javac key), not changed here.

**The forms.** `bin/javad vendor convert` (javac's tool `0c58be88`, `REPR_JAVA_STALE_OK=1`; `JAVAD_READ_CHUNKS=12`): 281 Java
files, 281 converted, 0 failed, 0 javac errors, 0 unreadable; 267 read natively, 14 read again by javac (a conditional's arm naming
its pattern binding 8, calling with it 4, a generic method's call in an argument context 1, `:names/hoist` no symbol 1: JN9's
declines). 315 files in `jvm/alliin/java/` and `module-info.ae`, manifest `f8310c14...` (`forms.edn`). The chunks' reads took
13.6 s to 172 s and 1.2 to 7.0 GB each, 397 s of reading in all (one process over the 281 files passed a 12 GiB cap: the read
accumulates). **One file is pathological**: `decompiler/modules/decompiler/exps/AssignmentExprent.ae` is 45,222,146 bytes and
375,708 lines from 138,171 bytes of Java; its method `inferDefinitionGenerics` (the Java's lines 2305-2531, 23 `return;`) is
372,665 lines. repr/java's `cond-form` (`arbace/repr/java/convert.ae`, "A branch may be repeated") converts `x instanceof T t &&
c` as `(if-instance [t x] (if c THEN ELSE) ELSE)`, its else branch once per conjunct, and the method nests such tests in each
other's else branches (alliin's decompiled style: `else if (source instanceof VarExprent param && source == right && ...)`, 8
copies; the `local` test inside it, 31): the else branches multiply. The other 314 files are 7.2 MB (52 MB in all, 2.1 MB
gzipped). The forms are what the converter makes, committed as they are; the fix is the converter's (below). `bin/javad vendor
verify` (8 chunks against the committed read's 12: the chunking does not change a file's forms) remade them byte for byte, 7 min
14 s, peak 7.1 GiB.

**The world's gaps** (Arbace's java.base, not alliin's: each needs a key window, none made here):

- **`java.lang.module`** is not in the world (no `jdk/forms/java/lang/module/`): `ModuleDescriptor` with its `Modifier`,
  `Requires$Modifier`, `Exports$Modifier`, `Opens$Modifier`, `Version` and `Builder` (`newModule`), `ModuleFinder` (`ofSystem`),
  `ModuleReader`, `ModuleReference`. alliin reads and writes module descriptors with them (`StructModuleAttribute.asDescriptor`,
  `ClassWriter`'s module-info, `ModuleBasedContextSource`, `ClasspathScanner`, `JrtFinder`): the self check's `module-info.class`
  needs them. The interpreted probe (below) stops on it: `java-check: load-failed: Unknown type: ModuleDescriptor`. It is also
  javac's tool's gap (`--module-version`: `ModuleDescriptor$Version is not in the closed world`): one gap, two keys (the runtime's,
  `gate_key`; javac's world, the javac key).
- **`ForkJoinPool`'s worker factory**: `ContextUnit.save` (every decompilation) makes `new ForkJoinPool(threads, namingScheme(),
  null, true)` with a `ForkJoinPool$ForkJoinWorkerThreadFactory` making `ForkJoinWorkerThread` subclasses. jrt's pool
  (`go/arbace/jrt/forkjoin.ae`) is hand-written and has neither the interface nor those constructors: "The worker factory (the two
  constructors that take one, defaultForkJoinWorkerThreadFactory, getFactory) waits for JBS6's jdk26u pool"
  (doc/go/JAVA-BASE-SURVEY.md, JBS6). The probe: `java-check: load-failed: Unknown type: ForkJoinPool$ForkJoinWorkerThreadFactory`.
- **`jrt:/`**: no file system provider for it (`FileSystems.newFileSystem(URI "jrt:/")` throws `ProviderNotFoundException`),
  so alliin's default library cannot be read on Arbace; the invocation names the platform's java.base instead (above), and the
  oracle records that it gives the default's bytes. Not needed for the exit; a provider over the own platform's modules would let
  javad run with its defaults.

A static census agrees: of the 102 JDK classes the forms import, the 9 found nowhere in `jdk/forms/`, `overlay/jdk/` or jrt's
hand-written Go are the `java.lang.module` ones and `ForkJoinPool$ForkJoinWorkerThreadFactory`. Members missing from classes that are
in the world are j2g's to list (`:unavailable`), at the program's build.

**The converter's gap**: `cond-form`'s repeated else branch (above) makes one 45 MB file. The fix is repr/java's (in the javac key:
the reader is compiled into javac's tool, and `jdk/` would be read again): when the else branch would be repeated and is more than a
leaf, emit it once (a `label` the then branch leaves with `break`, or the test's value bound first), as the converter already declines
to fold an `if` whose rest would be repeated (`dup-sides`).

**The interpreted probe** (JVS16 (b), the fallback): `test/java/run.ae` on `be3d7933`'s executable (the runtime `1f8fd557`, the
checkout's) with `ARBACE_PATH=jvm/alliin/java`, P1's invocation. It stops at the first gap, at definition: ForkJoinPool's factory;
with `ContextUnit`'s pool made `new ForkJoinPool(threads)` in a scratch copy (`.tmp/interp/forms`, never committed), at
`ModuleDescriptor`.

**The program's build** (`bin/javad build`, under the big lock at 40 GiB, 18:06-19:31 on the gate's build of the checkout's key,
`ARBACE_GATE_EXES/7ba746101d6c14baf188`, its compiled namespaces `b063f31c`): **failed at the print**, after 1 h 25 min, peak RSS 35.6
GB. The goi table and j2g ran: 48,258 classes analyzed (311 s), 48,108 reached with 215,938 methods (1,833 s), translated in 1,691 s,
5,774 files; the program's 277 classes in `jp_1`..`jp_3` and `jpdyn*`, j2g warning that the component of
`decompiler/api/java/JavaPassRegistrar` (209 classes, 52,131,417 bytes of Java forms, the 45 MB file among them) "would make an object
of about 3701330607 bytes, near Go's 4 GiB". Then repr/go's printer stopped: `OutOfMemoryError at java.lang.StringBuilder/append
(stringbuilder.ae:357). Requested array size exceeds VM limit`, in `print_code`'s nested `if_stmt`/`stmt_list` (one Go file's text
past the 2^31 a Java array holds). The converter's gap is the build's first blocker. j2g's report (kept in
`.tmp/javad/build-1209/report.edn` with the logs; the 1.8 GB build directory removed) lists the world's gaps as the probe found
them, nothing else of alliin's:

- 9 classes whose analysis failed: `StructModuleAttribute`, `ModuleBasedContextSource`, `JrtFinder` and its
  `JavaRuntimeModuleContextSource`, `ClasspathScanner` and its `ModuleContextSource`, `ConsoleDecompiler` (`java.lang.module`);
  `ContextUnit` (`ForkJoinPool$ForkJoinWorkerThreadFactory`); and `StructContext` ("No matching method isOwn": the method
  reference `ContextUnit::isOwn` to the failed `ContextUnit`, a consequence);
- 4 methods refused (`ClassWriter`'s module-info writers and `StructGeneralAttribute.init`: `StructModuleAttribute`'s members);
- 323 methods with missing parts: 206 from `StructContext`'s failure (it holds the decompiler's classes: nearly every path), 15
  from `java.lang.module`'s (with the 3 refused), 1 from `ContextUnit`'s; the other 101 the runtime's own (`VarHandle` 54, `MhUtil`
  19, ...: classes of the shipped build that name what the world cuts, as in every program).

So the build, once it prints, would run only up to `ContextUnit`: the two world gaps stop every decompilation, as the probe showed.

**Not done yet, and the next step.** The exit needs the world's two gaps filled (a key window: `java.lang.module` into the closure,
in java.base's world and javac's; jrt's `ForkJoinPool` factory constructors or JBS6 (b)'s jdk26u pool), then, on the program built
again:

    bin/javad build                              # under the big lock, HEAVY_MEM_GIB 40
    JAVAD_EXE=target/arbace-go/programs/javad/amd64/javad bin/javad check p1 self

`check p1` compares P1's two outputs with `oracle-jv5.edn`; `check self` compiles the vendored sources by javac on Arbace (445
classes, their manifest the JVM javac's), decompiles them `-g` (the 281 sources byte for byte) and compiles that again (every class
file equal). The converter's gap comes first (the print cannot hold its file): fixed in repr/java, `bin/javad vendor convert` remakes the forms
and `forms.edn` (about 7 MB in place of 52), and the build is tried again.

## As built: JV5's gaps (2026-12-09, branch `jv5-gaps-1209`)

On branch `jv5-gaps-1209` from `mac/window-1210` `1b5ffdcb5` with `mac/jv5-1209` merged. The three gaps above that block JV5's
build, each in its own commits.

**A. The converter's repeated else branch** (`arbace/repr/java/convert.ae`, `print.ae`; doc/classes/SPEC.md §5.8, "An else
branch emitted once"; the javac key: the reader is compiled into javac's tool). An if statement whose condition has patterns and
whose else branch would add more than 20,000 characters of Java text (the branch's text, its own repetitions counted, times its
copies less one; the source positions, the same for javac's trees and the native parser's) emits it once after a label the then
branch leaves: `(label :once-N TEST ELSE)`, TEST cond-form's tests with `(do)` at the else's places and the then branch as `(do THEN
(break :once-N))`; the printer unfolds the label back into the source's `&&`. Only the else (the printer folds `&&` chains, not
`||`).

- *The rule's ripple, measured before choosing it*: emitting every repeated non-leaf else once would change 89 if statements in 65
  files (jdk/ 10, javac's world 6, jdk26u's other sources 19, its tests 26, the repository's Java 4): every committed corpus would be
  read again. The bound keeps them as they are: the largest repeated else in jdk26u's sources and tests (5,485 files with a
  pattern `instanceof`) and the repository's Java (160 files) is 2,208 characters (jdk.compiler's `Gen.java`), and the largest
  repetition of both branches with the condition (what a printed if could carry in its else) 2,368: a ninth of the bound. In
  alliin six if statements switch (`AssignmentExprent` 5, `InvocationExprent` 1). `bin/repr-java check`: only the new sample
  changed.
- *The sample* `test/repr/java/java/sample/OnceElse.java`: seven nested pattern tests in a method that returns a value and in a
  loop's body (the then branches fall to the loop's next turn), two labels each. `bin/repr-java roundtrip --corpus samples --text`:
  forms 30 and ae 30 pass, OnceElse at every level (its class files javac's byte for byte), recorded in
  `test/repr/java/roundtrip/samples{,-text}.edn`; `front-check --corpus samples`: the native trees' forms equal javac's.
- *alliin's forms* (`bin/javad vendor convert`, javac's tool `0c58be88`, `REPR_JAVA_STALE_OK=1`, the converter from the checkout):
  52 MB to 7.4 MB, `AssignmentExprent.ae` 45,222,146 bytes to 506,059, `InvocationExprent.ae` to 325,907, the other 313 files
  unchanged; `vendor verify` byte for byte. Printed back (`bin/repr-java print jvm/alliin/java`) `AssignmentExprent.java` compiles
  with the other vendored sources (javac on Arbace, rc 0).
- *Limits found.* (1) The printed alliin is not javac's classes byte for byte: 41 of `AssignmentExprent`'s 119 methods differ at
  `-g:none`, the five once labels all in one of them, the rest the printer's known classes (`?:` as if and return, a pattern test's
  shape), and 74 javac errors in 20 other printed files (erased generic casts, `(List) m.get(k)` iterated as `VarType`): the
  printer on alliin is its own work, not JV5's. (2) The bound is measured on the text, so a file whose printed text re-shapes a
  repeated branch can cross it when read again: `AssignmentExprent`'s `if (source instanceof InvocationExprent captured && ... ||
  source instanceof FieldExprent capturedField && ...)` (its else 11,610 characters in the source) is printed as `if (A && b) T
  else if (C && d) T else E` (the printer does not fold `||`), whose outer else, the second test with the copy of T, measures
  34,219: read again it takes a once label, so alliin's forms round trip differs there (not a check of any gate step; every
  committed corpus is below a ninth of the bound in either shape). The fix is the printer's: fold a test tree whose leaves are
  one then and one else back into `||` and `&&`. *Closed by queue 636 (2026-12-10, branch `printer-fold-1210`)*: print.ae's
  `fold-cond` finds an expanded condition's two leaves and the `&&`, `||` and `!` over its tests, kept only when the forms
  cond-form and simplify make of it are the forms printed (an if statement's with a `||` or an inner `!`, a once label's, a
  `?:`'s and a pattern value's of two tests or more); `AssignmentExprent`'s if prints as the source's `||`, and its printed
  text read again without javac (`bin/repr-java read --no-javac`) gives the committed forms byte for byte (`REPR_JAVA_PRINT_FOLD=0`
  prints as before; `=values`, the statements' fold off, gives a sixth once label read again).

**C: ForkJoinPool's worker factory** (alliin's `ContextUnit` makes its pool with
`new ForkJoinPool(n, factory, null, false)`, its factory naming the threads). jrt's own pool (`go/arbace/jrt/forkjoin.ae`) takes
the four-argument constructor (an `IllegalArgumentException` for a parallelism under 1, an `NPE` for a null factory) and keeps
the factory, the handler and the mode (`getFactory`, `getUncaughtExceptionHandler`, `getAsyncMode` answer them);
`ForkJoinPool.ForkJoinWorkerThreadFactory` is jrt's interface and `DefaultForkJoinWorkerThreadFactory` its class, with the static
`defaultForkJoinWorkerThreadFactory`. A worker is the factory's thread when the pool's factory is not the default: its target the
task's runnable, its pool the pool, started (`startWorker` by way of `newWorker`); the default factory, or a factory that returns
null, gives jrt's own daemon thread with the pool's handler, as before (the JDK would leave the task queued for a later try; jrt
runs it). A factory's exception reaches the caller of `execute`/`submit`, the slot given back. `ForkJoinWorkerThread` is a
stand-in (`go/arbace/jrt/standin_forkjoin.ae`: its pool, `getPool`; the class j2g translates from the variant
`overlay/jdk/variants/ForkJoinWorkerThread.ae` replaces it in a program: the constructor names the thread by the pool's
`nextWorkerThreadName`, takes its handler, a daemon; `run` is `onStart`, Thread's `run`, `onTermination`; no work queue, pool
index 0) and in `arbace/j2g/model.ae`'s class-supers, so that a world holding it without a subclass still has its interface
(`bin/j2g --tests --slice 'java/util/concurrent/ForkJoinWorkerThread.*'`: rc 0, `ForkJoinWorkerThread_I` present, no
`J2g_Missing`). The manifest (`test/jrt/manifest.ae`'s two entries, `bin/jrt manifest --api`: no edge member jrt does not define).
`TestForkJoinFactory` (`bin/jrt test --arch amd64 --package jrt -run 'TestForkJoin|TestJB5Pool'`): the factory's worker
(`custom-1`, a `ForkJoinWorkerThread`, in the pool), a null from the factory (jrt's worker), a throwing factory (the exception at
`execute`, the pool terminating), a null factory, the default factory's threads (daemons named `ForkJoinPool-`). Left: the
ten-argument constructor (JBS6's), and B, `java.lang.module` in the runtime's and javac's worlds, after window-1210's JB3.

## As built: JV9's light part (write-ahead, 2026-12-10)

Queue 639, on branch `jvm-row-1210` from `27cf7ca91` (next `59b8567e2` with `jv4-1209` and `jv8-b2j` merged). Light: stage 0, the
records as they are, no run of a corpus, no record written. Nothing touches `test/reap/cells.edn`, `test/crops/crops.edn` or the
goal's numbers (JVS2 (a)); `gate_key` stays `e1b2f8d66f4e...`, the base's.

- **The reader**, `test/reap/main.ae`'s `:jvm-records`: a record by corpus (`{CORPUS {:files|:cases N :pass N ... :non-pass [[ID
  RESULT REASON] ...]}}`) or by section (`:sections`, the format checks' `{:own {...} :recorded {...} :non-pass [[NAME VERDICT CHECK
  STATED] ...]}`); `:pass-keys` (the corpora's format checks `[:ok :modules]`, the recorded mutants' `:agree`); each non-pass judged
  as its check's judge judges it, the class given with the entry (`:class-judged`): the source's classes with `:corpora` (eval.ae's
  lookup), then `:as-forms` (eval.ae's: a java case failing with its Java forms' result takes Java's interp class), then `:as-record`
  (eval_b2j.ae's `:as-classfiles`, the AOT routes' "as eval": a case failing with another record's result and reason takes that
  record's class); a part whose cases are not its passes and non-passes, or whose cases are not `:same-counts`' part's, a problem.
  Case by case against eval.ae's and eval_b2j.ae's own `class-of` over the records: eval 114 of 114 the same class; b2j's 6 the same,
  its 4 `:as-classfiles` resolved to the eval class they stand for, and one that neither can class from the records alone (below).
- **The classes files**, goi's format: `test/jvm/divergences.edn` (eval), `-aot.edn`, `-print.edn` (new, empty: each cell's sources
  take their own judge's classes, `divergences-eval.edn`, `divergences-b2j.edn`, `divergences-read.edn`, `-symbolic.edn`,
  `-checks.edn`, `-classfile.edn`, so that bin/reap and a check never class a case apart); `divergences-read.edn` stated in goi's
  format, `test/jvm/judge.ae` and `levels.ae` reading it beside repr/jvm's older shape (which bin/reap reads too, given a `:kind`).
- **The row**, `test/jvm/row/cells.edn` (read: roundtrip, symbolic, checks --corpora, checks, classfile-check beside; eval:
  `check-eval.edn` with `:as-forms`; AOT: JV7's and JV8's records with `:until`, `check-b2j.edn` beside; print: the round trip's and
  the symbolic layer's print sides), `crops.edn` (the crop, its controls' rules, its `:na-rules` entry), `independence.edn` (the five
  stages; the judge case-weighted, 223,912 own and 1,800 on HotSpot's record, 0.996); `test/jvm/row.ae splice-cells|splice-crops|
  splice-independence` writes a table's copy with them, checked to be the table plus the row: the JV9 commit's mechanics.
- **The AOT records' shape, proposed for JV7** (and JV8's `aot-b2j --record`): `test/jvm/check-aot.edn` and `check-aot-b2j.edn` in
  `check-eval.edn`'s format, a corpus an entry, `{:cases :pass :score :passes :message-differ :refused :non-pass [[ID RESULT REASON]
  ...]}`, the corpora eval's (`:same-counts check-eval.edn`: a corpus both hold has the same cases), RESULT eval's plus `unbuilt` (j2g
  or go refused the program) and `refused` (the decompiler or b2j), a reason prefixed by its route when the route fails before the run
  (`javad: `, `javac: not the same code `, `b2j: `, `j2g: `, `go: `); a failure with eval's result and reason takes eval's class.
  Proved on a fabricated record (eval's own as the AOT record): every non-pass "as eval"; one reason changed, in no class.
- **The fragment** `test/gate/crops/jvm.edn`, not spliced: `jvm-essential` (unit and the frozen jar's round trip: no javac, 2.5 GiB),
  `bytecode-check` a step, nightly `jvm-roundtrip`, `jvm-symbolic`, `jvm-checks`, `jvmi-check`, `jvmi-java` (rotated, inner heavy),
  `jvmi-b2j`; weekly `jvm-classfile`, `jvmi-java-whole`, and NO RECORD YET `jvmi-aot-b2j`, `javad-build`, `jvm-source`, `jvm-aot`.
  `gate.crops check` on a scratch splice (`:jvm` in `:new-crops`, half a share, `:crops 13`): 0 problems. Not measured: each
  `:mem-gib` from the figures above or an estimate, marked.
- **Scored apart** (`bin/crops-score --ref` on a scratch commit of the three spliced tables, the row's cells by `--input`):
  completeness 74.0% (read 100, eval 95.9 with the batch's 108 pending, AOT 0: no check yet, print 100), maturity 82.7% (91.1% with
  the fragment spliced), independence 99.9%.

Queue 640 (2026-12-10, the same branch; the user's (a) on 639's three decisions), light again, every key unmoved:

- **639-1 (a), the essential's pack.** `bin/repr-jvm pack make` makes `test/jvm/packs/essential.tar.xz`: bytecode-check's 24 class
  files, the samples' (javac-samples-java, -module) and java-jls's, by javac on Arbace (`bin/repr-java javac`, `REPR_JAVA_EXE`; the
  verifier tests' bytes from `bin/lib/jdk26u.bash`'s tree), each corpus held to `test/jvm/corpora.edn`'s pin or digest (`--accept`
  takes a corpus whose sources moved since its digest, printing its new `:count` and `:digest`), a deterministic tar.xz (the seed's
  recipe) with its pin `essential.sha256` and its members `essential.members` (sha256sum's lines, one a class file); `--javac CMD`
  makes a stand-in's into `.tmp`. `pack check`: the bytes against the pin, every member against its digest, no file beyond them,
  unpacked into `.tmp/repr-jvm/pack/SHA20`. The readers: the pack's corpora are read from the pack, before the host's made ones
  (`REPR_JVM_FROM_PACK`, default 1, so that every level reads the bytes its records were made of; 0: the pack only for a corpus
  absent here); `corpus make bytecode-check|java-jls` take
  the pack's when pinned (no javac, so bin/jvmi and bin/bytecode-check get theirs); `REPR_JVM_PACK` names another pack, taken as it is
  ("the named pack's"). The fragment's `jvm-essential` reads it (round trip with the frozen jar, symbolic, the format checks and the
  checks over the corpora, 2.5 GiB) and a new `jvmi-essential` runs the loader's bytecode corpus on the gate's executable (3 GiB,
  ESTIMATE). The pack is the main host's to make and commit. The samples' and java-jls's sources moved since JV0's digests (12-02):
  the samples gained `Binding*`, `Nil*` and `MrefVoid` (12-06), java-jls the six `JB5*` programs (12-07, 12-08), so the host makes it
  with `--accept` and re-records those corpora (corpora.edn's `:count` and `:digest`, the round trip's, symbolic's and checks
  --corpora's entries) in the same commit.
- **639-2 (a), the controls as data.** `test/jvm/controls-{read,symbolic,checks,eval}.edn` in `test/jvm/controls.ae`'s format (as
  MLIR's lists): each a control's case and the line its family's own judge must give it (`:expect`, or `:expect-match` where a count
  varies with the run); `_control/` a negative ("fails as it must"), `_check/` a positive ("passes as it must"); one whose subject the
  run does not hold is left, counted. The read and symbolic lists' subjects and the checks' bases are bytecode-check's files javac
  does not make (jdk26u's verifier bytes, J's forms), so each line is the same on every host and in the pack. The scripts run them
  beside the controls each run makes of its lists; judge.ae, levels.ae, checks.ae, checks_corpus.ae and eval.ae judge them.
  `checks --corpora` has its first controls (639's F8): a corpus file's verdict against another stated verdict, a module descriptor's
  against ok. `test/jvm/row/crops.edn`'s rules match the lists' data: maturity's controls item 7 of 7 (85.1%, from 82.7%).
- **639-3 (a), the class-file results kept.** `test/jvm/eval_b2j.ae`'s writer adds `:refs {ID [RESULT REASON]}` to a corpus's entry,
  the verdict each `:as-classfiles` row was judged against; `:jvm-records` takes them in place of the other record's row, and a kept
  verdict that record's classes do not class takes `:as-record`'s `:class-files` (eval_b2j.ae's `:as-classfiles`, `:kind :eval`,
  deferred in the AOT cell): `format-run/constant-value-instance/Hello` classed from the records alone (proved on a copy of the record
  with its `:refs`; a changed reason in them, in no class). `check-b2j.edn` is not rewritten: JV8's re-record writes `:refs` and
  drops the host path (the writer's fix, `748f642d1`).
- **639's F6, F4.** `:interpreted-speed` left `divergences-eval.edn`: no case of the records times out (D625-3 (a)); crops-score's
  problem is gone. `test/gate/caches.edn` has `.tmp/jvmi`'s row.

## As built: JV8's rest, the light part (queue 641, 2026-12-10)

On branch `jv8-rest-1210` from `27cf7ca91`, stage 0 the host (seed 2026-11-30), every run light (at most 3 GiB), no build.

- **Memory kept per definition** (`ab13f184a`, `arbace/classes/interp.ae`): the Java forms' interpreter named each lambda's class
  `Outer$$Lambda/N` from one count for the process, and jrt's registry kept every one (DefineDynamic), each holding its old class:
  about 1.4 MB a definition of bytecode-check's T2 lifted by b2j. N now counts per class and starts again when the class is defined
  again, so the registry replaces them. 60 definitions on stage 0: heap 535 to 620 MB before, 537 to 540 MB after; a control keeping
  each definition grows to 622 MB. The class-file loader has the same pattern (`Bytecode.lambdaKlass`, `$$Lambda/0x<n>`: the registry
  +20 classes and +1.56 MB a definition of jls/Lambdas), left to a loader batch.
- **ConstantBootstraps.invoke** in the loader (`aac047963`, `BytecodeCode.condyInvoke`, JVMS 5.4.3.6, jdk26u's
  `ConstantBootstraps.invoke` and `BootstrapMethodInvoker`; with an EnumDesc label in `switchIndex`), proven by `bin/j2g
  --analyze-only` alone (0 failures) until a build; and in b2j (`3ca03fd31`, `Rt/condy`), proven on stage 0 by the fixtures
  condy-invoke and condy-unknown and two mutants of `Rt` that fail them. `:condy-unresolved` is closed; jls/AnalysisGaps reaches b2j's
  next gap, an array type of ten dimensions (`:array-over-nine-dims`), and both ways' next, `java.lang.Enum$EnumDesc` absent from the
  world.
- **Array classes by name**: stage 0's jrt finds `[LC;` for a class its loader holds weakly only after `6dc7341dd` (not in stage 0),
  so b2j still gives its loader to a namespace's classes alone; no case of the record turns on it (java 428 of 428, jls 14 of 15).

## As built: JV6 (write-ahead, 2026-12-10, branch `jv6-1210`)

On branch `jv6-1210` from `mac/jv5-gaps-1209` `995424d18`. The source level's harness, its judges, records, classes and gate
fragment, proved on a stand-in for the decompiler; **javad on Arbace does not exist yet** (window-1210 merges JV5's gaps A, B and C,
then `bin/javad build`), so nothing is recorded: `test/jvm/source-results.edn` holds no module, and every judged run says "not
recorded" until javad's first whole run is recorded by hand. No key moved: `gate_key` `a7ad7bee`, `arbace_javac_key` `a112f354`,
`arbace_javac_rest_key` `9e9c8dc8`, `arbace_runtime_key` `2fb74558`, in this worktree and at the base (`env -u ARBACE_HOST_EXE
bin/arbace-go --gate-key`; `bin/lib/version.bash`, `bin/lib/javac-key.bash`); `test/gate/gate-key-crops-test.bash` passes. The
files: `bin/javad` (the verbs `source`), `test/jvm/source.ae` (namespace `jvm.source`), `test/jvm/{source-results,divergences-source,
subsets}.edn`, `test/jvm/source-essential.txt`, `test/gate/crops/jvm.edn` (not spliced), the Makefile's `javad-source` and
`javad-source-essential`. No file under `arbace/`, `go/`, `overlay/`, `jdk/` or `bin/lib/`.

**The pipeline** (`bin/javad source run [--standin] [--g G] [--rg RG] [--jobs N] [--only LIST] [--record] [nine|all|MODULE...]`),
per module:

1. *The variant* (`bin/javad source variant`): the module compiled again by javac on Arbace exactly as the own platform's build does
   (`jdk/javac/platform-build.edn`'s options and file list, checked against its `:files` and `:files-sha256`; the own gensrc of
   `ARBACE_GATE_EXES/platform-PIN20`) with `-g` replaced by `-g:G` (JVS12 (b); `vars` by default), into `.tmp/javad/platform-gG-KEY`,
   KEY the pin, platform-build.edn, G, javac's tool and jdk26u's commit. The nine modules at `-g:vars`, five at once: 91 s wall,
   about 2.4 GB a process (java.base 90 s). The decompiled input is the variant's class files (module-info.class aside): the local
   variable tables give the decompiler its names, as alliin's measure does (its rtg.jar is `-g:vars`).
2. *The decompile*: javad on Arbace (`JAVAD_EXE`, default `bin/arbace-go --build-program`'s `programs/javad/ARCH/javad`), alliin's
   invocation of JV5's record: `--include-runtime= -g -s -e=` the platform's other 67 modules, the module's directory as the input;
   under `bin/heavy-lock` (`JAVAD_DECOMPILE_GIB`, default 16, to measure) and a wall cap (`JAVAD_DECOMPILE_TIMEOUT`, 3,600 s). In
   slices when `JAVAD_DECOMPILE_SLICE=N`: N top-level classes a process by `-only=` (the whole module still the context). alliin keeps
   every result in memory until it saves, so java.base whole does not fit a 10 GiB heap (OutOfMemoryError in the decompiler's
   threads, after which its main thread waits for ever: the stand-in runs with `-XX:+ExitOnOutOfMemoryError`); with `-only=`
   alliin's directory saver is not asked for the package directories, so the harness makes them first (its `saveClassFile` fails
   with NoSuchFileException otherwise). Both are alliin's behaviours, so javad's. **Slicing is not neutral**: a class's output
   depends on the `-only=` set (below), so the records come from whole modules, a slice only where memory forces it.
3. *The recompile*: the decompiled sources of the judged classes' top-level classes, with the module's own `module-info.java` (the
   descriptor is not judged), compiled by javac on Arbace (`REPR_JAVA_EXE`) with the build's options and `-g:RG` (RG = G unless
   `--rg`), the decompiled tree the first root of `--module-source-path`'s pattern (`MIX/*:{gensrc}/*:...`; javac on Arbace's
   file manager refuses a module-specific `--module-source-path M=DIR`, below), `-implicit:none` keeping the original sources
   that fill what the decompiler did not write out of the output, `-Xpkginfo:always` (a `package-info.java` whose only
   annotations had source retention, java.net's `@SuppressWarnings`, decompiles to a bare package clause, for which javac's
   default writes no class), `-XDshould-stop.ifError=FLOW -Xmaxerrs 100000`. A decompiled file javac names in an error, or the
   decompiled file of a duplicate class, is taken out (its classes then `:refused` with javac's first error) and the module
   compiled again, at most `JAVAD_ROUNDS` (6) rounds.
4. *The judges* (`test/jvm/source.ae check`, on stage 0, `JAVAD_JUDGE_JOBS` shards), each class against the pinned platform's
   (`ARBACE_GATE_EXES/platform-PIN20/modules`, the build's `-g`) and the variant's file, through repr/jvm (`arbace.repr.jvm.full/
   decode`, `symbolic/lift`):
   - **same code** (the pass): javap `-p -c -constants`'s view as data, over repr/jvm's bare forms (`sym/bare`: the instructions'
     widths, `ldc_w`, `goto_w`, `jsr_w`, `wide`, set aside as the producer's choices, as javap's `#N` is): the class's flags javap
     shows (`0x2611`), names, super, interfaces, Signature; each field's flags (`0x00df`), name, descriptor, Signature,
     ConstantValue; each method's flags (`0x0dbf`), name, descriptor, Signature, Exceptions and its instructions and exception
     table, the labels nothing refers to dropped and the rest numbered in order. As alliin's `canon.py`, the references kept (javap's
     comment column): a call to another overload is another method. Not in it (as in javap's): the debug tables, the frames,
     NestMembers, MethodParameters, ACC_SYNTHETIC on members, the member order beyond each list's own;
   - **same class**: repr/jvm's code view (`sym/code-view`) but SourceFile, equal: the frames, max stack and locals, every
     attribute;
   - **byte for byte**: the recompiled file equal to the variant's (`-g:RG`'s) file.
   A pass's LEVEL is `:ident`, `:same` or `:code`; its causes below the next level (`:debug` the local variable tables' entries,
   `:pool-order`, `:frames`, `:max`, `:flags`, attribute names); a non-pass is `:code-differs` (with the first method whose code
   differs), `:class-differs`, `:refused`, `:no-source` (the decompiler wrote no file, or failed: its first exception), `:absent`.
   The variant column says whether the variant is the pinned class's same class (JVS12 (b)'s premise: 9,857 of 9,857 on the nine).
5. *The negative controls* (`test/jvm/source.ae control`, every run): for the first 12 recompiled classes, same code against the
   next class's pinned file, same code with one reference changed, same class with the last non-debug attribute dropped (else the
   minor version), byte identity with one byte changed: 48, each must fail; the judgment fails a run where one passes or none ran.
6. *The judgment* (`test/jvm/source.ae judge`) against `test/jvm/source-results.edn` (per module the counts, then a row a class:
   `[NAME :pass LEVEL "CAUSES"]` or `[NAME RESULT "REASON"]`), every non-pass in a class of `test/jvm/divergences-source.edn`
   (`:results`, `:names`, `:match`). `--record` rewrites the run's modules (whole modules only, never `--only`, never the stand-in's
   into this file); `--only LIST` (MODULE/PATH.class a line; `#` comments) judges what ran, row by row against the record.

**The stand-in** (`--standin`, `JAVAD_STANDIN=1`; off by default): alliin's decompiler built from the harvest
(`jvm/alliin/alliin-decompiler-6b82f937.tar.xz`) by jdk26u's javac into `.tmp/javad/standin`, its module's manifest JV5's oracle's
`:build-no-version` (`34801a3b...`), run on jdk26u's JVM read only (`-Xmx${JAVAD_STANDIN_HEAP:-6g}`). javad on Arbace is meant to
write the same bytes (JV5's exit: its output byte for byte alliin's on the JVM), so the stand-in's results are a forecast of javad's,
not a record: its runs write `.tmp/javad/source/standin-*/standin-results.edn`, and the judge refuses to record them into the
committed file.

**On the stand-in** (amd64, 2026-12-10; javac's tool `javac-8abb02f3ced136091975`, the judges on stage 0; the controls 48 of 48
failing in every run):

- *-g against -g:vars*: java.compiler decompiled from the pinned platform (`-g`) and from the variant (`-g:vars`): the 129 sources
  byte for byte the same (alliin's finding again: the line tables do not reach the output).
- *java.compiler whole*: 156 of 156 same code, 156 same class, 154 byte for byte (2: `:debug`); 25 s wall (decompile 1.9 s, recompile
  13 s at 1.7 GB, the judges 3 s).
- *A slice of java.base* (1,518 classes: `java/io`, `java/util/{regex,zip,stream,function,concurrent}`, `java/time`, `java/text`,
  `java/net`, `java/lang/invoke`, each package's own classes): 1,517 same code, 1,489 same class, 1,302 byte for byte; one
  `:code-differs` (`MergeCollation`, below); 54 s (decompile 11 s at 6.3 GB, recompile 23 s at 2.6 GB, the judges 19 s in 8
  processes).
- *The short list* (`test/jvm/source-essential.txt`, 264 classes): 264 same code, 263 same class, 258 byte for byte; 28 s.
- *The nine modules* (9,857 class files), three runs:

| run | same code | same class | byte for byte | non-pass |
|---|---:|---:|---:|---|
| A: `-g:vars`, slices of 500 (java.base's first slice again at 50; judged with the bare view) | **9,744** (98.85%) | | | 19 `:code-differs`, 94 `:no-source` |
| B: `-g:vars`, slices of 50 | **9,713** (98.54%) | 9,637 | 8,692 | 19 `:code-differs`, 31 `:refused`, 94 `:no-source` |
| C: alliin's measure (`--rg none`: `-g:vars` decompiled, both sides `-g:none`), slices of 50 | 9,713 | 9,637 | **9,356** | as B |

  C judges same code against the `-g:none` variant, as alliin's measure does (its reference is the originals at `-g:none`): javac's
  code itself differs between `-g` and `-g:none` (judged against the `-g` platform, 148 more classes of the nine differ, the one
  examined, jdk.jlink's `DefaultImageBuilder`, by its invokedynamics' bootstrap indices alone: the BootstrapMethods' order; against
  the `-g:none` variant none of them does), so `--rg none` takes the variant as the reference.
  Per module in B: java.compiler, jdk.internal.opt, jdk.jartool, jdk.jdeps, jdk.jlink, jdk.unsupported, jdk.zipfs 100% same code;
  jdk.compiler 1,563 of 1,608; java.base 7,334 of 7,433. Byte identity's causes in C (`-g:none`): `:pool-order` 280, `:frames`
  70, `:InnerClasses` 5, `:NestMembers` 1, `:frames-or-widths` 1 (alliin's 363: 307 pool order, 55 StackMapTable, 1 NestMembers);
  in B also `:debug` 742 (the local variable tables' entries in another order: a decompiled block declares its locals in another
  order). The variant `-g:vars` is the pinned `-g` class's same class for every class (JVS12 (b)'s premise). The non-passes:

  - *19 `:code-differs`, the decompiler's*, classed in `test/jvm/divergences-source.edn`: `:append-charsequence` (18:
    `java.text.MergeCollation`, `jdk.internal.classfile.impl.AnnotationImpl$AnnotationElementImpl`, 16 of jdk.compiler) and
    `:compound-concat-array` (`sun.security.tools.keytool.Main`). Both come from the JDK build's `-XDstringConcat=inline`
    (java.base, jdk.compiler, jdk.jartool of the nine; `jdk/javac/platform-build.edn`): an operand that is a CharSequence appended
    by `append(Object)`, printed without a cast so javac picks `append(CharSequence)`; `a[i] += ...` rebuilt as `a[i] = a[i] + ...`
    (no `dup2_x1`). alliin's own measure never met them: its rtg.jar is compiled without that option (indy concatenation).
    `java.nio.ByteBuffer`'s only difference, `ldc` against `ldc_w`, is the pool's order: same code over repr/jvm's bare forms.
  - *31 `:refused` (B and C only), the slices'*: at slices of 50 jdk.compiler's `Attr` (29 class files) prints `Resolve`'s nested
    `InapplicableSymbolError` unqualified ("cannot find symbol") and java.base's `CompactNumberFormat` (2) a `Format.Field` where
    a `NumberFormat.Field` is needed; at 500 both pass (A: 26 byte for byte, 5 same class). Not classed: an artefact of slicing.
  - *94 `:no-source`, the stand-in's heap*: `java.lang.Character$UnicodeScript` alone exhausts an 8 GiB heap (alone, one prefix
    `-only=java/lang/Character$UnicodeScript`, 10 s to the OutOfMemoryError; its 49,758-byte class holds the script table's
    static initializer), and with it its slice (`java/lang/Character` matches every `Character*` class by prefix). A 20 GiB try
    waited on the big lock and was withdrawn. Not classed: javad's own memory decides it.

  So, on the stand-in, **9,744 of 9,857 same code with whole contexts, every other class either decompiled and recompiled to
  the same code or classed (19), but for `Character`'s 94**, and byte identity at alliin's measure 9,356 of the 9,732 that ran
  (alliin's 9,499 of 9,862 on its rtg.jar, without inline concatenation).

**javac on Arbace refused no file the decompiler wrote with a whole context** (A: every module in one round); the 31 refusals
of B and C are the slices' (above). The recompile gaps by cause, on the stand-in: none of javac on Arbace's own; the round loop and
`:refused` wait for javad's output.

**The costs** (the stand-in; javac on Arbace and the judges are javad's run's too), the nine's 9,857 classes: the decompile 254 s
(A, slices of 500, 8 threads: 26 ms a class; B's slices of 50: 354 s, 36 ms) at up to 8.9 GB a process; the recompile 238 s
(24 ms a class, one module at a time, javac's peak 3.5 GB on java.base); the judges 94-146 s in 6 processes (10-15 ms a class of
wall); the variant 91 s for the nine at 5 at once (once per key); a run 634-702 s wall. **The budget**: the 68 modules hold about
27,700 class files, 2.8 times the nine: the variant about 13 minutes serial (`platform-own`'s 782 s) once per key; the recompile
about 11 minutes, the judges about 5 minutes at 6 processes; the decompile 12-17 minutes at the stand-in's speed, times javad on
Arbace's factor F against HotSpot (to measure at the first javad run: javac on Arbace's java.base build, 84-90 s, is the nearest
known figure; F of 3 to 10 gives 35 minutes to 3 hours). The whole source level: **about 30 minutes plus 12-17 x F minutes**, the
nine about a third of it; under the big lock for the decompile (javad's peak to measure; the stand-in's 8.9 GB a 500-class slice,
over 10 GB for java.base whole). Rotated nightly (a seventh of the nine plus the subset) about 5-10 minutes plus the decompile's
seventh; weekly whole. JVS18's half a crop's share holds if F is at most about 5.

**Gaps outside the crop's paths** (reported, not fixed here):

1. *javac on Arbace's file manager* (`jdk.internal.jrt.javac.FileManager/setModuleSourcePath`,
   `overlay/jdk/javac/jdk.compiler`'s jrt Java, the javac key): `--module-source-path M=DIR` (the module-specific form, JEP 261) is
   refused, "unsupported --module-source-path entry". The harness puts the decompiled tree first in the pattern form instead
   (only the module under test lives there), which gives javac the same search order.
2. *javad on Arbace*: JV5's gaps A (landed on `jv5-gaps-1209`), B (`java.lang.module` in the runtime's and javac's worlds, after
   window-1210's JB3) and C (landed), then the program's build (JV5's first failed at repr/go's print, a 4 GiB string).

**Open questions for the main session** (the fragment's header): (1) how the gate knows javad's program: a host `:javad` by its
executable, or a `:kind :build` step (`bin/javad build`) beside `javac-tool` whose output names `JAVAD_EXE`; (2) the essential
tier builds neither javac's tool nor javad's program, so `jvm-source-essential` is nightly (the chain `jvm-full` after `javac-tool`)
unless JV9 puts a build in the essential tier; (3) the class count: the nine modules of the own platform hold 9,857 class files
besides their 9 module-info.class, alliin's measure 9,862; its list is not in the harvest (`test/jvm/alliin/` holds the counts, not
the names), so the 5 are unreconciled; the exit criterion should read "every class file of the nine" (9,857 here).

**Commands once javad exists** (javac's tool at the checkout's `arbace_javac_key`, `REPR_JAVA_EXE`; the own platform built, as
`bin/javac-vendor platform-own` leaves it):

    export REPR_JAVA_EXE=$ARBACE_GATE_EXES/javac-KEY20/arbace-javac
    bin/javad build                                         # javad on Arbace (heavy, under the big lock)
    bin/javad source variant --jobs 4 all                   # the -g:vars variant, 68 modules (about 13 min serial)
    bin/javad source run --only test/jvm/source-essential.txt   # the short list first
    bin/javad source run --record nine                      # the exit's nine, whole modules; then classes for every non-pass
    bin/javad source run --jobs 2 --record all              # the 68 (JAVAD_DECOMPILE_SLICE only if javad's memory forces it)
    bin/javad source run --g vars --rg none nine            # alliin's own measure (both sides -g:none), not recorded
    bin/gate-subsets crops                                  # after the splice: test/jvm/subsets-source.edn's :subset-source

**As built: the decompiler's two classes fixed (queue 644, 2026-12-10, branch `jv6-concat-1210`, write-ahead).** Both are fixed
in alliin's sources, as **Arbace's patch series** `jvm/alliin/patches/` (unified diffs against the archive's tree, applied in
order with no fuzz by `bin/javad` before every read and every build from the sources: `vendor convert` and `verify`, `check
self`'s round 0, the stand-in; each patch's SHA-256 and the series' digest in `jvm/alliin/forms.edn`'s `:patches`; the forms'
headers name the patches that change their file). The stand-in is then the patched build, `.tmp/javad/standin-pSERIES16`, named
by the series' digest, after the unpatched one is held to JV5's oracle as before (`JAVAD_STANDIN_PATCHES=0`: the unpatched;
`JAVAD_PATCHES_SKIP=NNNN`: without a patch, the negative controls). `0001-append-narrower-overload`
(`InvocationExprent.appendParamList`): a reference argument is cast to the called method's parameter type when another overload
of the same arity is applicable to the written arguments by subtyping and more specific than the called one
(`getAmbiguousParameters`, when no candidate takes the argument's type exactly, flagged only javac's ambiguities);
`0002-compound-concat-inline` (`SecondaryFunctionsHelper.updateAssignment`, `ConcatenationHelper.inlineBuilderOperands`,
`compoundRemainder`): a StringBuilder chain of javac's inline shape whose first operand reads the written array element or
instance field through the duplicated stack values becomes `a[i] += rest`. On the stand-in over the nine (java.base's first slice
of 500 again at 50, as run A): **9,763 of 9,857 same code**, the 19 now same code (7 byte for byte, 9 same class, 3 same code only: frames),
no other class's output or row changed (the decompiled sources of the nine differ in the 18 files of the 19 alone: 29 casts and
one `+=`), the 94 `:no-source` (`Character`'s, the stand-in's heap) as before; `test/jvm/divergences-source.edn` holds no class.
The patched sources stay alliin's self-decompilation fixpoint (281 of 281 byte for byte on the patched stand-in) and P1's outputs
stay the oracle's. Their repros, each with a control: `test/jvm/source-repros/` (`bin/javad source repros`).

## As built: JV7's light part (write-ahead, queue 645, 2026-12-10, branch `jv7-1210`)

The decompiler route's AOT level as a harness, its record's judge and controls, proved light on the VM; the programs are built and
run on the main host. Every key unmoved (jvm/ and test/jvm/ crop paths; bin/jvmi, bin/javad and the Makefile in no key).

- **The verb**, `bin/jvmi aot [--plan] [--route-only] [--standin] [--only LIST] [--jobs N] [--record]` and `aot --judge RESULTS...`
  (its header the contract; `make jvmi-aot`, `jvmi-aot-route`). In bin/jvmi, not bin/javad: the eval cases, their plan, the run's
  judges (run_java) and aot-b2j's shape are there; bin/javad gives the decompile alone (`bin/javad decompile [--standin] IN OUT`, a
  class path directory decompiled as the source level decompiles a module). Its steps, each failure the case's row with its
  stage's prefix (the survey's shape, with `repr/java: ` added for the read): 0. the decompiler's input, the case's sources compiled
  again with `-g` before the test's options (`JVMI_AOT_G=g`, DECISION 645-1 (a)); 1. `javad: `; 2. `javac: refused ...`; 3. `javac:
  not the same code ...` (test/jvm/source.ae check against the eval's class file, gating by default, `JVMI_AOT_SAME=beside` lists
  it in `not-same.tsv` and goes on); 4. `repr/java: ` (`read --check --no-javac`, javac's tool the fallback; the native reader's
  declines kept); 5. a `--build-program` directory per case (`program.edn` `:main-class`, `java/` the forms); 6. java-check's compiled
  level's shards over the routed (java.check's `shards`, `merge`, `refusals`, `goerrors` over `WORK/aot-dec/run/ID/forms.dir`),
  `j2g: ` and `go: does not compile: ` rows `unbuilt`; 7. the runs on the shard's program by run_java (`-cp` an empty directory).
- **The record** `test/jvm/check-aot.edn` (none yet: the host's first run writes it) in check-eval.edn's format with `:refused`,
  `:unbuilt` and `:refs` (the eval verdicts the `:as-eval` rows were judged against, as check-b2j.edn's). **The judge**
  `test/jvm/eval_aot.ae` (eval.ae's definitions, eval_b2j.ae's shape): every non-pass in a class of `test/jvm/divergences-aot.edn`
  or `:as-eval` (eval's result and reason, masked as recorded; the eval verdict itself in a class of divergences-eval.edn); a refused
  or unbuilt row not as eval names a route's stage. **The controls** `test/jvm/controls-aot.edn`: the run's java controls (rows
  c00001..., run_java's) all failing; the verdict shift (each non-pass row against another case's eval verdict, none taken as eval).
- **Proved on the VM** (the stand-in for javad, the JDK's javac for javac on Arbace, repr/java on stage 0): the route over 20 java
  cases across the areas, 40 s at 2 jobs, each process under 1.0 GB: 17 to their forms with `-g` (13 with the eval's class files:
  their slots and generic locals lost), 3 stopped by the decompiler (`javac: not the same code` twice, a compound pre-decrement
  reordered and an empty enum switch dropped, both behaviour-preserving; `javac: refused` once, a local class's captured
  constructor); the native read 0 declines; java.check's shards over the route's layout (3 of 8); j2g's analysis of the 17 cases'
  forms with the world 0 failures (102 s, 2.87 GB). The judge on eval's own record as the AOT record (the survey's proof): written,
  read back, a reason changed failing, the shift control failing as it must and passing (WRONG) when a row takes another case's
  verdict, a route row without a stage failing, a run's java control passing failing.
- **The fragment** `test/gate/crops/jvm.edn`'s `jvm-aot` (NO RECORD YET): `bin/jvmi make java --list test/java/essential.txt` then
  `bin/jvmi aot`, `:heavy :inner`, `:needs [javad-build javac-tool]`, the host `:javad` (to declare at the splice), its controls
  `test/jvm/controls-aot.edn`; the row's cells and crops name `bin/jvmi aot`. `gate.crops check` on a scratch splice: 0 problems.

## As built: the decompiler route's three patterns fixed (write-ahead, queue 646, 2026-12-10, branch `jv7-three-1210`)

JV7's three `javac:` rows (t03439, t06065, t06155) are fixed in alliin's sources as patches 0003-0006 of Arbace's series
(`jvm/alliin/patches/`, queue 644's way; the series `751a9995…` in `jvm/alliin/forms.edn`'s `:patches`, the four changed files' forms
read again `--no-javac` on stage 0, the unpatched read of the same four byte for byte the committed forms first). Each patch keeps
alliin's self-decompilation fixpoint (the patched build decompiles to its own sources, 281 of 281, 0 lines of difference).
- `0003-pre-step-in-operand` (`SimplifyExprentsHelper`): `i3 -= --i1` was printed `i1--; i3 -= i1;` (javac then steps before
  loading `i3`). `findFirstValidUsage` gave up at any SUB or DIV; it now crosses one when the step's offsets and those of every read
  of the stepped local are known (`steppedAtUsage` orders them by offset already), and `steppedInPlace` takes an iinc by its
  instruction when the local's type is not known yet (a loop's phi).
- `0004-empty-default-switch` (`SwitchStatement.toJava`): `switch (e) { default: break; }` (a lookupswitch with no case) was
  printed `switch (e) { }`, which javac compiles to the selector's `pop`; a switch with no case statement and a default edge now
  prints `default:`.
- `0005-initializer-lambda-local-class` (`ClassesProcessor`): a local class declared in a lambda of a field initializer has an
  EnclosingMethod without a method (JVMS 4.7.7), was taken for a member class and written as a top-level `Outer$1Local`; it is now
  the local class of the one synthetic `lambda$` method that creates it or an anonymous class extending it (`initializerLambda`).
- `0006-local-class-anonymous-super-captures` (`NestedClassProcessor`): a local class created only as `new Local() {}` had its
  captured variables mapped to the outer instance (`Outer.this.length()`); `resolveAnonymousSuperCalls` maps them through the
  anonymous class's super call to its creation's variables. t06155 needs 0005 and 0006 together.

Proofs on the VM (the stand-in, the JDK's javac for javac on Arbace, repr/java on stage 0): the three cases routed to their forms,
14 of 14 classes the same code (`bin/jvmi aot --route-only --standin --only`, 10 s, 0.98 GB); `bin/javad source repros --standin`:
the six repros and their controls, 27 of 27 classes the same code and the text byte for byte `expected/`, and with each patch
skipped (`JAVAD_PATCHES_SKIP`) only its own repro failing, the controls' text and code unchanged (`bin/javad source repros` now
compiles a refused file alone so the others are still judged).

JV6's nine on the new series' stand-in (6g heap, slices of 500, java.base's first slice again at 50, as queue 644 ran them): **9,763 of
9,857 same code**, every one of the 9,857 rows (result, level, causes) identical to queue 644's patched run, the 94 `:no-source`
(`Character`'s, the heap) as before, the negative controls 48 of 48 failing; the decompiled sources differ from 644's in five files of
java.base alone, all 0003's (a pre-step folded into its read: `return ++maximumDigits;`, `fragLen = --fragLen - macLen;`, a for's
update), their classes the same code before and after; 0004-0006 change no file of the nine. A wider light sample, 83 java cases of
`test/java/essential.txt` across 30 areas (`bin/jvmi aot --route-only --standin`): 73 routed on the series 0001-0002, 76 on 0001-0006;
the seven left: `javac: not the same code` five (a for's variable declared in its init closing a scope, so javac threads no jump: t03795;
a lambda's return type `Object` printed as a cast to `String`: t05585; a constant read through an instance folded, javac's
`aload; pop` lost: t05905; a try-with-resources' assignment printed as a return inside it: t05976; an enhanced for over a type
variable's array rebuilt as an indexed loop, its slots renumbered: t06122), `javac: refused` one (a static import through a
package-private superclass qualified by the declaring class: t06391) and `repr/java:` one (the native read's decline on stage 0,
javac's tool its fallback on the host: t06245). Data for the host's first whole run; none patched here.

## As built: JV8's heavy part, its record, and 641's DECISION 4 (a) (write-ahead, 2026-12-10, branch `jv-rest-1210`)

On branch `jv-rest-1210` from `mac/line-batch-1210`, stage 0 the batch's (`batch-1210`'s, same pins), every run here light. Every path is
the crop's (`arbace/jvm/`, `bin/jvmi`, `test/jvm/`) or the Makefile's: no key moves.

- **b2j's AOT record** (DECISION 647-3 (a): the AOT cell counts a case passing either route). `bin/jvmi aot-b2j` (JV8's heavy route:
  each java case's and jls program's classes lifted by `bin/b2j lift`, j2g `--program` in shards with the build's compiled
  namespaces and `arbace.jvm.b2j.Rt` (its defclass from `arbace/jvm/b2j/rt.ae`), `bin/build-go`, each main run on its program) now
  writes `test/jvm/check-aot-b2j.edn` with `--record`, in check-eval.edn's format (a map per corpus: `:cases :pass :score :passes`
  (SHA-256 of the sorted passing ids) `:message-differ :refused :unbuilt :refs :non-pass`), every row not passing that its route
  did not build or run with its stage's prefix: `b2j: ` (a lift refused or failed), `j2g: ` (j2g refused a class of the case or
  gave no file), `go: ` (its Go does not compile: the shard's `go build` run again with `-e`, each error blamed on its case by the
  file's or the type's `J_..._J` stem, the case taken out and the shard built again, up to eight rounds). `--judge [--record]
  RESULTS...` judges a run's rows alone. The judge is `test/jvm/eval_aot.ae --route b2j` (`--route javad` the default, JV7's):
  the route's classes `divergences-aot.edn` then `divergences-b2j.edn`, its controls `test/jvm/controls-aot-b2j.edn`; a row that
  fails with eval's own result and reason takes eval's class (`:as-eval`; a jls verdict from the class files' run of the same
  build, `--ref jls-ref.tsv`, kept in the record's `:refs` for the reader); a stage's row whose reason names no stage fails.
- **Controls** (`controls-aot-b2j.edn`, test/jvm's listed format, each must fail with its `:expect-match`): `_control/java`
  (test/java/controls.edn's subjects against another test's verdict), `_control/jls` (each program's run against the next
  program's golden file), `_control/aot-verdict-shift` (every non-pass row against another case's eval verdict: none may be taken
  as eval), and, new for both routes, `_control/aot-route-stage` (every refused or unbuilt row with its prefix taken off: none may
  still pass as routed). Proven on fabricated runs (`.tmp/fab`, the 428 essential ids and the pack's 21 jls programs): the whole
  run passes and records; a changed reason, a refused row without its prefix, a control passing, two shifted verdicts and an
  unbuilt row's prefix taken off each fail the judge (2-3 failures each, the listed control named WRONG where it is the control's
  case); the javad route's judge and record unchanged on the same rows.
- **The cell's source**: `test/jvm/row/cells.edn`'s b2j AOT source keeps its `:until` until a record exists: `--record` (without
  `--records`, or with `--cells FILE`) drops the `:until` of the source whose `:file` is the route's record from the cells files
  (`test/jvm/row/cells.edn`, `test/reap/cells.edn`), only when the file read again is the same data less that key; JV7's
  `check-aot.edn` source likewise. Both sources now carry `:as-forms` (the java eval verdict of a case not in check-eval.edn,
  check-interp.edn's, as the judge's `class-of` takes it) and the b2j one `:as-record`'s `:class-files` (a jls row eval's classes
  do not class). Proven by `test/jvm/row.ae splice-cells` into a copy of the tree with the fabricated records: `bin/reap` reads
  the AOT cell as 444 passes (java 425 by both routes, jls 19 by b2j's), its non-passes in their classes, no problem of the row
  beyond the tree's own (the pending classes' kind, check-b2j.edn's Hello).
- **Memory**: one shard at a time under `bin/heavy-lock`, `HEAVY_MEM_GIB` by default `J2G_GOMEMLIMIT`'s GiB plus 5 (41 at the
  batch's 36GiB, queue 657: j2g GC-bound at 20GiB), else 24.
- **Arrays of more than nine dimensions** (DECISION 641-4 (a)): the forms' `C/N` names 1-9, so b2j types a deeper array as
  `java.lang.Object` (`arbace.jvm.b2j.types/deep?`) and lowers it through reflection: `anewarray` and `multianewarray`
  `Rt/newArray` (java.lang.reflect.Array.newInstance of the element class, the loader's class loader, a missing class
  NoClassDefFoundError), `arraylength` `Array/getLength`, `checkcast` `Rt/check` against `Rt/arrayClass`, `instanceof` its
  `isInstance`, `ldc` of such a class and a class argument `Rt/arrayClass`; `aaload` and `aastore` already went through
  `Object/1`. The unit case `test/jvm/b2j/cases/deep.ae` (ten and eleven dimensions, a method naming one, the casts' three
  outcomes, ArrayStoreException) passes both ways; HEAD's b2j fails it (`Unknown type: java.lang.Object/10`). Not covered: a deep
  array's `clone()` (a call on an `Object`), and two overloads differing only by deep array types (both `Object`: a collision).
- **Lifting a directory's classes together**: `bin/b2j lift DIR` lifted each class alone, refusing a class whose supertype was its
  sibling and linking siblings as absent; it now lifts them with `lift-closure` (the cases' peers), as `check --way b2j` does.
- **jls/AnalysisGaps** on stage 0 (`bin/jvmi check --way b2j`, its three-program list): `fail status 1 (expected 0): ...
  NoClassDefFoundError: java/lang/Enum$EnumDesc` (13 of 13 classes lifted), in the new deferred class `:enum-desc-absent`
  (`divergences-b2j.edn`, replacing the closed `:array-over-nine-dims`), check-b2j.edn's row with it (`:refused` 0). The gap
  closes with DECISION 641-1 (a): `java.lang.Enum$EnumDesc` as jrt's overlay, a top-level class named by its binary name (as
  `System$Logger`, queue 562; its closure, DynamicConstantDesc, ConstantDescs and ClassDesc, in the world since F26), with
  SwitchBootstraps' overlay taking EnumDesc labels as jdk26u's ResolvedEnumLabels does; prepared for the next world window
  (`line-world-1210`), not applied: it moves the keys.

## As built: review 659 of the deferred five's bootstraps (2026-12-10, branch `jv-deferred-1210`)

The VM's review of the next section's runtime commits (`reports/659-review-window-runtime.md`, at `b81da1a4c`), its
findings on b2j/indy-unknown's and b2j/condy-unknown's bootstrap methods and on the frozen namespaces' `init-ns`.

Taken on the same branch, `BytecodeCode` only (BytecodeFile and BytecodeVerifier are jvs13-loader-1210's), each a fixture's
expectation where the JVMS states one (the class files run on HotSpot of the jdk26u build for the text), each fixture's
`:loader-differs` stage 0's run until the build:

- **B1, fixed:** kind 10's target was called by `invokeWithArguments`, which collects a variable arity target's trailing
  array again; now as by `invokeExact` with the `CallSite`'s type (`jdk.internal.jrt.Invokers/invokeExactL`, JVMS 6.5,
  jdk26u's `CallSite.makeDynamicInvoker`). Fixture `b2j/indy-own` (`String...` and `Object...` targets found by
  `Lookup.findStatic` on the interpreted class itself, R6's suspicion with them).
- **B2, fixed:** a failed invokedynamic linkage was not kept: `linkIndy` keeps a `LinkageError` for its site (kind -1, thrown
  again at every execution, any other throwable not kept), the first of two threads under `Bytecode/LOCK` giving every one its
  result, as `condyInvoke` does (JVMS 5.4.3). Fixture `b2j/indy-fail` (the throwing bootstrap's site executed twice, its line
  printed once). Arbace throws the kept error object again; HotSpot a new one of its class and message, without the cause: the
  fixture prints only the class and message of the second.
- **R1, fixed:** `indyBootstrap`'s errors are jdk26u's by case (the call's exception and a non-`CallSite` value "bootstrap
  method initialization exception", the latter's cause `ClassCastException` "Cannot cast X to java.lang.invoke.CallSite"; null
  and the wrong type "CallSite bootstrap method initialization exception"), `b2j/indy-fail`'s four cases;
  `runtime/condy/BadBSMUseTest.java:55`'s text.
- **R2, fixed:** `callPoolHandle` collects a variable arity bootstrap's trailing arguments always, an array or a null among them
  too, as jdk26u's `Object`-typed calls do (`invokeWithArguments`, `BootstrapMethodInvoker`); condy-invoke's variable arity case
  passes scalars, its expectation unchanged. `b2j/indy-own`'s `bsmVar` (two static arguments collected).
- **R3, recorded** (doc/classes/BYTECODE-SURVEY.md §4): the resolution order (the type, the static arguments, then the handle;
  HotSpot's the handle first), with its two consequences. The descriptor's `MethodType` is now inside the wrap (a
  `BootstrapMethodError`, kept), not escaping unwrapped.
- **R4, recorded** (`arbace/jvm/run.ae`'s comment): `init-ns`'s `remove-ns` holds only because the `--init` process exits
  after the verdict (`Compiler.classForms` looks `arbace.classes.native` up by name); `ARBACE_LOADED_LOG` on the build's
  `bin/jvmi check --corpus frozen` would show no load after it.
- **R5, fixed:** JVMS 5.4.3.3 step 3 and 5.4.3.4 step 3 look a method up in the superinterfaces, then fail with
  `NoSuchMethodError`; 4abf758c3's kind 1 for a method no class declares now asks first whether a world interface above the
  interpreted class or interface declares it (`worldIfaceDeclares`, through the interpreted superclasses and superinterfaces
  transitively), else `Bytecode/error 5` (`'void C.nope()'`) at resolution, not an `AbstractMethodError` at the call; the
  intended cases (Iterable.forEach's override, an interpreted interface over a world interface) keep kind 1. Fixture
  `b2j/invoke-missing` (an abstract class's `run` through Runnable, then `nope`).
- **R6, fixed:** the three fixtures above, `:loader-differs` until the build, which runs them by `bin/jvmi check --corpus b2j`.
  The class's own condy bootstrap is `b2j/indy-own`'s `bsmC` (the constant's name and `Class`); its MutableCallSite's
  target changed by `main` between two executions of one site.
- **Nits:** N2 (b2j's `init-ns` docstring) and N4 (BytecodeIndy's kinds comment with kinds 10 and -1, `ldcOther`'s unreachable
  `:else` an internal error, run.ae's PRE comment) fixed; N1 (`RT.initClassLoaded`, RT.ae) and N3 (`klass`'s callees through
  vars, harmless while the registry holds no world class) left: outside this branch's files.

## As built: the eval level's deferred five (write-ahead, 2026-12-10, branch `jv-deferred-1210`)

Five non-passes of `test/jvm/check-eval.edn` (window-1210, `51457918f`, on the gate build `81a76a4d`), all `:deferred` then
(`:frozen-core` and `:frozen-shadowed` n/a since DECISION 647-1 (a); both now pass, their classes left matching nothing until the
next record, `:frozen-core`'s stated cause, memory, not the one found):

- **b2j/indy-unknown, b2j/condy-unknown**: the loader resolved an invokedynamic or a dynamic constant only by the bootstraps of
  doc/classes/BYTECODE-SURVEY.md §4 and refused any other with "bootstrap method ... is not in the Go build"; on the JV4 world
  that refusal is a `BootstrapMethodError`, where the fixtures stated stage 0's `LinkageError`. condy-unknown (and condy-invoke)
  are `ConstantBootstraps.invoke`, which queue 641 (`aac047963`) resolves: the `81a76a4d` build predates it, the next build
  passes them by the JVMS expectation (their `:loader-differs` then stale). indy-unknown's expectation was the refusal itself;
  it now states the JVMS's run (status 0, `from IndyU.bsm`), the refusal its `:loader-differs`. The loader invokes any other
  bootstrap method, the class file's own too, as JVMS 5.4.3.6 and jdk26u's `BootstrapMethodInvoker` do (`BytecodeCode`'s
  `indyBootstrap`, `condyBootstrap`, `bsmCall`; `condyCall`'s handle call shared as `callPoolHandle`): a `Lookup` on the class,
  the name, the `MethodType` or `Class`, the static arguments; the call site's `CallSite` target invoked as by `invokeExact`
  (review 659's B1, the section above). Proven by `bin/j2g --analyze-only` until a build; the next build's `bin/jvmi check --corpus b2j`
  runs it.
- **frozen/arbace.core** (`:frozen-core`): not memory. The jar's `arbace.core` re-binds the roots of the executable's core
  vars as it loads; the loader asks `arbace.classes.interp/klass` (`Bytecode.klassOf`) of every world class it resolves, and
  `klass` called `string?` and `deref` through their vars: the jar's interpreted `string?`'s `instanceof` asked `klass`, which
  called the jar's `string?`, a StackOverflowError in 2.5 s. `klass` now uses `instance?` and `.deref` (inline): the jar's core
  loads in 3.3 s, 722 public vars, 672 fns, 593 from the class files, on `81a76a4d` with the checkout's `arbace.classes.interp`
  (RT.toolSource).
- **frozen/arbace.classes.native** (`:frozen-shadowed`): the executable holds a namespace of that name, rewritten since the
  freeze, and the jar's ns form aliased `compiler` where the executable's aliases `arbace.classes.interp`. `arbace.jvm.run`'s
  `init-ns` takes such a namespace out of the registry (`remove-ns`, never `arbace.core`) before loading the jar's, which then
  loads alone, as on the JVM: 4 public vars, 4 fns, 4 from the class files; only under `--child-first` (the negative control
  `control/frozen/arbace.string`, the executable's classes first, keeps the executable's namespace and fails as it must). The
  frozen corpus on `81a76a4d` with both changes: 47 of 50, the control failing; left `arbace.instant` (RT/initClassLoaded,
  `739e8cf3c`, not in that build), `arbace.pprint` (jv-eval-gaps-1210's) and `arbace.xml`.
- **frozen/arbace.xml** (`:world-gap`): `arbace.lang.XMLHandler` extends `org.xml.sax.helpers.DefaultHandler`, which the shipped
  world cuts (doc/go/java-surface.edn `:treatment :cut`, java.xml's SAX API in javac's tool world alone), so j2g makes
  XMLHandler a cut class whose constructor throws (jrt's `absentMember`, "C's constructor is not in the Go build"); the
  executable's own `arbace.xml` catches it (VENDOR-NOTES' hand change 30), the jar's does not. Not fixed here: java.xml lives in
  javac's tool world by the user's decision java-design-1123 (`overlay/jdk/javac/closure.txt`), so shipping it is the user's to
  rule. For the ruling:
  - (a) ship java.xml's SAX API in the program's world: a list in `test/jrt/jrt_sources.ae` (`src/java.xml/share/classes/
    org/xml/sax/`'s `Attributes`, `ContentHandler`, `DTDHandler`, `EntityResolver`, `ErrorHandler`, `InputSource`, `Locator`,
    `SAXException`, `SAXNotRecognizedException`, `SAXNotSupportedException`, `SAXParseException`, `XMLReader`,
    `helpers/DefaultHandler`, KIND `share:java.xml`, as `xml-datatype-sources`), `bin/jrt-convert update` (`jdk/sources.txt`,
    `jdk/forms/org/xml/sax/`, the provenance), their lines out of `overlay/jdk/javac/closure.txt` and `bin/javac-vendor
    convert` (javac's world holds the shipped world's), `bin/j2g-edge update` after a gate build (the cut classes' entries
    go), a window's build; the init then passes (XMLHandler's constructor, the jar's proxy of ContentHandler), `parse` still
    fails at `SAXParserFactory` (the parsers stay in javac's world) in both namespaces, its own case;
  - (b) n/a: the frozen arbace.xml is Clojure's `clojure.xml`, a library over java.xml, which the shipped world leaves to
    javac's tool world by design (java-design-1123), as the executable's own arbace.xml records (hand change 30); outside the
    denominator as `:frozen-core` and `:frozen-shadowed` were ruled (DECISION 647-1 (a));
  - (c) by design: the same reason, kept in the denominator.

  **Decided (the user, 2026-12-10): (b) n/a.** `test/jvm/divergences-eval.edn`'s class `:frozen-xml` (`:kind :na`, `:tests
  ["frozen/arbace.xml"]`, first in the file so its `:tests` wins over `:world-gap`'s `:match`, which the same row's text also
  finds); java.xml stays in javac's tool world (java-design-1123), and it is not among the nine jdk26slim modules the crop
  supports (the user, 2026-12-08).

## As built: jv-eval-gaps-1210, RT.load's class step and its recorded deviation (2026-12-10, branch `jv-eval-gaps-1210`)

`916b9a054` gives RT.load a first step, `RT/initClassOwn` (`arbace/lang/RT.ae`): when `Compiler/LOADER` is bound to a class loader
other than the executable's own and `SCRIPTBASE__init` is a class that loader defines itself, that class is initialized through it
under the bindings the JVM's RT.load pushes, before any source (frozen/arbace.pprint's seven `(load ...)` files, also
arbace.instant's `instant_timestamp` and arbace.reflect; `4abf758c3`, `d3220ae13` the branch's other two cases). **The deviation,
accepted (the user's ruling, 2026-12-10: RT.load's tie):** on the JVM (Clojure's `RT.load` on HotSpot, the frozen tree's
`clojure/lang/RT.java` lines 424-454) a file's `__init` class and its source are both looked up through `baseLoader()` and the class
is taken only when it is strictly newer, `lastModified(classURL) > lastModified(cljURL)`: on a tie, or with an older class, the
source is loaded. Arbace compares no times: the bound loader's own class always comes first, a tie included. The reason: the two
candidates come from different places, the class from the user loader's program (the frozen jar's class files, b2j's) and the
source from the executable's embedded runtime, which has no modification time and is not that program's source at all; the JVM's
rule only ever weighs a class and a source of the same program, and with the jar alone (its classes compiled from its own sources)
it takes the classes, so taking the loader's class is what the JVM does for every case the corpus holds. Where it could differ,
a user loader that ships an `__init` class older than a source of the same name on its own class path, the JVM would load that
source; Arbace loads the class. Unbound, bound to the application loader, or a loader that only delegates the class: RT.load goes
on as before (embedded source, then `RT/initClassLoaded` where no source is found).

## As built: JVS13 (a), the mutants reviewed against the JVMS (2026-12-10, branch `jvs13-1210`)

The user's ruling of 2026-12-10 on JVS13: (a), review bytecode-check's 900 mutants against the JVMS. On branch `jvs13-1210` from
`mac/batch-1210` (its head `588674788` merged in: the eval re-record `51457918f`), stage 0 `batch-1210`'s, every run light. Every
path is the crop's (`test/jvm/`, `arbace/repr/jvm/`, `bin/repr-jvm`, the fragment, this survey): `gate_key` is `983d8410...` before
and after.

Since 2026-12-24 (the user's decision, about 16:05 UTC, relayed by the coordinator; branch `core-verify-1224`) two checks where HotSpot
goes beyond the JVMS are the loader's too: a handler over an `<init>` held to the frame after it, and a putfield before super() only of
a field the class declares. JVS13 (a) keeps the rest: the 900 mutants' verdicts, of which neither check changes one, and the 39
`:hotspot-differs` (doc/classes/BYTECODE-SURVEY.md §5).

- **The mutants.** `test/bytecode/check.ae`'s seeded generator: 300 of each of Hello (seed 3) and T2 (seed 7, with its 13
  dependencies), version 70, and Plain49 (seed 11), version 49; 15% set the low byte of a method's max_stack or max_locals (to 0, 1,
  2 or one more or less), 85% change one byte of its code (a random value or one more). HotSpot's verdicts are a record,
  `test/bytecode/expected.edn` (`bin/bytecode-check --record-jdk`: jdk26u's `java -Xverify:all`, `test/bytecode/HotSpotVerdicts.java`):
  772 VerifyError, 90 ok, 38 ClassFormatError. Until now `test/jvm/eval_cases.ae bytecode-mutants` (eval) and `test/jvm/checks.ae`'s
  `:recorded` (read, the format checker at `:link`) judged them by that record, 0.5 a case, beside since DECISION 647-2 (a).
- **The method: by class, with spot checks.** Each mutant's verdict is stated from chapter 4 by the rule that decides it, and the
  mutants are reviewed by class: the change's kind (an opcode's byte, an operand's, max_stack, max_locals, none) times the rule
  (42 classes, each with its rule and clause). The rule is found by the review's instrument, `test/jvm/bytecode_jvms.ae`: its own
  class-file reader, and the changed method checked by the JVMS's rules transcribed from its text and Prolog: 4.9.1's static
  constraints (undefined opcodes, an instruction past the code, `wide`, the switches' bounds and order, constant pool indexes and
  their kinds, local indexes, `newarray`'s type, `multianewarray`'s dimensions, `invokeinterface`'s and `invokedynamic`'s zero
  bytes, `jsr` from version 51, `<init>` only by `invokespecial`); for version 50 and later 4.10.1's type checker (4.10.1.5's
  initial frame, the stack map frames and their offsets, the handlers; 4.10.1.6's code stream, targets and fall-off; 4.10.1.4's
  assignability and stack size; 4.10.1.7's loads and stores; 4.10.1.9's rule for each instruction), for version 49 4.10.2's type
  inference (the data-flow analyzer and its merges). The first rule a method fails names the mutant's class; a mutant that breaks
  several rules has the same verdict by any. Neither HotSpot nor the loader is asked: the class hierarchy the assignability rules
  need is the bases' class files and the Java SE API's (superclasses and interface flags only, from the tools' host). The
  instrument keeps every rule on the 18 base methods (`bin/repr-jvm jvms bases`). 79 spot checks by hand: the first and second
  mutant of each class (the change read from the bytes, the clause applied), and every disagreement with HotSpot against the JVMS's
  text (SE 26's chapters 4, 5, 6 read for it).
- **The record.** `test/jvm/bytecode-jvms-verdicts.edn` (Clojure reader): `:review` (the ruling, the clauses, the method, the
  counts, the 79 spot checks, the 39 disagreements with HotSpot analysed), `:classes` (each class's verdict, rule, clause, kind,
  cases) and `:mutants` (`[ID VERDICT CLASS WHY]` for each of the 900). `bin/repr-jvm jvms derive` checks every entry against its
  derivation and every spot check against its entry (`--record` rewrites the entries, the review kept as written), with its
  negative control `jvms control` (each mutant's derivation against the wrong verdict, the record's entry of the next mutant whose
  verdict is another: none the same); 7 s and 1 GB.
- **Counts.** 809 VerifyError, 91 ok, 0 ClassFormatError, 0 left unspecified. By kind: opcode 422 (408 VerifyError, 14 ok),
  operand 335 (317, 18), max_locals 65 (42, 23), max_stack 54 (42, 12), unchanged 24 (ok). By rule: an operand type wrong 144
  (4.10.1.9), a constant pool index of the wrong kind or no entry 218, a branch target no instruction or with no frame 61, a local
  index past max_locals 83, a local's type 45, the stack past max_stack 52 (37 by max_stack, 15 by the opcode), an undefined
  opcode 52, an instruction past the code 31, a return of the wrong kind 15, `ldc` of an unloadable entry 20, `invokeinterface`'s
  count 9 and `invokedynamic`'s zero bytes 9, `<init>` not by `invokespecial` 6, `invokespecial`'s class 4, the switches' bounds 4
  and order 4, a frame not assignable 5, a frame's offset 1, `newarray`'s type 3, `multianewarray`'s dimensions 1, `jsr` in version
  70 2, the fall-off 1, a merge of stacks of two sizes (4.10.2.2) 1, this and the parameters past max_locals 24 (14 type checking,
  10 type inference), a frame's locals past max_locals 9, a frame's stack past max_stack 5; valid: a larger bound 35, a changed
  code that keeps every rule 32, the bytes unchanged 24. The JVMS leaves none unspecified: no allowed sets.
- **The disagreements with HotSpot: 39 of 900** (861 agree), every one HotSpot departing from the JVMS, listed in the record's
  `:hotspot-differs`. (1) 38 ClassFormatError where the JVMS states VerifyError: max_locals below this and the parameters (24:
  HotSpot's class file parser, "Arguments can't fit into locals"), below a stack map frame's locals (9) or max_stack below a frame's
  stack (5: HotSpot's verifier, "StackMapTable format error: bad type array size", a `class_format_error`). By the JVMS neither is
  a format check: 4.7.3 states no must for max_locals, 4.7.4 calls such a frame "an error" without naming a class, 4.8 exempts
  only StackMapTable's length, its checks not reaching a frame, so 5.3.5's ClassFormatError does not apply; the method is not type safe (4.10.1.5
  `methodInitialStackFrame`'s `expandToLength`, the frames of 4.10.1.4; 4.10.2.2's first frame for version 49), and 4.10.1 and
  5.4.1 throw a VerifyError at linking. (2) plain49/m0110, a VerifyError where the JVMS states ok: Plain.run's tableswitch at 200,
  its second padding byte 0 -> 2. 6.5 states that zero to three bytes act as padding, no value and no version condition; HotSpot
  (verifier.cpp and libverify's check_code.c, `NONZERO_PADDING_BYTES_IN_SWITCH_MAJOR_VERSION` 51) refuses nonzero padding before
  version 51, the second edition's zeroed bytes kept for old class files. The loader follows HotSpot in both (its
  `BytecodeFile.ae` and `BytecodeVerifier.ae`, the texts above).
- **The judges, at weight 1.** eval: `test/jvm/eval_cases.ae bytecode-mutants` reads the record, a row's reason "seen X, stated Y
  (CLASS)"; `test/jvm/eval.ae` weighs every case 1. read: `test/jvm/checks.ae`'s `:recorded` judges the checker's verdict against
  the stated one (an error the stated one, else no error where the stated verdict is not a ClassFormatError: the type checking
  beyond is eval's), HotSpot's verdicts recorded beside per class, not judged. The checker (`arbace/repr/jvm/checks.ae`, a crop
  path, its header the departures' rule: it follows the JVMS, the loader catches up in a batch) states the JVMS's VerifyError at
  `:link` for `:code-locals` (moved from the parse to the verifier's checks) and the StackMapTable's `:stackmap-tag`,
  `:stackmap-frame` and `:stackmap-size`, HotSpot's texts kept. `test/jvm/row/cells.edn` counts the 900: the read cell's checks
  source takes `:sections [:own :recorded]`, the eval cell's bytecode corpus is whole (no `:split-part`, no beside source).
  `test/jvm/row/independence.edn`'s judge names JVS13 (a) and the ruling (bytecode-check out of its steps: the loader's regression
  against the JDK's record, in no cell).
- **The negative controls.** eval: `_control/bytecode-wrong-verdict` (`test/jvm/controls-eval.edn`, kind `:bytecode-wrong`, in
  place of `:bytecode-next-hotspot`): each passing mutant's verdict judged against the wrong verdict (the other of ok and
  VerifyError than the one stated), none may pass: 861 judged, 0 the same; proven by a fabricated run whose stated verdicts are
  flipped (771 the same: the control and the judge both fail). read: each of the 900 passing with an error judged against the
  wrong verdict (129, none passing), and hello's verdicts against t2's stated ones; `bin/repr-jvm jvms control` for the record.
- **The oracle tier.** `jvm-jvms-oracle` (`:phase :oracle`, the fragment's chain `jvm-oracle`, stage 0, no JVM: HotSpot's verdicts
  are a record): `bin/repr-jvm jvms oracle`, the record against `test/bytecode/expected.edn`, every disagreement one the review
  lists (else a failure, and a listed one that agrees a failure), with its negative control (each stated verdict against the next
  other HotSpot verdict: 861 disagreements the review does not list). `jvm-essential` and `jvm-checks` run `jvms derive` and `jvms
  control`. `gate.crops check` on a scratch splice: the same five problems as before (the `:javad` host, the splice's hand edits).
- **The bytecode corpus re-judged, no case run.** 51457918f's `test/jvm/check-eval.edn` had the bytecode corpus 911 of 911 at the
  record's weights (every mutant seen as HotSpot's verdict, its passes digest these 911 ids'); its rows rebuilt from that (each
  mutant seen as HotSpot's recorded verdict) and judged by the record: 872 of 911, score 0.957. The 39 do not pass: 38 "seen
  ClassFormatError, stated VerifyError" (`:hotspot-error-class`) and plain49/m0110 "seen VerifyError, stated ok"
  (`:hotspot-switch-padding`), both `:deferred` in `test/jvm/divergences-eval.edn`: the loader's fix (a VerifyError for the two
  ClassFormatErrors; no padding check) moves the runtime key, so it waits for a loader batch (JVS8), after which the corpus is 911
  of 911 again. The format checks: `test/jvm/checks-results.edn` re-recorded, 2,242 of 2,242 (the 1,342 own and the 900, every
  one agreeing with its stated verdict: the checker's three StackMapTable checks and `:code-locals` now VerifyError);
  `checks --corpora` over the 8 corpora present unchanged.
- **Scored apart** (the row spliced into cells, crops and independence on a scratch worktree, the matrix written from the records,
  `bin/crops-score --ref SCRATCH --crop jvm`): independence 100.0% before (`588674788`) and after (judge 1: the 900 were beside, so
  no counted case rested on HotSpot; now they count, judged by the JVMS); completeness 75.0% -> 74.6% (read 133,771 -> 134,671
  pass, all; eval 1,845 pass, 3 deferred -> 2,706 pass, 42 deferred: 99.8% -> 98.5%; AOT no check yet; print 100%); maturity 68.5%
  both (the tree's own unclassed eval rows, b2j/indy-arbace and frozen/arbace.pprint, and no steps spliced).

### As built: the loader on the JVMS's 39 (2026-12-10, branch `jvs13-loader-1210`, `264c1396c`; unbuilt)

On branch `jvs13-loader-1210` from `mac/jv-deferred-1210` (`b81da1a4c`, the next window's line) with `mac/jvs13-1210` merged
(`b79eced33`; `test/jvm/divergences-eval.edn`'s classes a union, `:frozen-xml` first), stage 0 the main checkout's (`target/seed/amd64/arbace`, `ARBACE_HOST_EXE`),
every run light. The loader takes the JVMS's verdict on the 39 of `:hotspot-differs`, HotSpot's message texts kept:
- `arbace/lang/BytecodeFile.ae`'s Code attribute no longer throws "Arguments can't fit into locals" at parse; `BytecodeVerifier.ae`'s
  `verifyMethod` throws it as a `VerifyError` at each method's start, before type checking or inference and with no failover
  (4.10.1.5's `methodInitialStackFrame`, 4.10.2.2's first frame): the checker's order, `:code-locals` first at `:link`.
- `setLocals` and `decodeMap`'s "StackMapTable format error: bad type array size" are `VerifyError`s (kind 4, not 0). At version 50 such a
  method now fails over to inference, as HotSpot fails over on its ClassFormatError too (verifier.cpp, `can_failover`).
- the switches' padding check (`< 51`, "Non zero padding bytes in switch") is gone; nothing else of the switches' decoding changed.
- **Verification coverage.** Every class the loader defines is verified when it is linked (`Bytecode/link`: `CF$Klass.init`'s `linker`,
  `BytecodeCode.run` before any method of it runs, b2j's runs, bytecode-check's `link`); no loader, trusted or not, skips it (JVMS 5.4.1:
  no exemption; HotSpot's default leaves the boot loader's classes unverified, Arbace has no such path). Linking is lazy (5.4 allows it):
  a class defined and never initialized nor run now gets no error, where the parse's ClassFormatError came at definition; the JVMS
  states the error only where linking is required, so that is its verdict too.
- **The judges.** `bin/bytecode-check` (`test/bytecode/check.ae`) judges the mutants by `test/jvm/bytecode-jvms-verdicts.edn`, HotSpot's
  recorded verdicts printed beside, its control hello's verdicts against t2's stated ones; b2j's mutant runs (`test/jvm/eval_b2j_cases.ae`)
  take the record's 91 ok mutants (HotSpot's 90 before: plain49/m0110 added, so the bytecode corpus of `check-b2j.edn` has one more case
  on the build's re-record); `:hotspot-error-class` and `:hotspot-switch-padding` are `:pending`. The step `bytecode-check`'s inputs hold
  the record through the `:jvm` group's `test/jvm/`.
- **Proofs without a build.** `bin/j2g --analyze-only`: 4,246 files, 8,969 classes, 0 analysis failures (843 s). `bin/repr-jvm checks`:
  the table's texts found (`:code-locals` in `BytecodeVerifier.ae`; with the old place, `BytecodeFile.ae`, it is missing: the control),
  1,342 own and the 900 agreeing, 3,128 controls failing; `jvms derive`, `jvms control`, `jvms oracle` and `unit` pass. bytecode-check's
  judge on fabricated runs (no loader run): the stated verdicts 0 differ; HotSpot's verdicts as the run 39 differ (12 hello, 16 t2, 11
  plain49), every one `:hotspot-differs`'s; the control disagrees. `bin/jvmi judge` of JVS13's rebuilt bytecode rows: 872 of 911, the 39
  `pending` (38 and 1); the same rows with the 39 as stated: 911 pass, "passes now: --record" for the 39, the build's re-record.
- `gate_key` (`bin/arbace-go --gate-key`, `ARBACE_HOST_EXE` unset) `b9a1a68f...` before, `abef7fc8...` after: `arbace/lang` moves it, as
  expected; the window's build carries it.
- **Queue 660's review** (the Mac, an independent read of the SE 26 text: no blocker, the 39 right; `c825d3c48` the citations,
  methodInitialStackFrame §4.10.1.5) and its findings taken here:
  - C1: `vtype`'s bad verification type tag and `decodeMap`'s reserved frame type (128-246) are `VerifyError`s too (4.7.4 names no class,
    4.8 exempts only StackMapTable's length, its checks not reaching a frame, `parseCodeAttribute` wants a well-formed stack map: 4.10.1,
    5.4.1), HotSpot's texts kept; C2: `scan`'s three exception-table pcs not at an instruction (start_pc, end_pc, handler_pc) are
    `VerifyError`s (4.10.1.5 handlersAreLegal, 4.10.2.2; not 4.8's, so not 5.3.5's ClassFormatError), HotSpot's texts kept. The checker
    (`arbace/repr/jvm/checks.ae`) states the same, `:link` VerifyError, for `:stackmap-tag`, `:stackmap-frame` (already so) and
    `:handler-start`, `:handler-end`, `:handler-pc`; no case of the 2,242 reaches them (`checks-results.edn` re-recorded: no verdict moved).
    The exception table's range (`:exception-range`) was left a ClassFormatError for a ruling; the ruling (the coordinator, 2026-12-10)
    made it a VerifyError too, below.
  - C3: every failure the verifier throws is now a `VerifyError`, so a version 50 class fails over to type inference on each (4.10.1:
    "If, and only if, a class file's version number equals 50.0, then if the type checking fails, a Java Virtual Machine implementation
    may choose to attempt to perform verification by type inference", and then "in all cases where verification by type checking
    fails"); before, the tag, frame-type and exception-table ClassFormatErrors did not fail over. The args check's lack of failover
    changes no outcome (inference's first frame refuses it too).
  - The instrument's rule texts (`test/jvm/bytecode_jvms.ae`, patches (a) and (b)): the frame classes on 4.10.1.4, 4.9.1 and 4.9.2 where
    4.7.4's "greater than the maximum" does not reach (7 of the 14); the Plain49 members' classes on 4.10.2.2 and 4.9.2;
    args-locals-inference on 4.9.1 and 4.10.2.2's local-index rule; invokespecial-class on validSpecialMethodClassType. `jvms derive
    --record`: only `:classes`' `:jvms` texts moved, the 900's ids, verdicts, classes and whys unchanged; the `:review` reworded by hand
    where it said 4.8 "leaves StackMapTable out of format checking". `jvms control` (patch (c)) judges each mutant against its own entry
    with the other verdict, so a judge blind to the verdict is caught.
- **The ruling on `:exception-range`** (the coordinator, 2026-12-10, on queue 660's C2): the exception table's range is the
  verifier's too, so a `VerifyError` at linking. The JVMS checks it in handlersAreLegal (4.10.1.5: Start less than End, End an
  instruction's offset or code_length; 4.10.2.2 before version 50), not among 4.8's format checks, so 5.3.5's ClassFormatError
  does not apply (4.10.1, 5.4.1); HotSpot's parser throws a ClassFormatError (classFileParser.cpp, "Illegal exception table range
  in class file %s"). The check left `BytecodeFile.ae`'s `readCode`, whose parse keeps every check 4.8 makes (lengths, the catch
  type's constant), and is `BytecodeVerifier.ae`'s `scan`'s first exception-table check, before the three offsets (start_pc before
  end_pc, end_pc at most code_length, handler_pc within the code: the order HotSpot's text covers), HotSpot's text kept; the
  handler table is used only by the verifier and by `BytecodeCode.run` after linking, so nothing reads an unchecked entry. The
  checker states `:exception-range` a `:link` VerifyError (4.7.3, 4.10.1.5 handlersAreLegal), checked in `link-method` before
  `:handler-start`. The own format corpus's `handler-empty` and `handler-past-end` (10 cases) state VerifyError (`mutants.ae`,
  `:verdict vfe`), each with `:hotspot`, HotSpot's verdict where it is not the JVMS's; `(level k)` checks a VerifyError class at
  `:link` (test/jvm/checks.ae's own mutants and controls, eval_format's manifest, checks_oracle), and the format corpus links a
  mutant whose stated verdict is VerifyError after defining it (`test/jvm/eval_cases.ae`). The oracle tier's comparison
  (`test/jvm/checks_oracle.ae`) lists the 10 as HotSpot's differences (`:hotspot-differs` in `checks-oracle.edn`) and fails on an
  unlisted one (control: `:handler-empty`'s listing removed, 5 unlisted, exit 1). `checks-results.edn` re-recorded: only the two
  classes moved (verdict VerifyError, 5 of 5 each, `{:exception-range 5}`). The eval level: the format corpus run on the gate's
  latest executables (`983d84106b...`, `81a76a4d...`, both the old loader) gives the 10 as ClassFormatErrors (`differ`), the
  other 1,332 passing; re-recorded from that run (`check-eval.edn`'s `:format`: 1,332 of 1,342), the 10 in the `:pending` class
  `:hotspot-exception-range`; on the window's build they pass ("passes now: --record", the rows of a run with the fix).
  Proofs without a build: `bin/j2g --analyze-only` 4,246 files, 8,969 classes, 0 failures; `bin/repr-jvm checks` (1,342 own and
  the 900 at 1.0000, 3,128 controls failing; the texts found, `:exception-range` in `BytecodeVerifier.ae`), `checks --corpora`
  (no record moved), `jvms derive`, `control`, `oracle`, `bases` and `unit` pass; `checks-oracle` on jdk26u's HotSpot: 1,332 of
  1,342 the JVMS's verdict, 10 listed, 0 unlisted, 1,114 of 1,114 messages HotSpot's. `gate_key` (`ARBACE_HOST_EXE` unset)
  `974f4c8d...` before, `430dd785...` after (stage 0's `4ffa2d66...`, `155e1e02...`): `arbace/lang` moves it, the window's build
  carries it. Beside: `test/jvm/eval_cases.ae`'s last form closed the `let` one paren early (its `(System/exit 0)` a form of its
  own, then a stray paren the script never read), closed in place.

## As built: javad on Arbace runs, patch 0007 (2026-12-10, branch `javad-fix-1210`)

On branch `javad-fix-1210` from `mac/batch-1210` `b993dae14`. The batch's build of javad (`bin/javad build`, series `751a9995`) threw
a `NullPointerException` in `StructContext.getSentinel` on every input. **The cause**: `StructContext.getClass` caches each name's
`StructClass` in a `ConcurrentHashMap`, which holds no null, so a name no unit holds is cached as a sentinel `StructClass` compared
by identity alone (getClass returns null for it). alliin (Vineflower's code) made the sentinel by parsing its own class file,
`StructContext.class`, read with `Class.getResourceAsStream`; an Arbace program holds no class files, so the stream was nil.
**The choice: (a), a patch.** `jvm/alliin/patches/0007-sentinel-without-resource.patch` makes the sentinel
`StructClass.sentinel()` (a package-private factory over the private constructor: no name, no superclass, no interfaces, fields,
methods or attributes) and drops the read. (b), `StructContext.class` as a program resource, was declined: the class file would be
javac's output of alliin's own source carried into the program to be parsed for nothing but its identity, a build artefact standing
in for a constant. The sentinel's content reaches the output nowhere: its only other reader, `getSubclasses` (each cached value by
its superclass), now skips it (a null superclass), and alliin's sentinel, a `java/lang/Object` subclass there with no bridge method,
was skipped by `ClassWriter.inheritedBridgeParameters`, getSubclasses' one caller, all the same. The patch is written as the
decompiler prints it, so the fixpoint holds on the stand-in (the JVM's alliin of the patched sources, series `c202a149`): `bin/javad
check --standin self` 281 of 281 sources byte for byte the patched tree, 445 of 445 class files of round 1 equal to round 0's; `check
--standin p1` plain and `-g` byte for byte the record (`3ae17012`, `e1380b6f`): the series 0001-0007 leaves P1's output alliin's.

The rest of the fixes: `bin/javad`'s `origins` (`grep && echo` as a loop's last command ended it with status 1 for a file the last
patch does not change, which `pipefail` and `set -e` made the script's: `vendor convert` and `verify` stopped at once) is an `if`.
`check p1` with a series (the record is alliin's JVM run of the unpatched sources and names no patched build): the unpatched stand-in
is held to the record first, then javad's output tree is held byte for byte, file for file, to the patched stand-in's (the same JVM
build of the patched sources), the patched reference's distance from the record printed; the negative control is judged against
the `-g` reference the run holds. `check --standin [p1] [self]` puts the stand-in in javad's place (self: a patch's fixpoint before
javad is built). `vendor convert` (javac's tool `a6ccf528`, reader `a3ff113d`): 281 files, 0 failed, 268 read natively, 13 again by
javac; only `StructClass.ae` and `StructContext.ae` changed, the other 313 forms byte for byte the committed ones under the new reader
hash; forms `3351e359`; `vendor verify` (a fresh read, 8 chunks) byte for byte, `forms.edn` the read's.

**javad on the batch's runtime, 2026-12-10 (the race).** javad built on the batch's runtime (gate `983d84106b71`, program key moved by
its own forms alone: 1,084 s, j2g 431 s, build-go 644 s, peak RSS 37.7 GB, 888 MB) no longer throws the NPE, but its output is wrong
and changes from run to run: `check p1` fails plain and `-g` (stray `return;` lines, inverted ifs, methods "Couldn't be decompiled" with
a `ConcurrentModificationException` or a `NullPointerException`, at times "Unable to decompile class" for ArrayList itself), each run's
digest another, with `--thread-count=1` and `GOMAXPROCS=1` too; `check self` stops at Go's out of memory under `ulimit -v 8G` (6.2 GB in
use); `source repros` 26 of 26 same code, but the text level differs in one file (a stray `return;` in `PreStepOperandControl`'s
constructor); the stand-in is the same on every run and under `-XX:hashCode=0`, 2, 3 and 4 (identity hashes are no cause).
**The cause is jrt's**, not alliin's: `ALLIIN_TRACE` shows each method decompiled twice at once, even for one class with one thread.
jrt's `ForkJoinPool` starts a worker for each `submit`, and alliin's `waitForAll` calls `future.get()` at once: when the joiner claims
the task first (`complete`, `tryRun`) it runs it, and the worker's `runForked`, finding it `fjRunning`, ran `exec` again beside it (its
branch for a CountedCompleter forked again after an `exec` that returned false, which cannot tell a parked task from one running
elsewhere now). Any program that submits and gets races so. The fix (the coordinator's decision: the runtime, not an alliin patch) is
the branch `jrt-fj-1210`: each task counts the runs owed to the workers started for it, a joiner that claims the task takes one, a
worker runs only for a push left (one run a submit or fork, as the JDK's queue gives it; re-forks still run), with jrt's regression test
`TestForkJoinSubmitRunsOnce`. It moves `gate_key` and the runtime's key, so it goes in with the next window's build; javad is rebuilt,
and `check p1`, `check self` (under the lock), the repros and JV7's AOT route run, on that build. No AOT route ran on the batch's runtime.

## As built: javad on Arbace, patch 0008, and the shadowable `cast` (2026-12-11, branch `jv7-1210`)

On branch `jv7-1210` from `mac/window2-1210` (the jrt ForkJoinPool fix, `jrt-fj-1210`), with `javad-fix-1210` merged. javad built on the
window's build `2ba4ce63` (2,187 s in the big lock: j2g 430 s, build-go 898 s; peak RSS 37.4 GB) passed `check p1` three times out of
three (plain and `-g` byte for byte the patched stand-in's, which are the record's, `3ae17012` and `e1380b6f`; the control failing) and
`source repros` twice out of twice (27 of 27, the decompiled text byte for byte `expected/`, the two runs' text identical): the race is
gone. **`check self` failed** (in the lock, peak 8.5 GB): 54 of 281 sources differ, 437 methods "Couldn't be decompiled", round 1's javac
refusing the result (100 errors); a second run gave the same 437 and the same output file for file (but the one file its input changed).

**The cause is Arbace's, not alliin's.** 421 of the 437 are `ClassCastException: FunctionExprent cannot be cast to arbace.lang.IFn` at
`IfPatternMatchProcessor.foldedSource`. Its Java `right instanceof FunctionExprent cast && cast.getFuncType() == ... ?
cast.getLstOperands().get(0) : right` was read by repr/java as `(if-instance [^FunctionExprent cast right] ... (cast Exprent (.get
(.getLstOperands cast) 0)) ...)`. A Java cast is written as the bare head `cast`, `arbace.core/cast`, a core var: doc/classes/SPEC.md
§1.1 and §9.5 make the dialect's names vars a namespace can exclude or shadow like any other core var, only the starred special forms
(`class*`, `if-instance*`, ...) unshadowable, and `cast` is Clojure's own (§5.5). arbace/classes/analyze.ae's `analyze-op` lets the
local win, as Clojure does, so the cast called the FunctionExprent as a fn. The converter qualifies a head as `arbace.core/cast`
(`sh`, arbace/repr/java/convert.ae) only in `simplify` and only when the unit's `*local-names*` holds the name, and `*local-names*`
(the unit's VARDEFs that `attr/local-of` takes as locals) does not hold pattern bindings: the units whose only `cast` local is a
pattern binding have no qualified cast (IfPatternMatchProcessor 66 plain, 0 qualified; DoStatement 26 and 0), those with a declared
`cast` local some (IntersectionCastProcessor 11, CloiureBody 6). The other 16 methods are 13 whole classes failing in
`VarDefinitionHelper.rename` (a `NullPointerException`): each holds a lambda with an `instanceof` pattern (CloiureConstants:69, `ex
-> { if (ex instanceof AssignmentExprent as && ...`) whose content method threw the same exception, so its variables have no names,
and `rename(nameMap, null, ...)` evaluates `name::equals` on null, as Java does (JLS 15.13.3); no second bug.

**The census.** A scope-aware script on stage 0 (each binding of the symbol `cast` by let, loop, if-instance, when-instance, a
parameter or pattern vector, catch; its init excluded; every `(cast ...)` head in its scope) over the shipped forms, 7,931 files of
`jdk/forms`, `jdk/javac/forms`, `overlay/` and `arbace/`: 9 binding sites, no cast in a binding's scope (the one report,
arbace/rust/front/build_run.ae's local fn `cast`, is Clojure that calls it on purpose); 14 Clojure namespaces of `arbace/` the script
could not read (auto-resolved `::alias/kw`) name `cast` only in comments. **The shipped runtime is not affected.** Over alliin's forms
the script finds the one site, IfPatternMatchProcessor.ae:250 (its positive control).

**Patch 0008 (the milestone's workaround, the user's ruling of 2026-12-11).** `jvm/alliin/patches/0008-cast-local-shadows-core-cast.patch`
renames the pattern binding `castExpr`; its header says it works around Arbace's bug and is dropped with the fix. The decompiler prints
the local variable table's name, so the patched tree is its own self-decompilation: the stand-in of the series 0001-0008 (`d9ab7d94`)
`check --standin self` 281 of 281 byte for byte, the fixpoint 445 of 445; `check --standin p1` plain and `-g` the record's. `vendor
convert` on window2's javac tool `c9ad94a0` (and again on the batch's `a6ccf528`, the same 315 files byte for byte): only
IfPatternMatchProcessor.ae changes; forms `03108a6a`.

**Open item, after the milestone (both move keys):**
- (a) repr/java emits a head no local can shadow: every `cast` (and every other core head the converter writes) qualified as
  `arbace.core/cast` where a local of that name is in scope, the converter's own cast emission included, pattern bindings entering
  `*local-names*` (or the qualification unconditional). This is what the SPEC implies: `cast` is a core var, shadowable by design.
- (a') the Java forms' analyzer refuses to let a local shadow `cast`: not what the SPEC says (§1.1, §9.5: only the starred forms
  are unshadowable), so it would change the dialect.
Then patch 0008 is dropped and the forms read again.

**javad of the series 0001-0008 on Arbace** (window2's build `daebbff0`, the merge of `mac/window2-1210` b63e388be: gate `daebbff0`,
javac `c9ad94a0`, aot `a28fb21c` unchanged; `bin/javad build` 1,329 s in the big lock at 36GiB/44, j2g 441 s, build-go 881 s, peak RSS
37.4 GB): `vendor verify` byte for byte; `check p1` twice, plain and `-g` byte for byte the patched stand-in's (the record's), the
control failing; **`check self` passes**: 281 of 281 sources byte for byte the patched tree, the fixpoint 445 of 445 class files (in the
lock, peak 10.5 GB); `source repros` 27 of 27, the text byte for byte `expected/`. The 437 methods are decompiled: 0008 alone closed
the CCE and the NPEs it caused.

## As built: the application loader's class path (write-ahead, 2026-12-11, branch `jvm-apploader-1211`; unbuilt)

The user's ruling of 2026-12-11: jvmi runs a program exactly as `java -cp` does, so `ClassLoader.getSystemClassLoader()` is the
application loader, the one that defines the program's classes. JVS24 (a) had `arbace.jvm.run` name its own Loader as
`java.system.class.loader`; under it `ModuleLayer.boot().findLoader("jdk.compiler") == ClassLoader.getSystemClassLoader()`
(test/java/jls/ModuleLayers.java) was false, the JDK's `java -cp` true. jrt keeps honoring `java.system.class.loader` (jdk26u's
`initSystemClassLoader`); only the runner stops relying on it.

- **jrt's application loader holds a class path** (`go/arbace/jrt/classpath.ae`, from jdk26u's `ClassLoaders.AppClassLoader`,
  `BuiltinClassLoader` and `URLClassPath` at `baf63fb` as their documented behaviour): empty until an entry is appended by
  `AppClassLoader.appendToClassPathForInstrumentation(String)`, the VM's entry (JVMTI's `AddToSystemClassLoaderSearch`), now in
  `ClassLoaders$AppClassLoader`'s member table (package-private, as the JDK's); the path made absolute and canonical, a
  directory when it is one then, else a jar read at its first use (Go's `archive/zip`); an empty element the working directory.
  The closed world's programs never append: their `java.class.path` (entry names only) and their loading are as before.
- **loadClass and Class.forName of the application loader** (`appLoad`, BuiltinClassLoader.loadClassOrNull): the class it
  defined or the closed world's, else under the class's loading lock (the loader is parallel capable) the first entry's
  `NAME.class`, its package defined as `defineOrCheckPackage` defines it (a jar's manifest's specification and implementation
  attributes, the package's section first; none for a directory), the class defined by the application loader from the bytes
  (`defineClassBytes`, arbace.lang.Bytecode): its `getClassLoader()` is the application loader, the system class loader and the
  boot layer's loader of the application modules. Class.forName with the application loader also takes an array of a class path
  class, and keeps the registry's latest class of a name as before when neither finds it. `getSystemClassLoader`'s
  `java.system.class.loader` class is loaded by the application loader first (its class path's too), as jdk26u's.
- **Resources**: `jdk.internal.jrt.ClassPathResources` (`find`, `findAll`: the system loader's `getResource`, `getResources`,
  `getSystemResourceAsStream`) take the class path's after the embedded resources and before ARBACE_PATH's, as URLClassPath finds
  them (a directory's `file:` URL, a jar's `jar:` URL), through the native `appClassPath0` (`resources.ae`); its forms
  `jdk/forms/jdk/internal/jrt/ClassPathResources.ae` converted by repr/java (`bin/jrt-convert predict`'s read, no javac).
- **The runner** (`arbace/jvm/run.ae`): takes the application loader before its `-D` options (a `-Djava.system.class.loader`
  then names a class the application loader loads, made with it as parent), sets `java.class.path` and appends each entry by
  reflection, the system class loader the run's; on an executable whose application loader has no such method, a Loader of its
  own as before JVS24. The frozen corpus (`--child-first`, `--init`) keeps its Loader. b2j's runner (`arbace/jvm/b2j.ae`, the
  crop's) still names `arbace.jvm.b2j.Loader` as `java.system.class.loader`: a follow-up for its lifted definitions.
- **The definer** (the coordinator's follow-up, its contract agreed with jls-pkg-1211's b2j agent): b2j defines a class path
  class from the forms it lifts, not by the class-file interpreter, so the define step alone can be replaced.
  `jdk.internal.jrt.AppClassDefiner` (jrt's own class, no Java: `Class.forName` finds it) has static `set(Object)` and `get()`,
  the same registration also `ClassLoaders$AppClassLoader.setClassPathDefiner(Object)`; the definer a
  `BiFunction<ClassLoader, String, Class<?>>` or an Arbace fn of two arguments (adapted by `AdaptFn`), null none. appLoad calls
  `apply(appLoader, binaryName)` only for a name the class path holds, after the loaded or closed-world class and the package's
  definition, under the class's loading lock alone (a reentrant monitor: the same name from inside the definer comes back
  without a deadlock), its answer the loader's (not recorded: b2j's lifted classes are the registry's, whose loader is the
  application loader), null ClassNotFoundException with no fall-back to the bytes, its exceptions propagated; without one,
  `arbace.lang.Bytecode.define` as before. jrt's `TestAppClassDefiner` (a fake definer: its calls, the loader passed, the null
  and absent names, the same name reentered, the alias) and its negative control (set null: Bytecode.define defines the next
  class); the definer's call disabled, it fails.
- **Not here**: the manifest's `Class-Path`, sealing (a seal base is a translated `java.net.URL` jrt cannot make), a class's
  CodeSource and signers, ClassCircularityError for a class path cycle (the Loader's reentrant lock had the same gap).
- **Proof so far**: jrt's tests `TestAppClassPathEntries`, `TestAppClassPathLoad` and the negative control `TestAppClassPathEmpty`
  (no class path, or a name no entry holds: nothing defined, ClassNotFoundException), with a stand-in for Bytecode.define, pass
  with the JB5, ClassLoader, Package and Proxy tests (`go test -run 'TestAppClassPath|TestJB5|ClassLoader|Package|Proxy' ./jrt` on
  the module `bin/jrt test --package jrt` prints, under `ulimit -v` 8 GiB); appLoad made to return nil, `TestAppClassPathLoad`
  fails (classpath_test.go:124). `bin/jrt-convert predict` of the changed overlay class: 255 of 257 read natively as committed,
  `vet` 0 refused, j2g's analysis 0 failures and 0 stubs. The runner on the window's build `daebbff0` (its fallback, no such
  method there): jls/Lambdas passes and ModuleLayers runs.
  The combined build proves ModuleLayers, t03295, compiler/c1/TestClassConstantPatching and the jvmi corpora.

## As built: ordinary programs decompiled, patches 0047-0054 (2026-12-25, branch `class-ordinary-1225`)

91 ordinary Java programs (java 26's output their answer), compiled by javac 26, their classes decompiled, the printed Java compiled
again and run, by the stand-in of the series on the JDK's JVM. Until now the decompiler was judged by whether the same code comes
back on the JDK's own classes, which hold few of these shapes. On the series 0001-0046, classes with `-g`: 73 right, 17 refused by
javac, 1 compiling and printing something else; with `-g:none`: 63 right, 28 refused. Every class file written back is the same bytes
(1,296 of 1,296, and as many through the symbolic forms).

The programs that compile and answer something else come first. Probes around the one found made them these:
- `b[i]++` as a value on a byte, short or char array: the element was read after the step (patch 0047).
- `"" + (double)n`, `(float)`, and the same after `+=`: the cast lost (0048).
- `"" + (t ? 'a' : 'b')`: printed as 97 (0048). `"" + (t ? (int)c : 1)`: printed as a char (0048).
- `assert t : 'c'`: the error's message 99 (0048).
- One refused by javac, found beside them: a lambda whose only statement is an `assert`, its braces left out (0049).

Beside them, probed and right with `-g` and with `-XDstringConcat=inline`: compound assignment and steps of fields, elements, locals
and boxes as values; casts before an overload (`print((int)c)`, `List.remove((Object)i)`, `String.valueOf((char)x)`, `(float)d`
beside a double's), division under a cast, narrowed values compared; chars in conditionals, switch expressions and `append`; strings of
equal hash in a switch; `finally` over returns.

**Open, without a local variable table** (javac's default flags, and `-g:none`), and silent: the class file does not say a local's
type, and a short whose value fits a byte is taken for a byte; `f(t ? a : b)` of two such locals may then choose `f(byte)` where the
program chose `f(short)`. The same where an Integer and an int share a slot: `o(box.f++)` may choose `o(int)` and not `o(Object)`. The call's descriptor says which; the cure belongs to a call's arguments and is not made.

Repros, each with its control and each failing without its own patch: `NarrowElementStep`, `AssertDeclaredMessage`, `LambdaAssert`, and
`RecipeDeclaredType` on the route's way. The 281 sources are their own decompilation; the text of seven JDK modules is unchanged by
the three patches (java.compiler, jdk.internal.opt, jdk.jartool, jdk.jdeps, jdk.jlink, jdk.unsupported, jdk.zipfs: 411 files).
All of this on the stand-in; the decompiler built by Arbace has not run this series.

**The second series, patches 0050-0054** (the same day). The review of 0047-0049 gave three programs that still compiled and answered
something else; probes of record patterns gave two more, and the 91 programs one:
- `t ? (Object)i : (Object)d` of an Integer and a Double: both unboxed to one number (0050).
- `"" + (int)c[0]++` and `"" + (int)(c[0] = 'q')` of a `char[]` parameter: printed as chars (0050).
- `case P(var a, var b) when COND` in a switch: the guard lost, the case taken always (0051). A restart of the switch that is left over
  after the guards are found now refuses the method by name.
- `while (o instanceof Q(var a, var b))`: the component cast to the record, a ClassCastException at the run (0051).
- `((A)this).n` with an `n` in the class between: printed `super.n`, the other field (0052).
- An arm that is a field of a generic class, `t ? (Object)i.v : (Object)d` with an `i` of `Cell<Integer>`, or such a field under a
  cast that is not printed; and a static field reached through an instance, `((A)this).s` (0054, both from the second review).
- Texts that javac refused (0053): a static field set from another constant's field, a lambda that reads the static field it sets,
  `@Override` over a private method, an enum's constant as a case of a sealed interface, `case null` beside an exhaustive switch.

The 91 programs now: with `-g` 78 right, 13 refused by javac, none that answers something else; with `-g:none` 67 right, 24 refused,
none that answers something else. The 281 sources are their own decompilation, and the seven modules' text is unchanged. Repros, each
with its control and each failing without its own patch: `BoxedConditionalArms`, `RecordPatternGuard`, `RecordPatternInLoop`,
`RecordPatternPrimitives`, `HiddenField`, `EnumSiblingField`, `GenericFieldArms`, `HiddenStaticField`, and `ElementStepType` on the route's way.

**What is left, by cause** (with `-g`; nothing of it compiles to another answer):
- a record pattern whose component is itself switched on by type (several cases of one record that differ in a component's type): the
  inner `typeSwitch` stays, or the method is refused (4 programs of the 91);
- a type argument that the class file does not hold and inference does not find again: a raw `new`, a method reference through a
  wildcard, a raw cast in the source (5: `Optional::stream`, `new Outer<>(1).new In<>("two")`, `(List)List.of("s")`,
  `() -> new EnumMap<>(K.class)`, `Stream.<UnaryOperator<Integer>>of`);
- `m += m += m += 3` (1); a class whose simple name a local variable hides (1); a statement `null;` from an unused unboxing (1); a
  local record used before its place in an implicit class's `main` (1).

The second review's own programs add, refused: a guard on a record with a boolean or char component; a guard on a nested record pattern,
several cases of one record; `C.super.n` inside an anonymous class (printed as `C.access$001(C.this)`); `case 1` beside
`case Integer i when ...` on an Integer; with `-g:none`, `case Integer i` beside `case null`. And `mk().peek(x -> x)` for
`X.<Integer>mk().peek(x -> x.intValue())`, mk a generic static method: the call's type argument is not printed. A possible gap that
no program shows (39 arms tried): 0054 asks an arm's type of a copy, and an invocation's copy leaves out `pinnedTypeArgs`.

With `-g:none` 13 others are refused (and two of these are not): 11 for a local whose type, or its type argument, only the variable
table held, and 2 for a local the decompiler finds no type for and writes `<unknown>` (a closed resource, a pattern's binding).

**The same 91 sources through repr/java** (read without javac on stage 0, printed). 86 are read; five need javac's tool, by name (a
compact source file and a module import, whose imported classes the native reader does not find; three by its own refusals), and are
read by it. In the full layout all 91 come back byte for byte, one of them only since a cure made here: a case's guard with a
pattern keeps its value for the case's body, and the printer, taking that holder away, took the member for an edited one and printed it
anew (`Guard.java` in test/repr/java/layout). Printed anew (the lines layout) and compiled by javac 26, of 86: 58 compile and every one
prints the program's output; 28 are refused, 27 for type arguments the forms do not hold (doc/classes/PRINTER-NOTES.md, JP4) and one
for the same guard with a further condition, cured in the same place. Of these 86, 64 are read again
without javac; 56 give the same forms, and eight others that mean the same: a number's radix (`0xff`, 255), a constant's type or a
box written out (`1`, `1.0` where a double is wanted), a method reference's type arguments, a local's scope. The second print is the
first's but for three of the eight.
