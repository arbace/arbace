# REAP: read, eval, AOT and print for Clojure, Java and Go — survey and plan

Status: survey and plan, 2026-10-24, at the user's request (doc/JOURNAL.md, 2026-10-24, "the next
milestone's goal, full support for Clojure, Java and Go"). The milestone's working name is the
user's: **REAP**, Read + Eval + AOT + Print (it echoes REPL). Its tag is decided (the user,
journal 2026-10-24): **`arbace-reaps-3-crops-v1`**, the three crops being Clojure, Java and Go, an
annotated tag (and the journal's entry) naming the crops and their versions: Clojure at its
vendored revision (`clojure/clojure` `98d735fab02f`, 1.13.0-master-SNAPSHOT), Java 26 (jdk26u
`baf63fbe`), Go 1.27.1 (TamaGo's go1.27.1). Nothing else here is adopted: no
code under `arbace/`, `go/`, `bin/` or `test/` changed, and the decisions are the user's, as
proposals RPS1-RPS17 (§8). The milestones are REAP1-REAP9 (§7).

Reading this file after the tags. The sections from the Executive summary to Appendix A are the survey as of
2026-10-24, kept as written: their "today", "now", "running", "to come" and "not run" (the numbers of §1 to §5, the
plan's days and its running milestones, the risks) count from that date, and the "As built" and "Decided" sections are
dated as their headings say. The matrix's present is `bin/reap`'s and the two records: "REAP v1's divergences" (the tag
`arbace-reaps-3-crops-v1`, 2026-10-27) and "REAP v2's divergences" (the refreshed record at the tag
`arbace-reaps-3-crops-v2`, 2026-11-01: Java eval, AOT and print passing 1,848, 1,921 and
2,598 against v1's 1,683, 1,869 and 2,584; Clojure's deferred cases 1 against v1's 11).

Names. `RP1` is taken (the reproducibility amendments of 2026-10-11, doc/go/J2G-SPEC.md,
"Reproducibility"; BOX-NOTES.md, `test/jrt/tables.ae`), so the milestones are **REAP1..REAPn**; **RPS** is
unused and names the proposals. FS (the files' amendments FS1-FS7, JRT-NOTES.md), FL and FU were
also looked at: FS is taken.

Base: branch `full-support-survey`, from main `fcda820e`. The executable that measured is the
essential gate's build of main (`.tmp/arbace-go-gate/amd64/arbace`, 13:03 the same day, its
sources main's but for the journal's last commits), used read-only as the tools' host
(`ARBACE_HOST_EXE`); the Go forms measured are main's conversions of `$GOROOT/test`
(`.tmp/repr-go/forms/linux-test`, `linux-errtest`, of 04:26 the same day, the native reader's),
read in place; gc is TamaGo's go1.27.1 (`/root/tamago-go`), without cgo; every measurement ran
through the host's heavy-command slots, at 6 jobs (the evaluated build's j2g and suite at 8). The scratch is the worktree's `.tmp/fs/`
(Appendix A), kept.

The binding decisions (journal 2026-10-24): the criterion is goi's v1 rule (each language's
conformance corpus at each level against its reference; none fails; every non-pass in a recorded
class with its reason, by design or deferred and named); Java's read is javac on Arbace (JN9b-JN9d
beside, not gating); Go's AOT is Arbace's build of Go forms (repr/go's print and Go's toolchain,
`arbace.build.go`), checked over `$GOROOT/test` against gc as goi's check is; the host
(linux/amd64) alone, forms only (no box subsets, no language text at the REPL, no GPS11); the
tag `arbace-reaps-3-crops-v1`, annotated with the crops' versions. The Java
conformance survey's JC1-JC8 and JCS1-JCS15 (doc/classes/JAVA-CONFORMANCE-SURVEY.md) are binding
for Java's eval and AOT.

Contents: Executive summary · 1 The REAP matrix · 2 Clojure · 3 Java · 4 Go · 5 Measurements ·
6 The gaps by class · 7 Plan (REAP1-REAP9) · 8 Proposals (RPS1-RPS17) · 9 Risks · 10 Sources ·
Appendix A: the scratch.

## Executive summary (2026-10-24)

- **Where the matrix stands (§1).** Of the twelve cells, **six are at the v1 rule in substance
  today** — Clojure read and print, Go read, eval and print, Java read — with nothing failing; what
  they lack is the record in goi's form (classes as data, by design or deferred, judged by a tool).
  **Two are close**: Clojure eval (Clojure's suite 20,506 of 20,520 assertions on the test build,
  the 14 others and 230 not run all recorded with comments, the oracle 22,658 of 22,711 with 53
  known) and Go AOT (measured here: 1,032 of 1,051 run programs, 388 of 407 judgeable errorcheck
  programs, every non-pass in a class goi already has or a small new one). **Four have real work**:
  Clojure AOT (the suite has never run compiled; diffcheck's pair 12,020 of 12,041 with j2g's F2.4
  limit, 11 cases, open), and Java eval, AOT and print (the conformance sample interpreted 60.3%,
  by j2g 67.3%, the plan JC1-JC8 running; print checked on three corpora but not on the
  conformance corpus).
- **Go's AOT, measured (§5.1, §5.2).** No check ran `$GOROOT/test` through `arbace.build.go`
  before: goi's reference is the printed forms built by gc (Arbace's AOT itself), and repr/go's
  round trip proves the printed source compiles to gc's code symbol by symbol (1,713 test
  programs, 376 std packages), not that the module build runs as gc's run of the original does.
  Built here by `bin/build-go` from main's forms and run against gc's build of the originals: with
  the lines layout **1,032 of 1,051 run programs pass**, 6 fail (all in classes goi already
  records: the go command's logs 2, a `//line` directive, a selector or call split over lines 2,
  `runtime.GOROOT` under `-trimpath`), 13 need gc's flags; with `bin/build-go`'s default gofmt
  layout 1,022 (10 more: `runtime.Caller`'s lines). The errorcheck programs' printed forms compiled
  by gc and judged against the originals' `// ERROR` comments: **388 of 407** (16 fail: spellings,
  lines and imports the forms of an invalid program do not keep, goi's GC49 class and its kin; 3
  the printer refuses), 134 without forms (the invalid programs repr/go cannot convert), 124 with
  gc's later phases' flags (judgeable at this level, since it is gc: RPS17).
- **Clojure's eval and AOT (§2.4, §2.5, §5.3).** The suite's test namespaces are evaluated today on
  a compiled runtime; the evaluated build (`ARBACE_AOT=0`), measured here, gives the same 20,506 of
  20,520 with the same 14 (so the 14 are the evaluator's or the world's, not c2j's). The AOT level
  needs the suite compiled (REAP3), with F2.4's limit fixed (RPS6).
- **Java (§3).** Read is complete (2,121 of 2,121 tests read, 5,500 class files byte for byte;
  diagnostics 1,116 of 1,211, the rest `ct.sym`, doclint, options); eval and AOT are the conformance
  survey's plan; print adds a level to `bin/java-check` (REAP5) and decides the 39 type-argument
  files (RPS9).
- **Plan (§7): REAP1-REAP9 with Java's JC1-JC8, about 24 to 41 working days** (27-46 with JC7):
  REAP1 the record and `bin/reap` (2-3), REAP2 Go AOT as `bin/goi check --aot` (1-2), REAP3
  Clojure's suite compiled and F2.4 (3-5), REAP4 Clojure's deferred (1-3), REAP5 Java's print level
  (1-2), REAP6 goi's deferred (running), REAP7 a user's AOT entry (1-2), REAP8 the essential
  subsets (0.5-1), REAP9 the milestone run (1-2: `bin/gate --full`, the fixpoint, the re-seed, the
  tag); Java's JC1-JC6 and JC8's record 14.5-23, the long pole.
- **Recommended first:** REAP1 now (data and a tool, beside the five agents), REAP2 after
  `goi-after-v1` merges, REAP3 after JFS65 (b); RPS2 (a), RPS4 (a), RPS6 (a), RPS12 (a), RPS17 (a).

## 1. The REAP matrix

What each cell is in Arbace, its corpus, its reference, the check and number of 2026-10-24 ("today"), and the gap to
the v1 rule. "Record" says whether the non-passing cases are already data with a reason per class
(as `test/goi/divergences.edn`) or only scattered (a reference's comments, a known file's reasons
without by design/deferred).

| cell | in Arbace | corpus | reference | check (gate) | today | gap to the v1 rule | record |
|---|---|---|---|---|---|---|---|
| **Clojure read** | `LispReader`; repr/clojure `read` | the suite's `reader`, `edn`; the oracle's reader forms; the frozen `clojure/`, the suite, its libraries | upstream's suite; the frozen JVM; the original text | `suite-go`, `oracle-go` (essential); `bin/repr-clojure check --suite --roundtrip` (`--full`) | 7,796 of 7,796; 602 of 602; round trips 0 differences | none failing; the classes as data (the one-way rules) | prose (REPR-CLOJURE.md), known file empty |
| **Clojure eval** | the evaluator (`Compiler$Evaluator`) | Clojure's suite (85 ns, 20,750 assertions, 27 specs); the oracle (22,711) | upstream's run; the frozen JVM | `suite-go`, `oracle-go`, diffcheck (essential) | 20,506 of 20,520 run (11 fail, 3 errors), 230 not run; generative 27 of 27; oracle 22,658, 53 known | the 14 and the skipped as classes; 6 deferred named (REAP4) | the reference's comments; the oracle's reasons |
| **Clojure AOT** | c2j → j2g → `arbace.build.go` | the runtime's namespaces (every build); diffcheck's corpora; **the suite: not run** | upstream's run; the evaluated half (diffcheck) | diffcheck (essential), the suite and oracle over compiled core | diffcheck 12,020 of 12,041, 21 known (11 of them F2.4's limit) | the suite compiled (REAP3), F2.4 (RPS6), classes | diffcheck's known with reasons |
| **Clojure print** | `pr`, `print-method`, pprint; repr/clojure `print` | the suite's `printer`, `pprint`; the oracle's printing, format; repr/clojure's corpora | upstream's run; the frozen JVM; the original text | `suite-go`, `oracle-go`; `bin/repr-clojure check --roundtrip` | 548 of 548; 722 of 722; 0 differences | the record only | none needed beyond REAP1 |
| **Java read** | javac on Arbace + repr/java | jdk26u's jtreg tests (JCS2), repr/java's corpora, jdk26u's 68 modules, langtools' golden diagnostics | the JDK's javac (class files, diagnostics); javac on Arbace's trees (the converter's checks) | `javac-vendor classes`, `repr-java check --suite`, `--jdk`, `parse-check`, `front-check`, `attr-check` (`--full`); JC3 | sample 2,121 of 2,121, 5,500 class files equal; diagnostics 1,116 of 1,211 | JC3's levels; >9-dimension arrays (JCS12 (b)); classes (`ct.sym`, doclint, options) | prose (the conformance survey §5.5) |
| **Java eval** | `arbace.classes.interp` | the jtreg corpora (JC1), the JLS corpus | the JDK's run (JCS3, JCS5) | diffcheck's Java pair, oracle `defclass`; JC1's `bin/java-check` (running) | sample 1,279 of 2,121 (60.3%); diffcheck 723 of 725 | JC1, JC4, JC5, JC6, JC8 (842 non-passing: world 505, bugs 73, analysis 79, ...) | JC1's `test/java/divergences.edn` (to come) |
| **Java AOT** | j2g → `arbace.build.go` | as eval | as eval | diffcheck's Java pair, `bin/j2g-check`, the test build; JC2 | sample 1,427 of 2,121 (67.3%) | JC2, JC5, JC6 (refused 104, failing 145, ...) | to come with JC2 |
| **Java print** | repr/java `print` (lines; `:full`) | baseline 183, samples 14, `jdk/forms` 838 Java files; **not the jtreg corpus** | the original Java (text), the forms read back, javac's class files | `bin/repr-java roundtrip --corpus baseline,samples,jdk --text` (`--full`) | `:full` 1,035 of 1,035 byte for byte; anew: forms 1,080 of 1,117, javac rejects 39 jdk files, class files 628 of 1,035 (the rest by design) | the conformance corpus (REAP5); the 39 decided (RPS9) | `*-known.edn` with reasons |
| **Go read** | repr/go's native reader; gc's syntax errors | 22 corpora (std, `$GOROOT/test`, tamago, cmd, ...) | the helper (go/parser, go/types) | `bin/repr-go native-check --fresh` (`--full`) | 12,158 of 12,158 equal; 117 raw only, 73 rejected (by design) | the record only | `native-known.edn` (empty), raw-only in prose |
| **Go eval** | goi | `$GOROOT/test` (1,837) | gc | `bin/goi check` (`--essential`; `--full`), `divergences` | 1,610 pass, 0 fail, 227 in 17 classes | GC157 (6), `go:embed` (2): running | `test/goi/divergences.edn` |
| **Go AOT** | `arbace.build.go` (`bin/build-go`, `go/run-compiled`) | `$GOROOT/test`'s 1,051 run programs, 680 errorcheck, 127 run directory tests | gc on the originals | the round trips' code level (`--full`); **none of runs** | measured: run 1,032 of 1,051 (lines layout), errorcheck 388 of 407 judged | the check (REAP2), the classes, directory tests (RPS11), gc's flags (RPS17) | none (§5's scratch) |
| **Go print** | repr/go's printer | std 376, test programs 1,713, directory tests 254; `:full` over the same | gc's trees, export data, code; the original text | `bin/repr-go roundtrip`, `--text`, `--dirs` (`--full`) | every level 0 known; text 3 known; tests 9 known | the record only | `roundtrip-*-known.edn` with reasons |

## 2. Clojure

### 2.1 What the four levels are

Clojure's text is Arbace's text but for the dialect's renames (doc/VENDOR-NOTES.md), and Arbace
reads, evaluates and prints Clojure itself. So each level has a language half and a bridge half:

| level | the language's own | the bridge (repr/clojure) |
|---|---|---|
| read | Arbace's reader, `arbace.lang.LispReader` (and `arbace.edn`, `arbace.core/read`): Clojure's text into data | `bin/repr-clojure read`: a Clojure library's `.clj`/`.cljc` text into Arbace's `.ae` text, the rules of `arbace.repr.clojure.rules` |
| eval | the evaluator (`Compiler$Evaluator`, `arbace/lang/Compiler.ae`: each node's `evalIn`, F7's generated `CompilerNodes.ae`): code loaded from source at run time | — |
| AOT | c2j (`arbace.c2j.*`): a namespace's analyzed units compiled to Java forms, j2g to Go forms, repr/go's print, gc (`ARBACE_AOT=1`, the default since S6): the runtime's own namespaces in every build; any other namespace only in diffcheck's program | — |
| print | the printer (`pr`, `print-method`, `print-dup`, `arbace.pprint`, `cl-format`) | `bin/repr-clojure print`: `.ae` back to Clojure's text, each rule reversed |

Recommended (RPS2): both halves at read and print, the language's half being what Clojure's suite
and the oracle exercise and the bridge's what its round trip proves; neither alone is "Clojure
read" for a user, who reads Clojure files (the bridge) into forms (the reader).

### 2.2 The corpora and the references

- **Clojure's suite** at the vendored revision (`clojure/clojure` `test/` at
  `98d735fab02f337cee654cb0629bddc09883a75a`, Clojure 1.13.0-master-SNAPSHOT), 85 test namespaces,
  809 tests, 20,750 assertions and 27 test.generative specs, all passing upstream on the JDK
  (`test/baseline-results.edn`'s control run): the language's own conformance corpus, as
  `$GOROOT/test` is Go's. Its reference is upstream's run (every assertion passes), so a non-pass is
  any assertion that does not pass or does not run.
- **The oracle** (`bin/oracle`, doc/go/ORACLE.md): 22,711 cases (hand-written forms by topic, the
  suite's assertions harvested as self-contained forms, class scripts, regex), the frozen JVM
  Arbace's results (`arbace-for-java-26-v4`) recorded in `test/oracle/expected`.
- **diffcheck's Clojure pair** (`bin/diffcheck`, F2): the oracle's forms corpora evaluated against
  the same namespaces compiled by c2j (12,041 cases); no external reference, the two halves against
  each other.
- **repr/clojure's corpora**: the frozen `clojure/` (the vendored tree, from the tag), the suite
  (103 files) and its six test libraries (33 files); reference: the original text, byte for byte.

### 2.3 Read

- Arbace's reader: the suite's `reader` namespace 39 tests, 7,796 assertions, all pass; `edn` and
  `generators`' specs pass; the oracle's `forms/reader.ae` 466 of 466 and `harvest/reader.ae` 136
  of 136 (no known mismatch is the reader's); test.generative's reader specs (read of `pr-str`'s
  output) pass.
- repr/clojure (`bin/repr-clojure check --suite`, `--roundtrip`, `bin/gate --full`): the suite's
  translation against its digest (`test/repr/clojure/suite.sha256`), and Clojure → Arbace →
  Clojure byte for byte over the frozen tree, the suite and the libraries in each mode
  (`--keep-ext`, `.ae`, `--full`): **0 differences** (`test/repr/clojure/roundtrip-known.edn`, every
  corpus `{}`). One-way by design, recorded in REPR-CLOJURE.md ("The one-way rules"): a `.cljc`
  read without `--full` comes back as its `:clj` reading; `SecurityManager`'s spelling.
- Gap: none failing. Missing for the v1 rule: the classes as data (the one-way rules are prose and
  the check's tolerance; RPS3), and the corpus statement (which trees are the read level's corpus).

### 2.4 Eval

- **Clojure's suite on the test build** (`bin/clojure-tests` with `CLOJURE_TESTS_GO`, the essential
  gate's `suite-go`): every test namespace loaded from source and **evaluated**, on a runtime whose
  namespaces are compiled (`ARBACE_AOT=1`). 76 namespaces run (all load), 777 tests, 20,520
  assertions: **20,506 pass, 11 fail, 3 errors**; test.generative 27 of 27; 9 namespaces and 6
  tests skipped (`test/arbace-go-results.edn`'s `:skipped`, `:skipped-tests`), 230 of upstream's
  assertions not run (namespaces 190: `clojure-xml` 1, `genclass` 54, `java.javadoc` 5,
  `metadata` 53, `serialization` 77; tests 40: `compilation`'s `clj-1208`, `java-interop`'s four,
  `reflect`'s `invoke-checks-accessibility`, `transducers`' `seq-and-transducer`).
- The 14 not passing (all in the reference, each with a comment):
  - `compilation`: `primitive-return-decl` 2, `incorrect-primitive-type-hint-throws` 1 — the
    evaluator evaluates primitive fns boxed (EVAL-PLAN.md Q1: no recur-mismatch warning, no "Cannot
    coerce long to int"): **by design of the evaluator**; `test-compiler-line-numbers` 7 — the
    evaluator's stack traces give a field access, a field assignment and an invoke's `IFn` cast the
    enclosing call's line: **deferred** (a fix in the evaluator's frames, or by design);
  - `java-interop`: `test-invoke-fiprim-rets` 1 fail 1 error, `test-match-prim-args-only-to-2` 1
    error — a fn adapted to an interface `definterface` makes at run time (run-time interfaces
    carry no annotation; jrt adapts fns to the world's interfaces only): **deferred**;
    `test-proxy-super` 1 error — a proxy of `java.util.BitSet`, not one of the Go build's proxy
    superclasses: **deferred** (the proxy superclasses' list, J2G-SPEC).
- **The skipped**, by design (decided): D6's namespaces (`arbace.xml`/SAX, `inspector`/Swing,
  `javadoc`, `repl.deps`), gen-class, Java serialization (the user, 2026-10-10), the AOT class file
  test (`clj-1208`: no class files), `java.awt` (D6), ASM reading a proxy's class file; deferred:
  `javax.xml.stream` (`reflect`), and `seq-and-transducer`, 200,000 test.check trials beyond the
  900 s a namespace may take (574 s alone after step 7, EC7 not taken: speed).
- **The oracle** (`bin/oracle check`, essential gate): **22,658 of 22,711** (55 by V11), **53
  known** in 9 groups (`test/oracle/known-go-amd64-frozen.edn`): locales (root and English only,
  the user's decision) 42, the security providers 1, serialization 1, the evaluator's fns without
  primitive interfaces (Q1) 3, `SecurityManager` 1, a message's wording 1, main's divergences from
  v4 2, the StringBuilder's identity hash 1 (not reproducible), **the boxed NaN's identity** 1 (the
  file says the JVM's `false` is right: a bug of Arbace's, kept known: deferred, RPS5).
- **The evaluated build** (`ARBACE_AOT=0`, the runtime's namespaces evaluated too): not run since
  S6 made the compiled build the default (SA151's condition then: the suite and the oracle as
  recorded). Measured here (§5.3): the same 20,506 of 20,520, the same 14 not passing, test.generative 27 of 27.
- Gap: every non-pass is recorded with a comment, but not as classes (id, by design or deferred,
  where decided) and not judged by a tool that fails on an unclassed one (RPS3, REAP1); the
  deferred ones named: line numbers (7), FIPrims (2), BitSet's proxy (1), NaN's identity (1),
  `javax.xml.stream` (1 test), `seq-and-transducer` (1 test).

### 2.5 AOT

- **What runs compiled today.** Every namespace of the runtime (`arbace.core` and the 100-odd
  embedded) in every build since S6: Clojure's suite and the oracle run on compiled `arbace.core`,
  so both judge c2j over the runtime. A user's namespace is never compiled: `compile` writes no
  class files (D13), and nothing builds a program from a user's namespaces but diffcheck's own
  script (`bin/diffcheck` steps 3-4: prepare under `ARBACE_COMPILE`, `arbace.c2j.main/run`, j2g
  `--program`, `bin/build-go`; the compiled namespaces loaded by `Compiler$AOT/load`).
- **diffcheck's Clojure pair** (essential gate): **12,020 of 12,041** agree, 21 known
  (`test/diffcheck/known.edn`): compiled code interns the vars it names at load (4, as the JVM's
  AOT: by design), an identity hash (1, not reproducible), `Compiler/LINE` in a compiled loader (1,
  as the JVM's `__init`: by design), symbols shared in a compiled constant pool (1, F3.3 (a)
  decided), compiled fns implementing `IFn$LL`/`IFn$LOL` where the evaluator's do not (3: the
  compiled side is the JVM's answer; the evaluator's Q1), and **j2g's limit left by F2.4** (11: a
  compiled deftype or fn whose Clojure code names the namespace's vars, or holds a `deftype*` in a
  fn, is left out of j2g's analysis and the code naming it fails where it runs: deferred, a real
  gap of the AOT level).
- **Clojure's suite compiled**: never run. It is the AOT level's corpus as it is the eval level's
  (RPS4). What it takes (REAP3): the suite's namespaces and test libraries prepared and compiled
  with the runtime's (diffcheck's steps), the program built with the suite's Java fixtures (the
  test build's), and the runner loading each test namespace through its compiled loader (an
  embedded source's path in `RT.load`, or `Compiler$AOT/load` as diffcheck's driver does). The
  suite's own harvest in diffcheck (`forms/harvest/*`, 3,189 forms of the suite's assertions,
  compiled) agrees but for one case (`harvest/vars.ae:5`, the position above), so the expected
  differences are the namespaces' load-time semantics and F2.4's limit, not the assertions.
  Expected to pass where the evaluator does not: Q1's three `compilation` assertions (compiled fns
  are primitive, diffcheck's three).
- Gap: the corpus run (REAP3), F2.4's limit (fix or defer, RPS6), the classes (REAP1).

### 2.6 Print

- The printer: the suite's `printer` 74 of 74, `pprint` 474 of 474 (proxies of `BufferedWriter`),
  the oracle's `printing.ae` 396 of 396, `format.ae` 326 of 326 (no known mismatch is the
  printer's: the StringBuilder's hash is the hash's).
- repr/clojure print: §2.3's round trips, 0 differences; `print --in-place` of the translated suite
  equal to Clojure's tree (`check --suite`).
- Gap: the record only (REAP1).

## 3. Java

### 3.1 What the four levels are

| level | in Arbace | check today |
|---|---|---|
| read | javac on Arbace (javac's Java forms run by Arbace, `target/arbace-go/amd64/arbace-javac`) with repr/java's converter on it: Java text into Java forms (`bin/repr-java read`); the class files javac on Arbace writes as the front end's own output | `bin/repr-java check --suite`, `check --jdk` (68 modules, forms as hashes), `bin/javac-vendor classes`, `parse-check`, `front-check`, `attr-check` (all `--full`) |
| eval | the Java forms' interpreter, `arbace.classes.interp` with `Compiler$CF`/`CFGo` (a `defclass` at the REPL) | diffcheck's Java pair; the oracle's `defclass`; JC1's `bin/java-check --levels interp` (being built) |
| AOT | j2g: Java forms to Go forms in a closed world, `bin/j2g --program`, `bin/build-go` | diffcheck's Java pair; `bin/j2g-check`; the suite's Java fixtures (the test build); JC2 |
| print | `bin/repr-java print` (`arbace.repr.java.print`): Java forms back to Java, the lines layout or mode `:full`'s record | `bin/repr-java roundtrip --corpus baseline,samples,jdk --text` (`--full`) |

### 3.2 The corpus and the reference

jdk26u's jtreg tests at the platform's pin (JCS2 (b)), first the run tests of `jdk/java/*` (but
AWT and Swing), `langtools/tools/javac` and `hotspot/jtreg/compiler` (about 4,400 with the
`@compile` and JIT-option ones; the survey's sample 2,428, 2,121 passing on the JDK), and a small
hand-curated JLS corpus; the reference the JDK's run of the same renamed sources, recorded as data
(JCS3-JCS5), stdout and status. For read also the corpora repr/java already has (the baseline,
the samples, `jdk/forms`, javac's sources, jdk26u's 68 modules) and langtools' 1,211
golden-diagnostics tests.

### 3.3 Read

- The conformance survey's sample (§5.2, §5.5 there): **2,121 of 2,121** tests read (2,304 files),
  their 5,500 class files equal to the JDK javac's byte for byte; golden diagnostics 1,116 of
  1,211 (the JDK's own javac 1,157).
- Non-passing, by class: `--release N` (no `ct.sym` on Arbace: 31 of the 36 where only the JDK
  matches, and most of the 28 where both differ differently), doclint (4: jdk.javadoc's doclint is
  not in javac's world), `-encoding ascii` and a jar on `--module-path` (unsupported on Arbace), an
  annotation processor's message, a bad header's path, a lint option; the 23 + 3 where the golden
  files are not what either javac gives (the reference's, not Arbace's: out of the corpus by JCS3's
  rule); arrays of more than nine dimensions (2 tests: the forms do not read back, JCS12 (b), a
  fix).
- Gap: the levels `classes`, `read`, `diagnostics` in `bin/java-check` (JC3), the classes as data;
  JCS12 (b)'s fix (part of JC5).

### 3.4 Eval

The conformance survey's §5.3, §6.1-§6.2: **1,279 of 2,121** (60.3%, one `do` per test); 842 not
passing: the world 505 (reflection's annotations and generic types 70, extendable superclasses 67,
missing members 55, zip and jar 52, serialization 46, other classes 42, `java.lang.invoke` 35,
javac's API 34, management 31, logging 25, references 15, classfile 15, `StackWalker` 9, protected
members 5, locales 4), the interpreter's bugs 73 (JC4, running), the analysis 79 (JC5), the REPL's
model 23 (JC4's source lookup, JCS8 (b)), timeouts 83 (HotSpot's JIT warm-up loops: speed), the
harness 41, repr/java's arrays 2, others 33. Gap: JC1 (the check, running), JC4 (running), JC5,
JC6 (the world decided, the corpus widened), then the classes as v1 (JC8's record).

### 3.5 AOT

The conformance survey's §5.4: **1,427 of 2,121** (67.3%; 1,610 tests in one program, 88.6% of
them pass); refused by j2g 104 (the analysis 77, Go that does not compile 23, the edge and names
4), 308 refused for a JDK class outside the world, 99 left out by the harness, 145 failing (the
world's members 83, reflection over non-public members 13, jrt's `Calendar` and friends 11, the
unnamed-package roots 13, ...), 19 differing, 19 timeouts; 20 pass only interpreted, 232 only
compiled. Gap: JC2 (the compiled level and j2g's findings: a class's failure its own, JCS15's
names, the eight kinds of Go that does not compile, the unnamed-package roots), then the world (JC6).

### 3.6 Print

- `bin/repr-java roundtrip` (PRINTER-NOTES.md), three corpora: mode `:full`'s text level **1,035
  of 1,035** Java files byte for byte, their class files the originals', no known difference;
  the lines layout (forms printed anew): forms equal baseline 189 of 189, samples 17 of 17, jdk 874
  of 911; class files equal 143 of 183, 12 of 14, 473 of 838 (the rest by design: the forms do not
  record `?:` against `if`, a switch expression against a statement, a local's default
  initializer, fall-through, an increment's place, code order; 40 + 2 + 365 recorded); javac
  rejects 39 of jdk's printed files (Java's type arguments in code are not in the forms, SPEC §1
  principle 4, and the printer's casts do not recover them: 30 forms missing, 7 package files);
  `java/util/Random.ae`'s literal overload (1); radixes at the `ae` level (7 + 95). All in
  `test/repr/java/roundtrip/*-known.edn` with reasons.
- Not covered: the conformance corpus. Nothing prints jtreg's tests' forms back; JC's levels do
  not include print.
- Gap: the level `print` in `bin/java-check` (forms → Java → forms equal, javac accepts the
  printed Java, and its class files against the original's, by JCS3's classes; REAP5); the 39
  type-argument files decided (RPS9: deferred, the printer inferring type arguments, or the forms
  carrying them through JFS75 (b)'s model).

## 4. Go

### 4.1 What the four levels are

| level | in Arbace | check today |
|---|---|---|
| read | repr/go's native reader (`bin/repr-go read`, GP5: go/parser and go/ast run as compiled Go forms in goi's table, the loader, goi's checker in its resolve mode for the annotations), gc's syntax errors (`syntax-errors`, GP6) | `bin/repr-go native-check --fresh` (22 corpora against the helper, the oracle), the round trips' tree level |
| eval | goi (`arbace.go.*`, `go/arbace/goi`): Go forms interpreted, checked by goi's checker | `bin/goi check` (`--essential` in the essential gate), `bin/goi divergences` |
| AOT | `arbace.build.go` (`bin/build-go`, `go/run-compiled` at the REPL): repr/go's print into a module, gc builds it | `bin/repr-go roundtrip` (tree, export, code), `--dirs` (and run), goi's references; no run of `$GOROOT/test` through `arbace.build.go` against gc on the originals before this survey (§5.1) |
| print | repr/go's printer (`arbace.repr.go.print`), the lines and gofmt layouts and mode `:full` | `bin/repr-go roundtrip amd64`, `linux/amd64`, `--text amd64`, `--dirs` (`--full`) |

### 4.2 The corpus and the reference

`$GOROOT/test` of TamaGo's go1.27.1 for linux/amd64 (as goi's check: 1,051 single-file run programs
and 127 directory tests with a run action, 1,178 in all, and 659 errorcheck programs in goi's corpus
`linux-errtest`), and
for read and print also std (`linux-amd64`, 376 packages) and the round trips' 1,713 test
programs; the reference gc: the originals compiled and run as Go's test driver does, their
`// ERROR` comments judged by its judge (`gocmp errorcheck`), and for read the helper
(`tools/godump`: go/parser and go/types on the host's toolchain).

### 4.3 Read

- `native-check` (GP5, GPS49 (c); `--full`): over 22 corpora, 12,158 dumps resolved, E-tree,
  E-ann and E-forms (`.ae` text of both readers byte for byte, `:lines` and `:full`) all equal,
  `test/repr/go/native-known.edn` empty; 117 raw only (GC47's 64 invalid programs the converter
  cannot convert, 53 packages of TamaGo's goos module for other boards that do not type-check: by
  design, they have no final forms), 73 rejected by go/parser (judged on gc's syntax errors, GP6).
- Gap: none failing; the classes are a known file (empty) and the raw-only list in prose: one
  record with the others (REAP1).

### 4.4 Eval

`bin/goi check` (`test/goi/check-linux-amd64.edn`): **1,610 of 1,837 pass, 0 fail, 0 error**, 69
known, 140 unsupported, 18 skipped, each in one of the 17 classes of `test/goi/divergences.edn`
(`bin/goi divergences`); essential 801 of 801. Deferred and being built now (the agent
`goi-after-v1`): GC157 (`byte`, `rune` and aliases in messages, 6) and `go:embed` (GS14 (a),
GC161 (b): 2). Gap: those two, merged; nothing else.

### 4.5 AOT

- **The round trips prove the compiled code, not its runs.** `bin/repr-go roundtrip linux/amd64`
  compares gc's output for the original and the printed source symbol by symbol (tree, export
  data, code: instructions, relocations, data, type descriptors, DWARF): **376 of 376 std
  packages and 1,713 of 1,713 test programs** (run, build, compile, runoutput actions) pass every
  level, none known; `--dirs` 254 directory tests at tree, export and code, 127 of them at `run`
  (their output against the golden `.out`), the rest compile-only; the same for tamago and arm64.
  Identical code is a stronger judge than a run, but it is gocmp's layout (`go tool compile` per
  package, positions remapped), not `arbace.build.go`'s module build.
- **goi's references are an AOT run.** `bin/goi check`'s reference for a run program is the forms
  printed by repr/go and built by gc (GOPATH mode, not `arbace.build.go`'s module and
  `-trimpath`), so goi is judged against Arbace's AOT, and the AOT itself against gc on the
  originals only through the round trip's code level.
- **Measured here (§5.1, §5.2)**: every run program of `$GOROOT/test` built from its forms by
  `bin/build-go` (`arbace.build.go`) and run against gc's build and run of the original:
  **1,032 of 1,051 pass** with the lines layout (1,022 with `bin/build-go`'s default gofmt layout), 6 fail, all in classes goi already has, 13 need gc's flags; and every errorcheck program printed from its forms and compiled by gc, its errors
  judged against the original's `// ERROR` comments: **388 of 407** judgeable programs pass (16 fail: spellings, lines, imports and directives the `:lines` forms of invalid programs do not keep; 3 the printer refuses), 134 have no forms, 124 use gc's later phases' flags.
- `go/run-compiled` (G15) is the REPL's AOT: the package and the interpreted packages it imports
  written as a forms root and built by `arbace.build.go` (`test/goi/repl.ae` checks it).
- Gap: the check as a tool with its reference and classes (`bin/goi check --aot`, REAP2), the
  directory tests through `arbace.build.go` (their `./a` imports are not module paths: REAP2
  rewrites them under the module, or the level is the round trip's `run`, RPS11), and the classes
  of §5.1's non-passing programs.

### 4.6 Print

- `bin/repr-go roundtrip` (lines layout): §4.5's numbers, 0 known; `--text amd64` (mode `:full`,
  the original text byte for byte): all but **3 known** (`test/repr/go/roundtrip-text-known.edn`:
  an empty `import ( )` or `var ( )` group has no form to hold it, by design); `--tests` 9 known at
  the code level (TamaGo's tests embed their package's own sources: the embedded text differs, by
  design).
- Gap: the record only (REAP1).

## 5. Measurements

### 5.1 Go AOT: `$GOROOT/test`'s run programs through `arbace.build.go`

Method (`.tmp/fs/scripts/aot_one.sh`, `aot_all.sh`). For each package file of main's `linux-test`
conversion whose action is `run` (the 1,291 main packages of the corpus, 1,051 of them run programs:
goi's single-file ones): the action read as `bin/goi`'s `action_of` reads it (a `-t`
taken, an action with gc's flags skipped); **gc's reference**: the original's files (the package's
`:files`) built by `go build` in GOPATH mode in the test's directory (goi's `gc_env`), run in
`$GOROOT/test` with the action's arguments (a 30 s limit), stdin an empty file, stdout, stderr up
to the first `goroutine ` line (signal addresses normalized) and the status recorded, and the
output against the golden `.out` where there is one; **Arbace's**: the package file and its
directory copied into a forms root `src/go/test/...` and built by `bin/build-go -o EXE --work W
src` (`arbace.build.go` on the gate's executable: the module printed, `go build -trimpath`), run
the same way; pass when status, stdout and stderr's head are equal.

| result | gofmt layout (`bin/build-go`'s default) | lines layout (`--layout lines`) |
|---|---:|---:|
| **pass** | 1,022 | **1,032** |
| fail | 16 | 6 |
| skip: the action needs gc's flags (`-gcflags=-d=checkptr` 6, `-l=4` 2, `-d=softfloat`, `-d=ssa/check/on`, `-d=converthash`, `-d=maymorestack`, `all=-N -l`) | 13 | 13 |
| **run programs** | 1,051 | 1,051 |
| not run (other actions of the corpus: compile 192, build 24, runoutput 22, buildrun 1, one file gone) | 240 | 240 |
| wall time (6 jobs; a program's print and build 1.56 s on average) | 302 s | 328 s |

Of the 85 programs with a golden `.out`, gc's run of the original matches it in 84 (the other,
`fixedbugs/issue21808.go`, differs on this host and passes against gc's run). Every build
succeeded. The 6 failing with the lines layout, each in a class `test/goi/divergences.edn` already
has for goi:

| program | why | class |
|---|---|---|
| `devirtualization_nil_panics.go`, `fixedbugs/issue29504.go` | a selector or call split over lines (`v.` then `A()` on the next): mode `:lines` keeps a statement's line, not its expressions' line breaks, so a panic's line is the statement's | positions (goi's "runtime.Caller ... traces") |
| `fixedbugs/issue22662.go` | `//line` directives: the printed program has none | line directives |
| `winbatch.go` | `runtime.GOROOT()` is empty under `-trimpath` (`arbace.build.go`'s) | the toolchain's root |
| `fixedbugs/issue21317.go`, `linkobj.go` | they run the go command and log its times: gc's own run fails the same way (status 1 both), the timestamps differ | runs of the go command (nondeterministic) |

The gofmt layout fails 10 more, all positions (`runtime.Caller`'s lines: `bug347`, `bug348`,
`issue14646`, `issue22083`, `issue27201`, `issue34123`, `issue4562`, `issue5856`, `issue79762`,
`inline_literal`): `bin/build-go` prints gofmt's layout by default, readable Go whose lines are not
the forms'. The check should build with the lines layout (or `--line-file`), as the round trip's
`run` level does (RPS17).

### 5.2 Go AOT: the errorcheck programs, gc's errors on the printed forms

Method (`.tmp/fs/scripts/aot_err.sh`, `aot_err_all.sh`). The 680 programs of `$GOROOT/test` whose
action is `errorcheck` or `errorcheckwithauto` (goi's corpus `linux-errtest` holds 659 of them,
those go/build matches for linux/amd64): the flags as `bin/goi`'s `check_err` reads them (gc's later
phases' flags and `-goexperiment` set apart, as goi's unsupported; line directives apart);
**gc's reference** `go tool compile -p=p -d=panic -C -e -importcfg CFG -d=ssa/check/on` of the
original, judged by `gocmp errorcheck` (a program gc's own errors do not pass is skipped, as
goi's); **Arbace's**: the program's forms (`linux-errtest`, mode `:lines`) printed by `bin/repr-go
print` into a directory, the printed files compiled the same way there, judged against the
original's `// ERROR` comments (the printed lines are the forms' lines, the original's).

| result | programs |
|---|---:|
| **pass** (gc's errors on the printed forms match the original's `// ERROR` comments) | **388** |
| fail | 16 |
| the printer refuses the forms (`ddd1`, `fixedbugs/bug217`, `makenew`: forms of an invalid program) | 3 |
| no forms (the invalid programs repr/go cannot convert: go/parser rejects them, or the converter, GC47) | 134 |
| gc's later phases' flags (`-m` 63, `-d=` 26, `-l` 10, `-+` 6, `-live` 5, `-race` 5, `-N` 3, `-std` 3, `-goexperiment` 2, `-complete` 1), set apart as goi does | 124 |
| line directives | 7 |
| skip: gc's own errors do not pass the judge | 8 |
| **all** | 680 (122 s, 6 jobs) |

The 16 failing: an unused import the forms of an invalid program drop (`import1`,
`fixedbugs/issue11361`, `issue13539`, `issue20298`, `issue6428`: 5); misplaced directives, which
the forms do not hold (`directive`, `directive2`); a non-canonical import path printed canonical
(`issue11362`); `import init` (`issue4517d`); spellings mode `:lines` does not keep (literals:
`issue19947`, `issue56220`, `issue31747` (the language version's literal syntax); parentheses:
`issue11614`); lines (`funcdup2`, `goto`); and `return` (a final expression statement written as
its return). goi's class "message spellings, columns and lines the forms do not keep" (GC49) holds
the last seven for goi too; the imports, directives and paths are the printer's or the converter's
of invalid programs. Mode `:full`'s forms keep comments, spellings and lines (SPEC §3.1): printed
from them most of these would pass (not measured; RPS17).

### 5.3 Clojure's suite on the evaluated build (`ARBACE_AOT=0`)

Method (`.tmp/fs/scripts/eval_suite.sh`): `ARBACE_AOT=0 bin/arbace-go --build-tests` in the
worktree (amd64, the gate's executable as the tools' host), then `bin/clojure-tests -j 8` with
`CLOJURE_TESTS_GO` that executable, against `test/arbace-go-results.edn`.

| | the test build (`ARBACE_AOT=1`, the reference) | the evaluated test build (`ARBACE_AOT=0`) |
|---|---:|---:|
| namespaces run / loading | 76 / 76 | 76 / 76 |
| tests | 777 | 777 |
| assertions | 20,520 | 20,520 |
| pass | 20,506 | **20,506** |
| fail, error | 11, 3 | 11, 3 (the same tests) |
| test.generative | 27 of 27 | 27 of 27 |
| the executable | 153.2 MB (with the fixtures) | 93.9 MB |

The build took 508 s (j2g 421 s at 8 jobs), the suite 290 s at 8 jobs: "no regressions against
`test/arbace-go-results.edn`". So the evaluator alone (`arbace.core` evaluated from the image)
passes what the compiled runtime passes, and the 14 are not c2j's. (`bin/clojure-tests` fetched
test.generative 1.1.1 into the worktree's `.tmp/`, as it does on a fresh tree.)

### 5.4 What was not measured

- Clojure's suite compiled (§2.5): it needs REAP3's harness; its expected shape is diffcheck's.
- Java: the conformance survey's numbers stand (its scratch is gone, the journal's correction of
  2026-10-24; JC1 rebuilds them as `bin/java-check`); the print level over the jtreg sample
  (REAP5's first measurement).

## 6. The gaps by class

Per cell, the non-passing cases by class, their size, and what closes each: **fix** (code), **design**
(recorded by design, already decided or to decide), **defer** (recorded deferred and named), or
**tool** (a check or a record to build). Sizes are those of 2026-10-24 (or §5's).

| cell | class | size | closes it |
|---|---|---:|---|
| all | the classes as data, judged by a tool (`bin/reap`, per-check verbs) | 9 cells without | tool: REAP1 (RPS3, RPS13) |
| Clojure read | `.cljc` read without `--full` comes back as its `:clj` reading; `SecurityManager`'s spelling | rules, 0 files today | design (REPR-CLOJURE.md, decided) |
| Clojure eval | D6's namespaces, gen-class, serialization, `java.awt`, class files (AOT test), ASM | 9 namespaces, 5 tests, 228 assertions | design (decided 2026-10-10, D6) |
| Clojure eval | primitive fns boxed in the evaluator (Q1): `compilation` 3 assertions, oracle 3 | 6 | design (EVAL-PLAN Q1) |
| Clojure eval | stack trace lines of field accesses, assignments, `IFn` casts | 7 assertions | defer, or fix (RPS5) |
| Clojure eval | FIPrims through run-time interfaces | 2 tests (1 fail, 2 errors) | defer (RPS5) |
| Clojure eval | `BitSet` not a proxy superclass | 1 error | fix (REAP4) |
| Clojure eval | the boxed NaN's identity (`Util.equiv` on Go's shared box) | 1 oracle case | fix (REAP4) |
| Clojure eval | `javax.xml.stream` (D6) | 1 test | design (D6) or defer |
| Clojure eval | `seq-and-transducer`'s 200,000 trials (574 s) | 1 test | defer (speed) or a timeout (EC7) |
| Clojure eval | the oracle's world: locales 42, providers 1, `SecurityManager` 1, a message 1, main's divergences 2, an identity hash 1 | 48 | design (each decided, the known file's reasons) |
| Clojure AOT | the suite compiled | the whole suite | tool: REAP3 |
| Clojure AOT | F2.4: compiled classes naming the namespace's vars or holding `deftype*` in fns | 11 diffcheck cases (+ the suite's) | fix: REAP3 (RPS6) |
| Clojure AOT | compiled load-time semantics (vars interned at load, `Compiler/LINE`, shared symbols) | 6 diffcheck cases | design (as the JVM's AOT; F3.3 (a)) |
| Clojure print | — | 0 | — |
| Java read | `--release N` without `ct.sym`; doclint; `-encoding`, a jar on the module path; a message, a path | 41 of 1,211 diagnostics tests | design (javac's world) or defer `ct.sym` (RPS7) |
| Java read | arrays of more than nine dimensions | 2 tests | fix: JCS12 (b) (JC5) |
| Java eval | the world (jrt's classes and members, extendable superclasses) | 505 of 2,121 | JC6: each class design or defer (RPS8) |
| Java eval | the interpreter's bugs, the REPL's lookup | 73 + 23 | fix: JC4 (running) |
| Java eval and AOT | the analysis' gaps | 79 (j2g 77) | fix: JC5 (JCS11 (c)) |
| Java eval | timeouts (HotSpot's warm-up loops) | 83 | design (speed, the check's limit) |
| Java AOT | j2g's own: a class's failure stopping the run, names colliding, Go that does not compile, unnamed-package roots | 23 + 4 + 13, and the run-stopper | fix: JC2 (JCS15) |
| Java AOT | the world at run time (cut members, reflection over non-public members) | 83 + 13 | JC6 (design or defer) |
| Java print | the conformance corpus not printed | 2,121 tests | tool: REAP5 (RPS9) |
| Java print | Java's type arguments in code not in the forms | 39 of 838 jdk files (anew) | defer to JFS75 (b)'s model (RPS9) |
| Java print | the class files of printed Java: `?:` against `if`, switch expressions, initializers, fall-through, increments, order | 407 of 1,035 Java files | design (PRINTER-NOTES, the forms do not record them; `:full` passes all) |
| Go read | raw only (invalid programs, goos packages for other boards), go/parser's rejections | 117 + 73 | design (no final forms; judged on gc's syntax errors) |
| Go eval | GC157, `go:embed` | 6 + 2 | fix: running (`goi-after-v1`) |
| Go eval | the 15 other classes of v1 | 219 | design (GOI-SPEC "v1's divergences") |
| Go AOT | the check itself | — | tool: REAP2 (RPS10, RPS12) |
| Go AOT | `bin/build-go`'s gofmt layout moves lines | 10 run programs | fix: the check builds with `--layout lines` (RPS17) |
| Go AOT | expressions' line breaks, `//line` directives, `-trimpath`'s `GOROOT`, the go command's logs | 6 run programs | design (goi's classes; `:full` forms would keep the first two) |
| Go AOT | gc's flags of an action | 13 run, 124 errorcheck | fix: the build passes the action's `-gcflags` (RPS17), or design as goi's |
| Go AOT | invalid programs: no forms; the printer refusing; spellings, lines, imports and directives `:lines` drops | 134 + 3 + 16 errorcheck | design (GC47, GC49's kin) or fix by printing mode `:full`'s forms (RPS17) |
| Go AOT | directory tests through `arbace.build.go` | 127 run directory tests | fix: REAP2 (RPS11) |
| Go AOT | `runoutput` programs (a program that writes the program to run) | 22 | tool: REAP2 (the generated program read by repr/go and built) or design |
| Go print | an empty declaration group; TamaGo's tests embedding their sources | 3 + 9 | design (recorded) |

## 7. Plan (REAP1-REAP9)

Each milestone ends with its check green and its records (journal, agenda, this survey's "As
built"). Estimates in working days, as the repository's surveys give them (the recent ones have
run well under). Java's milestones are the conformance survey's JC1-JC8 (binding, JCS14 (a)'s
order), named here as they are; the others are this survey's.

| milestone | content | exit criteria | days | depends on |
|---|---|---|---:|---|
| **JC1** (running, `java-check-jc1`) | `bin/java-check`, its interpreted level and `read`, the JDK's references as data, the classes | the conformance survey's | 3-4 | — |
| **JC4** (running, `java-interp-jc4`) | the interpreter's bugs, the REPL's source lookup | the conformance survey's | 2-4 | JC1 to measure |
| **REAP1** the record and the matrix's tool | one classes file per language and level in `test/goi/divergences.edn`'s format (`test/clojure/divergences.edn`: the suite's skipped and non-passing assertions, the oracle's 53, diffcheck's 23, repr/clojure's one-way rules; Go's read and print classes beside goi's: `native-known.edn`'s, the raw-only list, the text level's 3, the tests' 9), each with by design or deferred and where decided; `bin/reap` (RPS13): reads every cell's reference and classes and prints the matrix, failing on a non-pass no class takes; the suite's results judged per assertion's test against the classes (`bin/clojure-tests --divergences`) | the matrix printed from the references, every non-pass of Clojure's and Go's cells in a class, `make reap` | 2-3 | — |
| **REAP2** Go AOT as a check | `bin/goi check --aot` (or `bin/build-go check`, RPS10): §5.1's and §5.2's method as a tool: the run programs built by `arbace.build.go` against gc's runs of the originals (cached by the original's and the toolchain's hashes, as goi's references), the errorcheck programs' printed forms compiled by gc and judged, the directory tests built (their local imports rewritten under the module, RPS11), results in `test/goi/check-aot-linux-amd64.edn`, the classes in `test/goi/divergences-aot.edn`; goi's own reference switched to gc on the originals (RPS12) | every program of goi's corpora with an AOT result, none failing outside a class; in `--full` beside goi's check | 1-2 | REAP1's format |
| **REAP3** Clojure's suite compiled | the suite's namespaces and test libraries (as `bin/clojure-tests` translates them) prepared and compiled by c2j with the runtime's (diffcheck's steps 3-4), the program built with the suite's Java fixtures (the test build's), the runner loading each through its compiled loader; `bin/clojure-tests --aot` with its reference `test/arbace-go-aot-results.edn`; F2.4's limit (j2g's analysis of compiled classes naming the namespace's vars, 11 diffcheck cases) fixed or deferred (RPS6) | the suite's counts at the AOT level recorded, every non-pass in a class; diffcheck unchanged or better | 3-5 | REAP1 |
| **REAP4** Clojure's eval classes closed | the deferred ones of §2.4 decided or fixed: the evaluator's line numbers in traces (7 assertions), FIPrims through run-time interfaces (2), `BitSet` among the proxy superclasses (1), the boxed NaN's identity (1 oracle case), `javax.xml.stream` (1 test); `seq-and-transducer` by its time (RPS5) | each fixed or recorded deferred by the user's decision; the suite's reference updated | 1-3 | REAP1 |
| **JC2** the compiled level | the conformance survey's | the conformance survey's | 3-4 | JC1 |
| **JC3** the front end's levels | `classes`, `read`, `diagnostics` in `bin/java-check` (Java's read cell) | the conformance survey's | 1 | JC1 |
| **REAP5** Java's print level | `print` in `bin/java-check` (RPS9): every test's forms printed by `bin/repr-java print` (lines layout) and read again (forms equal), javac on Arbace compiling the printed Java (accepted; class files against the original's, the differences classed as `roundtrip`'s: control flow, initializers, fall-through), and mode `:full` (text byte for byte); the 39 type-argument files decided (RPS9) | every test of JC1's corpora with a `print` result, every non-pass in a class | 1-2 | JC1, JC3 |
| **JC5** the analysis' gaps | the conformance survey's (with JCS12 (b), arrays of more than nine dimensions) | the conformance survey's | 3-5 | JC1, JC2 |
| **JC6** the world decided, the corpus widened | the conformance survey's; RPS8 decides the corpus the milestone takes | the conformance survey's | 2-4 | JC2, JC5 |
| **JC7** `/test/lib` and the frameworks | the conformance survey's; in the milestone or after it (RPS8) | the conformance survey's | 3-5 | JC6 |
| **JC8** (its host half) | Java's divergences recorded as v1 (no box, by the milestone's scope) | no test failing outside a class | 0.5-1 | JC2-JC6 |
| **REAP6** Go's deferred | GC157 and `go:embed` (running, `goi-after-v1`), merged; goi's divergences without deferred classes, or with those the user leaves | `bin/goi divergences` | 0 (running) | — |
| **REAP7** the user's AOT entry (optional, RPS14) | `bin/arbace-go --build-program DIR`: a program from a user's Clojure namespaces, Java forms and Go forms (c2j, j2g, `arbace.build.go`), the tool REAP3 and JC2 build for their corpora made general | a sample program of each language built and run | 1-2 | REAP3, JC2 |
| **REAP8** the essential subsets | each new check's essential subset in the essential gate (RPS15): Go AOT's (a few hundred fast programs), Clojure's compiled suite's (some namespaces), Java's (JCS13 (a)) | the essential gate under its present time plus a few minutes | 0.5-1 | REAP2, REAP3, JC1-JC2 |
| **REAP9** the milestone run | `bin/gate --full` with the new checks (`bin/reap`), `bin/arbace-go --fixpoint`, a re-seed (`bin/seed --make`, `--verify`) carrying every runtime change since `54f77c90`, the classes reviewed with the user, the record (a section "REAP v1's divergences" here and in each language's notes), the annotated tag `arbace-reaps-3-crops-v1` | the matrix all green, no cell with a non-pass outside a class | 1-2 | all |

**Total.** Java JC1-JC6 and JC8's half 14.5-23 days (JC1 and JC4 running), JC7 3-5 more if in;
REAP1-REAP5 and REAP8-REAP9 9.5-18 days; REAP7 1-2 if taken. **About 24 to 41 working days** with
JC7 out and REAP7 in (27 to 46 with JC7). Java is the long pole; the Clojure and Go milestones are
independent of it and of each other once REAP1's format is fixed.

**With the five agents running** (JFS65 (b) j2g's array casts, JFS75 (b) repr/java's model, goi's
GC157 and `go:embed`, JC1, JC4): REAP1 can start now (it touches only `test/` data, `bin/reap`
and the Makefile); REAP2 beside it (`bin/goi`, `test/goi/`: after `goi-after-v1` merges, since both
touch `bin/goi`); REAP3 after JFS65 (b) merges (both touch j2g; F2.4's fix is j2g's analysis) and
outside `arbace/lang/` while JC4 runs; REAP4 after JC4 (both change `arbace/lang/Compiler.ae`); JC2
after JC1 and JFS65 (b); REAP5 after JC1 and JFS75 (b) (the printer reads the model). At most four
agents at once keeps to the host's soft guide.

**Re-seeds.** The runtime changes batch: JC4's, JFS65 (b)'s, GC157/`go:embed`'s and GPS49 (c)'s
(already batched) into one re-seed after JC4 and JFS65 (b) merge; REAP3 (j2g's analysis), REAP4
(the evaluator) and JC5 (the analysis) into a second; REAP9's the last, from the milestone's
fixpoint. REAP1, REAP2 and REAP5 change no shipped code (tools and data under `test/`, `bin/`), so
no re-seed.

## 8. Proposals (RPS1-RPS17)

Decided already, not proposals (journal 2026-10-24): the criterion (goi's v1 rule), Java's read
(javac on Arbace; JN9b-JN9d beside), Go's AOT (`arbace.build.go` over `$GOROOT/test` against gc),
the scope (linux/amd64, forms only), the tag `arbace-reaps-3-crops-v1`, annotated with the crops'
versions; JC1-JC8 and JCS1-JCS15 for Java's eval and AOT.

- **RPS1 Names.**
  - Options: (a) the milestones REAP1-REAPn, the proposals RPS1-RPSn, Java's keeping their JC
    names (JC1-JC8) inside the plan; (b) everything renamed REAPn, JC1-JC8 included; (c) FL1-FLn
    and FLS1-FLSn (unused), "full support" in the names.
  - *Recommended: (a)*: the user's name for the milestone, and the JC milestones already
    running under their names (two branches).
- **RPS2 What Clojure's read and print are.**
  - Options: (a) both halves: the language's own (the reader and the printer, judged by the
    suite and the oracle) and the bridge's (repr/clojure's read and print, judged by its round
    trip); (b) the reader and the printer only (repr/clojure a tool); (c) repr/clojure only, as
    repr/java and repr/go are Java's and Go's read and print.
  - *Recommended: (a)*: a user reads a Clojure library through both, and both are checked
    today; for Java and Go the language's reader is the bridge itself.
- **RPS3 The record.**
  - Options: (a) per language and level, classes as data in `test/goi/divergences.edn`'s format
    (`:id`, `:title`, `:kind` `:design` or `:deferred`, `:why`, `:decided`, `:match` regexps over
    `RESULT REASON`), each check's references classified by a verb that fails on a non-pass no
    class takes; the existing known files (the oracle's, diffcheck's, the round trips') kept and
    their entries given a class; (b) one file for the whole matrix; (c) the known files as they
    are, the classes in this survey's prose.
  - *Recommended: (a)*: goi's v1 did it so and the rule is the same; one file per check keeps
    each check's owner the file's owner.
- **RPS4 Clojure's eval and AOT corpora.**
  - Options: (a) Clojure's suite at both levels: eval as today (the test namespaces evaluated on
    the compiled runtime), AOT the suite's namespaces compiled by c2j (REAP3), both against
    upstream's results (every assertion passing), with the oracle (eval) and diffcheck's pair (both
    levels against each other) beside; (b) the suite at eval, diffcheck's harvest (3,189 forms of
    the suite's assertions compiled) standing for the AOT level; (c) (a) and the evaluated build
    (`ARBACE_AOT=0`) as a third configuration.
  - *Recommended: (a)*: the suite is Clojure's own corpus, as `$GOROOT/test` is Go's; (b) leaves
    the namespaces' load-time semantics and the compiled deftypes untested (F2.4's 11 cases are
    exactly those); (c) checks a build nobody ships (§5.3 measures it once, for the record).
- **RPS5 Clojure's deferred non-passes.**
  - Options: (a) fix the local ones in REAP4 (the boxed NaN's identity, `Util.equiv`'s short-cut
    on Go's shared NaN box; `BitSet` among the proxy superclasses), and record deferred the evaluator's
    line numbers in traces (7), FIPrims through run-time interfaces (2), `javax.xml.stream` (1
    test), `seq-and-transducer` (speed: the evaluator's 574 s); (b) fix all, the line numbers and
    FIPrims included; (c) record all deferred.
  - *Recommended: (a)*, (b)'s two after the milestone: each needs a design change (frames per
    expression, annotated run-time interfaces), and the AOT level may pass them (REAP3 shows it).
- **RPS6 j2g's F2.4 limit (compiled classes naming the namespace's vars).**
  - Options: (a) fixed in REAP3: j2g's analysis of c2j's classes given what it lacks (the
    namespace's vars and the compiler's classes as the edge of the compiled tree), so that a
    compiled deftype or fn holding a `deftype*` or naming the namespace's vars is translated;
    (b) deferred, a class of the AOT level (its 11 diffcheck cases and whatever the compiled suite
    adds).
  - *Recommended: (a)*: a `defrecord` inside a fn is ordinary Clojure; an AOT level that drops it
    is not full support.
- **RPS7 Java's corpus for the milestone.**
  - Options: (a) JC1's corpora (`jdk/java/*` but AWT and Swing, `langtools/tools/javac`,
    `hotspot/jtreg/compiler`: run-plain, run-compile, run-jitopts), JC6's widening to all of
    `jdk/`'s plain run tests but AWT/Swing and `hotspot/jtreg/runtime`'s, langtools' golden
    diagnostics, the hand-curated JLS corpus (JCS2 (b)); JC7 (`/test/lib`, TestNG, JUnit) after
    the milestone; (b) (a) with JC7 in; (c) JC1's corpora alone, JC6's widening after.
  - *Recommended: (a)*: JC6 is where the world's classes are decided, which the v1 rule needs
    anyway; JC7 vendors two frameworks and is a corpus extension, not a level.
- **RPS8 The world's classes at the milestone.**
  - Options: (a) as JCS9 (b): JC6 ranks them by tests gained per jrt change, the user decides each
    as by design or deferred (named), and the milestone takes deferred world classes as the v1
    rule allows; (b) a floor: the milestone waits for the cheapest-ranked world classes (say the
    first ten) to be built; (c) every class not in J2G-SPEC §12 built first.
  - *Recommended: (a)*: the rule asks for the classes to be named, not for the world to be
    complete; (b) is the user's call after JC6's ranking.
- **RPS9 Java's print level.**
  - Options: (a) `print` in `bin/java-check` (REAP5: forms → Java → forms equal, javac on Arbace
    accepting the printed Java, its class files against the original's under `roundtrip`'s
    classes, and mode `:full`'s text), the 39 type-argument files (and the conformance corpus's
    like them) a deferred class until JFS75 (b)'s model can carry type arguments; (b) (a) and the
    printer inferring type arguments now (javac's attribution recorded in mode `:full`); (c)
    print judged on the three round-trip corpora only.
  - *Recommended: (a)*: the conformance corpus is the milestone's for every level; the type
    arguments belong to the forms' model, which JFS75 (b) is reworking.
- **RPS10 Go AOT's tool.**
  - Options: (a) `bin/goi check --aot`: goi's corpora and their reading, the references and the
    classes beside goi's, a level of the same check; (b) `bin/build-go check`, a tool of its own;
    (c) §5's scripts kept as they are.
  - *Recommended: (a)*: one corpus, two levels, as `bin/java-check`'s levels; the box parts of
    `bin/goi` untouched.
- **RPS11 Directory tests at the AOT level.**
  - Options: (a) built by `arbace.build.go`: the packages of `F.dir` placed under the module and
    their local imports (`"./a"`) printed as module paths, as Go's test driver's `-D` and importcfg
    resolve them; (b) the round trip's `run` level stands for them (gocmp's build of the printed
    files as the driver's, 127 of 127 against the golden `.out`); (c) out of the AOT corpus.
  - *Recommended: (a)*, with (b) as their reference meanwhile: the decision names `arbace.build.go`,
    and a user's multi-package program is a module.
- **RPS12 Go AOT's reference and limits.**
  - Options: (a) gc's build and run of the originals as Go's test driver runs them (GOPATH mode, the
    action's arguments, stdout and stderr to the first `goroutine ` line, the status, the golden
    `.out` where there is one), the time limit goi's (10 s, the action's `-t`, three times for the
    reference), and goi's own check moved to the same reference (today its reference is the
    printed forms' build, Arbace's AOT); (b) as (a) but goi's reference left as it is; (c) the
    golden `.out` alone.
  - *Recommended: (a)*: one reference per language at every level (RPS16); §5.1 shows gc on the originals and goi's present reference (the printed forms) differ only where a class already says why (positions, `//line`, `-trimpath`), so goi's results do not move but for those, and its known file already holds them*.
- **RPS13 The matrix's tool.**
  - Options: (a) `bin/reap` (and `make reap`): reads every cell's reference and classes (no runs),
    prints the matrix (pass, by design, deferred, per cell), fails on a non-pass no class takes,
    in the essential gate (seconds); (b) each check's own verb, the matrix in this survey only.
  - *Recommended: (a)*: the milestone's criterion becomes one command, and the agenda can print
    its state.
- **RPS14 An AOT entry for a user's program.**
  - Options: (a) REAP7 in the milestone: `bin/arbace-go --build-program DIR` from a user's
    Clojure namespaces, Java forms and Go forms (Go has `go/run-compiled` already); (b) after the
    milestone, the levels checked by the checks' own harnesses.
  - *Recommended: (a)*: "AOT for Clojure and Java" means little if only the checks can do it; the
    harnesses REAP3 and JC2 build are most of it.
- **RPS15 The gates.**
  - Options: (a) each new level's essential subset in the essential gate (Go AOT's fast programs,
    some of the compiled suite's namespaces, Java's JCS13 (a)), the wholes in `--full`; (b) the
    wholes in `--full` only.
  - *Recommended: (a)*: as goi's and diffcheck's; the essential gate grows by a few minutes.
- **RPS16 Per-cell criteria.**
  - Options: (a) each level against the language's reference, not against the other level
    (Clojure's eval and AOT both against upstream's suite, Java's both against the JDK's runs, Go's
    both against gc), the two levels' disagreements listed as diffcheck's are (a test passing at
    one level and not the other is a finding, not a class); print judged at the forms level (read
    back equal) and the text level (mode `:full`, byte for byte), the class files where the
    language has them; `bin/gate --full` as it is for the milestone run, its box steps as
    regression checks only (the milestone's scope is the host); (b) as (a), the box steps left out
    of the milestone's run; (c) the AOT level judged against the eval level (diffcheck's rule).
  - *Recommended: (a)*: one reference per language keeps the classes about the language; the box
    steps cost nothing new and guard what the earlier milestones built.
- **RPS17 How the AOT check builds a program.**
  - Options: (a) with the lines layout (`bin/build-go --layout lines`; or `--line-file`, which names
    the forms' files in positions), the action's gc flags passed to the build (`-gcflags` from the
    action line, and for errorcheck programs `go tool compile`'s flags), and the errorcheck
    programs printed from mode `:full`'s forms where the converter has them; (b) `bin/build-go`'s
    defaults (gofmt layout, no flags), the positions and flags as classes; (c) (a) without mode
    `:full` for errorcheck.
  - *Recommended: (a)*: positions are part of a program's behaviour (10 programs, §5.1); gc's
    flags are gc's to honour at the AOT level, which is gc (13 run and 124 errorcheck programs
    become judgeable); mode `:full` keeps what the GC49 kin needs. (c) if `:full`'s printing of
    invalid programs turns out costly.

## Decided (2026-10-24): RPS1-RPS17

The user decided every proposal as recommended, (a): RPS1 (REAP1-REAP9, RPS, Java's JC names kept),
RPS2 (Clojure's read and print both the reader and printer and repr/clojure), RPS3 (classes as data
per check, `test/goi/divergences.edn`'s format), RPS4 (Clojure's suite at eval and AOT, against
upstream's), RPS5 (NaN identity and `BitSet` fixed in REAP4; trace lines, FIPrims, `javax.xml.stream`,
`seq-and-transducer` deferred), RPS6 (F2.4 fixed in REAP3), RPS7 (JC1's corpora and JC6's widening,
the JLS corpus; JC7 after the milestone), RPS8 (the world's classes by JC6's ranking, deferred ones
allowed), RPS9 (Java's print level in `bin/java-check`, the 39 type-argument files deferred to JFS75
(b)'s model), RPS10 (`bin/goi check --aot`), RPS11 (directory tests built by `arbace.build.go`),
RPS12 (gc on the originals the reference of goi's check and of AOT), RPS13 (`bin/reap`), RPS14
(REAP7 in the milestone), RPS15 (essential subsets in the essential gate), RPS16 (each level against
the language's reference; `--full` as it is, its box steps regression checks), RPS17 (the lines
layout, the action's gc flags, errorcheck programs from mode `:full`). REAP1 and REAP2 started.

## Decided (2026-10-24): RPS18-RPS29

The user decided REAP1's proposals as recommended: RPS18 (b) (SL5 built in REAP4: the suite's
`metadata` and `java.javadoc`), RPS19 (a) (the `Method.invoke` message by design), RPS20 (a) (compiled
load-time semantics by design, as the JVM's AOT), RPS21 (a) (diffcheck's Java pair's world limits
deferred, decided with JC6's ranking), RPS22 (c), RPS23 (a), RPS24 (b), RPS25 (a), RPS26 (a), RPS27 (a)
(in JC2), RPS28 (a), RPS29 (a). The four `:pending` classes now cite this.

## As built: REAP2 (2026-10-24)

Branch `reap2-goi-aot`, from main `37422a67`. Go's AOT level is a level of goi's check (RPS10):
`bin/goi check --aot [--record] [--jobs N] [--only REGEX]`, its reference
`test/goi/check-aot-linux-amd64.edn`, its known differences `test/goi/check-aot-known.edn` (11
programs, each with its reason), its classes `test/goi/divergences-aot.edn` in
`test/goi/divergences.edn`'s format (RPS3), judged by `bin/goi divergences --aot`, which the whole
check runs after it (`make goi-check-aot`, `make goi-divergences-aot`); `bin/gate --full` runs it
as the step `goi-aot` after the step `goi` (the gate's executable the tools' host, so that
`arbace.build.go` runs compiled).

**What it does.** One corpus, goi's (1,837 programs: 1,051 run programs, 127 run directory
tests, 659 errorcheck programs), each at the AOT level:

- *Run programs*: the action's words split as Go's test driver splits them (`splitQuoted`: `xargs`'
  quoting), `-t` the time limit as goi's (10 s, the action's `-t`, `test/goi/timeouts.txt`; three
  times that for gc), its other flags passed to both builds as go build's (RPS17: `-gcflags=...`,
  `-tags=...`; `-goexperiment` and `-godebug` would be a skip, none in the corpus); the program's
  package file and forms directory copied alone into a forms root and built by `bin/build-go
  --layout lines --go-flag FLAG... --print-cache DIR` (`arbace.build.go`: the module printed,
  `go build -trimpath`), run in `$GOROOT/test` with the action's arguments, standard input an
  empty file; against gc's reference (below): status, standard output, standard error to the first
  `goroutine ` line, signal addresses normalized. The executable is deleted after its run.
- *Directory tests* (RPS11): the test's forms (`linux-dirtest`) copied into a forms root and made a
  module (`aot_dir_root`): under rundir the packages' paths are gc's `-D test` paths already
  (`test/a`), so the module is `test`, the main package at its root, and each local import
  (`"./a"`) printed as the path the forms' `:local-imports` resolve it to; under runindir the
  module is the directory's name, the forms' paths already; `program.edn`'s go line the main
  package's language version (runindir's `go.mod`, `-gomodversion`); the main package the one goi
  runs, other main packages dropped; the packages' assembly files (`:other-files`, left by the
  converter in the test's directory) copied from it; files named `*_test.go`, which the test driver
  compiles as any other and go build leaves out, renamed `*_test_.go` (two tests). rundir's flags
  become `-gcflags=test/...=FLAGS` and `-ldflags=...` (the driver's split at `-ldflags`). Against
  the golden output, as goi's directory tests (the driver's criterion).
- *Errorcheck programs* (RPS17): every flag of the action passed to `go tool compile` as the test
  driver passes them (`-d=ssa/check/on` added to the first `-d=` or alone; `-goexperiment`'s
  GOEXPERIMENT), so gc's later phases' flags (`-m`, `-l`, `-live`, `-race`, `-std`, `-+`, `-d=...`)
  and line directives are judgeable; gc's reference the original compiled so and judged by `gocmp
  errorcheck` (one gc's own errors do not pass is skipped); then the program's forms of mode `:full`
  (the new corpus `linux-errtest-full`, `bin/repr-go read --full --corpus linux-errtest`, made when
  missing, 88 s) printed by `bin/repr-go print` and compiled the same way, judged against the
  original's `// ERROR` comments.

**The reference (RPS12).** `gc_ref`: the original's files (the forms' `:files`) built by `go build`
in the program's directory in GOPATH mode with the action's flags, run as above; whether gc's
output is the golden `.out` recorded beside it (`golden`: ok, differs, none); cached in
`.tmp/goi-check/gcref` by the original files', the flags', the arguments' and the toolchain's
hashes. goi's own check (`check_one`) takes the same reference since this milestone (until now
gc's build of the forms printed by repr/go), and the box's check too (it shares `check_one`).
goi's errorcheck reference was already the originals'. `bin/goi`'s `< /dev/null` inputs are an
empty file, `.tmp/goi-check/empty`.

**Shipped code.** `arbace.build.go` takes `--go-flag FLAG` (repeated: passed to go build before
`-o`; doc/go/BUILD.md): the one change under `arbace/`, so it joins the next re-seed; until then a
host whose embedded copy differs evaluates the checkout's (`bin/gate --full`'s step passes the
gate's executable, which embeds it).

**Numbers** (the gate's executable of this branch, 8 jobs; `test/goi/check-aot-linux-amd64.edn`):

| programs | pass | known | unsupported | skip | fail, error |
|---|---:|---:|---:|---:|---:|
| run programs | 1,045 | 6 | 0 | 0 | 0 |
| directory tests | 126 | 1 | 0 | 0 | 0 |
| errorcheck programs | 514 | 4 | 137 | 4 | 0 |
| **all** | **1,685 of 1,837** | 11 | 137 | 4 | 0 |

The 13 run programs §5.1 skipped for gc's flags pass now (`-gcflags=-d=checkptr` and the rest, the
flag on both builds), and the 6 §5.1 failed are the 6 known; §5.1's 1,032 + 13 = 1,045. Of the
errorcheck programs 124 pass that goi sets apart (gc's flags 107: 55 `-m`, 9 `-l`, 5 `-race`, 5
`-live`, 4 `-m=2`, ...; line directives 4; errors of gc's phases after type checking 13), and
the 16 §5.2 failed with mode `:lines` pass from mode `:full` but one (`return.go`). The 152 not
passing, by class (`bin/goi divergences --aot`, 7 classes):

| class | kind | programs | decided |
|---|---|---:|---|
| invalid programs without forms (go/parser rejects 73, the converter 64: GC47) | design | 137 | GC47, G1, GPS9, GPS43 |
| gc's own errors no longer pass the test | design | 4 | GR7b |
| positions mode `:lines` does not keep: a call split over lines (`devirtualization_nil_panics`, `issue29504`), `//line` (`issue22662`) | design | 3 | RPS17 (a) |
| runs of the go command (`issue21317`, `linkobj`) and `runtime.GOROOT` under `-trimpath` (`winbatch`) | design | 3 | §1.1, GR4 (goi's class) |
| the printer refusing the forms of invalid programs (`ddd1`, `bug217`, `makenew`) | deferred | 3 | done (RPS32 (a), "As built: v2 small leftovers A") |
| the forms of invalid programs that say another program (`return.go`: a final expression statement printed as a return) | design | 1 | GC49 (goi's class) |
| go build's `-complete` (`issue9608`: a bodiless function in a package without assembly, eliminated as dead code under the driver's compile) | design | 1 | **pending** (RPS31) |

Across the levels (RPS16's findings, not classes): 137 programs pass at goi's level and not at
the AOT level (135 invalid programs goi judges on gc's syntax errors or their raw forms, which have
no final forms to print, and `ddd1`, `makenew`); 198 pass at the AOT level and not at goi's (gc's
flags, assembly, `go:linkname`, frames, memory, speed: goi's design classes).

**goi's reference switched: no program moved.** `bin/goi check --jobs 8` on gc's runs of the
originals gives `test/goi/check-linux-amd64.edn` byte for byte (1,618 pass, 138 unsupported, 63
known, 18 skipped; 0 fail, 0 error), so it is not re-recorded: the programs where the original and
the printed forms run differently under gc (positions, `//line`, the go command's logs) were
already known for goi, whose frames are its own (`fixedbugs/issue22662.go`, `issue29504.go`,
`issue21317.go`, `linkobj.go` in `test/goi/check-known.edn`), and `devirtualization_nil_panics.go`
and `winbatch.go` pass at goi's level against either reference. The essential subset 801 of 801.
The box's references (`check-box-*.edn`) were not run again (no box run in this milestone); their
programs share the switched reference.

**Time** (8 jobs, the host shared): the AOT check 554 to 582 s for 1,837 programs (two runs; 2.5 job-seconds a
program; 670 s with the first conversion of `linux-errtest-full`), goi's whole check 260 s; gc's
references are made once (the first run 508 s, both levels then share them).

**Proposals** (the user's to decide; RPS30-RPS39 are REAP2's):

- **RPS30 The positions class.**
  - Options: (a) by design as decided (RPS17's lines layout: the AOT level checks the printer's
    layout too); (b) the run programs built from their forms of mode `:full` (the original text: the
    3 pass, but the level then checks the printer's `:full` mode, which `roundtrip --text` already
    proves byte for byte); (c) both: the lines layout the check, the 3 known programs built from
    `:full` as well.
  - *Recommended: (a)*: the 3 are the forms' model (statements' lines), already goi's class.
- **RPS31 go build's `-complete`.**
  - Options: (a) by design: a module build always compiles a package without assembly with
    `-complete`, as a user's program is built; (b) the check adds an empty `.s` file to a package
    with a bodiless function (go build then omits `-complete`, as the driver's compile).
  - *Recommended: (a)*: (b) tests the harness, not Arbace; the test is about gc's dead code
    elimination under its own driver.
- **RPS32 The printer refusing invalid forms.**
  - Options: (a) deferred, the printer taught to print the three as written (a spread outside a
    call's arguments, a method without a receiver, `new`/`make` without a type), in REAP6 or after
    the milestone; (b) by design: the forms of invalid programs are outside the printer's contract
    (goi judges them; the AOT level has nothing to compile).
  - *Recommended: (a)*: mode `:full` claims the text; a few lines in the printer.
- **RPS33 REAP8's essential subset of the AOT level.**
  - Options: (a) about 240 programs (every directory test, the 13 flagged run programs, the 124
    flagged errorcheck programs' half, a sample of the rest), about 75 s at 8 jobs on gc's cached
    references; (b) the essential subset of goi's (801 programs, about 4 minutes); (c) none, the
    level in `--full` only.
  - *Recommended: (a)*: it covers the level's own paths (modules, flags, mode `:full`) within RPS15's
    "a few minutes".
- **RPS34 The box's references under the switched reference.**
  - Options: (a) re-recorded at REAP9's `bin/gate --full` run if they move (none is expected: no
    program of the linux check moved); (b) the box kept on the printed forms' reference.
  - *Recommended: (a)*: one reference (RPS16).

## Decided (2026-10-24): RPS30-RPS34

The user decided REAP2's proposals as recommended: RPS30 (a) (the positions class by design, the
lines layout checked), RPS31 (a) (go build's `-complete` by design), RPS32 (a) (the printer refusing
the forms of three invalid programs deferred: taught to print them as written, in REAP6 or after the
milestone), RPS33 (a) (REAP8's essential subset of the AOT level, about 240 programs, about 75 s),
RPS34 (a) (the box's references re-recorded at REAP9's `bin/gate --full` run if they move). The two
`:pending` classes of `test/goi/divergences-aot.edn` now cite this.

## As built: REAP4 (2026-10-24)

Branch `reap4-clojure-eval`, from main `407ed654`: RPS5 (a) as decided (journal 2026-10-24), and
SL5 (EVAL-NOTES.md's proposal of 2026-10-10, "not taken" then), added to REAP4 by the user's RPS18
(b). The runtime changes (`arbace/lang/Compiler.ae`, the proxy superclasses, the embedded
namespaces) reach stage 0 with the second batched re-seed, not this branch.

**The boxed NaN's identity: fixed.** Traced, the cause is not Go's boxing: jrt's `Double.valueOf`
boxes anew as the JVM's does (`(identical? (Double/valueOf ##NaN) (Double/valueOf ##NaN))` is false
on both). The reader's `##NaN` (`LispReader$SymbolicValueReader`'s static `specials` map) is one
Double, on the JVM too, so every `##NaN` read is the same object. The JVM's compiled code makes a
constant collection in the class's static initializer by `emitValue`, each Double element boxed
anew by `Double.valueOf`; the evaluator's `Evaluator.constant` (`ConstantExpr.evalIn`, made once
per constant) rebuilt the collections but kept their numbers themselves. So `[##NaN ##NaN]` held
one Double twice: the oracle's class script `^{:sig [Object Object]} (Util/equiv ##NaN ##NaN)`
(its arguments come in a constant map, `(oracle.driver/step {... :args [##NaN ##NaN]})`) took
`Util.equiv`'s identity short-cut, and in user code `(= [##NaN] [##NaN])`, `(= #{##NaN} #{##NaN})`,
`(contains? #{##NaN} ##NaN)` were true where the JVM answers false. The fix: `Evaluator.constant`
boxes an Integer, Long, Double or Character anew by its `valueOf`, as `emitValue` does (a
`NumberExpr` itself stays one constant per site on both: `(identical? ##NaN ##NaN)` is true on
the JVM too). c2j's compiled constants already did (`arbace.c2j.emit/emit-value`). Regression
cases: 15 forms appended to `test/oracle/forms/numbers.ae` (identity and equality of NaN, Inf,
characters and longs in constant vectors, lists, maps and sets, in fns and at the top level),
recorded on the frozen jar (`bin/oracle record forms/numbers`: 822 cases to 837); the Go build
passes all 837 and the class script's 614. The case leaves `test/oracle/known-go-amd64-frozen.edn`
(53 known to 52) and `known-go-box-amd64.edn` (not run here: the box's oracle subset is `--full`'s).

**`java.util.BitSet` among the proxy superclasses: fixed.** `arbace.j2g.model/proxy-supers` lists
it (J2G-SPEC §5.12 amended: the list, and a listed class is not a leaf): j2g writes
`DynSub_BitSet`, BitSet's uses become its class interface, `proxy-super flip` reaches BitSet's
implementation. `java-interop`'s `test-proxy-super` passes (3 assertions; the namespace 299 of
302). No hand-written jrt code names BitSet; the executable's size: see below.

**SL5: D6's namespaces embedded with their classes cut.** `arbace/inspector.ae`, `arbace/xml.ae`,
`arbace/java/browse.ae`, `arbace/java/javadoc.ae` restored from `ac66b276^` (S4 removed them; the
JVM's are on `arbace-for-java-26`), embedded (`arbace.j2g.embed/excluded` no longer lists them),
hand change 30 (VENDOR-NOTES.md): hand change 17's module checks gone, `arbace.xml`'s
`content-handler` nil when `XMLHandler` or its proxy throws. The classes they name and the world
lacks are cut (J2G-SPEC §4.1, M3), with one change to make it so: the cut candidates' packages
take `org.xml.sax` and `org.w3c.dom` (java.xml's) beside `java`, `javax`, `jdk`, `sun`
(`arbace.j2g.embed/cut-candidates`, `with-member-types`). `jdk/edge.edn` recorded afresh (`bin/j2g-edge
update`: the cut classes' member tables and their member types, 1.29 MB to 1.93 MB; j2g's input,
not shipped). `arbace.java.browse-ui` (a Swing window) is not restored: `browse-url` reaches it only
after the browser commands and `java.awt.Desktop` fail. Results: `metadata` **53 of 53** (6 tests);
`java.javadoc` **2 of 5**, its 3 errors: `Class.getModule` (jrt has no `java.lang.Module`; 2:
`java.lang.String`'s and `Map$Entry`'s URLs) and `Class/forName "java.sql.Connection"`, a class
the Go build lacks (D6: java.sql; 1). `clojure-xml` stays skipped: `arbace.xml` loads but `parse`
throws at `SAXParserFactory` (cut), its one test an error. SL5's estimate (half a day; "javadoc
(5) would pass") held for the embedding; the javadoc test needs a jrt class besides (RPS55).

**Numbers.** Clojure's suite on the test build, before (main `407ed654`) and after:

| | before | after |
|---|---:|---:|
| namespaces run (all load) | 76 | 78 |
| tests | 777 | 784 |
| assertions | 20,520 | 20,580 |
| pass | 20,506 | **20,564** |
| fail, error | 11, 3 | 11, 5 |
| namespaces skipped | 9 | 7 |
| test.generative | 27 of 27 | 27 of 27 |

The 16 not passing: `compilation` 10 (Q1's boxed primitive fns 3, by design; trace lines 7,
deferred), `java-interop` 3 (FIPrims, deferred), `java.javadoc` 3 (RPS55). The oracle (essential gate): **22,688 of
22,740** (the 15 new cases with it; 55 by V11), 52 known, 0 new. diffcheck: 12,778 of 12,801
agree, its 23 known, 0 new (the new forms compiled agree: c2j's constants were the JVM's). The
executable 153.5 MB (153,469,088 bytes; main's build of the same evening 152.4 MB, of a later
main: the embedded namespaces, their cut classes and `DynSub_BitSet` together about 1 MB). The
essential `bin/gate` passed at the branch's head (11m26s; the builds cached from the runs above).

**Deferred by RPS5 (a)**, their references' comments citing it (`test/arbace-go-results.edn`):
the evaluator's line numbers in stack traces (`compilation`'s `test-compiler-line-numbers`, 7
assertions), FIPrims through interfaces made at run time (`java-interop`'s
`test-invoke-fiprim-rets`, `test-match-prim-args-only-to-2`: 1 fail, 2 errors), `javax.xml.stream`
(`reflect`'s `invoke-checks-accessibility`, skipped), `seq-and-transducer` (`transducers`, skipped:
speed). For REAP1's `test/clojure/divergences.edn` (not written here), the classes: **by design**
`evaluator-boxed-primitive-fns` (Q1: `primitive-return-decl` 2, `incorrect-primitive-type-hint-throws`
1); **deferred (RPS5 (a), journal 2026-10-24)** `evaluator-trace-lines` (7), `fiprims-runtime-interfaces`
(2 tests), `javax-xml-stream` (1 skipped test), `seq-and-transducer-speed` (1 skipped test); **by
design (D6)** `sax-cut` (`clojure-xml`, skipped, now loading), `java-sql-cut` (javadoc's
`java.sql.Connection`, 1); **deferred or fixed (RPS55)** `class-get-module` (javadoc, 2). The
BitSet and NaN entries are gone (fixed); `metadata` and `java.javadoc` are no longer skipped.

### Proposals RPS50-RPS59

- **RPS50 The constants' boxes.** (a) every Integer, Long, Double and Character of a constant
  collection boxed anew, as `emitValue` (built); (b) Doubles only (the NaN case); (c) the reader's
  `##NaN` a new Double per read (diverges from the JVM's reader, which shares). *Recommended: (a)*:
  it is the JVM's rule, and c2j's already.
- **RPS51 Where the evaluator's constants are checked.** (a) the oracle's forms (built: 15 cases)
  and diffcheck's pair, which runs the same forms compiled; (b) also a unit test of
  `Evaluator.constant`. *Recommended: (a)*: the oracle is the JVM's answer, diffcheck c2j's.
- **RPS52 The proxy superclasses.** (a) a fixed list grown by need (built: BitSet); (b) every
  non-final translated class proxyable (a `DynSub_C` each, every class non-leaf: size and speed);
  (c) BitSet by design out. *Recommended: (a)*: a proxy of a JDK class is rare outside the suite.
- **RPS53 The evaluator's lines in stack traces (7).** (a) deferred past the milestone (RPS5
  (a)), REAP3's compiled suite showing whether the AOT level passes them; (b) frames per field
  access, assignment and `IFn` cast in the evaluator (a `line` per Code node, F7's generated
  nodes regenerated); (c) by design. *Recommended: (a)*, then (b) if REAP3's level passes.
- **RPS54 FIPrims through run-time interfaces (2 tests).** (a) deferred (RPS5 (a)); (b) the
  interfaces `definterface` makes carry `@FunctionalInterface`-equivalent data so `FISupport` and
  jrt's adapters see them. *Recommended: (a)*.
- **RPS55 `java.javadoc`'s three.** (a) a hand-written `java.lang.Module` in jrt (`getName`,
  `isNamed`, `toString`, `getDescriptor` throwing) and `Class.getModule` (java.base for the
  world's JDK and jrt classes, the unnamed module for Arbace's and the run time's; javac's tool
  world's modules by its sources' list), the manifest and member tables regenerated
  (`bin/jrt manifest`), the edge again: 2 of the 3 pass, about half a day and two build cycles;
  the third (`java.sql.Connection`) by design (D6); (b) all three recorded: `class-get-module`
  deferred, `java-sql-cut` by design. *Recommended: (a)* for the milestone (Clojure's own test
  passing beats a class), the java.sql assertion by design.
- **RPS56 `arbace.xml` and `clojure-xml`.** (a) by design, D6's SAX cut (the namespace loads,
  `parse` throws; the test skipped); (b) java.xml's SAX parser in the shipped world (javac's tool
  world holds it since JN7: the classes, `overlay/jdk/javac/closure.txt`), `clojure-xml`'s test
  passing, the executable larger. *Recommended: (a)*, (b) if the user wants `arbace.xml` working
  at the REPL.
- **RPS57 `arbace.java.browse-ui`.** (a) not restored (built): Swing is cut and its one fn
  needs a window; (b) restored and embedded, its proxy of `HyperlinkListener` expanding to a
  throw. *Recommended: (a)*.
- **RPS58 The cut candidates' packages.** (a) `org.xml.sax` and `org.w3c.dom` beside `java`,
  `javax`, `jdk`, `sun` (built); (b) any class the JVM has. *Recommended: (a)*: (b) would cut a
  library's own classes that a source names before the library is on `ARBACE_PATH`.
- **RPS59 The survey's account of the NaN case.** (a) corrected here (the cause is the
  evaluator's constants, not Go's box; EVAL-NOTES.md's and J2G-NOTES.md's lines left as dated
  records, the journal's entry at the merge naming the correction); (b) those notes edited too.
  *Recommended: (a)*.

## Decided (2026-10-25): RPS40-RPS59

The user decided REAP3's and REAP4's proposals as recommended. REAP3's: RPS40 (b) (REAP8's subset of
the compiled suite, about 15 namespaces compiled alone, with (a)'s cached path), RPS41 (a) (`:fn-fields`
deferred, (b) in jrt after the milestone), RPS42 (a) (compiled frames' lines deferred beside the eval
level's), RPS43 (a) (`seq-and-transducer` run at the AOT level), RPS44 (a) (a redefined deftype: the last
definition wins, as the JVM's AOT), RPS45 (a) (the compiled suite's classes appended to
`test/clojure/divergences-aot.edn`, done at the merge), RPS46 (a) (diffcheck's two excluded defclasses
given the vars edge), RPS47 (a) (qualified methods' thunks analyzed at emit time), RPS48 (a), then (b)
once RPS40's subset lands, RPS49 (a) (the second batched re-seed). REAP4's: RPS50 (a), RPS51 (a), RPS52
(a), RPS53 (a), RPS54 (a), RPS55 (a) (a hand-written `java.lang.Module` and `Class.getModule` in jrt for
the milestone; the `java.sql` assertion by design), RPS56 (a) (SAX by design), RPS57 (a), RPS58 (a),
RPS59 (a). The `:pending` classes cite this.

## As built: RPS55 (2026-10-25)

Branch `jrt-module-rps55`, from main `840e514b`: RPS55 (a) as decided. A runtime change (jrt): it
reaches stage 0 with the second batched re-seed (RPS49 (a)), not this branch.

**`java.lang.Module` in jrt.** `go/arbace/jrt/module.ae` (doc/go/JRT-NOTES.md, "Modules"): a
hand-written leaf class in the manifest (`test/jrt/manifest.ae`'s list) with `getName`, `isNamed`,
`getClassLoader` and `toString` (the JDK's texts), two instances: java.base (the bootstrap loader,
`getClassLoader` null) and the application loader's unnamed module. `Class.getModule` places a class
by `classPlace`, the rule `ClassCastException`'s messages and `Class.getClassLoader` already follow:
java.base for the primitive types and the `java.`, `javax.`, `jdk.`, `sun.` classes (every JDK source
of the shipped world is java.base's: `jdk/sources.txt`, 839 of 839), the unnamed module for Arbace's
and the run time's; an array in its element type's. `getDescriptor` is **not** built: its type,
`java.lang.module.ModuleDescriptor`, is outside the world (as `getLayer`'s and `getPackages'`), the
suite does not call it, and a use is j2g's stub that throws (Reflector's "No matching method" at the
REPL), which is what "throwing" asked. javac's tool world: its `getModule` calls (plugins, annotation
processors, the source launcher) each go on to a `Module` member jrt does not have, so they throw as
before, one call later; its `ToolProvider` is a variant that does not ask; javac's world is placed by
the same prefix rule, not by its sources' list (RPS80).

**Regenerated.** `bin/jrt manifest`: `manifest.edn` (`Class` 58 of 170 JDK members, `Module` 4 of 69),
`manifest_test.ae`, `reflect_tables.ae`. `bin/jrt test` (`TestClassLoaders` with the modules' checks,
`TestReflect*`) passes on amd64. Nothing of `overlay/jdk/java.base` changed, so no `bin/jrt-convert
update`; `bin/j2g-edge update` left `jdk/edge.edn` **unchanged** (`java/lang/Module` stays among the edge's
classes, the JVM's answers about it as before: the manifest adds j2g's declaration of it), and `verify`
passes.

**Numbers.** Clojure's suite on the test build (the essential gate's run): `java.javadoc` **4 of 5**
(2 of 5 before), its one error `Class/forName "java.sql.Connection"` (`ClassNotFoundException`), by
design (D6); the whole suite 78 namespaces, 784 tests, 20,580 assertions: **20,566 pass** (20,564),
11 fail, **3 errors** (5); re-recorded in `test/arbace-go-results.edn`. The class `:javadoc-url`
(`test/clojure/divergences.edn`) narrowed to the java.sql assertion, now `:design` (D6, RPS55 (a)),
matching `(fail 0, error 1)` only. `bin/reap`: 0 problems. The oracle unchanged: 22,688 of 22,740,
52 known, 0 new. diffcheck 12,789 of 12,801, 12 known, 0 new. The executable 153,874,592 bytes, 8 KB
more than main's gate build of the same day (153,866,400). The essential `bin/gate` passed (25m06s, the
builds afresh).

### Proposals RPS80-RPS89

- **RPS80 The modules of javac's tool world.** (a) the prefix rule for both worlds (built): exact for
  the shipped world, javac's world's `javax.tools`, `javax.lang.model` (java.compiler), `javax.xml`
  (java.xml) said to be java.base and `com.sun.tools.javac` unnamed; (b) a package-to-module table
  generated from `jdk/sources.txt` and `jdk/javac/sources.txt` (about 150 packages) into jrt, each
  named module a `Module` instance, the build tools unnamed; (c) the module per class in `ClassInfo`,
  written by j2g from the forms' provenance. *Recommended: (a)*: nothing in javac's world reads a
  module's name on a path the tool runs, and (b) is an hour when something does.
- **RPS81 Module's other members.** (a) the four built, the rest j2g's stubs (built); (b) also
  `getPackages` (the registry's packages of the module) and `getResourceAsStream` (the class path's
  resources, as `Class.getResourceAsStream`), which libraries use for their own resources;
  (c) `getDescriptor` with a hand-written `ModuleDescriptor` (name only). *Recommended: (a)*, (b) when
  a library loaded at the REPL needs it.
- **RPS82 The AOT level's java.javadoc.** `test/arbace-go-aot-results.edn` still records
  `java.javadoc` as skipped ("not in the Go build", before REAP4's SL5) and
  `test/clojure/divergences-aot.edn`'s class matches only that skip; `bin/clojure-tests --divergences`
  of the eval level's results reports `javadoc-url-test` (and `seq-and-transducer`) "in no class of
  divergences-aot.edn", as it did before this branch (3 then, 2 now). (a) at the next `--aot`
  re-record (RPS40's subset, REAP8), the namespace's run recorded and the java.sql class added to
  `divergences-aot.edn`; (b) the class added here without a run. *Recommended: (a)*: a class is
  written from a recorded run.

## Decided (2026-10-25): RPS80-RPS82

The user decided RPS55's proposals as recommended: RPS80 (a) (the prefix rule for the modules of both
worlds; a package-to-module table when something reads a module's name), RPS81 (a) (Module's four
members, the rest j2g's stubs; `getPackages` and `getResourceAsStream` when a library at the REPL needs
them), RPS82 (a) (java.javadoc recorded at the AOT level, its java.sql class added, at REAP8's `--aot`
re-record).

## Decided (2026-10-25): RPS60-RPS78

The user decided REAP5's and REAP8's proposals as recommended. REAP5's: RPS60 (a) (the printer's syntax
fixed for the milestone, REAP5b), RPS61 (a) (the casts assignment contexts need, with RPS60), RPS62 (a)
(javac's other refusals triaged with RPS60), RPS63 (a) (an in-ns-only unit's package line kept), RPS64
(a) (the printed Java read to other forms deferred and decided per kind), RPS65 (a) (the overload-choosing
cast kept by the converter, in JC5), RPS66 (a), then (b) at the next reference recording, RPS67 (a) (the
print level in `--full` only), RPS68 (a), RPS69 (a). REAP8's: RPS70 (a) (Go's AOT subset a committed list
by its rule, regenerated at each re-record), RPS71 (a), RPS72 (a), RPS73 (a) (one whole-program j2g at a
time, `J2G_LOCK`), RPS74 (b) (`seq-and-transducer` skipped in the compiled suite's subset only), RPS75 (a),
RPS76 (a), RPS77 (b) (the Clojure subset's work trees removed after its build), RPS78 (a). The six
`:pending` classes of the print level cite this.

## As built: harness follow-ups (2026-10-25)

Branch `harness-followups`, from main `6f3a93ad`, with JCS70 (a) and JCS71 (a)
(doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: harness follow-ups"). No shipped code changes.
Logs in `.tmp/hf/` (`gate-before-1.txt`, `gate-before-cached.txt`, `gate-after-1.txt`,
`gate-after-cached.txt`, the subset's `suite-aot-essential-*.log`).

- **RPS74 (b)**: `test/clojure/essential-aot-skipped.edn` lists the tests the subset skips beyond the
  reference's `:skipped-tests` (`{NS {TEST REASON}}`): transducers' `seq-and-transducer`. `bin/clojure-tests
  --aot --essential` writes the subset's reference, `RUN/expected-essential.edn`: the AOT reference
  with them skipped, the namespace's `:test` one less each and the test's `:failing` entry gone, its
  `:pass` the same (a listed test must make no assertion when it passes, as `seq-and-transducer`,
  whose `is` runs only on a failure: one that does shows as a regression), passed to the namespaces'
  processes (`CLOJURE_TESTS_EXPECTED`) and in the program's key (the skipped test is not compiled
  either). The whole `--aot` still runs it (RPS43 (a)). The subset: **338 tests** (339), 7,273
  assertions, 7,243 pass, as before; transducers 18 tests, 108 of 108, **0.9 s** (104 s in the
  cached run before).
- **RPS77 (b)**: after the subset's build, its work module and j2g tree (`aot-build/work`,
  `aot-build/j2g`) are removed; a hit reads only the program and its key, a miss translates and
  prints anew (repr/go's print cache warm). The subset's cache **618 MB → 252 MB (366 MB less)**; the
  whole `--aot` keeps its trees.

| essential gate | before (base `6f3a93ad`) | after (`2b73e0d9`) |
|---|---:|---:|
| cached: the gate | 2m47s | **2m50s** |
| cached: `suite-aot-essential` | 1m56s | **0m36s** |
| the subset's program made anew (its key changed) | — | 4m24s (c2j 101 s, j2g 68 s, build 62 s) |

The cached gate's wall does not move: its longest steps are `suite-go` (2m12s-2m16s) and `go-smoke`
(about 2 minutes), beside which the subset now takes a third of its old time; the 80 s come off the
slot the gate shares with the other checks.

## Decided (2026-10-25): RPS90-RPS99

The user decided REAP7's proposals: RPS90 (a) (DIR's layout as built), RPS91 (a) (`:main NS` or
`:main-class CLASS`), RPS92 (b) now (a program's Go forms compiled: printed into the module and listed in
a goi table of the program's own, for the milestone; REAP7b), RPS93 (c) (a Java package's namespace
embedded as a no-op loader, with a warning at build time when `src/` requires one), RPS94 (c) (`.clj` and
`.cljc` sources translated into `.ae` by repr/clojure first), RPS95 (a), then (b) at the re-seed (stage 0
a base once `bin/seed --build` keeps its `aot/`), RPS96 (a), RPS97 (a), then (b) after the milestone
(one library for the three harnesses), RPS98 (c) (the essential gate builds `mixed`, the rest in
`--full`), RPS99 (a).

## Decided (2026-10-25): RPS83-RPS87

The user decided REAP5b's proposals as recommended: RPS83 (a) (the converter's `:java/file` on an
in-ns-only unit, mode `:full` printing from it), RPS84 (a) (the converter writing `Integer/TYPE` and
`Character/TYPE`, the printer still reading the old spelling), RPS85 (a) (the converter keeping a local's
declared box type), all three converter work in JC6; RPS86 (a) (the rename as built, the `&&` fold with
RPS64 later), RPS87 (a) (as built). `:print-full-empty-unit` cites this.

## Decided (2026-10-25): RPS100-RPS109

The user decided REAP7b's proposals as recommended: RPS100 (a) (one goi table per program), RPS101 (a)
(a package outside module `arbace` a module of its own under `_modules/`), RPS102 (a) until the milestone,
then (b) (a refused package a build error), RPS103 (b) (a `--full` sample whose Go package calls back an
Arbace fn through `arbace.Invoke`), RPS104 (a), RPS105 (a), RPS106 (a), RPS107 (a), RPS108 (a), RPS109 (a)
(the second batched re-seed).

## REAP v1's divergences (2026-10-27, the tag `arbace-reaps-3-crops-v1`)

The milestone's record: read, eval, AOT and print for Clojure (`98d735fab02f`, 1.13.0-master-SNAPSHOT),
Java 26 (jdk26u `baf63fbe`) and Go 1.27.1, on the host (linux/amd64), forms only. The rule (goi's v1
rule): none fails, every non-pass in a recorded class, by design or deferred and named, each citing where
it was decided. `bin/reap` judges the matrix from the checks' recorded results (`test/reap/cells.edn`,
`test/reap/main.ae`); its output at the tag: 12 of 12 cells checked, 0 problems, no class pending.

| | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,049 / 80 / 5 | 804 / 28 / 6 | 1,031+ / 0 / 0 |
| Java | 7,738 / 3 / 93 | 1,683 / 325 / 1,312 | 1,869 / 181 / 1,270 | 2,584 / 637 / 99 |
| Go | 12,158 / 204 / 0 | 1,618 / 219 / 0 | 1,685 / 149 / 3 | 2,584+ / 141 / 0 |

Pass / by design / deferred, summed over each cell's sources (a cell's checks: Clojure's suite and its
compiled suite, the oracle, diffcheck's pairs, repr/clojure's rules; Java's `bin/java-check` levels over
3,320 jtreg and JLS tests and 1,194 golden-diagnostics tests; Go's `bin/goi check` and `--aot` over
`$GOROOT/test`'s 1,837 programs, repr/go's native reader and round trips). The classes, cell by cell
(the classes files are the authority; the counts are cases, a case counted once per source naming it):

- **Clojure read**: by design 2 cases in 1 classes (`one-way-rules`); deferred 0 in 0 classes.
- **Clojure eval**: by design 80 cases in 11 classes (`class-files`, `javadoc-url`, `out-for-good`, `q1-boxed-prims`, `identity-hash`, `locales`, `main-since-v4`, `method-invoke-message`, `security-manager`, `security-providers`, `serialization`); deferred 5 in 4 classes:
  - `fiprims` (2): FIPrims through interfaces definterface makes at run time
  - `seq-and-transducer` (1): speed: transducers' seq-and-transducer (200,000 test.check trials)
  - `trace-lines` (1): the evaluator's stack traces: lines of field accesses, assignments, IFn casts
  - `xml-stream` (1): javax.xml.stream (reflect's invoke-checks-accessibility)
- **Clojure AOT**: by design 38 cases in 9 classes (`class-files`, `javadoc-url`, `out-for-good`, `q1-evaluated`, `compiled-loader-line`, `identity-hash`, `interned-at-load`, `q1-compiled-prims`, `shared-symbols`); deferred 6 in 4 classes:
  - `fiprims` (2): FIPrims through interfaces definterface makes at run time
  - `fn-fields` (2): a compiled fn's closed-over values are its code object's fields, not its class's
  - `compiled-trace-lines` (1): compiled frames' lines: an unboxed field access or method call, field assignments
  - `xml-stream` (1): javax.xml.stream (reflect's invoke-checks-accessibility)
- **Java read**: by design 3 cases in 1 classes (`classloading`); deferred 93 in 7 classes:
  - `diag-release` (44): javac on Arbace: --release N, any N (no ct.sym in its platform)
  - `diag-processors` (25): javac on Arbace: annotation processors from class files ("Could not instantiate an instance of processor", proc.processor.cant.instantiate)
  - `diag-doclint` (8): javac on Arbace: -Xdoclint (compiler.warn.doclint.not.available)
  - `diag-file-manager` (8): javac on Arbace's file manager (jdk.internal.jrt.javac.FileManager, not javac's BaseFileManager): file names in full in raw diagnostics, no source.no.system.modules.path warning for -source N, -source 8's platform classes, a module-info's error twice
  - `diag-command-line` (4): javac on Arbace's command line (jdk.internal.jrt.javac.Main, javac's API underneath, not javac's Main): -XDexpectKeys, the error count after a plug-in error, -encoding ascii, --module-path a jar
  - `read-platform` (3): javac on Arbace: options its platform lacks (--release N without ct.sym, the charset alias utf8)
  - `diag-closed-world` (1): javac on Arbace: a JDK class outside javac's closed world reached (java.lang.annotation.Annotation, java.lang.Module): the compiler's crash
- **Java eval**: by design 325 cases in 11 classes (`classfile`, `classloading`, `desktop`, `flaky-timeout`, `foreign`, `jdi`, `serialization`, `smartcardio`, `speed`, `xml`, `zip`); deferred 1314 in 45 classes:
  - `security` (361): security (KeyStore, certificates, providers, permissions, key generators)
  - `net` (232): networking (datagrams, multicast, NIO channels and selectors, URL protocols, HTTP client, network interfaces, RMI)
  - `interp-extends` (105): a superclass the Java forms cannot extend yet (Thread, ArrayList, AtomicReference, streams...)
  - `nio` (93): NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTime, Charset's encoders)
  - `reflection` (81): annotations and reflection's types and metadata (getAnnotation, getTypeParameters, generic types, Proxy, AccessFlag, isLocalClass, canonical and InnerClasses names, javac's synthetic members)
  - `management` (65): java.lang.management, JMX
  - `tls` (58): TLS (javax.net.ssl, javax.net socket factories, HTTPS)
  - `interp-protected` (41): a protected or inherited member of a world class (setChanged, AQS' getState, clearError, findLoadedClass, GregorianCalendar.computeTime, a world superclass's field; since JC6 a protected constructor: AbstractList's, Calendar's, BreakIterator's)
  - `invoke` (41): java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionException)
  - `javac-api` (39): javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's tool, not the shipped program
  - `logging` (28): java.util.logging, System.Logger
  - `threads` (25): threads and concurrency's members jrt lacks (thread groups, platform threads, ForkJoinPool's, FutureTask's, Phaser's, ScopedValue, Timer)
  - `charsets-locales` (20): charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's aliases, Lithuanian casing, number systems)
  - `references` (16): references, finalization, collection (PhantomReference, Cleaner, runFinalization, a referent not collected)
  - `scripting` (12): javax.script (ScriptEngineManager, ScriptEngine, Invocable)
  - `jrt-dates` (10): jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behaving otherwise than the JDK's (fields after getTime, far dates in UTC, zone names, week dates, the Buddhist calendar, ISO 8601 zones)
  - `util-classes` (10): java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, PropertyResourceBundle, spi.ToolProvider, String.transform, System.inheritedChannel, TypeNotPresentException
  - `repl-sibling` (9): the REPL's model: a class of the do used before it is defined, a test's class named as a java.lang class
  - `stack` (9): StackWalker, stack traces and their line numbers
  - `naming` (8): JNDI (javax.naming: InitialContext, LdapName, Rdn, directory attributes)
  - `random` (6): java.util.random (RandomGeneratorFactory and the algorithms by name)
  - `system-properties` (6): the JVM's identifying system properties (java.version, java.vm.specification.vendor, java.runtime.version) and Runtime.Version
  - `sql` (4): JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time)
  - `class-init` (3): class initialization of interfaces (JLS 12.4.1: an interface with default methods initialized with its implementing class, in order; NoClassDefFoundError after a failed initialization)
  - `identity` (3): stdout prints identity hash codes or traces (Object.toString, a stack trace to stdout): the same on each side's runs, not between them
  - `jrt-strings` (3): jrt's StringBuffer: its capacity, its synchronized methods and an append's bounds
  - `jvm-tools` (3): a JDK tool the test runs or its jtreg actions ran: the java launcher (java.home's bin/java), a jar the jar tool made
  - `text-data` (3): java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of other locales
  - `lambda-bridges` (2): a lambda's bridges in reflection (getDeclaredMethods lists one m)
  - `url-headers` (2): URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap has no table), no last-modified date (Date.parse is not jrt's)
  - `interp-world-limits` (2): the interpreter's known limits: a run-time class extending java.io.StringReader, java.lang.invoke's MethodHandles
  - `boxed-foreach` (1): for-each over an Iterable<Float> into a float with an int's arithmetic (BoxedForeach)
  - `bridge-order` (1): a generic method's bridges with reordered bounds (ReorderedBoundsTest)
  - `clock` (1): stdout names the run's clock (a file's last-modified time made by the run)
  - `identity-sum` (1): stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCode() totals)
  - `interp-default-method` (1): the interpreter: a default method inherited through a superclass and an interface overriding it (B extends A implements I2, A implements I1, I2 extends I1)
  - `interp-jls` (1): the interpreter: the JLS corpus's finding: finally's return swallowing an exception
  - `interp-synchronized` (1): the interpreter: wait() in a synchronized method called from a thread (IllegalMonitorStateException: current thread is not owner)
  - `interp-thread-local` (1): the interpreter: ThreadLocal.initialValue overridden by an interpreted subclass, read on another thread
  - `jrt-io` (1): jrt's FileInputStream.skip of a negative count
  - `jrt-math` (1): jrt's Math.pow at large exponents
  - `jrt-streams` (1): jrt's own streams otherwise than the JDK's: a closed DataInputStream over a FileInputStream (OpsAfterClose's output 12 bytes shorter), the standard output flushed at exit (CounterOverflow: the JDK's System.out is not flushed)
  - `local-class-names` (1): two local classes of one name in one method, one inside an anonymous class (NameCollision2)
  - `read-failed` (1): not interpreted or compiled: the read level failed (the test's class at that level)
  - `record-pattern-null` (1): a record pattern over a null component (DeconstructionDesugaring: MatchException wrapping a NullPointerException)
- **Java AOT**: by design 193 cases in 10 classes (`classfile`, `classloading`, `desktop`, `flaky-timeout`, `foreign`, `serialization`, `speed`, `xml`, `zip`, `jforms-corpus-own`); deferred 1274 in 51 classes:
  - `j2g-unresolved` (305): j2g: a class whose analysis stops at a type the world does not have (Cannot convert ... of type :null to, an empty message): the world, not the analysis
  - `security` (242): security (KeyStore, certificates, providers, permissions, key generators)
  - `net` (156): networking (datagrams, multicast, NIO channels and selectors, URL protocols, HTTP client, network interfaces, RMI)
  - `j2g-world` (95): j2g: a JDK class outside the closed world named by the test whose package the refusal does not name (a java.lang class, which no import names; Unable to resolve, Unknown type: the forms, jrt and the edge do not have it)
  - `nio` (88): NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTime, Charset's encoders)
  - `reflection` (72): annotations and reflection's types and metadata (getAnnotation, getTypeParameters, generic types, Proxy, AccessFlag, isLocalClass, canonical and InnerClasses names, javac's synthetic members)
  - `management` (45): java.lang.management, JMX
  - `invoke` (36): java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionException)
  - `j2g-edge` (30): j2g: a JDK class's facts the edge does not record (generic signatures, enum constants of Thread$State, AtomicReference...)
  - `charsets-locales` (22): charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's aliases, Lithuanian casing, number systems)
  - `threads` (21): threads and concurrency's members jrt lacks (thread groups, platform threads, ForkJoinPool's, FutureTask's, Phaser's, ScopedValue, Timer)
  - `javac-api` (17): javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's tool, not the shipped program
  - `logging` (16): java.util.logging, System.Logger
  - `j2g-reflection` (15): j2g's reflection: members of the program's own classes that are not public (getDeclaredField of a private field, newInstance of a nested class, strictfp and private methods, a nested enum's static flag, the declared members' count and order)
  - `jrt-dates` (13): jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behaving otherwise than the JDK's (fields after getTime, far dates in UTC, zone names, week dates, the Buddhist calendar, ISO 8601 zones)
  - `references` (9): references, finalization, collection (PhantomReference, Cleaner, runFinalization, a referent not collected)
  - `interp-protected` (8): a protected or inherited member of a world class (setChanged, AQS' getState, clearError, findLoadedClass, GregorianCalendar.computeTime, a world superclass's field; since JC6 a protected constructor: AbstractList's, Calendar's, BreakIterator's)
  - `stack` (8): StackWalker, stack traces and their line numbers
  - `j2g-findings` (7): j2g's translation found wrong: an intersection's lambda cast (IntersectionOrderTest2), javac's synthetic null checks (TestSyntheticNullChecks), a generic record's deconstruction (GenericRecordDeconstructionPattern), a deconstruction's exception (TypedDeconstructionPatternExc), CopyMethods' class initialization, a store moved out of a loop (TestMoveStoresOutOfLoops)
  - `random` (6): java.util.random (RandomGeneratorFactory and the algorithms by name)
  - `system-properties` (6): the JVM's identifying system properties (java.version, java.vm.specification.vendor, java.runtime.version) and Runtime.Version
  - `util-classes` (4): java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, PropertyResourceBundle, spi.ToolProvider, String.transform, System.inheritedChannel, TypeNotPresentException
  - `jforms-namespace-body` (4): diffcheck's exclusions: Clojure in a class body naming the namespace's vars or a deftype made in the body
  - `class-init` (3): class initialization of interfaces (JLS 12.4.1: an interface with default methods initialized with its implementing class, in order; NoClassDefFoundError after a failed initialization)
  - `identity` (3): stdout prints identity hash codes or traces (Object.toString, a stack trace to stdout): the same on each side's runs, not between them
  - `j2g-outer-super` (3): j2g: Outer.super.m() (javac's access$N01 with an invokespecial)
  - `jrt-strings` (3): jrt's StringBuffer: its capacity, its synchronized methods and an append's bounds
  - `jvm-tools` (3): a JDK tool the test runs or its jtreg actions ran: the java launcher (java.home's bin/java), a jar the jar tool made
  - `text-data` (3): java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of other locales
  - `identity-sum` (2): stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCode() totals)
  - `j2g-go` (2): j2g: Go that does not compile (a local class's captured values missing from its constructor call, a captured variable undefined in a lambda or a nested local class, an any returned as int32, finalize of a class that does not declare it, a member through a null constant)
  - `j2g-pattern-label` (2): j2g: a constant label in a pattern switch (case E.A on another type, Java 21)
  - `j2g-pp-override` (2): j2g: a package-private method redeclared by a class of another package (Go would override it)
  - `jrt-streams` (2): jrt's own streams otherwise than the JDK's: a closed DataInputStream over a FileInputStream (OpsAfterClose's output 12 bytes shorter), the standard output flushed at exit (CounterOverflow: the JDK's System.out is not flushed)
  - `lambda-bridges` (2): a lambda's bridges in reflection (getDeclaredMethods lists one m)
  - `thread-order` (2): the order of two threads' output lines: a thread started and the starting thread print at once, HotSpot runs the started one later, Go's scheduler at once
  - `tls` (2): TLS (javax.net.ssl, javax.net socket factories, HTTPS)
  - `url-headers` (2): URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap has no table), no last-modified date (Date.parse is not jrt's)
  - `boxed-foreach` (1): for-each over an Iterable<Float> into a float with an int's arithmetic (BoxedForeach)
  - `bridge-order` (1): a generic method's bridges with reordered bounds (ReorderedBoundsTest)
  - `clock` (1): stdout names the run's clock (a file's last-modified time made by the run)
  - `flaky` (1): flaky: the result depends on the threads' timing or a Random's draw; passed when run again (JCS71 (a)), or fails by chance
  - `j2g-capture-names` (1): j2g: the outer instance two levels out in a constructor's prologue (MultiLevelOuterInstance's anonymous class in this(...)'s argument: two captured this$0 parameters, F_val_this_0 redeclared; named apart, the second's parameter undefined in the Go)
  - `j2g-coercion` (1): j2g: a lambda's return of an Object to an int (SamConversion's test3)
  - `j2g-deep-stack` (1): j2g: deep recursion beyond the goroutine stack (LambdaTest5)
  - `jrt-io` (1): jrt's FileInputStream.skip of a negative count
  - `jrt-math` (1): jrt's Math.pow at large exponents
  - `local-class-names` (1): two local classes of one name in one method, one inside an anonymous class (NameCollision2)
  - `read-failed` (1): not interpreted or compiled: the read level failed (the test's class at that level)
  - `record-pattern-null` (1): a record pattern over a null component (DeconstructionDesugaring: MatchException wrapping a NullPointerException)
  - `sql` (1): JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time)
- **Java print**: by design 637 cases in 1 classes (`print-classes`); deferred 99 in 4 classes:
  - `print-forms` (64): print: the printed Java read again gives other forms (a literal's sign, width or rounding; a cast or a local's tag; a restructured if, loop, label, try or temporary)
  - `print-type-arguments` (32): print: javac rejects the printed Java for want of Java's type arguments in code (inference, captured and type-variable types, generic conversions)
  - `print-release` (2): print: javac on Arbace refuses --release N (no ct.sym in its platform), as for the original (the classes level)
  - `read-failed` (1): not interpreted or compiled: the read level failed (the test's class at that level)
- **Go read**: by design 204 cases in 3 classes (`goos-other-boards`, `invalid-programs`, `parser-rejects`); deferred 0 in 0 classes.
- **Go eval**: by design 219 cases in 16 classes (`call-depth`, `foreign-code`, `frames`, `gc-flags`, `gc-phases`, `gc-reference`, `gc-std`, `line-directives`, `memory`, `no-forms`, `race`, `speed`, `spellings`, `std-out-of-scope`, `toolchain`, `unsafe-layout`); deferred 0 in 0 classes.
- **Go AOT**: by design 149 cases in 6 classes (`gc-reference`, `go-build-complete`, `no-forms`, `positions`, `spellings`, `toolchain`); deferred 3 in 1 classes:
  - `printer-invalid` (3): the printer refusing the forms of invalid programs
- **Go print**: by design 141 cases in 4 classes (`unsafe`, `compile-only-dirtests`, `tests-embed-sources`, `empty-decl-group`); deferred 0 in 0 classes.

The gate at the tag: `GATE_FULL_SERIAL=1 bin/gate --full` on `5cfb1f4a`, every step passed (227m17s),
the parked sub-projects' steps out of it (the box, tamago/, the toolchain's forms, repr/haskell,
repr/rust: the user, 2026-10-26); the fixpoint and the seed `b4ac198d` verified (stage 0 = G1 = G2 = G3 =
`45df0046`). What comes next: the scripts' sweep, then `arbace-reaps-3-crops-v2` (the efficient gate,
REAP's small and medium leftovers), then C23 (doc/AGENDA.md).

## As built: v2 small leftovers A (2026-10-27)

Branch `v2-small-a`, from main `2e8629c7`, for `arbace-reaps-3-crops-v2`: four of the user's decided leftovers.

- *RPS32 (a), the printer*: `arbace/repr/go/print_code.ae` prints as written what it refused: `make` and `new`
  with no argument, with a type alone or with more than the type argument (`new(int, 2)`), and a spread in them
  (`new(int...)`, `make([]byte, n...)`; `spread-or`), and a method without a receiver or with several
  (`func () x()`, `func (a b, c d) x()`: in mode `:full` the parameters named before the receiver list's closing
  parenthesis are its entries). The three programs print byte for byte as the originals (`ddd1`, `makenew`,
  `bug217`). `bin/goi check --aot --only` on them: 3 pass (were known); their lines of
  `test/goi/check-aot-linux-amd64.edn` re-recorded by hand (`--record` with `--only` writes only the selection),
  `check-aot-known.edn` loses the three, the class `:printer-invalid` of `test/goi/divergences-aot.edn` is
  removed (empty). Go AOT: by design 149 cases in 6 classes, deferred 0 (were deferred 3 in 1 class); `bin/repr-go
  roundtrip amd64` (no regressions against `roundtrip-amd64.edn`) and `--text amd64` (1705 of 1708 identical, 3 known)
  unchanged.
- *RPS102 (b), the fallback gone*: `build_program` stops when `report.edn`'s `:refused-program` is not empty, printing
  `PACKAGE: the checker's first error`; the embedding of `go/` (`--resources DIR/go=go`), its c2j units and the warning
  are removed. The test of the fallback becomes `test/programs-fail/bad-go` (a package returning a string as an `int`,
  `expected-error` holding the message): `--check` builds it, requires the failure and the message (`bin/arbace-go
  --build-program --check bad-go` alone; with no names all of `test/programs` and then `test/programs-fail`); the
  essential gate's `programs` step runs `mixed bad-go` (the failure is at goi's table, before j2g: seconds).
- *RPS95 (b), stage 0 as a base*: `bin/seed --build` (without `--no-aot`) has stage 0 compile the checkout's namespaces
  into `target/seed/aot` with `aot.key` and `aot.runtime` (`bin/arbace-go --compile-aot HOST OUT`, `seed_aot`: when
  stage 0's runtime is the checkout's, else nothing and a note; 173 s, 130 sources, 11,980 classes); `program_base`
  takes `target/seed` last in its list, and when the sources of `arbace/` moved but the runtime did not it compiles
  stage 0's again (`seed_aot`) before falling back to a `--build`. A fresh clone with stage 0 only builds a program
  without a `--build`: the five samples and `bad-go` (`--build-program --check`, 11 of 11) on stage 0 as the base,
  no `target/arbace-go`. The gate's stage 0 step runs `--no-aot` (its `--gate-build` makes its own).
- *JCS76 (a), `aot.runtime`*: `aot_key_write` writes the runtime key beside `aot.key`; `--gate-build` copies it into the
  cache; `bin/java-check`'s `aot_fresh` reads it first and falls back to the executable's runtime for a tree made
  before.

Shipped code (`arbace/`): `arbace/repr/go/print_code.ae` only (a tool, run from the checkout over the embedded copy; no
runtime, no `go/`, `overlay/` or `jdk/` change), so the runtime key is unchanged (`55012cc3...`) and the re-seed may
carry it. The gate's cache key moves with the scripts.

## As built: v2 small leftovers B (2026-10-27)

Branch `v2-small-b`, from main `b60d3075`, for `arbace-reaps-3-crops-v2`: RPS64, RPS86 (b), RPS80 (b) built, RPS81 (b)
stopped at a design (RPS150).

- *RPS64, the 47 of `:print-forms`, by kind.* The forms step of the print level had 64 non-passes (47 in `:print-forms`,
  the rest in classes with "(also: classes)", the overload cast and the 21 of REAP5b among them); each rebuilt by
  printing a test alone (`bin/repr-java read`, `print --layout lines`, `read`, the two outputs compared as data) and
  the kinds fixed in `arbace.repr.java.print`, none in the converter (so no forms of `jdk/` or `test/repr/java/expected`
  change, and nothing of the read is touched beside JN9f): a constant the converter widened (`float f = -1`,
  `v = 1445825238`, `(double 1163089569715148800)`) printed as the integer's own literal where it printed a
  rounded float or double literal or a negation (TestLinearScanHasFPURegisters, TestFloatVect and the
  other negative float constants, Tester, Test6663854's digits, Numbers, StaticFieldTest ...); a negated hex, octal or
  binary literal as `-(1)` (BinaryLiterals, UnderscoreLiterals, cr6646020's Tester, cr6663848); a double's cast to
  float kept in a comparison (TestFMA); the `return;` after a `try` (T6978574); an enum constant with an empty class
  body, `V {}` (T8034044, SwitchEnumConstants); a static field assigned through an expression, `((Bar) b).si = 6`,
  which printed `Bar.si = 6` and so dropped the qualifier's evaluation (AccessMethodsLHS, NullStaticQualifier: a real
  printer bug the forms step found); `a[e] = a[e] + 1` written out where it was printed `a[e] += 1`, which reads back
  with a temporary (CipherInputStreamExceptions); a box's `false` kept as its initializer (`Boolean As = false` was
  printed without one; CombinationsTargetTest1-3). Rules in doc/classes/PRINTER-NOTES.md, "RPS64 and RPS86 (b)".
- *RPS86 (b), Guards.* The converter's expansion of `a && x instanceof P && c` (nested tests repeating the else branch)
  is followed by the printer (`and-chain`) while the nested test's else equals the outer one (`cond`s and `when`s
  compared as nested `if`s) and printed as the source's single condition, with the bindings in the branch: no rebinding,
  no `i_1`; only for a chain with a pattern, the forms read back the same. Guards, `typeGuardIfTrueIfStatement` and its
  kin read back equal. A first version rebuilt the branch through the comparison's normal form and lost the forms'
  metadata (an anonymous class's `^void`, PatternVariablesAreNonFinal2 regressed at the javac step); fixed, the branch
  followed in the original forms.
- *The classes of what is left* (`test/java/divergences.edn`): `:print-forms`, one class of 47 by `:match`, becomes three
  by `:tests`: `:print-shapes` (by design, 17: the converter reads one construct in more than one shape, by what
  surrounds it, and names its temporaries `o-30`, `a-31`, `old-1`: Java cannot spell the dash, and the numbering moves
  with what is printed), `:print-erasure` (by design, 16: Java's type arguments are not in the forms, so the erasure
  cast of a raw `.next`, a for-each variable's type and a conditional's lub hint come back as the printer wrote them),
  and `:print-forms` (deferred, 5: a constant's widening in a compound assignment or a bare box, RPS85's, RPS151).
  A test not named by a class now fails the check.
- *Numbers.* Print level 3,321 tests, `bin/java-check --levels read,print --record`: 2,597 pass (were 2,584), 689 differ,
  34 fail, 1 unread; the forms step's non-passes 64 to 38; 13 more tests pass whole (Numbers, TestLinearScanHasFPURegisters,
  Test6909839, TestFloatVect, TestIntFloatVect, TestFMA, CoLocatePack, StaticFieldTest, IllegalLoadFactor,
  RandomTestChiSquared, BinaryLiterals, UnderscoreLiterals, T6978574) and 13 pass the forms step and fall to the classes
  step (by design, `:print-classes`: the class files differ from the original's by the forms' known kinds). `check-read.edn`
  unchanged; 0 regressions after the second run (the first found 4: float literals' own digits, `1.2345679E8f`, printed
  as an integer, and the anonymous class above). `bin/reap`: Java print **2,597 / 683 / 41** (were 2,584 / 637 / 99),
  12 of 12 cells, 0 problems; Java's deferred 99 to 41.
- *RPS80 (b), the modules of javac's tool world.* `go/arbace/jrt/module_table.ae`, generated by the new `bin/jrt modules`
  (`--check`) from `jdk/sources.txt` and `jdk/javac/sources.txt`: "package module" for the 64 packages of java.compiler (6),
  java.xml (35), jdk.compiler (22) and jdk.internal.opt (1); `module.ae` reads it at `init` into one `Module` per module
  and `Class.getModule` looks the package up before the prefix rule (loaders: java.compiler the platform's, java.xml the
  bootstrap, the others the application's; the build tools stay in the unnamed module). `TestClassLoaders` checks one class
  of each; `bin/jrt test --arch amd64` passes (its frozen-jar test data from the oracle's jar, `FROZEN_JAR`). The shipped
  world has none of these packages: its answers do not change. JRT-NOTES.md, "Modules".
- *RPS81 (b) stopped.* `getPackages` returns a `Set` and `getResourceAsStream` an `InputStream`: types jrt's hand-written
  `Module` cannot name, as `Class.getResourceAsStream`, which j2g makes (`out/support-forms`, `main.ae`'s scan) once
  `ByteArrayInputStream` is translated. Built the same way it edits j2g's `out.ae` and `main.ae`, which JC4c works in, and
  is a runtime change: RPS150.

Shipped code: `go/arbace/jrt/module.ae`, `go/arbace/jrt/module_table.ae` (new, generated), `go/arbace/jrt.ae` (its load and
file list), `go/arbace/jrt/reflect_test.ae` (the test; not shipped), `bin/jrt` (the verb); `arbace/repr/java/print.ae` is a
tool (the printer, evaluated from the checkout over the embedded copy), no runtime. The runtime key moves with `go/`, so the
re-seed carries `Module`.

**The checks.** The essential `bin/gate` at the branch's head (`arbace/repr/java/print.ae`'s last commit and the records):
passed (30m, builds afresh: go-build 13m54s; suite 20,566 of 20,580 as recorded, oracle, diffcheck, goi's 801 and 248,
Java's essential, the compiled subset, programs, generated, j2g-edge, reap 12 of 12 with 0 problems). First gate run
at the first commit: all but `reap` (24 problems: the print level not recorded yet). `bin/repr-java roundtrip --corpus
baseline,samples,jdk --text` (exit 0): every level's summary as its committed reference (baseline forms 189, ae 182, classes
143 of 183, text 183; samples 18, 18, 12 of 15, text 15; jdk forms 943, ae 877, classes 511 of 906, text 906, anew 867),
nothing recorded again. Not run: `bin/gate --full`, `bin/repr-java check`/`parse-check`
(no converter change).

### Proposals (RPS150-RPS154)

- **RPS150 Module's `getPackages` and `getResourceAsStream` (RPS81 (b)).**
  - Options: (a) j2g support forms for `Module` beside `Class`'s (`out/support-forms`): `getResourceAsStream` over
    `ResourceOrPath` (the name from the module's root, no leading `/`; null when absent) and `getPackages` building a
    `HashSet` from module_table.ae's packages (java.base: the packages of the registered classes), the manifest entries
    and the scan registration, about half a day and a j2g runtime change (a re-seed); (b) (a) after JC4c merges, so the
    edits to `out.ae` and `main.ae` do not collide; (c) by design: libraries read their resources through
    `Class.getResourceAsStream`, which exists, and `getPackages` has no user in the shipped world.
  - *Recommended: (b)*: the same code as (a) without the collision, when a library loaded at the REPL asks for it.
- **RPS151 The five of `:print-forms` (RPS85 again).**
  - Options: (a) the converter keeps the widening of a constant where javac's tree has it (a compound assignment's int
    operand `f3 += -2061721519`, an `Integer.valueOf` argument against a bare box, a long constant in a local's
    initializer: t03458, t03822, t06270, t06350, t08323), in JN9f's converter work, expected forms written again where
    they change; (b) by design.
  - *Recommended: (a)*: the same meaning lost at the read as RPS85's; the five are small.
- **RPS152 `:print-shapes` and `:print-erasure` as by design.**
  - Options: (a) as built, by design (RPS64 (a) decided restructurings by design; temporaries' names follow, and the
    erasure casts follow RPS9); (b) the converter names its temporaries with underscores (`o_30`) so the printed Java's
    names read back, a change of every temporary in `jdk/` (the forms of the shipped world, a re-seed) for 4 tests, and
    the numbering would still move; (c) the printer's canonical shapes, one per construct, in the converter too (JC5).
  - *Recommended: (a)*: (b) changes shipped data for a name Java cannot spell either way.
- **RPS153 An enum constant with arguments and an empty body (`W(1) {}`).**
  - Options: (a) the converter reads it as `(W [1])` and the plain `W(1)` the same (the empty body lost, the empty-argument
    `(V [])` kept), so the printer cannot tell; the converter keeps a marker (`(W [1] ())`), in JN9f, expected forms
    again; (b) by design: a constant's empty body changes no class file but a class `En$1`.
  - *Recommended: (b)* now, (a) with the next converter change that touches enum constants.
- **RPS154 The module table's other consumers.**
  - Options: (a) as built: `Class.getModule` only; (b) also `Class.getPackageName`/`Package.getName` by the table once a
    library asks; (c) `ModuleLayer.boot().findModule(name)` over the table's modules.
  - *Recommended: (a)*: nothing in javac's tool world reads more, as RPS80 found.

## 9. Risks

- **Java is the long pole.** JC1-JC6 are 14-22 days of the 24-41, and the world's long tail
  (the conformance survey §10) makes the classes large; the rule asks for them to be named, so the
  risk is the user's decisions' pace (RPS8), not the code's.
- **The compiled suite may find more of F2.4's kind.** diffcheck's corpora are forms written to be
  compiled; the suite's namespaces define deftypes, protocols and records inside fns and macros,
  and redefine vars at load. REAP3's estimate assumes the compiled suite's new non-passes are a few
  classes; a j2g analysis change is a runtime change (a re-seed) and j2g's own fixpoint.
- **Memory and the shared host.** j2g's whole-program runs (the compiled suite, Java's shards)
  take up to 20 GiB and a heavy slot each; the measurements here queued behind other agents' jobs
  for a long time (Appendix A's wall times are of the runs alone).
- **Nondeterminism.** The Clojure suite's concurrency tests and the oracle's are made
  deterministic (ORACLE.md's rule); Go's AOT runs of `$GOROOT/test` have their own (timing,
  `runtime.NumGoroutine`); a program whose two gc runs differ needs the status-only rule Java's
  JCS3 has (REAP2).
- **References that move.** Clojure's is upstream's suite at the vendored revision (fixed); Java's
  the JDK's runs recorded (JCS5 (b)); Go's gc (cached by hash). A toolchain or jdk26u re-pin records
  them again.
- **Speed classes.** The evaluator's and goi's speed classes (`seq-and-transducer`, goi's 6, Java's
  83 timeouts) are by the check's time limits; they shrink only with speed work (F10), which is
  not in this plan.

## 10. Sources

- Arbace main at `fcda820e`: CLAUDE.md; doc/AGENDA.md; doc/JOURNAL.md (2026-10-24, "the next
  milestone's goal"); doc/REPR-CLOJURE.md ("Print", "The round trip", "Checks"); doc/go/EVAL-NOTES.md
  ("Phase 2C", "The suite's last failures", "The suite's Java fixtures"); doc/go/SPEED-NOTES.md (EC7);
  doc/STANDALONE-NOTES.md (S6, SA141-SA152); doc/FUTAMURA-SURVEY.md (F2, F3.3, F2.4); doc/go/ORACLE.md;
  doc/classes/JAVA-CONFORMANCE-SURVEY.md (§5, §6, §8, §9, "Decided"); doc/classes/JAVA-FRONTEND-SURVEY.md
  ("As built: JN9a"); doc/classes/PRINTER-NOTES.md ("The round trip", "Mode :full as built");
  doc/go/GOI-SPEC.md (§11, "As built: GR10", "v1's divergences"); doc/go/GO-PARSER-SURVEY.md (GP3-GP5);
  doc/go/BUILD.md; doc/go/ROUNDTRIP.md ("Directory tests").
- Data: `test/arbace-go-results.edn`, `test/baseline-results.edn`, `test/diffcheck/known.edn`,
  `test/oracle/known-go-amd64-frozen.edn`, `test/goi/check-linux-amd64.edn`,
  `test/goi/divergences.edn`, `test/repr/go/*.edn`, `test/repr/java/roundtrip/*.edn`,
  `test/repr/clojure/roundtrip-known.edn`; main's last gate logs (`.tmp/gate/`, `.tmp/diffcheck/check.txt`,
  `.tmp/oracle/check.txt`, 2026-10-24 13:03-13:11).
- Code read: `bin/goi` (`check_one`, `check_err`, `gc_env`, `action_of`), `bin/diffcheck`,
  `bin/build-go`, `arbace/build/go.ae` (`build`), `arbace/go/repl.ae` (`run-compiled!`),
  `arbace/lang/RT.ae` (`load`'s compiled loaders), `bin/arbace-go` (`build_tests`), `bin/clojure-tests`.
- Clojure's suite: `clojure/clojure` `test/` at `98d735fab02f337cee654cb0629bddc09883a75a`. Go:
  TamaGo's go1.27.1 at `/root/tamago-go` (`$GOROOT/test`). Java: jdk26u at
  `baf63fbe42b8758448fee570a9d9bb914272d259`.

## Appendix A: the scratch

In the worktree's `.tmp/fs/` (not tracked; kept, to be copied to main's `.tmp/` before the
worktree goes, as the journal's correction of 2026-10-24 asks):

| file | what |
|---|---|
| `scripts/aot_one.sh P` | §5.1 for one run program: gc's build and run of the original, `bin/build-go`'s of its forms, compared; prints `P RESULT REASON GOLDEN` |
| `scripts/aot_all.sh` | every program of `programs.txt`, 6 at a time: `results.tsv`, `wall.txt` |
| `scripts/aot_err.sh P` | §5.2 for one errorcheck program: gc's errors of the original and of the printed forms, judged by `gocmp errorcheck` |
| `scripts/aot_err_all.sh` | every program of `errprograms.txt`, 6 at a time: `eresults.tsv`, `ewall.txt` |
| `scripts/eval_suite.sh` | §5.3: the evaluated test build and Clojure's suite on it: `eval-build.log`, `eval-suite.log`, `eval-suite.txt` |
| `scripts/aot_one_lines.sh`, `scripts/aot_all_lines.sh` | §5.1 again with `bin/build-go --layout lines`: `results-lines.tsv`, `wall-lines.txt`, `work-lines/` (`failing.txt`, `results-lines-failing.tsv`: the gofmt run's 16 tried first) |
| `programs.txt`, `errprograms.txt` | the programs measured |
| `importcfg` | std's export data for linux/amd64 (`go list -export std`), the errorcheck compiles' |
| `summary.md`, `matrix.md`, `plan.md`, ... | this survey's drafts |
| the worktree's `target/arbace-go/amd64/arbace-tests` | §5.3's evaluated test build (93.9 MB), and `.tmp/clojure-tests/evaluated/` its suite run |
| `work/`, `ework/` | per program: the outputs of both sides (`gc/out`, `gc/err`, `a.out`, `a.err`, the build logs; `ref.out`, `aot.out`, the judges) |

## As built: REAP1 (2026-10-24)

Branch `reap1-classes`, from main `37422a67` (after JC4's merge). The record of RPS3 and the tool of
RPS13: every cell's non-passes as classes in `test/goi/divergences.edn`'s format, judged by
`bin/reap` from the checks' recorded results alone (no runs: 0.8 s on the tools' host), in the
essential gate (its step `reap`) and `make reap`. No shipped code changed (no re-seed).

**The tool.** `bin/reap` (bash, `arbace_tool -m reap.main`) reads `test/reap/cells.edn`, the per-cell
source table (data): for each language and level its classes file and its sources, each with a
reader (`test/reap/main.ae`'s `read-source`: Clojure's suite against upstream's results, the
oracle's expected files and known mismatches, a known file in the oracle's shape, repr/clojure's
rules and round-trip known file, repr/go's native-check numbers and known file, goi's and
`bin/java-check`'s result rows, repr/go's round-trip references with their known files, the text
level's known file), `:include`/`:exclude` regexps choosing its part (namespaces, files, cases), a
`:role` (`:check`, the level's conformance check, or `:beside`, a check of the same code that is not
the level's reference, RPS16: diffcheck's pairs, the oracle's Java forms and Go files), and `:until`
for a check not recorded yet. A non-pass's class is the first whose `:match` finds its `RESULT
REASON` (and, for `bin/java-check`'s rows, whose `:level` is the row's, or that names it in `:tests`,
as JC1's `java.check` does). It fails on a non-pass no class takes, on a class whose `:kind` is
neither `:design` nor `:deferred` nor mapped by the cell's `:kind-map`, and on a recorded reference
gone; a cell none of whose checks is recorded prints "no check yet (MILESTONE)" and does not fail.
Classes whose `:decided` is `:pending` are listed at the end, not failed. `bin/reap --entries` lists
every non-pass under its class; `bin/reap record-native-check [REPORT]` writes Go's read numbers.
`bin/clojure-tests --divergences [RESULTS]` judges a suite run (`RUN/results.edn`) or the reference
per test against the Clojure levels' classes (the same namespace, `--suite`): a test failing that no
class takes fails it (checked with a fabricated failing test).

**The plug-ins.** REAP2: `test/goi/check-aot-linux-amd64.edn` (rows `[ID RESULT REASON]` as goi's)
with `test/goi/divergences-aot.edn`; REAP3: `test/arbace-go-aot-results.edn` (the suite's shape);
JC1: `test/java/check-read.edn`, `check-classes.edn`, `check-interp.edn` with `test/java/divergences.edn`
(its `:level` per class, its kinds mapped: `:world`, `:interp`, `:analysis`, `:repl`, `:repr-java`,
`:harness`, `:other` deferred, `:speed` by design, RPS22); JC2: `test/java/check-compiled.edn`, level
`:compiled` (a guess at JC2's names, RPS29); REAP5: `test/java/check-print.edn`, level `:print`. Each
is a source already in `cells.edn`: the cell turns on when its file is committed. Tried with
`java-check-jc1`'s committed data (`1aae6470`) in a scratch root: Java read 5,930 / 0 / 4, eval 1,364
/ 278 / 1,325, 0 problems.

**Units.** Each source counts in its own unit, summed per cell: Clojure's suite one case per test
(eval: 6 tests failing, 7 not run, and 7 namespaces not run counting their 27 upstream tests, a
namespace at least one; test.generative's 27 specs with eval; the assertions in the detail line: 7,796 read, 12,162
eval, 548 print), the oracle per case (its files split by level: the reader's three files read,
the printer's four print, `defclass`, `defclass_corpus` beside Java's eval, `go` beside Go's eval,
the rest eval; 22,725 cases since JC4 added 14 to `defclass.ae`), goi per program, repr/go per dump,
package, program, directory test or file, repr/clojure per rule or file. A `+` marks a cell one of
whose checks records only its non-passes (repr/clojure's round trip, repr/go's text level), so its
passes are not all counted (RPS24).

**The matrix as printed** (`bin/reap`, at this branch's head, pass / by design / deferred):

| | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,026 / 79 / 14 (1 pending) | no check yet (REAP3) | 1,031+ / 0 / 0 |
| Java | no check yet (JC1) | no check yet (JC1) | no check yet (JC2) | no check yet (REAP5) |
| Go | 12,158 / 204 / 0 | 1,618 / 219 / 0 | no check yet (REAP2) | 2,584+ / 141 / 0 |

Beside (not in the numbers): Clojure AOT's diffcheck pair 21 known (10 by design, 5 of them
pending, 11 deferred: F2.4, REAP3), Java eval's diffcheck pair 2 (deferred, pending) and the oracle's
Java forms files 358 of 358, Go eval's oracle file 150 of 150. 6 of 12 cells checked, 0 problems.

**The classes files and their counts** (cases; design / deferred / pending):

| file | cell | classes | cases by class |
|---|---|---|---|
| `test/clojure/divergences-read.edn` | Clojure read | 1 | one-way rules 2 (design: REPR-CLOJURE.md, "The one-way rules") |
| `test/clojure/divergences.edn` | Clojure eval (and the oracle beside Java's, Go's) | 17 | suite: out for good 23 (XML, gen-class, serialization, Swing/AWT, jars: D6's "Not to be done"), class files 2 (D13), Q1 2 (design); D6's namespaces cut 7 (metadata 6, java.javadoc 1: deferred, SL5 "not taken for now", RPS18), trace lines 1, FIPrims 2, BitSet 1 (REAP4), `javax.xml.stream` 1, `seq-and-transducer` 1 (deferred, RPS5); oracle: locales 42, providers 1, serialization 1, SecurityManager 1, identity hash 1, main since v4 2, Q1 3 (design), Method.invoke's message 1 (design, pending: RPS19), NaN 1 (deferred, REAP4) |
| `test/clojure/divergences-aot.edn` | Clojure AOT (diffcheck beside) | 6 | interned at load 4, compiled loader's `Compiler/LINE` 1 (design, pending: RPS20), shared symbols 1 (F3.3 (a)), Q1 compiled 3, identity hash 1 (design); F2.4's limit 11 (deferred: RPS6, REAP3) |
| `test/clojure/divergences-print.edn` | Clojure print | 0 | none |
| `test/java/divergences-diffcheck.edn` | Java eval (diffcheck beside) | 1 | the interpreter's world limits 2 (deferred, pending: RPS21) |
| `test/repr/go/divergences-read.edn` | Go read | 3 | invalid programs 64 (GC47), goos for other boards 53 raw only + 14 the helper's failures (GP3, GPS17), go/parser's rejections 73 (GP6) (all design) |
| `test/goi/divergences.edn` (goi's, unchanged) | Go eval | 16 used | 219, all design (GC157 and `go:embed` built since the survey: 1,618 pass) |
| `test/repr/go/divergences-print.edn` | Go print | 4 | `unsafe` 2 (export, code), compile-only directory tests' run level 127, TamaGo's tests embedding their sources 9, empty declaration groups 3 (all design: ROUNDTRIP.md, G2F6) |

Totals of the checked cells: 645 by design, 14 deferred (all Clojure eval's: RPS5's six and RPS18's
two), 1 pending in the matrix and 7 beside. The kept known files are unchanged
(`known-go-amd64-frozen.edn`, `diffcheck/known.edn`, the round trips', `native-known.edn`): their
entries are classed by their reasons. Go's read numbers, which no file recorded (native-check prints
them), are `test/repr/go/native-check-results.edn`, written by `bin/reap record-native-check` from
the report of main's last full native-check (`bd3ba0bb`, 06:07 the same day: 22 corpora, 12,275
dumps, 12,158 equal at every level, 117 raw only, 14 dumped natively and not by the helper, 73
rejected by go/parser).

**What `bin/reap` found beside the survey.** (1) `metadata` and `java.javadoc` are deferred, not by
design: EVAL-NOTES.md's amendments of 2026-10-10 record SL5 (embed D6's namespaces with their classes
cut, half a day) as "not taken for now", where §2.4 above called D6's namespaces by design (RPS18).
(2) Five of diffcheck's Clojure-pair classes and the oracle's message are recorded as known with a
reason but by no decision (RPS19, RPS20). (3) The 127 compile-only directory tests' `run :skip` and
the 14 goos packages the helper cannot dump are non-passes the survey's §6 did not count (RPS28).

### Proposals (RPS18-RPS29)

- **RPS18 `metadata` and `java.javadoc` (7 tests, 58 assertions).**
  - Options: (a) deferred as recorded (SL5 "not taken for now"), built after the milestone; (b) SL5
    built in REAP4 (embed `arbace.inspector`, `arbace.xml`, `arbace.java.browse`, `javadoc`, `shell`
    with Swing, SAX and `Desktop` cut: they load, their fns throw; half a day); (c) by design, D6
    amended (the namespaces out for good with Swing and SAX).
  - *Recommended: (b)*: cheap, and the two namespaces' tests then run as upstream's; (c) if the user
    prefers no stub namespaces in the executable.
- **RPS19 The oracle's `Method.invoke` message (1 case, `native.ae:652`).**
  - Options: (a) by design: jrt words it as JDK 26's `DirectMethodHandleAccessor` does, the frozen
    reference's wording is the JVM Arbace's call path; (b) deferred: jrt's message aligned with the
    reference's.
  - *Recommended: (a)*: the JDK the milestone names words it so; the exception's class is the same.
- **RPS20 Compiled load-time semantics (diffcheck: vars interned at load 4, the compiled loader's
  `Compiler/LINE` 1).**
  - Options: (a) by design, as Clojure's AOT on the JVM does (upstream's reference behaves the same,
    RPS16); (b) deferred: the compiled loader interning lazily and setting `Compiler/LINE` per form.
  - *Recommended: (a)*: the AOT level's reference is the JVM's AOT, which they match.
- **RPS21 diffcheck's Java pair (2: a run-time class extending `java.io.StringReader`, `MethodHandles`).**
  - Options: (a) deferred, decided with JC6's ranking of the world's classes (extendable
    superclasses, `java.lang.invoke`; JCS9 (b), RPS8 (a)); (b) by design (the interpreter's model).
  - *Recommended: (a)*: they are JC1's `interp-extends` and `invoke` classes, which JC6 ranks.
- **RPS22 JC1's kinds and RPS3's two.**
  - Options: (a) as built: `bin/reap` maps JC1's finer kinds onto design and deferred by the cells'
    `:kind-map` (`:speed` by design; `:world`, `:interp`, `:analysis`, `:repl`, `:repr-java`,
    `:harness`, `:other` deferred), JC1's file keeping its kinds for its owner; (b) JC1's classes
    rewritten to `:design`/`:deferred` with the finer kind as `:owner`; (c) (a), and JC8's record
    reviewing `:harness` and `:other` (a check's own failures and the untriaged are not Arbace's
    deferred work).
  - *Recommended: (c)*.
- **RPS23 Go's read numbers.**
  - Options: (a) `bin/repr-go native-check --record` writing `test/repr/go/native-check-results.edn`
    itself on a run over every corpus (as `bin/goi check --record`), `bin/gate --full`'s run
    comparing; (b) as built: `bin/reap record-native-check` after a full run, by hand.
  - *Recommended: (a)*, in REAP9's run at the latest.
- **RPS24 Checks that record only their non-passes** (repr/clojure's round trip, repr/go's text
  level, diffcheck's pairs: the `+` cells and "?" sources).
  - Options: (a) each records its per-file (per-case) results as a reference, as repr/go's round
    trips do, so every cell has its totals; (b) their totals as one line in their known files;
    (c) left as `+`.
  - *Recommended: (b)*: the pass count is what the matrix needs; per-file references for three
    corpora of repr/clojure (about 300 files) and the text level add little.
- **RPS25 The suite's unit.**
  - Options: (a) as built: tests (a skipped namespace counts its upstream tests; the assertions in
    the detail); (b) assertions (the reference does not record a skipped test's assertions, so a
    namespace's remainder would be split by guess).
  - *Recommended: (a)*: `bin/clojure-tests --divergences` judges per test, and the reference names tests.
- **RPS26 Go's print scope.**
  - Options: (a) as built: linux/amd64's round trips (std, the test programs, the directory tests),
    std with its tests (tamago/amd64's: the only `--tests` reference) and the text level (amd64);
    (b) every configuration's references (tamago, arm64) too.
  - *Recommended: (a)*: the milestone's scope is the host (decided); the others stay `--full`'s
    regression checks.
- **RPS27 diffcheck's exclusions** (`test/diffcheck/jforms-excluded.edn`: 14 classes of the Java
  forms' corpora not given to j2g; `excluded.edn`, empty).
  - Options: (a) a source beside Java's AOT with its classes, in JC2 (F2.4's kin deferred to REAP3,
    the corpus's own classes failing in both halves by design); (b) left out of the matrix.
  - *Recommended: (a)*, JC2's.
- **RPS28 A level that does not apply** (the 127 compile-only directory tests' `run`, `unsafe`'s
  export and code: 129 of Go print's 141).
  - Options: (a) as built: non-passes in by-design classes, as goi's skips are; (b) not cases at that
    level (the reader drops a `skip` the corpus's action implies).
  - *Recommended: (a)*: one rule, goi's; the class says why.
- **RPS29 The plug-ins' names.**
  - Options: (a) as built in `test/reap/cells.edn` (REAP2's and REAP3's as the plan names them;
    JC2's `check-compiled.edn` at level `:compiled` and REAP5's `check-print.edn` at `:print`
    guessed), each owner editing its source's entry if its names differ; (b) the owners keep these
    names.
  - *Recommended: (a)*.

**Pending the user's decision** (`:decided :pending`, listed by `bin/reap`): `:method-invoke-message`
(`test/clojure/divergences.edn`, 1 case, RPS19), `:interned-at-load` (4) and `:compiled-loader-line`
(1) (`test/clojure/divergences-aot.edn`, RPS20), `:interp-world-limits`
(`test/java/divergences-diffcheck.edn`, 2, RPS21); and the kind of `:d6-namespaces-cut` (recorded
deferred, RPS18).

## As built: REAP3 (2026-10-25)

Clojure's AOT level (RPS4 (a), RPS16) and F2.4's limit fixed (RPS6 (a)), on the branch
`reap3-clojure-aot` from main `407ed654`. Measured on the worktree's own builds (the gate's
executables of the branch, `bin/arbace-go --gate-build`), every heavy run in the host's heavy slots,
at 8 jobs.

### `bin/clojure-tests --aot`

- **What it does.** The suite and its test libraries translated by repr/clojure exactly as for the
  eval level (`RUN/suite`, `lib-arbace/`), then: (1) the gate's executables (`--gate-build`;
  `CLOJURE_TESTS_AOT_EXES` names others, for measurements); (2) the runner's new `compile` mode on
  the test build (`arbace-tests`, which holds the Java fixtures the suite names), under
  `ARBACE_COMPILE`, `ARBACE_PREPARE`, `ARBACE_NO_AOT`, `ARBACE_NO_IMAGE`: the reference's skipped
  tests not compiled (the run's `skip-at-load!`), every test namespace of the list required in the
  run's order, then test.generative's runner, each suite source **recorded as an embedded one is**
  (`test/suite_aot_hook.ae`'s `:record` mode: `arbace.core/load`, a `^:redef` var that `load-one`
  calls through, replaced by a fn that loads a source found on `ARBACE_PATH` and not embedded through
  `Compiler$Image/load`, so that its units reach `Compiler$AST`), then `arbace.c2j.main/run` over every
  recorded unit; (3) `bin/j2g --program --input test/java-fixtures/forms --input` the tree, on the
  gate's executable (the checkout's runtime, as bin/diffcheck's); (4) `bin/build-go --line-file` into
  `RUN/aot-build/arbace-aot`; steps 2-4 cached by the key of the executables, the translated suite and
  libraries, `arbace/` (the tools the executables load from the checkout when they differ), the
  hook, the runner, the reference and the script. Then each test namespace runs on it, loaded **through
  its compiled loader** (the hook's `:compiled` mode: a source on `ARBACE_PATH` whose
  `SCRIPTBASE__init` the program holds runs it by `Compiler$AOT/load`, as `RT.load` runs an embedded
  source's; one without loads from source), test.generative likewise, against
  `test/arbace-go-aot-results.edn`; then the runner's new `levels` mode lists what passes at one level
  and not at the other (RPS16: a finding, printed, not a regression) and both levels' totals beside
  the JVM baseline's (`RUN/levels.txt`). The sources c2j does not compile are compared with the
  reference's `:not-compiled` (none).
- **Corpus.** 156 sources compiled, 0 failed: the suite's 77 (the 76 test namespaces' and their
  fixtures), its libraries' 26 (test.check, test.generative, data.generators, tools.namespace,
  tools.reader, java.classpath, `clojure/test_helper.clj` among them), and the 53 runtime namespaces
  they load; 15,219 classes; j2g analyzes 19,562 classes with no failure; the program 256,771,080
  bytes.
- **Result (the reference).** 76 namespaces run, all load; **778 tests, 20,520 assertions: 20,489
  pass, 28 fail, 3 errors**; test.generative **27 of 27**; 9 namespaces and 5 tests skipped. Upstream:
  809 tests, 20,750 assertions, all passing. The eval level (`test/arbace-go-results.edn`): 777 tests,
  20,506 pass, 11 fail, 3 errors.
- **Every non-pass in a class** (`test/clojure/divergences-aot-suite.edn`, REAP1's format; 23 cases, 0
  without a class, checked with REAP1's case strings): by design `:out-for-good`,
  `:fixtures-excluded-upstream`, `:class-files`, `:q1-evaluated` (primitive-return-decl and
  incorrect-primitive-type-hint-throws evaluate their code at run time, `eval-in-temp-ns` and
  `load-string`: the evaluator's Q1 at the AOT level too); deferred and decided `:d6-namespaces-cut`,
  `:xml-stream`, `:fiprims`, `:proxy-bitset` (REAP4); **deferred, pending the user**: `:fn-fields`
  (clearing, 2 tests, 19 assertions: RPS41) and `:compiled-trace-lines` (test-compiler-line-numbers,
  5 of 16 forms: RPS42).
- **The two levels' disagreements** (the levels mode): clearing's `test-clearing` and `test-nested`
  fail compiled only (a compiled fn's closed-over values are its code object's fields, SA141, so
  reflection over the fn's class finds none: the fn reads as cleared before its call);
  `seq-and-transducer` runs and passes compiled only (200,000 test.check trials in 75 s, where the
  evaluator needs 1,700 s and the eval level skips it: RPS43). The same outcome with other counts:
  test-compiler-line-numbers fails 5 forms compiled (unboxed field and method, field assignments) and
  7 evaluated (field accesses, assignments, IFn casts), none in both.
- **Time.** On the gate's build of the head (the back end compiled, `compiled-back-end`): the
  translation 1-2 minutes, the compiling 76 s (167 s with a back end the executables load from the
  checkout, evaluated), j2g 73 s, the build 76 s (19 s with repr/go's print cache warm), the
  namespaces 186 s of processes at 8 a time (about 2 minutes), the specs 60 s: about 7 to 8 minutes,
  4 when the program's key is unchanged.

### F2.4 fixed (RPS6 (a))

The edge of the compiled tree: what j2g's analysis of the Java forms compiler's classes lacked in a
program that never loaded their namespace.

- **The namespace's vars.** `arbace.classes.native`'s record of a compilation (`compiled`, while the
  program prepares) keeps `:vars`: every symbol of its forms that resolves to a var in the namespace
  then, with the var's namespace, name and the metadata the analysis reads (`:tag`, `:arglists`,
  `:dynamic`, `:macro`, `:private`), but `arbace.core`'s by their own names; c2j writes them in the
  class's file as `(c2j/refer-vars [[symbol ns name meta] ...])` after its `in-ns` and `import`; j2g's
  world (`arbace.j2g.world/refer-vars!`, a namespace form beside `in-ns` and `import` in `enter!`)
  interns each var its namespace lacks (with that metadata), refers an unqualified symbol to it (in
  place of `arbace.core`'s mapping the namespace had replaced), and aliases a qualified one's
  namespace. A var or mapping the program has is kept. The shipped tree has no such class: its
  files do not change.
- **The macros' namespace.** `arbace.classes.analyze/macroexpand1` expands a macro in the code's
  namespace (`(:ns actx)`) when it is not `*ns*`: `deftype` names its class after `*ns*`, so j2g (in
  `user`) analyzed `user.InFn` for `native.nested_deftype.InFn`.
- **The compiler's classes.** A `deftype*` in code handed to the Java forms compiler is analyzed by
  `arbace.lang.Compiler` (`analyze-clj-special`), its class made then, recorded by its event but in no
  unit's tree: c2j now emits it from the event (`unit-method`, after the unit's code, when its class
  is not emitted yet: none of the shipped tree's); and in j2g's world (`env/*from-source*`) a
  `deftype*` whose class the tree holds (that one, or the Java forms compiler's own file for a deftype
  whose methods use the code forms) is not made again (`Unknown type: arbace.lang.IType` before).
- **diffcheck.** The 11 cases pass: **12,774 of 12,786 agree, 12 disagree** (Clojure's pair 12,031
  of 12,041, the Java forms' 743 of 745), all recorded; the F2.4 group removed from
  `test/diffcheck/known.edn` (12 cases left in 5 groups). j2g's report: no analysis failure (10
  before). `jforms-excluded.edn`'s `dcf.defclass.Clj` and `native.nested_deftype.Host`, hand-written
  `defclass` forms of the Java forms' pair (not the Java forms compiler's records), stay excluded
  (RPS46).

### What the compiled suite needed (c2j, j2g, the image)

Found by compiling the suite, fixed (each small, none changing the shipped tree's forms but the
changed namespaces' own code; checked below):

| where | what | the suite's case |
|---|---|---|
| the image (`go/arbace/cmd/arbace/image.ae`) | a unit the image cannot encode (a fn in a def's metadata) leaves its source out of the image (`image: X not recorded`), the units still recorded for c2j; was a fatal panic | api, compilation, numbers, reader ... (test.generative's `defspec`) |
| c2j `emit-value`, `pool-kind` | a record or deftype literal (`#my.Rec{...}`) made again from its reader text (the JVM's `Rec/create`, `T.`) | protocols, compilation |
| c2j `qualified-method-expr` | a qualified method as a value (`String/.length`, `File/.isDirectory`): its field overload, or its thunk analyzed at emit time as `QualifiedMethodExpr.buildThunk` does; one tagged with a functional interface adapted to it | java-interop, method-thunks, param-tags |
| c2j `constant`, `emit-value` | a constant holding an evaluated fn (test.generative's generators in a var's metadata): made where used by its code, as the JVM's `emitValue` makes a new instance | api, compilation, data-structures, edn, numbers, reader, reducers |
| c2j `emit-fn-class!` | a fn whose name ends a binary-name segment with `$` (`dec$`: `ns$dec$`) given a name (`ns$dec$_`) | transducers |
| c2j `emit-deftype-class!` | a deftype redefined (CLJ-979's `Y`): the last definition is the class, as the JVM's AOT keeps the last class file (RPS44); a field named `this` (the receiver `this__`) | compilation, protocols |
| c2j `ret-body` | nil unboxed (`(fn ^long [^long a])`): as an `Object` local, so that Go does not lose its type (`nil.LongValue__J`) | java-interop, compilation |
| c2j `emit-binding-init` | a let or loop local tagged with a functional interface: its init adapted (`FISupport.maybeEmitFIAdapter`) | java-interop, generated-all-fi-adapters-in-let |
| c2j `emit-assign` | a final field assigned: by reflection, which refuses it as the evaluator does (the Java forms assigned `PersistentHashMap/EMPTY`) | compilation |
| c2j `runtime-class?` | a class an `eval` made while a namespace loaded (no event): named by reflection where used (`Compiler$AST/dynamic`, a new native over jrt's `dynamicClasses`) | compilation.examples' `X` |
| c2j `class-ns`, `run*` | a holder for a class nesting under a name that is no class (`RecordToTest$reify__N`) in its package; packages whose classes name each other in a cycle (a source defining two namespaces, protocols' `protocols.other`) merged; file names unique ignoring case (deftypes `T` and `t`) | protocols, java-interop |
| j2g `translate-loop` | a loop variable only `recur` assigns (`(loop [_ iter] ...)`) is not marked used, so `fold-items` gives it its `_ =` (Go: declared and not used) | data-structures-interop |

### Changes to the shipped program

`arbace/c2j/emit.ae`, `arbace/c2j/main.ae`, `arbace/classes/native.ae`, `arbace/classes/analyze.ae`
(`macroexpand1`, `analyze-clj-special`), `arbace/j2g/world.ae` (`refer-vars!`, `enter!`),
`arbace/j2g/code.ae` (`translate-loop`), `arbace/lang/Compiler.ae` (one native declaration,
`Compiler$AST/dynamic`), `go/arbace/jrt/natives.ae` (its Go), `go/arbace/cmd/arbace/image.ae`
(`Unit`, `End`, the encoder's `broken`). The second batched re-seed (§7) carries them.

### The checks

- The essential gate (`bin/gate`) at the branch's head: passed (14m13s): the suite on the test build
  20,506 of 20,520 as recorded, the oracle 22,672 of 22,725 (53 known), diffcheck 12,774 of 12,786
  (12 known), goi's essential check, the generated variants, j2g's edge as recorded (the new code
  names no JDK class the edge lacks).
- `bin/clojure-tests --aot` against `test/arbace-go-aot-results.edn`: no regressions (on the gate's
  build of the head: 20,489 of 20,520, 27 of 27 specs, the levels' three disagreements above).
- The shipped program's translation: the branch's build (the gate's, `bin/arbace-go --build`)
  against main `407ed654`'s, built the same way from a copy of its tree: c2j's tree differs in the
  changed namespaces' own classes only (`arbace.c2j.emit`, `arbace.c2j.main`, `arbace.classes.analyze`,
  `arbace.classes.native`, `arbace.j2g.code`, `arbace.j2g.world`) and in `arbace.j2g.main`'s
  auto-gensyms' numbers; j2g's Go forms of the program in those packages, the embedded sources, the
  image's Go (`image.ae`), jrt's `natives.ae` and `arbace/lang`'s `Compiler.ae` (the new native
  `Compiler$AST/dynamic`, the lines after it) and `j2g_classes.ae` (its reflection entry): every
  other file byte for byte. So j2g's changes (the macros' namespace, `refer-vars!`, the loop
  variables) leave the program's own translation as it was.
- `bin/arbace-go --fixpoint`: holds, G1 = G2 = G3 byte for byte (152,711,328 bytes, j2g's
  programs equal by `diff -r`); stage 0 = G1 not, as expected until the re-seed (RPS49).

### The essential subset (REAP8, proposed; not added)

The compiling, j2g and the build cost about 4.2 minutes whatever the namespaces run (the
compiling is the runtime's 53 namespaces and the suite's prepare, j2g the program's), the runs 2 to 3
minutes; a subset saves only by compiling less. RPS40.

### Proposals (RPS40-RPS49)

- **RPS40 The AOT level in the essential gate (REAP8's subset).**
  - Options: (a) the whole `--aot` in the essential gate, beside the suite-go step (about 8 minutes on
    a change to `arbace/` or the suite, its program cached by key otherwise: then the runs, about 3
    minutes); (b) a subset: about 15 namespaces chosen for the compiled code's risks (protocols,
    compilation, java-interop, data-structures, clearing, reducers, transducers, method-thunks,
    param-tags, generated-all-fi-adapters-in-let, numbers, sequences, vars, macros, special) compiled
    alone with their libraries (the runtime's namespaces they load), estimated 4-5 minutes cold, 1.5
    cached (not measured); (c) `--full` only (as built).
  - *Recommended: (b)*, with (a)'s cached path: the compiled suite found eleven back-end bugs no other
    check had (§ the table above), and a subset keeps the essential gate within RPS15's few minutes.
- **RPS41 Compiled fns' closed-over fields (`:fn-fields`, clearing's 2 tests).**
  - Options: (a) deferred, named (as recorded, pending); (b) fixed in jrt: a Dyn fn class
    (`Compiler$AOT/fnClass`) reports its code object's fields as its own to reflection
    (`getDeclaredFields`, `Field.get` reading through the fn), so that a test of locals clearing sees
    them; (c) by design: the fn's representation (SA141) is the AOT level's, and clearing itself is
    the JVM's.
  - *Recommended: (a)*, (b) after the milestone: the clearing the tests check is right (c2j clears as
    `ObjExpr.emitLocal`); only reflection over the fn's own fields differs.
- **RPS42 Compiled frames' lines (`:compiled-trace-lines`, 5 forms).**
  - Options: (a) deferred, beside the eval level's `:trace-lines` (RPS5 (a)); (b) fixed in c2j: the
    field access's, assignment's and unboxed call's own line on their Java forms (`:c2j/line` of the
    inner form, as the JVM's emit marks it), checked by the suite; (c) by design.
  - *Recommended: (a)*, (b) with the eval level's after the milestone: both levels' frames are a
    design change of their own kind (frames per expression).
- **RPS43 `seq-and-transducer` at the AOT level.**
  - Options: (a) run at the AOT level (as built: 75 s), skipped at the eval level only (its class
    there stays deferred: speed); (b) skipped at both, for the two references' symmetry.
  - *Recommended: (a)*: the level runs it within the namespace's time, and a pass is a pass.
- **RPS44 A deftype defined twice in compiled code.**
  - Options: (a) as built: the last definition is the class, as the JVM's AOT keeps the last class
    file (CLJ-979's test asks for it), code compiled against an earlier one failing where it runs, as
    on the JVM; (b) each definition its own class, the earlier ones renamed (`Y__1`), compiled code
    naming the one it was analyzed against (closer to the evaluator, unlike the JVM's AOT).
  - *Recommended: (a)*: the AOT level's reference is the JVM's AOT semantics (the suite's CLJ-979),
    and (b) needs class identity in c2j's naming throughout.
- **RPS45 The classes' file.**
  - Options: (a) at the merge, `test/clojure/divergences-aot-suite.edn` appended to REAP1's
    `test/clojure/divergences-aot.edn` (its `:f2.4-limit` dropped, F2.4 being fixed), and the suite's
    source of the `[:clojure :aot]` cell read (`test/reap/cells.edn`: its `:until "REAP3"` dropped);
    (b) the cell given two classes files (`bin/reap` taking a vector).
  - *Recommended: (a)*: one file per check's cell, as RPS3 (a) decided.
- **RPS46 The Java forms' pair's excluded classes `dcf.defclass.Clj`, `native.nested_deftype.Host`.**
  - Options: (a) given the same edge: `test/diffcheck/gen.ae` records the vars each hand-written
    `defclass` names (as `arbace.classes.native` does for the Java forms compiler's) as
    `(c2j/refer-vars ...)` in its Java forms file, both classes back in the pair; (b) left excluded
    (their reasons in `jforms-excluded.edn`).
  - *Recommended: (a)*: small (the generator and the exclusion file), and it closes F2.4 for the Java
    forms' own corpus.
- **RPS47 Qualified methods as values compiled.**
  - Options: (a) as built: c2j analyzes the value's thunk at emit time as
    `QualifiedMethodExpr.buildThunk` does (its arities from reflection, or its param-tags), and a value
    tagged with a functional interface is adapted to it at the call (FISupport); (b) the thunk analyzed
    while the program prepares (a field of the node, `Compiler.ae`), c2j reading it.
  - *Recommended: (a)*: it leaves the evaluator untouched (REAP4's file), and its output is the JVM's.
- **RPS48 The runtime's part of the compiled suite's program.**
  - Options: (a) as built: the runtime's namespaces the suite loads (53) compiled with it, the others
    evaluated if loaded; (b) every embedded namespace prepared first and compiled, as bin/diffcheck's
    compiling does, so that the program's runtime is the shipped build's (about 2 minutes more, a
    larger j2g run).
  - *Recommended: (b)* when the subset of RPS40 lands, (a) until then: no namespace the suite loads is
    evaluated either way.
- **RPS49 The re-seed.**
  - Options: (a) REAP3's changes to the shipped program (c2j, j2g, the analysis, the image, a jrt
    native) ride the second batched re-seed with REAP4 and JC5, as §7 planned; (b) a re-seed of their
    own now.
  - *Recommended: (a)*: no build needs them before the milestone's run (stage 0 builds the program
    from the checkout's back end, `compiled-back-end`).

## As built: REAP8 (2026-10-25)

Branch `reap8-essential`, from main `840e514b`, main merged at `af1e916f` (RPS55: jrt's
`java.lang.Module`). The essential subsets of the three new checks in the essential `bin/gate`
(RPS15), as decided: RPS33 (a), RPS40 (b) with (a)'s cached path, RPS48 (a) for the subset and (b) for
the whole suite, JCS41 (a). Every heavy run in the host's heavy slots, at 8 jobs; the times below are
the gate's own clock (the slots' queue not counted). No shipped code changes: the scripts of `bin/`,
data under `test/`, the Makefile; so no re-seed. The measurements' logs are in `.tmp/reap8/` (the
gates' `gate-before-cold.txt`, `gate-before-cached.txt`, `gate-after-cold.txt`, `gate-after-cold2.txt`,
`gate-after-cached.txt`; the subsets' first runs; the whole `--aot` runs `aot-full-head.txt`,
`aot-full-b.txt`, `aot-full-merged.txt`).

### What the essential gate runs now

Three steps beside the old ones in step 4, concurrently:

- **`goi-aot-essential`**: `bin/goi check --aot --essential --jobs 8` (RPS33 (a)), after `goi-check`
  in one chain (both read `$GOROOT/test`'s corpora when they are missing, and the AOT level also
  converts `linux-errtest-full`, 88 s, once), the gate's executable the tools' host (as `--full`'s
  `goi-aot`). Its list `test/goi/essential-aot.txt`, **248 programs**, made by the rule its header
  states from `test/goi/check-aot-linux-amd64.edn` and goi's reference: every directory test that
  passes (126: the modules, local imports rewritten, RPS11), every run program passing with gc's
  flags (13: goi skips them), every second errorcheck program that passes and goi sets apart (62 of
  124: gc's later phases' flags, line directives, errors after type checking; printed from mode
  `:full`), every fourth run program passing here and known at goi's level (11 of 41: frames, memory,
  speed), and of goi's essential list's programs passing at both levels every 25th run program (22)
  and every 10th errorcheck program (14). **248 of 248 pass, 69-71 s** (gc's references cached in
  `.tmp/goi-check/gcref`, which depend on the toolchain only); the step 77 s in the gate.
- **`java-compiled`**: `bin/java-check --essential-compiled --jobs 8` (JCS41 (a)): the tests of
  `test/java/essential.txt` that `test/java/check-compiled.edn` passes (derived at each run: **420 of
  428**; the 8 others are JC2's "only interpreted" kind: `Runtime.exec`'s overloads, reflection over
  non-public members and `getMethods`' order, `strictfp` by reflection, `TestSyntheticNullChecks`,
  escape analysis's `ClassCastException`, and `CaptureVariablesAnonymous`, Go that does not compile:
  JCS42), from their committed forms, in **one program**: the tests' forms merged by `java.check`'s
  `shards` and `merge` (one shard: their files' places do not collide), `bin/j2g --program` with the
  compiled namespaces (the gate's, below; their `aot.key` checked against the checkout's: JCS46 (a)'s
  check for this step), `bin/build-go`; cached in `.tmp/java-check/essential-compiled/prog` by the key
  of the host executable, the namespaces' key, `arbace/`, `go/`, `overlay/`, `jdk/`, `x509roots/`, the
  tests' forms and list, the scripts (`bin/j2g`, `bin/build-go`, `bin/jrt`, `bin/java-check`,
  `test/java/check.ae`) and Go's version. Every test must pass: no refusal rounds (a refusal, a build
  failure or a run not passing fails the step). A timeout runs again once, alone, at twice the limit
  (JCS47 (a); the first cold gate run timed out eight `java/net` tests of a fraction of a second while
  j2g and two builds ran beside them). Its own scratch, `.tmp/java-check/essential-compiled`, so that it
  runs beside `--essential`. Cold: j2g 70-90 s, the build 200 s (repr/go's print cache cold for the
  tests' packages; less when warm), the runs 13 s; **cached 14 s**; j2g's peak resident 20 GB.
- **`suite-aot-essential`**: `bin/clojure-tests --aot --essential -j 8` (RPS40 (b)): the 15 namespaces
  of `test/clojure/essential-aot.txt` (protocols, compilation, java-interop, data-structures,
  clearing, reducers, transducers, method-thunks, param-tags, generated-all-fi-adapters-in-let,
  numbers, sequences, vars, macros, special) compiled **alone**, with their test libraries and the
  runtime's namespaces they load (RPS48 (a)'s shape for the subset), into their own program
  (`.tmp/clojure-tests/aot-essential/aot-build`, cached by `--aot`'s key plus the list), each
  process requiring the subset's namespaces only, against the same reference
  (`test/arbace-go-aot-results.edn`); no test.generative, no levels compared (the whole `--aot`'s).
  **339 tests, 7,273 assertions: 7,243 pass, 28 fail, 2 errors**, the reference's for these
  namespaces (clearing's 19, compilation's 8, java-interop's FIPrims 3). Compiled: 95 sources, 9,997
  classes in 53 s; j2g 54 s (14,077 classes); the build 56 s; the runs about 80 s, transducers'
  `seq-and-transducer` 75 of them (RPS43 (a)); the step 5m29s-5m43s in the cold gate (the translation of
  the suite, 1-2 minutes, included), 1m53s cached; j2g's peak resident 20 GB.
- **One j2g at a time** (`J2G_LOCK`, a one-line hook in `bin/j2g`: when set, j2g holds the lock
  file until it exits): diffcheck's, `java-compiled`'s and `suite-aot-essential`'s whole-program runs
  take up to `GOMEMLIMIT` (20 GiB) each, so the gate serializes them (about 4 minutes of j2g cold,
  none cached); their builds and runs overlap. The gate unsets it before `--full`'s chains, which run
  as before.
- **The gate's cache keeps the compiled namespaces**: `bin/arbace-go --gate-build` copies `aot/` and
  `aot.key` (77 MB) beside the cached executables (`.tmp/arbace-go-gate/amd64/`), the namespaces
  `java-compiled` translates with; `target/arbace-go/aot` is the fallback.

Makefile: `goi-check-aot-essential`, `java-check-compiled-essential`, `suite-aot-essential`.

### The essential gate's time

| | before (main `840e514b`) | after (this branch) |
|---|---:|---:|
| cold (a fresh `.tmp/` and `target/`: the executables built afresh, every cache empty; Go's build cache warm) | 20m51s | **21m23s** |
| cached (nothing changed since the last run) | 2m29s | **2m42s** |

Cold, the build (`go-build`, 10-13 minutes) comes first and dominates; then the checks' phase, before
7m20s (diffcheck's cold program the longest), after 7m52s: diffcheck 7m52s (its j2g waiting for the
lock), goi's chain 7m52s (`goi-check` 5m10s reading the corpora, then `goi-aot-essential` 2m42s making
gc's references and `linux-errtest-full`), `suite-aot-essential` 5m29s, `java-compiled` 3m06s. Cached,
goi's chain is the longest (1m10s and 1m19s), then the suite (2m08s) and the Clojure subset (1m53s:
the translation's check and the runs, transducers' 75 s); `java-compiled` 22 s. RPS15's "present time
plus a few minutes" holds: 32 s more cold, 13 s more cached. (A first cold run, before
`java-compiled`'s retry, failed on its eight `java/net` timeouts: 22m52s.)

### The whole compiled suite: the reference re-recorded

`bin/clojure-tests --aot` on this branch: (1) at the base, before any change, against the reference
REAP3 recorded before REAP4's merge: **no regression; it moved**: java-interop's `test-proxy-super`
passes (BitSet among the proxy superclasses, REAP4: 296 to 299 of 302, one error less); metadata and
java.javadoc were still skipped by the reference's `:skipped` though SL5 embeds them. (2) With RPS48
(b) (below) and the two namespaces run: 78 namespaces, 785 tests, 20,580 assertions, 20,547 pass;
metadata 53 of 53, java.javadoc 2 of 5 as at the eval level then; nothing else moved. (3) After main's
merge (RPS55's Module), the record: **78 namespaces, 785 tests, 20,580 assertions: 20,549 pass, 28
fail, 3 errors**, test.generative 27 of 27 (java.javadoc 4 of 5, its java.sql assertion), against
REAP3's 778 tests, 20,520 assertions, 20,489 pass; the levels' disagreements clearing's two and
`seq-and-transducer` (the javadoc and metadata ones gone). `test/arbace-go-aot-results.edn` written from it
(metadata and java.javadoc recorded, RPS82 (a)); `test/clojure/divergences-aot.edn`: `:proxy-bitset`
dropped (fixed), `:d6-namespaces-cut` replaced by `:javadoc-url` (the java.sql assertion, by design,
D6, citing RPS55 (a) and RPS82 (a), as the eval level's class); `bin/reap` 0 problems.

**RPS48 (b) built for the whole `--aot`**: every embedded namespace of the runtime (listed as
bin/diffcheck lists them, `arbace.j2g.embed/sources`) required before the suite's in the compiling
run, so that the program's runtime is the shipped build's: 235 sources compiled (156 before),
22,838 classes (15,219); the compiling 125 s (76), j2g 132 s (73), the build 91 s; peak resident 21.7
GB; no test moved by it. The essential subset keeps (a)'s shape (RPS40 (b)'s "with the runtime's
namespaces they load").

### Proposals (RPS70-RPS79)

- **RPS70 The AOT subset's list.**
  - Options: (a) as built: a committed list made by its stated rule, regenerated by the rule when
    the AOT reference is recorded again; (b) derived at run time from the reference by the rule (no
    list to keep, but the subset moves with every re-record); (c) goi's essential list's own
    programs only.
  - *Recommended: (a)*: the subset stays what the gate has proved, a re-record does not change the
    gate silently, and the list is goi's essential list's kind.
- **RPS71 Java's compiled subset.**
  - Options: (a) as built: derived at each run from `test/java/essential.txt` and
    `test/java/check-compiled.edn`'s passes (420); (b) a committed list; (c) every essential test,
    the 8 not passing compiled as known.
  - *Recommended: (a)*: the compiled level's reference already decides which pass, and the essential
    tests' forms are committed; a test that starts passing compiled joins at the next record.
- **RPS72 A failure in Java's compiled subset.**
  - Options: (a) as built: any refusal, build failure or run not passing fails the step; (b) the
    whole level's rounds (a refused test taken out, the rest built again) with the refused test
    failing the step afterwards.
  - *Recommended: (a)*: every test of the subset passed compiled when recorded, so a refusal is a
    regression; the rounds cost a second j2g pass the gate does not need to name it.
- **RPS73 The whole-program j2g runs in the essential gate.**
  - Options: (a) as built: one at a time (`J2G_LOCK`), builds and runs overlapping; (b) concurrently
    with `GOMEMLIMIT` lowered for each (more GC, about the same time, the host's memory shared with
    the other slot); (c) diffcheck, the Java and the Clojure subsets in one chain (simpler, about 4
    minutes more cold).
  - *Recommended: (a)*: three 20 GiB runs beside the suite, the oracle and another heavy slot do not
    fit 62 GB; the lock costs only the j2g passes' serialization.
- **RPS74 `seq-and-transducer` in the Clojure subset.**
  - Options: (a) kept (as built: 75 s of the subset's runs, cold and cached); (b) skipped in the
    subset only (a subset overlay of `:skipped-tests`), its whole-suite run kept (RPS43 (a)); (c)
    transducers out of the subset.
  - *Recommended: (b)*: the cached gate's longest new part is that one test's 200,000 trials, which
    the whole `--aot` runs in `--full`; transducers' other 18 tests stay.
- **RPS75 RPS48 (b) for the whole compiled suite.**
  - Options: (a) as built: every embedded namespace prepared and compiled first (the program's
    runtime the shipped one's; about 3 minutes more, j2g's peak 21.7 GB); (b) back to the 53
    namespaces the suite loads.
  - *Recommended: (a)*: decided (RPS48), measured, no outcome moved; `--full` only.
- **RPS76 The gate's cached compiled namespaces.**
  - Options: (a) as built: `--gate-build` keeps `aot/` beside its executables (77 MB), the Java
    subset's input; (b) the Java subset compiles its own namespaces (c2j, as diffcheck: minutes more
    cold); (c) `target/arbace-go/aot` only, with its key checked.
  - *Recommended: (a)*: the gate's executables and their namespaces are one build; (c) breaks
    whenever a `bin/arbace-go --build` of other sources replaced the target tree.
- **RPS77 The programs' caches on disk.** The gate keeps three cached programs besides its executables:
  diffcheck's (1.2 GB with its trees), the Clojure subset's (about 620 MB with its work module) and
  the Java subset's (220 MB).
  - Options: (a) as built: each kept until its key changes; (b) the Clojure subset's work module and
    j2g tree removed after its build, as the Java subset does (about 400 MB less, the next miss
    printing anew from repr/go's print cache).
  - *Recommended: (b)*: the trees are not read on a hit.
- **RPS78 The levels' disagreements of the subset.**
  - Options: (a) as built: none (the subset runs at the AOT level only; the whole `--aot` lists them
    in `--full`); (b) the subset's namespaces compared with the eval level's reference too.
  - *Recommended: (a)*: a disagreement is a finding, not a regression (RPS16), and the eval level's
    suite runs beside it.

## As built: REAP5 (2026-10-25)

Java's print level (§3.6, RPS9 (a), RPS16), on the branch `reap5-java-print` from main `840e514b`.
Measured on main's javac tool executable (`target/arbace-go/amd64/arbace-javac`, key `bf740cf0…`,
`REPR_JAVA_STALE_OK=1`, as JC1-JC3 ran: javac's world has not changed since, repr/java's
namespaces load from the checkout where they differ) and the worktree's stage 0 as the tools'
host, 8 jobs, every run in the host's heavy slots. No shipped code changed (`arbace/`, `go/`,
`overlay/`, `jdk/` untouched; no file of `gate_key` or of javac's tool key): no re-seed.

**The level.** `bin/java-check --levels print` (the shell side a section of its own in
`bin/java-check`, `print_level`, hooked after the compiled level; the data side the new namespace
`java.print`, `test/java/print.ae`, on the tools' host beside `java.check`). For each run test
whose read passed (its forms F1, the read level's cache):

1. *print*: F1 printed by `arbace.repr.java.print` in the lines layout with `jdk/forms` as its
   index (`bin/repr-java print --layout lines --index jdk/forms`'s output, byte for byte on the
   samples compared; the index loaded and declared once for the run, the tests' own declarations
   added per test), and the test's sources read in mode `:full` (`read --full`, cached in
   `.tmp/java-check/forms-full` by the sources, the options and the reader) printed in the full
   layout: one host process for every test, 24 s for 2,720;
2. *javac*: javac on Arbace (`bin/repr-java javac`, the classes level's options `-g:none -nowarn
   -XDsuppressNotes -proc:none -implicit:none` and the test's) accepts the printed Java;
3. *forms*: the printed Java read again (F2, on the tool, cached as the read level's) holds F1's
   forms, as data, metadata included (`arbace.repr.java.roundtrip/compare-forms`: the ae files'
   text after their first line, else their forms);
4. *text*: mode `:full` printed back is the renamed source, byte for byte, file by file;
5. *classes*: the printed Java's class files against the original's: the JDK javac's digest (the
   reference's, which javac on Arbace's of the original equals at the classes level), and when they
   differ against javac on Arbace's class files of the original, the differing ones compared
   method by method, instruction by instruction (Arbace's own reading of the code, after
   `jrt.classfile`: the check needs no JVM, so not `javap`), the differences named as
   `bin/repr-java roundtrip` names them (a value's control flow, a local's initializer, a switch's
   arms, an increment's place, the order of code or of the constant pool).

A test's result is the first step not passing in that order (`fail` for print and javac, `differ`
for forms, text and classes), the others after it as "(also: ...)"; `java.print judge` prints the
steps' counts. Results in `test/java/check-print.edn` (`--record`; level `:print`, the name
REAP1's `cells.edn` guessed, RPS29), classes in `test/java/divergences.edn` (`:level :print`, put
before the classes of no level, whose regexps would take the printed Java's messages). In
`bin/gate --full`'s java chain: `java-check-full` runs `--levels
read,interp,classes,compiled,diagnostics,print`. Makefile: `java-check-print`. Cost: the mode
`:full` reads 12.9 min cold (cached after), the printing 24 s, javac and the read of the printed
Java 13.7 min (2,720 tests): about 27 min cold, 14.6 min with the `:full` reads cached.

**Numbers** (2,722 run tests the JDK passes, JC1's corpora):

| step | took it | pass | not |
|---|---:|---:|---:|
| print (lines and full layouts) | 2,720 | 2,718 | 2 (arrays of 50 and 255 dimensions: F1 does not read back, `:repr-java-dims`) |
| javac accepts the printed Java | 2,718 | 2,625 | 93 |
| the read again: forms equal | 2,625 | 2,577 | 48 |
| mode `:full`: text byte for byte | 2,720 | 2,717 | 3 (the two arrays' `:full` read; FirstChar's empty unit) |
| class files the original's | 2,625 | 2,121 | 504 |
| **the level** | 2,722 | **2,104** | 618 |

By class (the first step not passing): **by design** 472 (`:print-classes`: the forms do not
record the source's choice; of the class files' reasons, per test (a test may name several), 344 a value's control flow, 69 a local's
initializer, 65 a switch's arms, 3 an increment's place, 46 the constant pool's order or an
attribute, 21 the order of the code, 58 another instruction (one the overload-choosing cast, below; the rest taken as the converter's
restructuring of loops and `if`s as PRINTER-NOTES.md has them)); **deferred, decided** 36: Java's type
arguments in code 30 (`:print-type-arguments`, RPS9 (a): the conformance corpus's kin of the 39 jdk
files), `--release` 2 (`:print-release`, JCS50 (a)), the dimensions 2 (`:repr-java-dims`, JCS12
(b)), the read failed 2 (`:read-failed`); **pending** 110: the printer's syntax 45
(`:print-syntax`, RPS60), the printed Java read to other forms 47 (`:print-forms`, RPS64),
conversions 9 (`:print-conversions`, RPS61), javac's other refusals 7 (`:print-javac-other`, RPS62),
an empty unit 1 (`:print-empty-unit`, RPS63), the overload-choosing cast 1 (`:print-overload-cast`,
RPS65). `bin/reap`: Java print **2,104 / 472 / 146 (110 pending)**, 12 of 12 cells checked, 0
problems.

**What the level found that the round trip's corpora did not.**

- *The printer's syntax* (45): an array creation as an operand (`new byte[n][0] = 0` where Java needs
  `(new byte[n])[0]`: HotSpot's generated fuzz tests, `cannot find symbol` and `unexpected type`), a
  switch expression or a lambda as a receiver (`switch (i) {...}.g()`, `(Integer) (() -> ...).get()`:
  the cast to the functional interface gone), an array type in a method reference (`int::1/.clone`
  for `int[]::clone`, the forms' `int/1` spelled through), local and anonymous classes' names
  (`Outer.Inner1.1.this`, `T.1 o1`), a qualified inner class creation (`new Outer().new
  X.Outer.Inner()`). The jdk corpus has few of these shapes; jtreg's tests are written to reach them.
- *The read again* (47): a negative literal and a negation trade places (a float literal of F1
  read back as `unchecked-negate-float` of one, 9; two int negations read back as literals), an int widened to a float constant written in decimal where the float
  is not that value (`float f = 16777217;` as `1.6777217E7f`, read as 16777216), a literal's overload
  (`(long 1)`), casts the converter adds or drops on raw iterators and boxes, a local's `:mutable`
  tag, `when` against `if`, a loop label's or a temporary's name.
- *A cast the forms lose* (1, the JLS corpus's `Overloads`): `v((Object) "s")` is read as
  `v("s")`, so the printed Java (and the interpreter, `:interp-jls`) calls `v(String)`; the print
  level saw it in the class files (`invokestatic v:(Ljava/lang/Object;)…` against
  `(Ljava/lang/String;)…`), the forms step passing (F1 lost it at the read). Of the other "another
  instruction" differences, the one looked at closely (`java/io/LineNumberReader/MarkReset`)
  is a loop's `continue` printed as the `if`'s other arm: the converter's restructuring; the rest are
  taken as such by the by-design class (RPS66).
- *An empty compilation unit* (1): `langtools/tools/javac/unicode/FirstChar.java` holds a comment
  and its package line only; its converted file holds `(in-ns ...)` alone, which the printer takes
  for a namespace file, so no Java file is printed and the read again lacks the package's `load`.
- *Mode `:full`*: 2,717 of 2,720 tests printed back byte for byte (the three above), the printed
  full layout taken whole (no member edited).

**Scratch** (the worktree's `.tmp/`, kept for the merge): `print-full.log` (the whole run's log, with
the steps' counts), `print-results-1.tsv` (its `results.tsv`, both levels), `print-np.tsv` (the 618
non-passes with their reasons), `read-cold.log` (the read level's cold run).

### Proposals (RPS60-RPS69)

- **RPS60 The printer's syntax (45 tests, `:print-syntax`).**
  - Options: (a) fixed in `arbace.repr.java.print` within the milestone: parentheses around an
    array creation, a switch expression, a conditional, an assignment or a cast lambda in operand and
    receiver places (JLS 15's primary rules), `int[]::clone` for an array type's method reference,
    local and anonymous classes named as the converter keeps them, a qualified inner class creation
    written with its simple name; the samples (`test/repr/java/java`) taking a case of each, the round
    trip's references recorded again; (b) deferred after the milestone, the class kept.
  - *Recommended: (a)*: printer-only work (no shipped code, no re-seed), about a day, and the level
    would pass them; the round trip gains the samples.
- **RPS61 Conversions (9, `:print-conversions`).**
  - Options: (a) the printer writes the cast an assignment context needs where the forms' value is
    another primitive or box than the target's (`(int) x.byteValue()` into an `Integer`,
    `Byte.valueOf((byte) 0)` into a `Byte[]`, a `char` label's constant as a char), from the
    declarations it already consults; (b) deferred with the type arguments to JFS75 (b)'s model.
  - *Recommended: (a)*: the printer knows the targets' types (its index); with RPS60's work.
- **RPS62 javac's other refusals (7, `:print-javac-other`).**
  - Options: (a) triaged one by one with RPS60 (a pattern binding's scope in a nested `if`, three
    locals whose names differ by supplementary characters printed alike (`_abc`), a missing `return`
    after a switch, a lambda's capture of a local the printer reassigns, a repeated type annotation,
    the import of a package-private class, a raw `new DiagnosticCollector()` whose unchecked warning
    fails `-Werror`: a lost diamond, RPS9's kind), each fixed or given a
    class of its own; (b) the class kept deferred as one, after the milestone.
  - *Recommended: (a)*, (b) for any that turns out to need the forms' model.
- **RPS63 An empty compilation unit (1, `:print-empty-unit`).**
  - Options: (a) `arbace.repr.java.print/unit` keeps a converted file of a Java origin that holds only
    `in-ns` and prints its package line (and mode `:full` its record: the comment and the line); (b)
    by design: a file with no declarations is not Java's to print.
  - *Recommended: (a)*: a few lines, and mode `:full`'s promise (the file back byte for byte) holds
    for it.
- **RPS64 The printed Java read to other forms (47, `:print-forms`).**
  - Options: (a) deferred, decided kind by kind after the milestone: the converter folding a negated
    literal (`-1.0f` one literal, as javac's tree has it, JC5's converter work), the printer writing a
    float constant exactly (`1.6777216E7f`), the literal's overload and casts as RPS61's, the
    restructurings (when/if, labels, temporaries) by design; (b) by design all (the read normalizes;
    F2 means what F1 means: the class files equal the original's for 16 of them, the other 31 differ
    by the classes above); (c) fixed now in the converter
    and the printer.
  - *Recommended: (a)*: the literals are cheap and belong to JC5's converter changes; the
    restructurings' kind is the class files' (by design), but which is which needs the per-kind look.
- **RPS65 The overload-choosing cast (1, `:print-overload-cast`).**
  - Options: (a) the converter keeps a cast that changes the overload javac chose (javac's
    attribution knows the method symbol; the cast is a widening the forms elide), in JC5, with the
    interpreter's `:interp-jls` case passing; (b) deferred after the milestone.
  - *Recommended: (a)*: it is a meaning lost at the read, not a print matter; JC5 owns the converter.
- **RPS66 How the class files are compared.**
  - Options: (a) as built: the JDK javac's digest first, then javac on Arbace's class files of the
    original, the differences named by Arbace's own reading of the code (no JVM), every difference
    by design when the forms step passed; (b) (a), and `--record-ref` also compiling and running the
    printed Java on the JDK (the printer run at recording time), so a class-file difference is judged
    by the run's behaviour too; (c) (a) with the code compared after the converter's known
    restructurings are normalized (a branch's layout), so only unnamed instructions remain.
  - *Recommended: (a)*, (b) at the next recording of the reference: the print level found the
    overload cast only because the class files differed; behaviour is the stronger check, and the
    reference is the JDK's anyway.
- **RPS67 The print level in the gates.**
  - Options: (a) as built: in `bin/gate --full`'s `java-check-full` only (it needs javac's tool and
    about 15 minutes); (b) an essential subset (REAP8's), the essential tests' committed forms printed
    and judged at the forms and text levels without javac.
  - *Recommended: (a)*: the forms level needs the read (javac's tool) and the text level the `:full`
    forms; neither is in the essential gate's means. REAP8 may revisit with RPS15.
- **RPS68 One result per test.**
  - Options: (a) as built: the first step not passing (print, javac, forms, text, classes), the others
    named "(also: ...)", the steps' counts in the run's log; (b) one level per step (`print-forms`,
    `print-text`, `print-classes`, each a `check-*.edn` and a source of the cell), every step's
    non-passes classed.
  - *Recommended: (a)*: one cell, one row per test, as the other levels; the order puts the steps
    whose failures are bugs before the classes' by-design differences. (b) if the user wants the text
    level's 2,717 in `bin/reap`.
- **RPS69 The printer's index.**
  - Options: (a) as built: `jdk/forms` as the index, its declarations made once per run without the
    tests' packages (equal to `bin/repr-java print --index jdk/forms` on the samples compared; a test
    in a package `jdk/forms` declares would see the index's declarations made without its classes);
    (b) `bin/repr-java print` per test (7 s each: about 5 hours a run); (c) no index.
  - *Recommended: (a)*: the same output in 24 s; (c) would drop the generic classes' knowledge the
    printer's casts need.

**The checks.** The essential `bin/gate` at the branch's head: passed (9m17s; the gate's
executables main's, the same `gate_key`): the suite 20,564 of 20,580 as recorded, the oracle 22,688
of 22,740 (52 known), diffcheck 12,789 of 12,801 (12 known), goi's and Java's essential checks,
the generated variants, j2g's edge, `bin/reap` (12 of 12 cells, 0 problems). `bin/java-check
--levels print --only ...` alone (the read level's cache, not its rows) gives the recorded rows.
`bin/gate --full` was not run (the policy until the milestone).

## As built: REAP7 (2026-10-25)

The user's AOT entry (RPS14 (a)), on the branch `reap7-build-program` from main `6f3a93ad`:
`bin/arbace-go --build-program DIR` (`make program DIR=...`), the tool `bin/clojure-tests --aot`
(REAP3) and `bin/java-check`'s compiled level (JC2) build for their corpora, made general. Measured on
the branch's own shipped build (`bin/arbace-go --build`, amd64, its host main's gate executable),
every heavy run in the host's heavy slots, at 8 jobs (`J2G_JOBS=8`, `GOMAXPROCS=8`).

### The design

- **DIR's layout** (doc/go/BUILD.md, "A user's program"): `program.edn` (read with the Clojure
  reader: `:main NS`, a Clojure program, `NS/-main` the entry; `:main-class CLASS`, a Java forms
  program, `CLASS.main(String[])` the entry; neither, a Go program; `:name`, the executable's name,
  default DIR's; a Go program's `:module` and `:go`, `bin/build-go`'s; any other key an error);
  `src/` the Clojure namespaces and resources (a directory of the class path), `java/` the Java forms
  (SPEC §9.2's packages), `go/` Go forms (SPEC §4.1), `runs/` the samples' runs (`bin/build-go
  test`'s format).
- **A Clojure or Java forms program.** (1) The base: the shipped build whose compiled namespaces it
  reuses, `ARBACE_PROGRAM_BASE`, else `target/arbace-go`, else the gate's cache
  `.tmp/arbace-go-gate/amd64`, the first whose `aot.key` is the checkout's (`aot_key`: the runtime key
  and Arbace's sources, as the test build's reuse, SA157) and whose executable's `:runtime` is the
  checkout's; else `--build` for the host's architecture first. (2) goi's table, `bin/goi table`
  (cached by its key, the build's). (3) With `src/`: on the base's executable, `java/`'s package
  namespaces required, then every namespace of `src/`, under `ARBACE_COMPILE`, `ARBACE_NO_IMAGE`,
  `ARBACE_PATH_FIRST` (the program's `.ae` sources recorded as embedded ones; the runtime's
  namespaces from their compiled loaders, as `--build-java` compiles repr/java's reader), then
  `arbace.c2j.main/run` over the units of the program's own sources (`src/`'s and the `go/` sources
  they load) into `programs/NAME/aot`. (4) `bin/j2g --program --input BASE/aot [--input
  programs/NAME/aot] [--input DIR/java] --gotable ... [--resources DIR/src] [--resources DIR/go=go]`
  with the entry (`--entry-arg -m --entry-arg NS`, or `--entry CLASS`), on the base's executable
  (`J2G_GO_EXE`; under `J2G_LOCK` when set, bin/j2g's); (5) `bin/build-go --line-file` with jrt's
  overlay, `x509roots`, the print cache and the link's flags (`-s -w`, Arbace's version). No image
  of prepared namespaces: every namespace is compiled.
- **A Go program.** `bin/build-go --line-file DIR` alone (stripped): no Arbace runtime.
- **j2g's three options** (`arbace/j2g/main.ae`, `embed.ae`; the shipped program's j2g, so the next
  batched re-seed): `--entry CLASS` (the main package's `main` calls `CLASS`'s static `main`, a root,
  in place of `arbace.lang.Main`'s), `--entry-arg ARG` (arguments before the command line's), both
  without rlwrap (the command line is the program's); `--resources DIR[=PREFIX]` (every file under
  DIR embedded at its relative path: sources join the embedded sources, so that `RT.load` finds them
  embedded and runs their compiled loaders and the cut classes cover the classes they name; other
  files the resource data; a path embedded already is an error). Without them j2g's output is as
  before: the branch's shipped translation against main's, both of the same runtime, differs only in
  `arbace.j2g.main`'s and `arbace.j2g.embed`'s own compiled classes and embedded sources (`diff -rq`
  of the program trees: 10 files); the main package's `main.ae` and `arbace.ae` byte for byte.
- **The output.** `target/arbace-go/programs/NAME/ARCH/NAME` (`--arch`, default the host's; `-o OUT`
  a copy), the last line printed naming it; cached by the key of the base's executable and compiled
  namespaces, goi's table, DIR's files but `runs/`, the runtime, x509roots, j2g's edge, the scripts
  and Go's version; the intermediate trees (c2j's, j2g's about 315 MB, the work modules) removed
  after the build (`ARBACE_PROGRAM_KEEP=1` keeps them).
- **The check.** `bin/arbace-go --build-program --check [NAME...]` (`make programs-check`): each
  sample of `test/programs/` built and run on its runs (stdout equal, the exit code, stderr's start),
  an Arbace program's with `ARBACE_LOAD_TIMES=1`: none of its own sources may load from source (each
  ran its compiled loader).

### The samples and their results

| sample | what | c2j | j2g | build | executable | runs |
|---|---|---|---|---|---|---|
| `hello-clojure` | two namespaces (a record, a protocol extended, a transducer, `slurp *in*`, `frequencies`), `-main`, `System/exit` | 2 sources, 19 classes, 1 s | 140 s | 88 s | 154,288,288 B | 2 of 2; 0.14 s |
| `hello-java` | package `hello`: `Main` (`ArrayList`, `TreeMap`, `BufferedReader` over `System.in`, `while`, `for-each`) and `Shapes` (a nested interface and two static classes, an array of them) | none | 143 s | 96 s | 154,144,928 B | 2 of 2; 0.07 s |
| `hello-go` | module `example.com/hellogo`, two packages (`bufio`, a method `String`, two results) | none | none | seconds | 1,536,160 B | 2 of 2 |
| `mixed` | `mixed.main` requires the Go forms package `mixed/caps` (`strings` from goi's table) and imports the Java forms class `mixed.text.Words`, which calls back a Clojure fn (`IFn`) | 3 sources (the `go/` package's loader among them), 6 classes, 1 s | 137 s | 34 s | 154,206,368 B | 2 of 2; 0.9 s (goi checks the package at load) |

**8 of 8 runs pass**; no source of a sample loads from source (no `load` line of `ARBACE_LOAD_TIMES`
at all: the runtime's namespaces are compiled too). One expectation was wrong at first (`hello-java`
with no arguments exits 1, the size of its list holding "world"; the JVM's would too). A build is
about 3 to 4 minutes in a free heavy slot (c2j a second, j2g 140 s at 20 GiB, the build 35-95 s with
repr/go's print cache warm or cold); the whole check cached (keys unchanged) 6.5 s. The base's
`--build` (one j2g run, the host compiling the namespaces) was needed once, because the branch's j2g
changes change the compiled namespaces' key; a checkout whose `target/arbace-go` or gate cache is
current builds without it.

**What the samples showed.** Nothing of c2j, j2g or the runtime needed a fix: a Clojure namespace
importing a Java forms class that was interpreted when c2j compiled it, and a Go forms namespace
compiled by c2j and interpreted by goi, run as at the REPL. The limits found are design choices,
proposed below: a Java package's namespace is not embedded (a namespace imports its classes; at the
REPL one requires the package first, RPS93); `.clj` and `.cljc` sources are embedded but not
compiled (RPS94); Go forms in an Arbace program are interpreted (RPS92).

### Changes

Shipped: `arbace/j2g/main.ae` (`--entry`, `--entry-arg`, `--resources`; `program-entry-main`),
`arbace/j2g/embed.ae` (`user-resources`). Scripts: `bin/arbace-go` (`--build-program`, `--check`:
new functions and two lines of dispatch), `Makefile` (`program`, `programs-check`). Samples:
`test/programs/`. Docs: doc/go/BUILD.md ("A user's program"), CLAUDE.md's `bin/arbace-go` paragraph.

### Proposals (RPS90-RPS99)

- **RPS90 DIR's layout.**
  - Options: (a) as built: `program.edn` (`:main`, `:main-class`, `:name`, a Go program's `:module`
    and `:go`) beside `src/`, `java/`, `go/` and `runs/`, the language of each tree by its directory;
    (b) one source root, each file's language by its forms (`ns` with `go/package`, `defclass`, the
    rest Clojure), as `ARBACE_PATH` holds them at the REPL; (c) a `deps.edn`-like `:paths` map.
  - *Recommended: (a)*: the three trees go to three different tools (c2j, j2g's inputs, goi's
    embedded namespaces or `arbace.build.go`), and a directory each says which without reading a
    file; (b) would make a Java package namespace and a Clojure one indistinguishable to the build.
- **RPS91 The entry.**
  - Options: (a) as built: `:main NS` (`-m NS` before the command line, through `arbace.lang.Main`),
    `:main-class CLASS` (its `main(String[])` called directly, as `java CLASS`), neither for a Go
    program; j2g's `--entry` and `--entry-arg`; (b) a `:main` symbol whose kind is found (a namespace
    on `src/`, else a class of `java/`); (c) `:main-class` through `arbace.lang.Main` too (`-e`).
  - *Recommended: (a)*: explicit, and a Java program does not start Clojure's runtime it does not ask
    for; (b) is a convenience that can come later without changing (a)'s files.
- **RPS92 Go forms in an Arbace program.**
  - Options: (a) as built: embedded and interpreted by goi (their std imports compiled, from goi's
    table), the namespaces' loaders compiled by c2j where it can; (b) compiled: the program's Go
    packages printed into the module (`bin/build-go --root`) and listed in a table of the program's
    own (`bin/goi table` with an extra list and root), so that goi calls them compiled as it calls
    std; (c) both, (b) when the package type-checks for the table.
  - *Recommended: (b) after the milestone, (a) now*: (a) is what the REPL does and works today; (b) is
    the real AOT of Go inside an Arbace program but needs the table generator to take a user's root
    (about a day) and costs a table build per program.
- **RPS93 Java package namespaces at run time.**
  - Options: (a) as built: not embedded; a namespace imports the classes (`:import`), a `(require
    'pkg)` of a Java package fails at run time; (b) the package namespaces embedded as empty loaders
    (their `require` a no-op once the classes are the program's); (c) (b) and the warning at build
    time when `src/` requires one.
  - *Recommended: (c)*: code written at the REPL requires the package first (the smoke test's `jl`);
    a no-op loader makes that code build unchanged (a few lines in j2g's `--resources` handling).
- **RPS94 `.clj` and `.cljc` sources.**
  - Options: (a) as built: embedded, loaded from source (`ARBACE_PATH_FIRST` records a `.ae` only);
    (b) `ARBACE_PATH_FIRST` taking `.clj` and `.cljc` too (RT.load's three suffixes), so they are
    compiled; (c) translated by repr/clojure into `.ae` first (`bin/repr-clojure read`), as the
    compiled suite does.
  - *Recommended: (c)*: the dialects' divergences are repr/clojure's table's; a Clojure library then
    builds as the suite does; (b) is a shipped change to `RT.load` (a re-seed) for less.
- **RPS95 The base's reuse.**
  - Options: (a) as built: `ARBACE_PROGRAM_BASE`, `target/arbace-go`, the gate's cache, the first
    whose `aot.key` and runtime are the checkout's, else a `--build` (about 3 to 5 minutes); (b) the
    seed's stage 0 as a base too, when its compiled namespaces are kept with it (`bin/seed --build`
    leaves none today); (c) always a `--build` first.
  - *Recommended: (a)*, (b) at the next re-seed: a user with a fresh clone has stage 0 and no shipped
    build; stage 0's `aot/` kept would spare the first build.
- **RPS96 The image of prepared namespaces.**
  - Options: (a) as built: none (every namespace compiled; a source c2j does not compile is
    evaluated from its text at load); (b) the program prepared once and linked with its image, as
    `--build` does (a second link, seconds), so that the evaluated rest replays.
  - *Recommended: (a)*: the samples load nothing from source; (b) when a user's program has sources
    c2j refuses.
- **RPS97 The other harnesses on it.**
  - Options: (a) `bin/clojure-tests --aot` and `bin/java-check`'s compiled level keep their own
    builds (the suite's hook, the shards and refusals are theirs); (b) both call `--build-program`'s
    functions (the base, the compile, j2g, the build) as a library (`bin/lib/program.bash`); (c) both
    lay their corpora out as DIRs.
  - *Recommended: (b) after the milestone*: one place for the base's key and the build's flags; (a)
    until then, since the harnesses are being changed concurrently (JC5, the follow-ups).
- **RPS98 The samples' check in the gates.**
  - Options: (a) in the essential gate (`bin/arbace-go --build-program --check`, concurrent with the
    others): one j2g whole-program run per Arbace sample (three, about 2-3 minutes each under the
    gate's `J2G_LOCK`), cached by key, so seconds when nothing changed; (b) in `bin/gate --full` only;
    (c) the essential gate builds the `mixed` sample only (it holds the three languages), the rest
    in `--full`.
  - *Recommended: (c)*: the mixed program exercises c2j, j2g's Java inputs, `--entry-arg`,
    `--resources` and goi's embedded packages; one j2g run (about 2 minutes, cached when the gate's
    key holds) is the essential gate's price; `hello-java`'s `--entry` and the Go program in
    `--full`.
- **RPS99 The output.**
  - Options: (a) as built: `target/arbace-go/programs/NAME/ARCH/NAME`, `-o OUT` a copy, the
    intermediate trees removed; (b) `DIR/target/NAME` (beside the program, as a project's build
    directory); (c) (a) with `--arch` defaulting to `ARBACE_GO_ARCHES`.
  - *Recommended: (a)*: the checkout's target/ is where builds live and is ignored; a program
    directory may be read-only (test/programs).

**The checks.** The essential `bin/gate` at the branch's head (the gate's executables built afresh,
865 s, the `gate_key` changed): every step passed but `suite-aot-essential`, whose j2g run was
killed by the kernel for memory (a 20 GiB run beside the other heavy slot; it uses none of j2g's
new options); that step run again alone in a heavy slot passed (15 namespaces, 7,243 of 7,273 as
recorded, no regressions; 299 s, 20 GiB). The rest: the smoke test, the suite on the test build
20,566 of 20,580 as recorded, the oracle 22,688 of 22,740 (52 known), diffcheck 12,789 of 12,801 (12
known), goi's essential checks (801 and 248 of 248 compiled), Java's (428 interpreted, 420 compiled),
the generated variants, j2g's edge (no new JDK class named), `bin/reap` (12 of 12 cells, 0 problems).
`bin/arbace-go --build-program --check`: 8 of 8. `bin/gate --full` was not run (the policy until the
milestone).

## As built: REAP5b (2026-10-25)

RPS60-RPS63 (a), on the branch `reap5b-printer` from main `6f3a93ad`: repr/java's printer
(`arbace.repr.java.print`) fixed so that javac on Arbace accepts the printed Java of the 62 tests of
`:print-syntax` (45), `:print-conversions` (9), `:print-javac-other` (7) and `:print-empty-unit` (1).
Measured as REAP5 was: main's javac tool executable (`target/arbace-go/amd64/arbace-javac`, key
`bf740cf0…`, `REPR_JAVA_STALE_OK=1`: javac's world is unchanged, repr/java's namespaces load from the
checkout), main's stage 0 as the tools' host, 8 jobs, every run in the host's heavy slots. Only the
printer changed (`arbace/repr/java/print.ae`, evaluated from the checkout on the tools' host; not
embedded in the shipped program): no converter change, no shipped code (`go/`, `overlay/`, `jdk/`, the
program's `arbace/` untouched), no re-seed. The javac tool's key moves (it embeds `arbace/repr/java`),
as for any repr/java change; nothing reads the printer there.

**The fixes**, each with its case in the samples (`test/repr/java/java/sample/PrintSyntax.java`, new:
the round trip's forms, ae and text levels pass it; below, "The checks"):

- *Parentheses and casts Java's grammar needs* (RPS60): an array creation indexed is `(new byte[n])[0]`;
  a switch expression is a unary expression (JLS 15.15), so a receiver or a postfix operand puts it in
  parentheses, `(switch (x) {...}).trim()`, and a standalone one (a receiver) gives its lambda arms
  their casts; a lambda or method reference as a receiver, as an argument for a parameter declared of
  another type (`Object`, not a type variable), as an element of an `Object[]` initializer or as a
  for-each's `Iterable` is cast to its interface with the type arguments the lambda's instantiated
  tags give (`((Supplier<Integer>) () -> 3).get()`, `(Iterable<Integer>) s::iterator`; raw when the
  tags give none); an assignment as a conditional's false branch is parenthesized; `(do obj (C/m))`
  is `obj.m()` only when `obj` is a reference (`(x = 1).isTrue()` and `sb.setLength(45).valueOf(45)`
  were `x = 1; ... isTrue()`); the intersection cast of a method reference's receiver lambda,
  `((A & B & AB & C) () -> ...)::b`, as the converter's nested casts give it.
- *Names* (RPS60): an array type's method reference, `int[]::clone` (the converter's `int/1/.clone`
  reads as namespace `int`, name `1/.clone`); a type variable's method reference, `T::get` (the forms
  name its erasure, which does not declare `get`); a local class by its simple name and its member
  classes outside it as `Local.Member`; an anonymous class's type as `var`, its `this` unqualified
  (`Outer$Inner1$1/this`); `o.new Inner() {...}` with the simple name; an inner class of a generic
  class's literal qualified (`Outer.Inner.class`: by simple name Java takes it as `Outer<T>.Inner` in
  a static context); a member class of a package-private class named through the public subclass the
  file imports (`Named.X`, an `import static a.Named.X` of `a.Private$X`); identifiers with
  supplementary characters kept apart as Unicode escapes (`𐐀abc`, not `_abc`); the
  converter's `Int/TYPE` and `Char/TYPE` in an annotation's value as `int.class`, `char.class`
  (RPS84).
- *Conversions* (RPS61): the casts assignment contexts need (JLS 5.2), from the printer's index: a
  primitive into another primitive's box, `(int) x.byteValue()` into an `Integer`; a box into a narrower
  primitive or another box, `(byte) (int) i`; an int literal for an `Integer`, `Short`, `Byte` or
  `Character` target without its `L`; a narrowed compound assignment on a box written out
  (`b = (byte) (b + i)`: `(Byte) (int)` is no cast); a constant variable left to Java's narrowing.
- *javac's other refusals* (RPS62), the seven: a pattern binding rebound in the scope of one of its
  name, where the converter nested a `&&` chain's `if-instance`s (Guards), renamed `i_1`; a loop whose
  pattern binding escapes into the statements after it (`while (!(o instanceof String s)) {}`, and
  the do-while's) printed as that loop, in a block of its own with the statements after it when a
  later one binds the name again (BindingsTest1, the block the forms do not keep); a labeled switch
  whose breaks give the method's value, `return switch (...) {...}` (ExpressionSwitchBreaks1: it lost
  the values before); a local a lambda captures declared without initializer when a `try` assigns it
  and its `catch`es rethrow (AccessControlTest; for captured locals only, which keeps the round trip's
  class files, RPS87); a declaration's TYPE_USE annotation that the converter also keeps on a
  qualified type's outer class written once (`@TypeAnno("O") public Outer<..>.Inner<..> foo2()`); the
  package-private class above (T6225935); `new C<>()` for a parameterized target whose class the index
  does not declare generic (javax.tools' `DiagnosticCollector`: the raw `new` warned under `-Werror`).
  None needed the forms' model.
- *An empty compilation unit* (RPS63): a converted file of a Java origin holding only its `in-ns` is a
  unit without forms, printed as its package line, so the read again gives the package's namespace
  its `load` (FirstChar's forms step passes). Its mode `:full` record is not in the forms: the
  converter writes `:java/file` on a unit's first form and this unit has none, so the full layout
  prints the package line alone and the text step differs (`:print-full-empty-unit`, `:pending`,
  RPS83).
- Also: the host's bridge methods are left out of its declarations (`clone()Object` beside the
  covariant one), and a class neither the index nor the host declares has no known `clone()` type
  (URICertStoreParameters' `p1.clone()` was `Object`).

**Numbers** (2,722 run tests the JDK passes; REAP5's in parentheses):

| step | took it | pass | not |
|---|---:|---:|---:|
| print (lines and full layouts) | 2,720 | 2,718 (2,718) | 2 (the dimensions) |
| javac accepts the printed Java | 2,718 | 2,686 (2,625) | 32 (93): 30 type arguments, 2 `--release` |
| the read again: forms equal | 2,686 | 2,618 (2,577) | 68 (48) |
| mode `:full`: text byte for byte | 2,720 | 2,717 (2,717) | 3 (the two arrays; FirstChar) |
| class files the original's | 2,686 | 2,149 (2,121) | 537 (504) |
| **the level** | 2,722 | **2,132** (2,104) | 590 (618) |

By class: by design 484 (`:print-classes`, 472: the tests javac now accepts whose class files differ
by the forms' known kinds); deferred, decided 105: type arguments 30 (`:print-type-arguments`: REAP5's
30 but TargetType05, now at the forms step, and RemoveMicroBenchmark, `Stream.<Collection<Integer>>of`,
moved from `:print-syntax` by `:tests`), the printed Java read to other forms 68 (`:print-forms`, 47:
the 21 javac refused before, below), `--release` 2, the dimensions 2, the read failed 2, the overload
cast 1; **pending** 1 (`:print-full-empty-unit`, RPS83). `:print-syntax`, `:print-conversions`,
`:print-javac-other` and `:print-empty-unit` are gone. `bin/reap`: Java print **2,132 / 484 / 106 (1
pending)**, 12 of 12 cells, 0 problems. Of the 62 tests: 28 pass, 21 differ at the forms step, 12 at
the classes step (by design), 1 at the text step (FirstChar).

The 21 now at the forms step (`:print-forms`, RPS64's kinds): the casts of the conversions where the
converter's forms type a box otherwise than its declaration (`Byte x = 1;` is
`(let [x (Integer/valueOf 1)] ...)`: an `Integer` to the forms, so `x = (byte) x` needs `(int)` and reads
back with it; TestByteBoxing, TestShortBoxing, TestRemoveUnreachableCCP, the three
TestLoadSliceWithMultipleMemoryInputStates, TestDuplicateSimpleLoopBackedge, Big, TargetType05:
RPS85); the renamed binding (Guards, RPS86); a `long` literal's negation, a float constant's digits, a
byte's cast to byte (HotSpot's generated fuzz tests, six), an unexpanded temporary (`o_3`, Test6712835), a label's name
(ExpressionSwitchBreaks1), `when` against `when-instance` (BindingsTest1), a for-each binding's and a
switch's local's tag (IteratorMicroBenchmark, ExpressionSwitchEmbedding).

**The round trip** (`bin/repr-java roundtrip --corpus baseline,samples,jdk --text`): the baseline and
jdk corpora as their references, byte for byte at every level (baseline forms 189, ae 182, classes 143
of 183, text 183; jdk forms 874, ae 816, classes 473 of 838, text 838, anew 799); the samples 18
converted files (17 and `PrintSyntax.ae`): forms 18, ae 18, classes 12 of 15 (`PrintSyntax`'s class
files differ by a known kind, a value's control flow), text 15 of 15, anew 15; references
recorded again (`--record`) for the new sample alone. A first version counted a `catch` that rethrows
as assigning for every local, not only captured ones: jdk's classes 478 (six more files' locals
declared as written) but `CollatorProviderImpl` one less, the baseline's 145, and at the print level's classes step 9
tests more passing and 13 fewer; the rule stays the captured locals' (RPS87). `bin/repr-java check
--update` wrote the sample's expected forms (`test/repr/java/expected/java/sample/PrintSyntax.ae`, the
package's namespace file); `parse-check`, `front-check` and `attr-check --corpus samples` pass with it
(a qualified anonymous creation, `new Outer().new In() {}`, was left out of the sample: the native
attribution provider declines it, JN9c's; java-check's AnonymousInSuperCallTest and MissingCast2 hold
it); `bin/javac-vendor classes samples` compares it as the others.

**Scratch** (the worktree's `.tmp/`, for the merge): `print-full.log` (the level's last run, with the
steps' counts), `print-results-1.tsv` (the first run's `results.tsv`, before RPS87's restriction and
the two regressions' fixes), `print-np-after.tsv` (the non-passes but the classes step), `run62-after.log`
(the 62 tests alone), `roundtrip1.log` (the first round trip), `roundtrip2.log` (the recording),
`reap-entries-before.txt` (`bin/reap --entries` at the base), `gate.log`, `gate-1.log` (the gate's two runs),
`oracle-rerun.log`.

### Proposals (RPS83-RPS87)

- **RPS83 An empty unit's mode `:full` record (1, `:print-full-empty-unit`).**
  - Options: (a) the converter writes `:java/file` (the text, no starts) on the `in-ns` of a unit without
    declarations (convert.ae's `(and *full* (seq forms))`), in JC5 or after it, and the printer's full
    layout prints a unit without forms from it; (b) by design: a file without declarations has no form
    to hold its text, its package line is printed.
  - *Recommended: (a)*: mode `:full`'s promise (every file back byte for byte) then holds for it; a few
    lines on each side, the converter's in the converter's owner's hands.
- **RPS84 The converter's `Int/TYPE` and `Char/TYPE`.**
  - Options: (a) the converter writes `Integer/TYPE` and `Character/TYPE` for `int.class` and
    `char.class` in an annotation's value (convert.ae's `attr-value`, `str/capitalize` of the primitive's
    name), in JC5, the expected forms written again where they change, the printer's reading of the
    old spelling kept for forms written before; (b) as built: the printer reads them.
  - *Recommended: (a)*: the forms name classes that do not exist, which the interpreter and j2g would
    meet in an annotation's value (Primitives passes the print level only by the printer's reading).
- **RPS85 A box the forms type otherwise than its declaration (9 of `:print-forms`).**
  - Options: (a) the converter tags such a local with its declared box, or boxes its initializer to it
    (`Byte x = 1` as `^Byte x (Byte/valueOf (unchecked-byte 1))`), in JC5, so the printer needs no
    cast and the forms step passes; (b) as built: the printer's casts, the tests at the forms step,
    RPS64 deciding the kind.
  - *Recommended: (a)*: the forms are wrong about `x`'s type (an `Integer` to the interpreter), which
    is a meaning lost at the read.
- **RPS86 A pattern binding rebound in the scope of its name (Guards).**
  - Options: (a) as built: renamed (`i_1`), javac accepting, the forms step differing by the name; (b)
    the printer folds the converter's nested `if-instance`s of a `&&` chain back into the condition
    (its else branches equal), giving the source's forms; (c) the converter keeps the `&&` chain.
  - *Recommended: (a)* now, (b) with RPS64's decision on restructurings: (b) is the printer's alone but
    needs the else branches' equality, which the fuzz-like tests make large.
- **RPS87 A local declared without initializer.**
  - Options: (a) as built: definite assignment counts a rethrowing `catch` only for a local a lambda or
    class captures (where Java needs the declaration without initializer), the round trip's references
    unchanged; (b) for every local: six more jdk files' and two of the baseline's class files the
    original's, one jdk file fewer, and at the print level 9 tests more and 13 fewer; (c) the converter records whether the source
    wrote the initializer (JF3's kind, `:full` mode's text has it).
  - *Recommended: (a)*: the forms do not say which the source wrote, and (b) trades one way for the
    other; (c) with JF3.

**The checks.** The essential `bin/gate` at the branch's head (`c82dcaed`, the printer and the records):
passed, run again (3m13s, its builds cached) after a first run whose `oracle-go` step failed on the
frozen jar's build, made at once by that step and `j2g-edge` in a fresh worktree (the oracle alone then
passed, as recorded): the suite 20,566 of 20,580 as recorded, the oracle 22,688 of 22,740 (52 known),
diffcheck 12,789 of 12,801 (12 known), goi's 801 and 248, Java's essential 428 interpreted and 420
compiled, the compiled suite's subset 7,243 of 7,273 as recorded, the generated variants, j2g's edge,
`bin/reap` (12 of 12 cells, 0 problems, 1 pending). Beside it, as above: `bin/java-check --levels
read,print` (all 2,722, its report recorded with `--record`: `check-print.edn`; `check-read.edn`
unchanged), `bin/repr-java roundtrip --corpus baseline,samples,jdk --text --record`, `bin/repr-java
check --update`, `parse-check`, `front-check`, `attr-check --corpus samples`, `bin/javac-vendor
classes samples` (11 files, 40 classes, byte for byte). `bin/gate --full` was not run (the policy until
the milestone).

## As built: REAP7b (2026-10-25)

The user's decisions on REAP7 (RPS92 (b) for the milestone, RPS93 (c), RPS94 (c), RPS98 (c)), on
the branch `reap7b-programs` from main `a24605e6`. Every heavy run in the host's heavy slots, at 8
jobs, one j2g at a time.

### What was built

- **A program's Go packages compiled (RPS92 (b)).** `bin/arbace-go --build-program` lists `go/`'s
  packages (each package file's `go/package :path`) in `programs/NAME/gotable-program.edn` and makes a
  goi table of the program's own: `bin/goi table --out programs/NAME/gotable --configs linux/ARCH
  --program-list FILE --program-root DIR`, goi's list (`go/arbace/gotable.edn`) with the program's
  packages after it. The generator (`arbace.go.table`) reads a path its configuration's root does not
  hold from DIR's forms (`source-of`, the atom `user-root`), checks the program's packages with goi's
  checker as it checks std's, and lists each that checks (`report.edn`'s `:program`); one that does not
  is left out with the checker's message (`:refused-program`, printed `goi table: the program's package
  P is not listed (interpreted): ...`). The table's key (bin/goi) covers the list and DIR's `go/` files.
  j2g takes the program's table (`--gotable`), and `bin/build-go --root DIR` prints `go/`'s packages into
  the module. A package outside the module `arbace` (`mixed/caps`) is a module of its own: its path's
  first element, printed under `_modules/M/` with a `go.mod` of its own and required by `require M
  v0.0.0` and `replace M => ./_modules/M` in the main `go.mod` (`arbace.build.go`'s `program` and
  `print-module`: a package of another root outside the module was an error before; the main module's
  own packages unchanged). At run time `RT.load` asks the table first (VENDOR-NOTES.md, hand change 26):
  `(require 'go.mixed.caps)` makes the table's namespace, whose vars call the compiled Go functions,
  and the `go/` sources are neither embedded nor compiled by c2j. One runtime fix was needed: a compiled
  namespace's constant pool interns the vars it names (`RT/var`) when its loader class is initialized,
  before its `ns` form requires the package, so `go.mixed.caps/Shout` existed unbound when
  `arbace.go/table-ns!` made the namespace, and its resolver, which answers only absent names, never
  bound it; `table-ns!` now makes the members whose vars are interned and unbound already (six lines of
  `arbace/go.ae`). **The fallback (RPS92 (a))**: with a refused package `go/` is embedded under `go/`
  (`--resources DIR/go=go`) and its sources are c2j's units, as REAP7 built every package; the build
  warns (`arbace-go: NAME: warning: Go packages that do not check for the table, interpreted by goi:
  P`). The checker records its errors in the package's result rather than throwing them, so the
  generator reads them there (the first, with the count of the rest). Since goi's checker is the
  table's, a refused package fails the same way when goi loads it at run time: the fallback keeps a
  program building whose broken package it does not require, and moves the error from the build to
  the package's `require`. Tried on a copy of `mixed` with a second package, `mixed/bad`, whose
  `Bad` returns `"x"` as an `int` (`.tmp/fallback/`): before the fix the table listed it (the errors
  were not read) and gc refused the build (`_modules/mixed/bad/bad.ae:5: cannot use "x" (untyped string
  constant) as int value in return statement`); after it, `goi table: the program's package mixed/bad
  is not listed (interpreted): bad.go:5: cannot use "x" ...`, the build warns, embeds `go/` and
  compiles 3 sources (6 classes), and the program runs as `mixed` does, `mixed/caps compiled` (162 s).
- **Java package namespaces (RPS93 (c)).** j2g's `--java-namespaces DIR` (`arbace.j2g.embed/
  package-loaders`): every file of DIR whose first form is `(ns P)` (SPEC.md §9.2's package files) is
  embedded at its path as the no-op loader `(ns P)`, beside the program's sources (a path taken is left
  as it is); `--build-program` passes `java/`. The compile step reads each `src/` namespace's `ns` form
  and warns of a `:require` of a Java package (`aot: warning: mixed.main requires the Java package
  mixed.text (a no-op loader in the program: its classes are the program's, RPS93)`). The loader is
  evaluated from its text at run time (`load mixed/text.ae 18 ms` with `ARBACE_LOAD_TIMES=1`).
- **`.clj` and `.cljc` sources (RPS94 (c)).** When `src/` holds one, `bin/repr-clojure read -q -o
  programs/NAME/src src/` translates the tree first (the other files copied), and that tree is
  compiled and embedded (removed after the build with the other intermediate trees); the check's "no
  source loaded from source" maps `x.clj`/`x.cljc` to `x.ae`.
- **The gates (RPS98 (c)).** `bin/gate`'s step `programs`, concurrent with the others under
  `J2G_LOCK`: `bin/arbace-go --build-program --check mixed` with `ARBACE_PROGRAM_BASE` the gate's cache
  (its executable and compiled namespaces); `bin/gate --full`'s `programs-full`, every sample, in the
  Go chain after `suite-aot`. `make programs-essential` runs the gate's.
- **The samples.** `mixed`: `mixed.main` requires `mixed.text` (the Java package's namespace) and
  prints `mixed/caps compiled` when `mixed/caps` is in the program's table (`(arbace.go/packages)`) and
  goi's interpreter state `arbace.go.repl`, which every interpreted package's macros load, was never
  loaded (`find-ns`), else `interpreted`: its runs expect `compiled`, so the gate proves that no goi
  interpretation of the package happens. `hello-clojure`: a third namespace, `hello.fmt`, a `.cljc` file
  (`clojure.string`, a reader conditional `#?(:clj ... :cljs ... :default ...)`), printing `== HELLO
  (clj) ==`.

- **A Go package importing Arbace's (RPS103 (b)).** The sample `callback` (`test/programs/callback`):
  `callback.main` requires the package `callback/relay`, a module of its own under `_modules/` that
  imports the package `arbace` of the main module (`[arbace "arbace"]`): `relay.Apply` calls an
  anonymous Clojure fn through `arbace.Call` and `relay.Named` resolves a var with `arbace.Var` and
  calls it (`callback.main/shout`), the result read back with `arbace.Long` and `arbace.GoStr`. The
  import resolved without a fix (Go's build list holds the main module, whose `go.mod` `require`s and
  `replace`s `callback`), the package is compiled through the program's table (`callback/relay` in
  `(arbace.go/packages)`, goi's interpreter never loaded: the runs print `callback/relay compiled`), and
  `Hooks` is set in the compiled program. Its two runs pass (`apply 42`, `HELLO, WORLD!`); c2j 1 source,
  5 classes, j2g 63 s, the build 61 s. Not in the essential gate; `bin/gate --full`'s `programs-full`
  runs it with the other samples (the whole `--check`: 10 of 10 runs pass). (The first spelling `(int x)` for a conversion was refused by the
  table, `annotation conv ... forms say a call`, and the build then stopped at the package's `require`
  by the fallback; Go forms spell it `(conv int x)`.)

### Results

| sample | c2j | j2g | build | executable | runs |
|---|---|---|---|---|---|
| `hello-clojure` (now with `hello/fmt.cljc`) | 3 sources (the `.cljc`'s `.ae` among them), 22 classes, 1 s | 77 s | 31 s | 154,435,744 B | 2 of 2 |
| `hello-java` | none | 76 s | 93 s | 154,255,520 B | 2 of 2 |
| `hello-go` | none | none | seconds | 1,536,160 B | 2 of 2 |
| `mixed` (its Go package compiled) | 1 source, 4 classes, 4 s | 123 s | 145 s | 154,280,096 B | 2 of 2; 0.24 s; `mixed/caps compiled` |

**8 of 8 runs pass** (`bin/arbace-go --build-program --check`, on the gate's executable), none of the
programs' own sources loading from source; `mixed`'s runs print `mixed/caps compiled`, and its build
warns of the Java package's `require`.

The mixed program's own table: 97 packages (goi's 96 and `mixed/caps`), 85 s for linux/amd64 on the
gate's executable (58 s alone in a slot), 101 files, cached by its key; c2j now compiles 1 source (4
classes; REAP7: 3 sources, the package's loader among them); its run takes 0.24 s against REAP7's 0.9 s
(goi no longer checks the package at load). Cold (its key changed, the print cache cold): table 85 s,
c2j 4 s, j2g 123 s, the build 145 s, 360 s in all; with the print cache warm (the gate's run 5): j2g 69
s, the build 6 s, 153 s.

**The essential gate, before and after** (`bin/gate` through the heavy slots; its own reported wall
time). Before: main's head `a24605e6` in a worktree of its own; after: the branch's head. "Cold":
the gate's cache of executables removed (`.tmp/arbace-go-gate`; two Go-hosted builds), the other
caches warm.

| essential gate | before (`a24605e6`) | after (`reap7b-programs`) |
|---|---:|---:|
| cached | 2m53s | **2m53s** (`programs` 3 s) |
| cold (the gate's cache removed; the mixed program cached: its key holds, the executables rebuilt byte for byte) | 10m01s | 10m41s (`programs` 2 s) |
| cold, the mixed program's cache removed too | — | **10m28s** (`programs` 2m33s: table 85 s, j2g 69 s, the build 6 s) |

The step costs nothing in wall time: cached it takes seconds, and cold it runs beside `go-smoke`,
`suite-go` and the rest, after the executables' build, which is most of a cold gate. The first runs in
each worktree, with every cache cold, are not comparable and not in the table (before: 26m33s, its
`go-smoke` failing on its REPL-under-rlwrap timing under load, passing in the next two runs; after:
18m41s, `java-compiled`'s j2g killed by the kernel for memory beside the other heavy slot, as in
REAP7's run, passing in the next four). The final run at the branch's head (`687051a0`, the
checker's errors fix: every key changed, the executables, diffcheck's, java-compiled's,
suite-aot-essential's and the mixed program's caches cold, beside another agent's heavy slot): **passed**,
22m51s (go-build 12m24s, diffcheck 10m13s, programs 3m52s).

### Changes

Shipped (the next batched re-seed): `arbace/go.ae` (`table-ns!`: the early-interned vars made),
`arbace/go/table.ae` (`--program-list`, `--program-root`, `:refused-program`), `arbace/build/go.ae`
(the other roots' modules under `_modules/`), `arbace/j2g/main.ae` and `arbace/j2g/embed.ae`
(`--java-namespaces`, `package-loaders`). Scripts: `bin/arbace-go` (`build_program`: repr/clojure, the
program's table, the fallback, the warning; `program_key` takes the table; `check_programs`' load
mapping), `bin/goi` (`table`'s two options and key), `bin/gate` (`programs`, `programs-full`),
`Makefile` (`programs-essential`; the `program` and `programs-check` lines). Samples:
`test/programs/mixed`, `test/programs/hello-clojure` (`src/hello/fmt.cljc`). Docs: doc/go/BUILD.md ("A
user's program"), CLAUDE.md (the `bin/arbace-go` paragraph and the gate's).

### Proposals (RPS100-RPS109)

- **RPS100 The program's table.**
  - Options: (a) as built: goi's whole list with the program's packages, one configuration per
    architecture built, per program (85 s, cached by its key: the list, the forms, DIR's `go/`); (b) a
    second table package of the program's packages alone (`arbace/gotable2`, its digest merged at
    registration), the shipped build's table reused; (c) the program's packages in the shipped table
    when the program is built from a checkout's `--build` (no extra table).
  - *Recommended: (a)*: one generator, one table and one digest per program, 85 s once per change of
    `go/`; (b) spares the 85 s but splits goi's registry and digest in two (a runtime change), worth it
    only for programs whose `go/` changes often.
- **RPS101 Packages outside the module `arbace`.**
  - Options: (a) as built: each path's first element a module under `_modules/`, `require` and
    `replace` in `go.mod`; (b) `program.edn`'s `:go-module PATH` naming the user's module, its packages
    under it (as a Go programmer's `go.mod`); (c) the packages renamed into the module (`arbace/user/...`).
  - *Recommended: (a)*: no file to write and the import paths stay the user's; (b) when a program's
    packages need a module path of their own (a dependency's `go.mod`), compatible with (a).
- **RPS102 The fallback.**
  - Options: (a) as built: a package goi's checker refuses is left to goi (`go/` embedded), the build
    warns; (b) a refused package is an error at build time (the build stops with the checker's
    message); (c) (a) with the refused packages' sources alone embedded.
  - *Recommended: (b) after the milestone, (a) until then*: the checker is goi's, so the fallback only
    moves the error from the build to the `require`; an error at build time is what a user of
    `go build` expects; (a) is what the user asked for the milestone.
- **RPS103 A program's Go package importing Arbace's.**
  - Options: (a) as built and not exercised: a package of `go/` importing the package `arbace` (Go
    forms' API, §7.3) or `arbace/goi` resolves to the main module from `_modules/`' module (Go's build
    list holds the main module), untested; (b) a sample (`mixed/caps` calling back an Arbace fn through
    `arbace.Invoke`) in `--full`'s check.
  - *Recommended: (b)*: the API is what makes the three languages one program; one more package in a
    sample, no new mechanism.
- **RPS104 The Java packages' loaders.**
  - Options: (a) as built: `(ns P)` embedded and evaluated at run time (18 ms on `mixed`'s first
    `require`); (b) compiled by c2j with the program's units (no evaluation); (c) `RT.load` answering a
    package of the program's classes itself (a runtime change).
  - *Recommended: (a)*: one form, evaluated once; (b) if a program's start time matters.
- **RPS105 The warning.**
  - Options: (a) as built: `aot: warning: NS requires the Java package P` at build time; (b) no
    warning (the no-op loader makes the `require` harmless); (c) an error unless `program.edn` allows it.
  - *Recommended: (a)*: the user decided (c) of RPS93, the warning, and it costs a read of each `ns` form.
- **RPS106 The `.clj` and `.cljc` translation.**
  - Options: (a) as built: the whole `src/` translated into `programs/NAME/src` when it holds one
    `.clj` or `.cljc`, the rest copied; (b) only the `.clj` and `.cljc` files translated, the tree
    overlaid; (c) repr/clojure's translation cached by its sources' hash, as `bin/clojure-tests` caches
    the suite's libraries.
  - *Recommended: (a)*: seconds on a program's sources, and an `.ae` in `src/` renamed by repr/clojure's
    rules too is what the suite does; (c) for large libraries.
- **RPS107 The proof that Go runs compiled.**
  - Options: (a) as built: the sample prints `compiled` when its package is in the table and
    `arbace.go.repl` was never loaded; (b) the check's own: `--check` runs each Arbace sample with a
    goi flag (an environment variable making goi print each package it interprets) and fails on any;
    (c) both.
  - *Recommended: (a)*: no runtime change; (b) needs one in goi (a re-seed) for what the sample shows.
- **RPS108 The samples in the gates.**
  - Options: (a) as built (RPS98 (c)): `mixed` in the essential gate, all four in `--full`; (b)
    `hello-clojure` in the essential gate too (repr/clojure's translation, a second j2g run when its
    key changes).
  - *Recommended: (a)*: the essential gate's cold wall did not move with one sample, and the
    translation is repr/clojure's, checked by its own steps in `--full`.
- **RPS109 The re-seed.**
  - Options: (a) the shipped changes (`arbace/go.ae`, `arbace/go/table.ae`, `arbace/build/go.ae`,
    `arbace/j2g/`) with the next batched re-seed; (b) a re-seed for them now.
  - *Recommended: (a)*: the tools run them from the checkout (a namespace whose source differs from
    the embedded copy), and a program's runtime is its base's, built from the checkout, `table-ns!`'s
    fix with it; stage 0 needs them only when it becomes a base (RPS95 (b)).

## As built: Clojure's deferred cases (2026-10-27)

Branch `v2-clojure-deferred`, from main `b60d3075`, for `arbace-reaps-3-crops-v2`: the four Clojure cases
the milestone's agenda lists as deferred, RPS41 (b) as decided (2026-10-25), and RPS42, RPS53 and RPS54
in their (b) options, which each proposal's recommendation held for after the milestone ("(b) with the
eval level's after the milestone"; RPS54's (a) was the milestone's, its (b) the way past it). These are
runtime changes, listed below: they reach stage 0 with the v2 re-seed.

### What was built

- **RPS41 (b), `:fn-fields`.** A compiled fn's class (`Compiler$AOT/fnClass`, one `Class` per code,
  made at run time) now reflects the code object's closed-over fields. `fn-wrap` (c2j) binds the code
  object before the class is looked up and passes it to `fnClass` when the code closes over something;
  `fnClass` calls the native `Compiler$Dyn/defineAOTFnFields` (`arbace/j2g/dyn.ae`, as `defineFnField`
  is), which asks jrt's `AOTFnFields` (`go/arbace/jrt/class.ae`) to read the Go struct of the code
  object with `reflect`: each field `F_x` is a `FieldInfo` named `x`, typed by its Go kind (a primitive
  class or Object), whose `Get` reads the field of the fn's code object (`F_body` of `AOTFn` or
  `AOTRestFn`). The cost is one reflection per code that closes over a value, at its first fn;
  codes that close over nothing (most top-level `defn`s) pass `nil` and do nothing. The clearing is
  c2j's own, unchanged. Clearing: 3 tests, 12 of 31 assertions passing before at the AOT level, 31 of 31
  now.
- **RPS42 (b), `:compiled-trace-lines`.** The five forms of `test-compiler-line-numbers` that gave
  another line than the JVM's, in c2j (`arbace/c2j/emit.ae`): (1) a field assignment, `set!` of an
  instance field (typed, reflected) or of a static one (final: reflection refuses it), carries the
  target's own line (`InstanceFieldExpr.emitAssign` marks its line after the value), where it carried
  the method's; (2) an unboxed field or method call returned as the fn's `^long`: the conversion
  wrapper `ret-body` makes (`.longValue (cast Number ...)`, `.booleanValue ...`, `(long ...)` for an
  `int` returned as `long`) is on the body's line (`with-line-of`), and a `do` of one form is the form
  (`emit`, `emit-unboxed`), so the frame's statement is the call's. Before: 5 of the 16 forms failing at
  the AOT level; now none. Every compiled statement of that kind has its call's line, the runtime's
  too.
- **RPS53 (b), the evaluator's lines.** The seven forms the evaluator gave the enclosing call's line:
  `CodeHostField.run` and `CodeAssign` (kinds 4 and 5) call `Evaluator/at` with the field expression's
  line after the target (and the value) are evaluated, as the JVM's emit marks it; the `invoke` kind
  sets the frame's line between its function and the cast to `IFn` (`InvokeExpr.emit` marks it there)
  through a new template directive, `(at-line line x)` in `arbace.c2j.node` (the emitter ignores it,
  the evaluator's half is `(let [at__ x] (set! (.-line f) line) at__)`), `CompilerNodes.ae`
  regenerated (`test/c2j/gen_nodes.ae`, deterministic, byte for byte under `bin/generated-check`).
- **RPS54 (b), FIPrims.** The Go build gives an interface `gen-interface` makes at run time no
  annotation data, and `ClassInfo.FromFn` (jrt's adapter) is j2g's for the world's interfaces only.
  `gen-interface` (`arbace/genclass.ae`) now, for an interface marked `^{java.lang.FunctionalInterface
  true}` with one method of at most ten parameters (what `FISupport.maybeFIMethod` accepts), expands to
  a registration of the adapter (`Compiler$FISupport/register c (fn [f] (reify C (m [_ a0 ...] (f a0
  ...))))`) followed by the class; `FISupport` keeps the registry (`maybeFIMethod` also accepts a
  registered class) and `Reflector.boxArg` adapts through it before the runtime's `adaptFn`. The adapter
  is a `reify`, so it is a compiled class at the AOT level (the interface is a compiled class there,
  where j2g's `FromFn` excludes compiled packages) and a run-time class at the eval level, with one code
  for both. Before: the two tests failed at both levels; now they pass.

### Numbers

- Clojure's suite on the test build (`test/arbace-go-results.edn`): 784 tests, 20,580 assertions,
  20,576 pass (before: 20,566), 3 fail, 1 error (the evaluator's boxed fns, 3, Q1; `java.sql.Connection`'s,
  D6); compilation 114 to 121 of 124 assertions, java-interop 299 to 302 of 302.
- The AOT level (`bin/clojure-tests --aot`, `test/arbace-go-aot-results.edn`): 785 tests, 20,580
  assertions, 20,576 pass, 3 fail, 1 error (before: 20,549, 28 fail, 3 errors); the two levels now
  disagree on one test only, `seq-and-transducer` (speed, skipped at the eval level). The AOT essential
  subset (`--aot --essential`): 15 namespaces, 7,270 of 7,273 assertions, the three being Q1's.
- `bin/reap`: Clojure eval 21,052 pass / 80 by design / 2 deferred (was 5 deferred: the 3 tests),
  Clojure AOT 809 / 28 / 1 (was 6 deferred), 12 of 12 cells checked, 0 problems. The classes
  `:trace-lines`, `:fiprims` (eval) and `:fiprims`, `:compiled-trace-lines`, `:fn-fields` (AOT) are
  removed from `test/clojure/divergences.edn` and `divergences-aot.edn`; what is still deferred is
  `seq-and-transducer` (speed) and `xml-stream` (`javax.xml.stream`, out of the world).

### Shipped files changed (for the v2 re-seed)

`arbace/lang/Compiler.ae` (`Dyn.defineAOTFnFields`, `AOT.fnClass`'s `body`, `FISupport`, `CodeHostField`,
`CodeAssign`, `StaticFieldExpr.line` public), `arbace/lang/Reflector.ae` (`boxArg`), `arbace/genclass.ae`
(`gen-interface`), `arbace/lang/go/CompilerNodes.ae` (generated), `arbace/c2j/emit.ae`, `arbace/c2j/node.ae`
(the compiled runtime's code: `fn-wrap`, the lines), `arbace/j2g/dyn.ae` (the native), `go/arbace/jrt/class.ae`
(`AOTFnFields`, `aotFieldClass`). `jdk/` is not touched.

### Proposals

- **RPS130 Reflecting a compiled fn's fields.**
  - Options: (a) as built: jrt reads the code object's Go struct with `reflect` at the first fn of a code
    that closes over something; (b) c2j emits an accessor per code (a method `field(i)` and a table of
    names and types), no reflection, a larger executable; (c) the member table filled lazily at the first
    `getDeclaredFields` of a fn class (a hook in `EnsureMembers`).
  - *Recommended: (a)*: no code per fn, a reflection only where a fn closes over a value; (c) if the
    reflection at startup shows in a profile (core's closures made at load are a few hundred).
- **RPS131 A form of one `do`.**
  - Options: (a) as built: `emit` and `emit-unboxed` return the form of a `do` of one form (the line
    of the form, not of its parent), c2j's whole output smaller by the `do`s; (b) only `ret-body` unwraps
    (the wrapper keeps the `do`, its line the last form's); (c) the `do` keeps its form and takes the
    line of its last form when it has one only.
  - *Recommended: (a)*: the Java forms' `(do x)` is `x`, and the compiled runtime has the same lines
    as the test programs.
- **RPS132 The evaluator's `IFn` cast.**
  - Options: (a) as built: the line is set between the function and the cast (`at-line`), the order the
    JVM keeps (the cast before the arguments); (b) the cast after the arguments, one `set!` for both
    (simpler, a non-`IFn` function with arguments that throw would throw theirs first).
  - *Recommended: (a)*: the order is the JVM's, and the directive is two lines.
- **RPS133 FIPrims for the world's interfaces made at run time through jrt.**
  - Options: (a) as built: Clojure's adapter, a `reify` registered by `gen-interface`; (b) `FromFn` of
    interfaces made at run time (`Dyn.defineInterface`) set by jrt, with a Dyn class adapter, for every
    interface a program defines at run time and for `definterface` without Clojure's macros; (c) j2g's
    `FromFn` for the compiled interfaces (`compiled-pkg?` taken out of `fromfn/fis`).
  - *Recommended: (a)*: it is what Clojure's `FISupport` does (an adapter made at run time for the
    interface), nothing in j2g; (c) if `Class.isAnnotationPresent(FunctionalInterface)` should be true
    of compiled interfaces for Java forms programs too (the Java forms' annotations, JC's area).
- **RPS134 The remaining deferred cases.**
  - Options: (a) `seq-and-transducer` stays deferred (speed: 200,000 trials) and `xml-stream` (`javax.xml.stream`
    is not in the world); (b) `xml-stream` by design with the SAX cut (D6: `java.xml` stays out of the
    shipped world), the test skipped for good.
  - *Recommended: (b)* for `xml-stream`: it follows RPS56's decision (SAX by design); `seq-and-transducer`
    stays a speed matter.

## Decided (2026-10-28): RPS130-RPS134, RPS150-RPS154

The user decided the proposals of Clojure's deferred cases and of v2's small leftovers B as recommended, inside the
milestone `arbace-reaps-3-crops-v2`: RPS130 (a) (a compiled fn's fields reflected from its Go struct), RPS131 (a)
(a `do` of one form unwrapped), RPS132 (a) (the `IFn` cast before the arguments, the JVM's order), RPS133 (a)
(FIPrims through Clojure's adapter, a `reify` registered by `gen-interface`, as built), RPS134 (b) (`xml-stream` by
design with the SAX cut, after RPS56; `seq-and-transducer` stays deferred, a speed matter); RPS150 (Module's
`getPackages` and `getResourceAsStream` as j2g support forms, after JC4c merges, in v2), RPS151 (the converter
keeps a constant's widening, in JN9f: the 5 deferred `:print-forms` tests), RPS152 (`:print-shapes` and
`:print-erasure` by design), RPS153 (an enum constant with arguments and an empty body by design for now), RPS154
(no other consumer of the module table).

## As built: RPS151 (a) in JN9f (2026-10-28)

Built in repr/java's JN9f (doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN9f", JN9f.7): the converter writes a
`long` constant's widening to `float` or `double`, boxes a `long` constant into a reference other than `Long`, and
boxes a primitive conditional with a literal branch into a reference whole (SPEC.md §5.5). The five tests of
`:print-forms` pass the forms step: TargetType05 passes whole, Tester (cr6714694), TestStoreSunkToOuterLoop,
DeconstructionDesugaring and BackEnds fall to the classes step (`:print-classes`, by design); the class is removed.
Java print 2,597 / 683 / 41 to 2,598 / 687 / 36 (TypedDeconstructionPatternExc, JCS114's, now in `:print-erasure`).
What moved: `jdk/forms` 3 files, `jdk/javac/forms` 3, `test/repr/java/expected/jdk26u.sha256` 30 of 13,566, the
essential tests' forms 1, 21 jtreg tests' forms; none regressed at the levels read, interp, compiled and print.

## As built: RPS150 and JCS123 (b) (2026-10-28)

Branch `v2-rps150`, from main `3aef964c`, for `arbace-reaps-3-crops-v2`: RPS150 (b) (decided "Decided (2026-10-28): RPS130-RPS134,
RPS150-RPS154") and JCS123 (b) (doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Decided (2026-10-28): JCS120-JCS123").

- *RPS150 (b), Module's support forms.* `out/support-forms` (arbace/j2g/out.ae) writes, beside `Class.getResourceAsStream`'s and
  under the same conditions, two methods on jrt's `*Module`: `GetResourceAsStream_String__InputStream` (when `ByteArrayInputStream`
  is translated: the name from the module's root, one leading `/` dropped, over `ResourceOrPath` as the embedded resources and
  `ARBACE_PATH`, a `ByteArrayInputStream`; nil when absent) and `GetPackages__Set` (when `HashSet` is translated: a `HashSet` of
  the packages of the registered classes whose `GetModule` is the module, and for a named module the packages of
  module_table.ae; the unnamed package is not listed). `main.ae`: the scan registers both under `:methods "Module"`, and
  `HashSet`'s `<init>` and `add` are roots when `HashSet` has Java forms. No manifest entry: `Class.getResourceAsStream` has none
  either (an edge member jrt leaves undefined, j2g's support method), so the pattern is Class's exactly. Checked by a program
  (`.tmp/rps150/prog`, `--build-program`, run: `.tmp/rps150/prog-run.out`): `String.class.getModule().getPackages()` holds
  `java.lang` and `java.util` and not `hello`, the unnamed module's holds `hello` and not `java.lang`, a missing resource
  (with or without `/`) is null; the print caches' `j2g_support.go` of the java-check runs compiled with it. No test of the
  corpora calls either method (the sources searched), so no recorded result moves from this part.
- *JCS123 (b), (i) getMethods' order.* `member-table-form` (out.ae) sorted a class's methods by name first; for an own interface
  of a `--program` (`own` and `iface`) it now keeps declaration order, the order the JVM gives a class it loads in this
  position (the edge's `:method-order` covers only archived JDK classes, whose order comes from the JVM and stays): t04530
  (NonPublicStaticInitializer) passes compiled.
- *JCS123 (b), (ii) the enum.* The cause was not the modifiers: the converter writes `V() {}` as `(V [])` (a constant with
  arguments or a body is a list, a plain one a symbol), and `arbace.classes.parse` read a list without body forms as having no
  body, so no `T8034044$En$1` existed and `En.V.getClass()` was `En`, which is static. `parse.ae` now reads `(V [])` with no
  arguments and no pinned parameter tags as a constant with an empty body (a constant with arguments and no body is still
  `(V [1])`, the shape of `V(1) {}` too: the forms cannot tell them apart, and the pinned empty-argument case with an empty
  body stays without one). The anonymous class takes javac's InnerClasses flags (final, enum, not static): t05967 passes
  compiled, interpreted as before. This is the Java forms' analysis, the executable's own: it moves the runtime of the re-seed,
  and is not exercised by the host that runs j2g from the seed (the gate's build carries it). Not run: the whole compiled
  level, so a test with an empty constant body beside others is checked only by the gate's subsets.
- *The classes.* `:j2g-reflection` shrinks to t04863 (IllegalAccessInInvoke) and becomes `:design`: the Go build has no
  run-time access checks, caller-sensitive checks left out by JCS123 (b).
- *Numbers (`bin/reap`, before to after).* Java AOT 1,910 / 180 / 1,230 to 1,912 / 180 / 1,230 (t04530 and t05967 pass;
  `levels-known.edn` loses both lines); read 7,740 / 3 / 93, eval 1,804 / 329 / 1,189 and print 2,597 / 683 / 41 unchanged
  (the interpreted level already passed both); 12 of 12 cells, 0 problems. Records: `test/java/check-compiled.edn` (two
  lines), `test/java/levels-known.edn`, `test/java/divergences.edn`.

Shipped files changed (the re-seed): `arbace/j2g/out.ae`, `arbace/j2g/main.ae` (j2g's support forms and scan: they change the
`j2g_support.go` of every program with `ByteArrayInputStream` or `HashSet` translated) and `arbace/classes/parse.ae` (the
Java forms' analysis in the executable). No file of `go/`, `overlay/` or `jdk/`.

Scratch (`.tmp/rps150/` of the worktree): `prog/` (the Module program) with `prog-build.log` and `prog-run.out`, `c4.log` to
`c6.log` and `rec.log` (the java-check runs), `reap-after.log`, `gate-build.log`, `run-all.sh`, `record.sh`.

**The checks.** The essential `bin/gate` at commit `80e7e678` passed (17 steps run, 11m27s of wall time on warm caches for its
builds, the lock waited separately): oracle 22,688 of 22,740 as recorded, diffcheck 12,795 of 12,807 as recorded, goi's 801
and 248, Java's essential 428 of 428 interpreted and 428 of 428 compiled, the AOT suite subset, the programs (3 of 3), the
generated variants, j2g's edge, `bin/reap` 12 of 12 cells with 0 problems (Java AOT 1,912 / 180 / 1,230). Log:
`.tmp/rps150/gate.log` of the worktree. The ad hoc runs used main's stale `arbace-javac` (`REPR_JAVA_STALE_OK=1`, read level
only) and the gate's own executable and compiled namespaces (`.tmp/arbace-go-gate`) for the compiled level.

**The full compiled level (before the re-seed).** `bin/java-check --levels compiled` (no `--record`, `--jobs 8`, the gate's
executable and compiled namespaces, main's `arbace-javac` with `REPR_JAVA_STALE_OK=1`; `.tmp/rps150/full.log`,
`full-results-compiled.tsv`): 3,322 tests, 1,913 pass (recorded 1,912), 968 refused, 395 fail, 23 timeout, 22 differ,
1 unread; 3,315 as recorded. Five lines differ from `check-compiled.edn`, none about an enum constant: t04602 (recorded
flaky) passes; t05565 (LockStep, recorded fail on ObjectOutputStream) passed in the full run and fails as recorded when run
alone (the shard's world held the class); t05445 (HugeToString) timed out twice on the loaded host and passes alone
(flaky by JCS71 (a)); t07649 (recorded timeout) is a differ with a long stdout, the same speed class; t08122 (Thread-4 against
Thread-2 in the message) is the same failure. A rerun of t05445, t05565, t07649 and t04602 alone (`again.log`): 0 regressions.
The parse.ae change produced no regression.

## REAP v2's divergences (2026-11-01, the tag `arbace-reaps-3-crops-v2`)

The milestone's record at the tag: read, eval, AOT and print for Clojure, Java 26 (jdk26u `baf63fbe`, the clean
run's pin) and Go 1.27.1, on the host (linux/amd64), forms only, modelled on "REAP v1's divergences". The rule is v1's:
none fails, every non-pass in a recorded class, by design or deferred and named, each citing where it was decided.
`bin/reap` judges the matrix from the checks' recorded results (`test/reap/cells.edn`, `test/reap/main.ae`); its output
at the tag is below, with v1's beside it: 12 of 12 cells checked, 0 problems, no class pending.

The tables between the markers are generated: `doc/v2-record/refresh.sh` (plain shell and awk, seconds, no builds; with its
hand-kept notes `doc/v2-record/changes.tsv`; VM report 095 hardened it: it fails rather than write on a bad input)
reads `bin/reap`'s output (`REAP_OUT=FILE` uses a saved one), the classes files it names and v1's section from the tag,
and rewrites everything between `<!-- v2-record:begin -->` and `<!-- v2-record:end -->`:

```
ARBACE_HOST_EXE=/path/to/stage0/arbace doc/v2-record/refresh.sh
```

Since 2026-11-29 (the user) `doc/v2-record/` lives only at the tag `arbace-reaps-3-crops-v2`, its section being frozen there: `git show arbace-reaps-3-crops-v2:doc/v2-record/refresh.sh` (and `changes.tsv`) gives it back.

Counts are cases, as in v1 (a case counted once per source naming it). "v1" is the count in v1's section (by design
classes were listed there by name only: `-`). "Since v1" is computed (new, removed, shrunk, grew, reclassified) and
carries, from changes.tsv, the tests that moved and the section that made the change.

**Caveat: Java's timeouts are by design by a catch-all.** Java's `speed` class (`test/java/divergences.edn`, kind
`:speed`, by design in `test/reap/cells.edn`'s kind maps) has one `:match`, `^timeout `, no `:level` and no `:tests`: it
takes every test that runs out its limit. So the 51 interpreted and 14 compiled timeouts of the records
(`test/java/check-interp.edn`, `test/java/check-compiled.edn`) count as by design in Java eval and Java AOT without being
judged one by one, and nothing tells a slow test from a hung one (the queue's report 021, `reports/021-audit-reap.md`,
finding 2: two of the draft's timeouts were not speed, t03832 DekkerTest an interpreter bug and t07649 TestOutOfMemory
the missing heap limit). Decided by the user (2026-10-31): the record keeps them so, and they are curated after the tag.
The audited timeouts are not in the 51: `audit-timeout` (harness, `:audited true`, 07194e71) comes after `speed`, takes no
case of the matrix, and holds in the clean run's judgment the interp timeouts of tests that pass compiled, which strace's
system time causes (a per-test limit for java-check is proposed after the tag).
Decided again by the user (2026-11-02, VM audit 149 F2): `speed` keeps this caveat for the next tag too; the timeouts
are curated with GTS102's lowering of the per-test limits, after the clean run. `speed`'s `:decided` cites this decision.

**After the tag (2026-11-02): Java print's class files narrowed (the user; VM audit 149 F1).** The tables below are the tag's; "REAP v3's divergences" counts this. `print-classes` (by design) took every
`differ classes:` row, 72 of them a code difference `test/java/print.ae` does not name (`code: METHOD: INSTR`), the kind
of loss RPS65's overload cast was. It now takes only a row all of whose reasons are print.ae's named kinds (a value's
control flow, an increment's place, a local's initializer, a switch's arms, the constant pool's order, the code's order
with the same instructions); the rest, those 72 and any "class files only in the original's", are the new deferred
`print-classes-unnamed`, to triage. Java print: 2,598 / 615 / 109 (was 2,598 / 687 / 37).

<!-- v2-record:begin (generated by doc/v2-record/refresh.sh from bin/reap's output of 2026-11-01; do not edit between the markers) -->

Now (`bin/reap`; pass / by design / deferred), with v1's beside it:

| | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,052 / 81 / 1 | 809 / 29 / 0 | 1,031+ / 0 / 0 |
| Java | 7,742 / 3 / 93 | 1,848 / 285 / 1,189 | 1,921 / 172 / 1,229 | 2,598 / 687 / 37 |
| Go | 12,158 / 204 / 0 | 1,618 / 219 / 0 | 1,688 / 149 / 0 | 2,584+ / 141 / 0 |

| v1 (the tag) | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,049 / 80 / 5 | 804 / 28 / 6 | 1,031+ / 0 / 0 |
| Java | 7,738 / 3 / 93 | 1,683 / 325 / 1,312 | 1,869 / 181 / 1,270 | 2,584 / 637 / 99 |
| Go | 12,158 / 204 / 0 | 1,618 / 219 / 0 | 1,685 / 149 / 3 | 2,584+ / 141 / 0 |

Its last line: `reap: 12 of 12 cells checked, 0 with no check yet; 0 problems`.

**Clojure read** (classes file `test/clojure/divergences-read.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `one-way-rules`: repr/clojure's one-way rules: a .cljc's conditionals, SecurityManager's spelling | by design | 2 | - | unchanged | doc/REPR-CLOJURE.md, "The one-way rules" |


**Clojure eval** (classes file `test/clojure/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `locales`: locale data: root and English only | by design | 42 | - | unchanged | the user, 2026-10-11; doc/go/JRT-NOTES.md, "Text and locales", TM4, TL5 |
| `out-for-good`: XML (SAX), gen-class, Java serialization, Swing/AWT, classes from jars | by design | 23 | - | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/EVAL-NOTES.md, "The suite's last fail... |
| `q1-boxed-prims`: the evaluator's fns are boxed (Q1): no primitive interfaces | by design | 5 | - | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `class-files`: class files: the Go build writes and reads none | by design | 2 | - | unchanged | doc/STANDALONE-SURVEY.md D13; doc/VENDOR-NOTES.md, hand change 23 |
| `main-since-v4`: main's divergences from the frozen reference (v4) | by design | 2 | - | unchanged | doc/STANDALONE-NOTES.md, "S4: the oracle's reference"; commit ac8b9718; the .ae rename (2026-10-11) |
| `javadoc-url`: java.javadoc's javadoc-url-test: java.sql.Connection is not in the Go build | by design | 1 | - | unchanged | doc/go/B1-PLAN.md D6; RPS55 (a): the java.sql assertion by design |
| `xml-stream`: javax.xml.stream (reflect's invoke-checks-accessibility) | by design | 1 | 1 | reclassified deferred to by design: RPS134 (b) ("Decided (2026-10-28): RPS130-RPS134, RPS150-RPS154": java.xml out of the shipped world, the SAX cut) | RPS134 (b), doc/FULL-SUPPORT-SURVEY.md, Decided (2026-10-28) |
| `identity-hash`: identity hashes (not reproducible) | by design | 1 | - | unchanged | doc/go/EVAL-NOTES.md, phase 2B (as decided for #object printing) |
| `method-invoke-message`: a message's wording: Method.invoke on a receiver of another class | by design | 1 | - | unchanged | RPS19 (a), by design |
| `security-manager`: java.lang.SecurityManager not in the world | by design | 1 | - | unchanged | doc/VENDOR-NOTES.md, hand change 11 |
| `security-providers`: security providers: SUN and SunJCE only | by design | 1 | - | unchanged | doc/go/JRT-NOTES.md, "Security", SC4 |
| `serialization`: Java serialization | by design | 1 | - | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/ORACLE.md, Exclusions |
| `seq-and-transducer`: speed: transducers' seq-and-transducer (200,000 test.check trials) | deferred | 1 | 1 | unchanged: stays deferred, a speed matter (RPS134 (b)) | RPS5 (a), doc/FULL-SUPPORT-SURVEY.md (deferred: speed); doc/go/SPEED-NOTES.md, EC7 |
| `fiprims`: FIPrims through interfaces definterface makes at run time | (deferred in v1) | 0 | 2 | removed: RPS54 (b), FIPrims through Clojure's adapter (same section) | (removed) |
| `trace-lines`: the evaluator's stack traces: lines of field accesses, assignments, IFn casts | (deferred in v1) | 0 | 1 | removed: RPS53 (b), the evaluator's lines (FULL-SUPPORT-SURVEY.md, "As built: Clojure's deferred cases") | (removed) |


**Clojure AOT** (classes file `test/clojure/divergences-aot.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `out-for-good`: XML (SAX), gen-class, Java serialization, Swing/AWT, classes from jars | by design | 23 | - | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/EVAL-NOTES.md, "The suite's last fail... |
| `interned-at-load`: compiled code interns the vars it names when its namespace's loader starts | by design | 4 | - | unchanged | RPS20 (a), by design as the JVM's AOT |
| `q1-compiled-prims`: compiled fns are primitive where the evaluator's are not (Q1) | by design | 3 | - | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `class-files`: class files: the Go build writes and reads none | by design | 2 | - | unchanged | doc/STANDALONE-SURVEY.md D13; doc/VENDOR-NOTES.md, hand change 23 |
| `q1-evaluated`: code the tests evaluate at run time: the evaluator's fns are boxed (Q1) | by design | 2 | - | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `javadoc-url`: java.javadoc's javadoc-url-test: java.sql.Connection is not in the Go build | by design | 1 | - | unchanged | doc/go/B1-PLAN.md D6; RPS55 (a): the java.sql assertion by design |
| `xml-stream`: javax.xml.stream (reflect's invoke-checks-accessibility) | by design | 1 | 1 | reclassified deferred to by design: RPS134 (b) ("Decided (2026-10-28)") | RPS134 (b), doc/FULL-SUPPORT-SURVEY.md, Decided (2026-10-28) |
| `compiled-loader-line`: Compiler/LINE in a compiled loader | by design | 1 | - | unchanged | RPS20 (a), by design |
| `identity-hash`: identity hashes (not reproducible) | by design | 1 | - | unchanged | doc/go/EVAL-NOTES.md, phase 2B (as decided for #object printing) |
| `shared-symbols`: symbols shared in a compiled class's constant pool | by design | 1 | - | unchanged | doc/FUTAMURA-SURVEY.md, F3.3 (a) (the user, 2026-10-17) |
| `fiprims`: FIPrims through interfaces definterface makes at run time | (deferred in v1) | 0 | 2 | removed: RPS54 (b) ("As built: Clojure's deferred cases") | (removed) |
| `fn-fields`: a compiled fn's closed-over values are its code object's fields, not its class's | (deferred in v1) | 0 | 2 | removed: RPS41 (b), a compiled fn's fields reflected (same section) | (removed) |
| `compiled-trace-lines`: compiled frames' lines: an unboxed field access or method call, field assignm... | (deferred in v1) | 0 | 1 | removed: RPS42 (b), the compiled frames' lines (same section) | (removed) |


**Clojure print** (classes file `test/clojure/divergences-print.edn`)

No class: nothing to record at this cell.


**Java read** (classes file `test/java/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | by design | 3 | - | unchanged | J2G-SPEC §12 |
| `diag-release`: javac on Arbace: --release N, any N (no ct.sym in its platform) | deferred | 44 | 44 | unchanged | JCS50 (a), with (b) first: deferred, --release 26 as -source/-target 26, then the pinned ct.sym served as J... |
| `diag-processors`: javac on Arbace: annotation processors from class files ("Could not instantia... | deferred | 25 | 25 | unchanged | JCS51 (a): deferred, processors given as sources defined by the interpreter and handed to javac as instances |
| `diag-doclint`: javac on Arbace: -Xdoclint (compiler.warn.doclint.not.available) | deferred | 8 | 8 | unchanged | JCS52 (a): deferred, jdk.javadoc's doclint added to javac's world |
| `diag-file-manager`: javac on Arbace's file manager (jdk.internal.jrt.javac.FileManager, not javac... | deferred | 8 | 8 | unchanged | JCS53 (a): deferred, Arbace's Main calling javac's Main.compile with Arbace's file manager, file objects as... |
| `diag-command-line`: javac on Arbace's command line (jdk.internal.jrt.javac.Main, javac's API unde... | deferred | 4 | 4 | unchanged | JCS53 (a): deferred |
| `read-platform`: javac on Arbace: options its platform lacks (--release N without ct.sym, the ... | deferred | 3 | 3 | unchanged | survey §5.5, JC3 |
| `diag-closed-world`: javac on Arbace: a JDK class outside javac's closed world reached (java.lang.... | deferred | 1 | 1 | unchanged | As built: JC3 (deferred, JCS9 (b): JC6 ranks the world's classes) |


**Java eval** (classes file `test/java/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `serialization`: serialization (ObjectInputStream, ObjectOutputStream, Externalizable) | by design | 168 | - | unchanged | J2G-SPEC §12 (2026-10-10) |
| `speed`: speed: beyond the check's limit (20 s an action, the definition included) | by design | 51 | - | unchanged class (by design in v1, named only): 86 timeouts in v1's record, 91 at the draft, 51 at 1f0cd7b1: of the draft's 91, 38 pass under GT6's CPU-time limits (GTS16 (a)), t03832 fails (`interp-volatile`), t07649 differs (`memory-limit`); taken by the catch-all `^timeout `, not judged one by one (curated after the tag) | survey §6.1, JCS10 (a) |
| `xml`: XML (javax.xml, the XML signature API, Properties in XML) | by design | 22 | - | unchanged | J2G-SPEC §12 (2026-10-10) |
| `classfile`: java.lang.classfile, java.lang.constant | by design | 14 | - | unchanged | JCS9 (b), JC6; JCS95 (a): by design |
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | by design | 13 | - | unchanged | J2G-SPEC §12 |
| `foreign`: the foreign function and memory API (java.lang.foreign: Arena, MemorySegment;... | by design | 8 | - | unchanged | JCS95 (a): by design, FFM |
| `jdi`: the debugger interface (com.sun.jdi) | by design | 4 | - | unchanged | JCS97 (a): by design, no JVM to debug |
| `smartcardio`: javax.smartcardio (PC/SC smart card readers) | by design | 2 | - | unchanged | JCS97 (a): by design, no card reader in the sandbox |
| `desktop`: AWT, Swing (java.desktop) | by design | 1 | - | unchanged | J2G-SPEC §12 |
| `j2g-reflection`: reflection's access checks (Method.invoke, Field.get: the caller's class from... | by design | 1 | - | new at this level: t04863 (IllegalAccessInInvoke, "Reflection access checks are disabled"), `reflection` in v1; by design since JCS123 (b), and this class's since 16f44307 put it before `reflection` (the user's choice (b)) | JCS98 (a), JCS117 (a) built in JC4c; JCS123 (b): the two j2g ones built, the access checks left out by design |
| `zip`: the jrt: URL (the run-time image's file system; zip, jar and the jar: URL are... | by design | 1 | - | unchanged | JCS106 (a): by design, no run-time image |
| `flaky-timeout`: flaky-timeout | (by design in v1) | 0 | - | unchanged class (by design in v1, named only): 8 tests in v1's record, 5 at the draft (6ad08d82), none at 1f0cd7b1 (v1's 8 pass): the set rotates; noise by nature (JCS71 (a)) | (removed) |
| `security`: security (KeyStore, certificates, providers, permissions, key generators) | deferred | 361 | 361 | unchanged | JCS9 (b), JC6; JCS90 (b): deferred |
| `net`: networking (datagrams, multicast, NIO channels and selectors, URL protocols, ... | deferred | 233 | 232 | grew by 1: t05016 (Socks/SocksV4Test) load-failed in v1 at Thread (not extendable); since JC4b it loads further and stops at java.net.Authenticator, this class's member | JCS9 (b), JC6; JCS91 (b): deferred |
| `nio`: NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTim... | deferred | 93 | 93 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `reflection`: annotations and reflection's types and metadata (getAnnotation, getTypeParame... | deferred | 80 | 81 | shrunk by 1: t04863 (IllegalAccessInInvoke, the access checks) left for `j2g-reflection`, which 16f44307 put before this class (the v2 record's finding, the user's choice (b)) | JCS9 (b), JC6; JCS94 (b): deferred, its own amendment (it reverses J2G-SPEC's R16) |
| `management`: java.lang.management, JMX | deferred | 65 | 65 | unchanged | JCS9 (b), JC6; JCS95: java.lang.management's MXBeans deferred (b), JMX by design (a) |
| `tls`: TLS (javax.net.ssl, javax.net socket factories, HTTPS) | deferred | 58 | 58 | unchanged | JCS90 (b): deferred, providers into the closure first, then TLS over Go's crypto/tls |
| `invoke`: java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionExce... | deferred | 41 | 41 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `javac-api`: javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's ... | deferred | 39 | 39 | unchanged | JCS9 (b), JC6; JCS95: deferred (not run on arbace-javac before the milestone) |
| `logging`: java.util.logging, System.Logger | deferred | 28 | 28 | unchanged | JCS9 (b), JC6; JCS95: deferred (not built before the milestone) |
| `threads`: threads and concurrency's members jrt lacks (thread groups, platform threads,... | deferred | 26 | 25 | grew by 1: t05602 (Properties/StoreDeadlock) and t08237 (SeedGenerator/Priority_Inversion), load-failed in v1 (Thread not extendable), run since JC4b and differ on this class's members; t05676 (BlockingQueue/MissedPoll, Phaser.onAdvance) passes since JC4b | JCS9 (b), JC6; JCS96 (b): deferred |
| `charsets-locales`: charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's alia... | deferred | 20 | 20 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `interp-protected`: a protected member of a world class that is not an extendable class's instanc... | deferred | 19 | 41 | shrunk by 22 (41 to 19): JC4b B, then JC4c JCS112 (protected statics); the rest JCS120 or by design | survey §6.1, JC4; JCS98 (a) built in JC4b, JCS112 (a) in JC4c (the protected static methods in the member ... |
| `references`: references, finalization, collection (PhantomReference, Cleaner, runFinalizat... | deferred | 16 | 16 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `jrt-dates`: jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behav... | deferred | 13 | 10 | grew by 3: t05451, t05462, t05468 (GregorianCalendar, Calendar, TimeZone), load-failed in v1 (protected members, TimeZone not extendable), run since JC4b and fail on the class's members, not a re-recording | JCS96 (b): deferred |
| `scripting`: javax.script (ScriptEngineManager, ScriptEngine, Invocable) | deferred | 12 | 12 | unchanged | JCS97 (b): deferred |
| `util-classes`: java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, Propert... | deferred | 10 | 10 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `repl-sibling`: the REPL's model: a class of the do used before it is defined, a test's class... | deferred | 9 | 9 | unchanged | survey §6.1, JCS8 (b), JC4 |
| `stack`: StackWalker, stack traces and their line numbers | deferred | 9 | 9 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `naming`: JNDI (javax.naming: InitialContext, LdapName, Rdn, directory attributes) | deferred | 8 | 8 | unchanged | JCS91 (b): deferred, JNDI 1-2 days |
| `system-properties`: the JVM's identifying system properties (java.version, java.vm.specification.... | deferred | 7 | 6 | grew by 1: a test load-failed in v1 (Thread not extendable) runs since JC4b and fails on this class's member, not a re-recording | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `random`: java.util.random (RandomGeneratorFactory and the algorithms by name) | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jrt-strings`: jrt's StringBuffer: its capacity, its synchronized methods and an append's bo... | deferred | 4 | 3 | grew by 1: a test load-failed in v1 (Thread not extendable) runs since JC4b and fails on this class's member, not a re-recording | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `sql`: JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time) | deferred | 4 | 4 | unchanged | JCS97 (b): deferred |
| `identity`: stdout prints identity hash codes or traces (Object.toString, a stack trace t... | deferred | 3 | 3 | unchanged | As built: JC1 |
| `jvm-tools`: a JDK tool the test runs or its jtreg actions ran: the java launcher (java.ho... | deferred | 3 | 3 | unchanged | JCS103 (a): the JDK's own tools a test runs, a harness class |
| `text-data`: java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of oth... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `interp-clone`: the interpreter: clone() of an interpreted Cloneable class | deferred | 2 | - | new at this level: the class is in v1's file with no case (the level had the two tests as load-failed: AbstractMap and LinkedList not extendable); recorded since JC4b: t05425 (Object.clone's super call) and t05562 (CloneNotSupportedException: t05562.Clone$LinkedList2), both match the class's reasons | survey §6.2, JC4 |
| `jrt-streams`: jrt's own streams otherwise than the JDK's: a closed DataInputStream over a F... | deferred | 2 | 1 | grew by 1: t04243 (DataOutputStream/CounterOverflow), load-failed in v1 (`interp-protected`: the protected field written), runs since JC4b and differs on this class's member, not a re-recording | JCS101: jrt flushing its streams at exit by design (a); the other behaviours deferred with JCS96 (b) |
| `thread-order`: the order of two threads' output lines: a thread started and the starting thr... | deferred | 2 | - | new at the interp level: t04319 (PipedInputStream/Constructors) and t04327 (PipedReader/Constructors), load-failed in v1 (Thread not extendable), run since JC4b; t04319 differs by the same line order as compiled, t04327 passed on its second run in 1f0cd7b1's (flaky, the known pair); the class has no :level now (JC4b) | JCS104 (b): the two threads' output order recorded status-only |
| `url-headers`: URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap h... | deferred | 2 | 2 | unchanged | JCS105 (b): deferred with JCS96 |
| `interp-world-limits`: the interpreter's known limits: a run-time class extending java.io.StringRead... | deferred | 2 | 2 | unchanged | RPS21 (a), deferred, decided with JC6's ranking |
| `clock`: stdout names the run's clock (a file's last-modified time made by the run) | deferred | 1 | 1 | unchanged | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `environment`: the run's environment: temporary directory, canonical paths | deferred | 1 | - | new: t04272 (File/UserDirChangedTest) passed in v1 and at the draft (6ad08d82) and differs at both levels in 1f0cd7b1's (a canonical path); the class (As built: JC1, JC2) is :unstable and names it in :tests | As built: JC1, JC2 |
| `identity-sum`: stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCo... | deferred | 1 | 1 | unchanged | As built: JC1 (:identity, JCS17 (b): hash codes after an @ masked); the sums cannot be masked; JCS99 (a), (c) |
| `interp-extends`: a superclass the Java forms cannot extend yet: a class of the world not liste... | deferred | 1 | 105 | shrunk: JC4b A, then JC4c JCS111 (jrt's leaves extendable); the rest is JCS120 (b), after the tag | survey §6.1, JC4/JC6; JCS98 (a) built in JC4b, JCS111 (a) in JC4c |
| `interp-jls`: the interpreter: the JLS corpus's finding: finally's return swallowing an exc... | deferred | 1 | 1 | unchanged | As built: JC1, JC4, JC5 |
| `interp-synchronized`: two threads' interleaving in synchronized methods printed (Test8267042: read(... | deferred | 1 | 1 | reclassified to the harness (the interleaving of two threads): JC4b G ("As built: JC4b") | JCS98 (a): built in JC4b; the interleaving is JCS71 (a)'s kind |
| `interp-volatile`: the interpreter's volatile fields: no sequential consistency between threads ... | deferred | 1 | - | new: t03832 (compiler/membars/DekkerTest), load-failed in v1 (Thread not extendable), timed out at the draft (`speed`), fails in 1f0cd7b1's run: the interpreter's volatile fields are not sequentially consistent (JCS127 (a), deferred, the fix after the tag) | JCS127 (a): deferred, a class now, the fix after the tag arbace-reaps-3-crops-v2 |
| `jrt-io`: jrt's FileInputStream.skip of a negative count | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jrt-math`: jrt's Math.pow at large exponents | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `memory-limit`: no heap limit: a test waiting for OutOfMemoryError (the JDK's -Xmx2g) allocat... | deferred | 1 | - | new at this level: t07649 (CheckUnhandledOops/TestOutOfMemory) timed out in v1 and at the draft (`speed`) and differs in 1f0cd7b1's run (17,825,792 bytes of output against the JDK's 6,949), the class's own case (JCS99 (a)) | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |
| `class-init`: class initialization of interfaces (JLS 12.4.1: an interface with default met... | (deferred in v1) | 0 | 3 | removed: JC4b C, the superinterfaces' initialization ("As built: JC4b") | (removed) |
| `lambda-bridges`: a lambda's bridges in reflection (getDeclaredMethods lists one m) | (deferred in v1) | 0 | 2 | removed: JC4c JCS116 (a) ("As built: JC4c") | (removed) |
| `boxed-foreach`: for-each over an Iterable<Float> into a float with an int's arithmetic (Boxed... | (deferred in v1) | 0 | 1 | removed: JN9f, JCS115 (a), a primitive for-each binding over another primitive's box ("As built: JCS114 (a), JCS115 (a) in JN9f") | (removed) |
| `bridge-order`: a generic method's bridges with reordered bounds (ReorderedBoundsTest) | (deferred in v1) | 0 | 1 | removed: JC4b ("As built: JC4b") | (removed) |
| `interp-default-method`: the interpreter: a default method inherited through a superclass and an inter... | (deferred in v1) | 0 | 1 | removed: JC4b F, the most specific default (JAVA-CONFORMANCE-SURVEY.md, "As built: JC4b") | (removed) |
| `interp-thread-local`: the interpreter: ThreadLocal.initialValue overridden by an interpreted subcla... | (deferred in v1) | 0 | 1 | removed: JC4b A, the superclasses of the world ("As built: JC4b") | (removed) |
| `local-class-names`: two local classes of one name in one method, one inside an anonymous class (N... | (deferred in v1) | 0 | 1 | removed: JC4b H ("As built: JC4b") | (removed) |
| `record-pattern-null`: a record pattern over a null component (DeconstructionDesugaring: MatchExcept... | (deferred in v1) | 0 | 1 | removed: JC4b ("As built: JC4b") | (removed) |


**Java AOT** (classes file `test/java/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `serialization`: serialization (ObjectInputStream, ObjectOutputStream, Externalizable) | by design | 117 | - | unchanged | J2G-SPEC §12 (2026-10-10) |
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | by design | 18 | - | unchanged | J2G-SPEC §12 |
| `speed`: speed: beyond the check's limit (20 s an action, the definition included) | by design | 14 | - | unchanged class (by design in v1, named only): 23 timeouts in v1's record and at the draft, 14 at 1f0cd7b1: 7 pass under GT6's CPU-time limits (GTS16 (a)), t07649 and t07728 went to `memory-limit`; taken by the catch-all `^timeout `, not judged one by one (curated after the tag) | survey §6.1, JCS10 (a) |
| `jforms-corpus-own`: diffcheck's exclusions: the Java forms compiler's corpus's own classes that f... | by design (beside) | 12 | - | unchanged | RPS27 (a): the corpus's own classes failing in both halves by design |
| `classfile`: java.lang.classfile, java.lang.constant | by design | 10 | - | unchanged | JCS9 (b), JC6; JCS95 (a): by design |
| `foreign`: the foreign function and memory API (java.lang.foreign: Arena, MemorySegment;... | by design | 6 | - | unchanged | JCS95 (a): by design, FFM |
| `xml`: XML (javax.xml, the XML signature API, Properties in XML) | by design | 4 | - | unchanged | J2G-SPEC §12 (2026-10-10) |
| `desktop`: AWT, Swing (java.desktop) | by design | 1 | - | unchanged | J2G-SPEC §12 |
| `j2g-reflection`: reflection's access checks (Method.invoke, Field.get: the caller's class from... | by design | 1 | 15 | shrunk by 14 (15 to 1): JC4c (JCS117 (a)) passed 10 and sent t07681, t07691 (Field.getInt) and t04863 to `reflection`; RPS150 (b) with JCS123 (b) passed the last two (t04530, t05967); since 16f44307 the class comes before `reflection` and takes t04863 again, by design (the access checks) | JCS98 (a), JCS117 (a) built in JC4c; JCS123 (b): the two j2g ones built, the access checks left out by design |
| `zip`: the jrt: URL (the run-time image's file system; zip, jar and the jar: URL are... | by design | 1 | - | unchanged | JCS106 (a): by design, no run-time image |
| `flaky-timeout`: flaky-timeout | (by design in v1) | 0 | - | removed at this level: none of the recorded run's tests timed out and passed again (v1: t05706); the set rotates (interp: 8 in v1, 5 at the draft, none at 1f0cd7b1), noise by nature (JCS71 (a)); t05445 HugeToString timed out under load in RPS161 (b)'s run and passed alone, so the class stays | (removed) |
| `j2g-unresolved`: j2g: a class whose analysis stops at a type the world does not have (Cannot c... | deferred | 305 | 305 | unchanged | JCS69 (a), then (b): the world, until JCS44 (a)'s messages name the class, then the analysis failing at the... |
| `security`: security (KeyStore, certificates, providers, permissions, key generators) | deferred | 242 | 242 | unchanged | JCS9 (b), JC6; JCS90 (b): deferred |
| `net`: networking (datagrams, multicast, NIO channels and selectors, URL protocols, ... | deferred | 156 | 156 | unchanged | JCS9 (b), JC6; JCS91 (b): deferred |
| `j2g-world`: j2g: a JDK class outside the closed world named by the test whose package the... | deferred | 95 | 95 | unchanged | JCS9 (b), JC6; JCS44 (a): after the world classes |
| `nio`: NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTim... | deferred | 88 | 88 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `reflection`: annotations and reflection's types and metadata (getAnnotation, getTypeParame... | deferred | 74 | 72 | grew by 2: t07681 and t07691 (Nestmates privateFields, privateStaticFields), `j2g-reflection` in v1 (NoSuchFieldException), find their fields since JC4c (JCS117 (a)) and stop at jrt's missing Field.getInt | JCS9 (b), JC6; JCS94 (b): deferred, its own amendment (it reverses J2G-SPEC's R16) |
| `management`: java.lang.management, JMX | deferred | 45 | 45 | unchanged | JCS9 (b), JC6; JCS95: java.lang.management's MXBeans deferred (b), JMX by design (a) |
| `invoke`: java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionExce... | deferred | 36 | 36 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `charsets-locales`: charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's alia... | deferred | 22 | 22 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `j2g-edge`: j2g: a JDK class's facts the edge does not record (generic signatures, enum c... | deferred | 22 | 30 | shrunk by 8: after jdk/edge.edn and JC4b/JC4c, 7 tests pass that v1 refused for "not in the declared edge" (t04557, t04558, t05944-t05947, t05951); t04686 now fails at ThreadGroup | survey §7.3, JCS9 (b), JC6 |
| `threads`: threads and concurrency's members jrt lacks (thread groups, platform threads,... | deferred | 21 | 21 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `javac-api`: javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's ... | deferred | 17 | 17 | unchanged | JCS9 (b), JC6; JCS95: deferred (not run on arbace-javac before the milestone) |
| `logging`: java.util.logging, System.Logger | deferred | 16 | 16 | unchanged | JCS9 (b), JC6; JCS95: deferred (not built before the milestone) |
| `jrt-dates`: jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behav... | deferred | 13 | 13 | unchanged | JCS96 (b): deferred |
| `references`: references, finalization, collection (PhantomReference, Cleaner, runFinalizat... | deferred | 9 | 9 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `interp-protected`: a protected member of a world class that is not an extendable class's instanc... | deferred | 8 | 8 | unchanged | survey §6.1, JC4; JCS98 (a) built in JC4b, JCS112 (a) in JC4c (the protected static methods in the member ... |
| `stack`: StackWalker, stack traces and their line numbers | deferred | 8 | 8 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `random`: java.util.random (RandomGeneratorFactory and the algorithms by name) | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `system-properties`: the JVM's identifying system properties (java.version, java.vm.specification.... | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `util-classes`: java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, Propert... | deferred | 4 | 4 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jforms-namespace-body`: diffcheck's exclusions: Clojure in a class body naming the namespace's vars o... | deferred (beside) | 4 | 4 | unchanged | RPS27 (a): F2.4's kin deferred to REAP3 |
| `flaky`: flaky: the result depends on the threads' timing or a Random's draw; passed w... | deferred | 3 | 1 | grew by 2: re-recording noise of unstable tests, not a move: t04819 (EnqueuePollRace, the collector's count) and t05565 (LockStep, its Random) passed in v1 and passed on their second run in 1f0cd7b1's (JCS71 (a)); both named by the class' :tests (at the draft: t04602 and t05565) | JCS71 (a) |
| `identity`: stdout prints identity hash codes or traces (Object.toString, a stack trace t... | deferred | 3 | 3 | unchanged | As built: JC1 |
| `jrt-strings`: jrt's StringBuffer: its capacity, its synchronized methods and an append's bo... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jvm-tools`: a JDK tool the test runs or its jtreg actions ran: the java launcher (java.ho... | deferred | 3 | 3 | unchanged | JCS103 (a): the JDK's own tools a test runs, a harness class |
| `text-data`: java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of oth... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `j2g-go`: j2g: Go that does not compile (a local class's captured values missing from i... | deferred | 2 | 2 | unchanged | JCS42 (b): fixed in JC5 |
| `j2g-pp-override`: j2g: a package-private method redeclared by a class of another package (Go wo... | deferred | 2 | 2 | retitled: names the renaming j2g lacks (JCS122 (b): left) | J2G-SPEC §4.4, As built: JC2; JCS118 (a): not built in JC4c, JCS122 |
| `jrt-streams`: jrt's own streams otherwise than the JDK's: a closed DataInputStream over a F... | deferred | 2 | 2 | unchanged | JCS101: jrt flushing its streams at exit by design (a); the other behaviours deferred with JCS96 (b) |
| `memory-limit`: no heap limit: a test waiting for OutOfMemoryError (the JDK's -Xmx2g) allocat... | deferred | 2 | - | new at this level: t07649 and t07728 (reflect/ReflectOutOfMemoryError) timed out in v1 and at the draft (`speed`); in 1f0cd7b1's run t07649 differs and t07728 fails, and 1f0cd7b1 names t07728 in the class (JCS99 (a)) | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `tls`: TLS (javax.net.ssl, javax.net socket factories, HTTPS) | deferred | 2 | 2 | unchanged | JCS90 (b): deferred, providers into the closure first, then TLS over Go's crypto/tls |
| `url-headers`: URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap h... | deferred | 2 | 2 | unchanged | JCS105 (b): deferred with JCS96 |
| `clock`: stdout names the run's clock (a file's last-modified time made by the run) | deferred | 1 | 1 | unchanged | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `environment`: the run's environment: temporary directory, canonical paths | deferred | 1 | - | new: t04272 (File/UserDirChangedTest) passed in v1 and at the draft (6ad08d82) and differs at both levels in 1f0cd7b1's (a canonical path); the class (As built: JC1, JC2) is :unstable and names it in :tests | As built: JC1, JC2 |
| `identity-sum`: stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCo... | deferred | 1 | 2 | shrunk by 1: t03542 differed in v1 and passes now (identity hash sums are not reproducible, so a pass is chance, not a fix) | As built: JC1 (:identity, JCS17 (b): hash codes after an @ masked); the sums cannot be masked; JCS99 (a), (c) |
| `j2g-deep-stack`: j2g: a StackOverflowError expected of unbounded recursion (LambdaTest5's a3 =... | deferred | 1 | 1 | retitled: names V1 (JCS121 (c): kept) | JCS98 (a), JCS118 (a): found in JC4c to be V1, not a limit |
| `jrt-io`: jrt's FileInputStream.skip of a negative count | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jrt-math`: jrt's Math.pow at large exponents | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |
| `sql`: JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time) | deferred | 1 | 1 | unchanged | JCS97 (b): deferred |
| `thread-order`: the order of two threads' output lines: a thread started and the starting thr... | deferred | 1 | 2 | shrunk by 1: t04327 (PipedReader/Constructors) differed in v1 and passes in the recorded run since JC4c (the order of two threads is a race: noise, not a move); t04319 still differs | JCS104 (b): the two threads' output order recorded status-only |
| `j2g-findings`: j2g's translation found wrong: an intersection's lambda cast (IntersectionOrd... | (deferred in v1) | 0 | 7 | removed: JC4c JCS114, JCS118; JCS114 and JCS115 finished in JN9f ("As built: JC4c", "As built: JN9f") | (removed) |
| `class-init`: class initialization of interfaces (JLS 12.4.1: an interface with default met... | (deferred in v1) | 0 | 3 | removed: JC4b C, the superinterfaces' initialization ("As built: JC4b") | (removed) |
| `j2g-outer-super`: j2g: Outer.super.m() (javac's access$N01 with an invokespecial) | (deferred in v1) | 0 | 3 | removed: JC4b D, Outer.super.m() in j2g ("As built: JC4b") | (removed) |
| `j2g-pattern-label`: j2g: a constant label in a pattern switch (case E.A on another type, Java 21) | (deferred in v1) | 0 | 2 | removed: JC4b E, constant labels over a box ("As built: JC4b") | (removed) |
| `lambda-bridges`: a lambda's bridges in reflection (getDeclaredMethods lists one m) | (deferred in v1) | 0 | 2 | removed: JC4c JCS116 (a) ("As built: JC4c") | (removed) |
| `boxed-foreach`: for-each over an Iterable<Float> into a float with an int's arithmetic (Boxed... | (deferred in v1) | 0 | 1 | removed: JN9f, JCS115 (a), a primitive for-each binding over another primitive's box ("As built: JCS114 (a), JCS115 (a) in JN9f") | (removed) |
| `bridge-order`: a generic method's bridges with reordered bounds (ReorderedBoundsTest) | (deferred in v1) | 0 | 1 | removed: JC4b ("As built: JC4b") | (removed) |
| `j2g-capture-names`: j2g: the outer instance two levels out in a constructor's prologue (MultiLeve... | (deferred in v1) | 0 | 1 | removed: JC4c JCS113 (a), the capture chain (JAVA-CONFORMANCE-SURVEY.md, "As built: JC4c") | (removed) |
| `j2g-coercion`: j2g: a lambda's return of an Object to an int (SamConversion's test3) | (deferred in v1) | 0 | 1 | removed: JC4c JCS118 ("As built: JC4c") | (removed) |
| `local-class-names`: two local classes of one name in one method, one inside an anonymous class (N... | (deferred in v1) | 0 | 1 | removed: JC4b H ("As built: JC4b") | (removed) |
| `record-pattern-null`: a record pattern over a null component (DeconstructionDesugaring: MatchExcept... | (deferred in v1) | 0 | 1 | removed: JC4b ("As built: JC4b") | (removed) |


**Java print** (classes file `test/java/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `print-classes`: print: the printed Java's class files differ from the original's by what the ... | by design | 652 | - | grew by 15: 17 tests fall from the forms step to the classes step (13 with RPS64, 4 with RPS151 (a)), t08323 (jls/BackEnds.java, JC4b) is new; t06357 and t06376 went to `print-erasure`, t03447 to `print-shapes` (GT7's fix round) | RPS9 (a): print's class files against the original's under bin/repr-java roundtrip's classes |
| `print-shapes`: print: the printed Java is read to another shape of the same Java (a when for... | by design | 18 | - | new, by design: RPS64's 17 (RPS152 (a), "Decided (2026-10-28)") and t03447 (TestFloatVect) from `print-classes` (GTS70-GTS78 decided, 2026-10-30; GT7's fix round, 4836664f) | RPS64 (a): restructurings by design, the temporaries' names with them |
| `print-erasure`: print: the printed Java is read to forms with the casts and tags of Java's ty... | by design | 17 | - | new, by design: RPS64's 16, with JCS114's TypedDeconstructionPatternExc (RPS152 (a); "As built: v2 small leftovers B", "As built: JCS114 (a), JCS115 (a) in JN9f") | RPS9 (a), RPS64 (a): type arguments are not in the forms until JFS75 (b)'s model carries them |
| `print-type-arguments`: print: javac rejects the printed Java for want of Java's type arguments in co... | deferred | 33 | 32 | grew by 1: t08324 test/java/jls/BackEnds2.java, added by JC4c (8723bb60) and first in the print level's record with GT7's fix round (4836664f): javac rejects the printed method reference, the class's own case | RPS9 (a): deferred until JFS75 (b)'s model carries type arguments |
| `print-release`: print: javac on Arbace refuses --release N (no ct.sym in its platform), as fo... | deferred | 2 | 2 | unchanged | JCS50 (a) |
| `print-overload-cast`: print: the forms lose a cast that chooses an overload (v((Object) "s") read a... | deferred | 1 | - | unchanged class; in v1's counts its test sat under the first matching class, print-forms (a test in two classes counts once) | RPS65 (a): deferred to JC5, the converter keeping a cast that changes javac's overload choice |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |
| `print-forms`: print: the printed Java read again gives other forms (a literal's sign, width... | (deferred in v1) | 0 | 64 | removed: RPS64 (the 47 by kind, FULL-SUPPORT-SURVEY.md "As built: v2 small leftovers B") and RPS151 (a) (the last 5, "As built: RPS151 (a) in JN9f") | (removed) |


**Go read** (classes file `test/repr/go/divergences-read.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `parser-rejects`: files go/parser rejects | by design | 73 | - | unchanged | doc/go/GO-PARSER-SURVEY.md, GPS9, "As built: GP6" |
| `goos-other-boards`: TamaGo's goos packages for other boards and architectures | by design | 67 | - | unchanged | doc/go/GO-PARSER-SURVEY.md, "As built: GP3", GPS17 |
| `invalid-programs`: invalid programs the converter cannot convert (raw forms only) | by design | 64 | - | unchanged | GC47 (a); doc/go/GO-PARSER-SURVEY.md, GPS9, "As built: GP3" |


**Go eval** (classes file `test/goi/divergences.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `gc-flags`: gc's optimizer diagnostics and flags | by design | 111 | - | unchanged | §1.1, GC46 |
| `frames`: runtime.Caller, runtime.Callers, FuncForPC and traces naming goi's frames | by design | 21 | - | unchanged | §1.1, §10.6 |
| `memory`: finalizer timing, escape analysis, memory statistics, heap profiles | by design | 17 | - | unchanged | §1.1 |
| `gc-phases`: errors of gc's phases after type checking | by design | 13 | - | unchanged | GC46, GPS41 (c) |
| `foreign-code`: assembly, cgo, go:linkname | by design | 9 | - | unchanged | §1.1 |
| `spellings`: message spellings, columns and lines the forms do not keep | by design | 9 | - | unchanged | GC49, SPEC.md §6.4, §10.1 |
| `gc-std`: gc compiling std or the runtime | by design | 7 | - | unchanged | §1.1, GC46 |
| `line-directives`: line directives | by design | 7 | - | unchanged | GC46 |
| `speed`: speed: programs beyond the check's 10 s | by design | 6 | - | unchanged | §11.1, GR3's criterion |
| `race`: -race | by design | 5 | - | unchanged | §1.1, GC46 |
| `no-forms`: syntax errors gc's types2 reports on syntax's tree | by design | 4 | - | unchanged | GC47, G1, GPS9, GPS43 |
| `gc-reference`: gc's own errors no longer pass the test | by design | 3 | - | unchanged | GR7b |
| `toolchain`: runs of the go command and the toolchain's root | by design | 3 | - | unchanged | §1.1, GR4 |
| `unsafe-layout`: unsafe layout and memory order gc decides | by design | 2 | - | unchanged | §1.1, §5.4 |
| `call-depth`: S23's call depth | by design | 1 | - | unchanged | S23 |
| `std-out-of-scope`: standard packages out of goi's scope | by design | 1 | - | unchanged | GR8a |


**Go AOT** (classes file `test/goi/divergences-aot.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `no-forms`: invalid programs without forms | by design | 137 | - | unchanged | GC47, G1, GPS9, GPS43 |
| `gc-reference`: gc's own errors no longer pass the test | by design | 4 | - | unchanged | GR7b |
| `positions`: positions mode :lines does not keep: expressions' line breaks, //line directives | by design | 3 | - | unchanged | RPS17 (a), SPEC.md §10.1 |
| `toolchain`: runs of the go command and the toolchain's root | by design | 3 | - | unchanged | §1.1, GR4; BUILD.md (-trimpath) |
| `go-build-complete`: go build's -complete | by design | 1 | - | unchanged | RPS31 (a), by design |
| `spellings`: the forms of invalid programs that say another program | by design | 1 | - | unchanged | GC49, SPEC.md §6.4 |
| `printer-invalid`: the printer refusing the forms of invalid programs | (deferred in v1) | 0 | 3 | removed: RPS32 (a), repr/go prints the three invalid programs as written (FULL-SUPPORT-SURVEY.md, "As built: v2 small leftovers A") | (removed) |


**Go print** (classes file `test/repr/go/divergences-print.edn`)

| class | kind | cases | v1 | since v1 | decision |
|---|---|---:|---:|---|---|
| `compile-only-dirtests`: directory tests that only compile: no run level | by design | 127 | - | unchanged | doc/go/ROUNDTRIP.md, "Directory tests"; test/repr/go/roundtrip-dirtest-known.edn |
| `tests-embed-sources`: TamaGo's tests embed their package's own sources | by design | 9 | - | unchanged | doc/go/ROUNDTRIP.md, "Known gaps"; test/repr/go/roundtrip-tests-known.edn |
| `empty-decl-group`: an empty declaration group (import ( ), a local var ()) | by design | 3 | - | unchanged | doc/go/PRINTER-NOTES.md, G2F6 (the user, 2026-10-17); doc/go/SPEC.md §10.2 |
| `unsafe`: unsafe has no export data or code | by design | 2 | - | unchanged | doc/go/ROUNDTRIP.md, "The corpus and the configuration" |

<!-- v2-record:end -->

### What changed since v1, in brief

The work since v1: the scripts' sweep (no cell: tooling), GT1-GT7 (the keyed, audited gate and its clean run,
doc/GATE-SURVEY.md: no cell), v2's small leftovers A and B, JC4b, JC4c, Clojure's deferred cases, JN9e (no cell: repr/java
reads without javac), JN9f, RPS134 (b), RPS150 (b) with JCS123 (b), RPS97 (b) and RPS161 (b) (no cell), and Java's levels
interp and compiled re-recorded with the fixed judge (1f0cd7b1, "Landed since the draft").

- **Clojure** (eval 21,049 / 80 / 5 to 21,052 / 81 / 1; AOT 804 / 28 / 6 to 809 / 29 / 0): deferred classes `trace-lines`,
  `fiprims` (eval) and `fiprims`, `compiled-trace-lines`, `fn-fields` (AOT) removed by RPS41 (b), RPS42 (b), RPS53 (b),
  RPS54 (b) ("As built: Clojure's deferred cases"); `xml-stream` from deferred to by design in both, RPS134 (b)
  ("Decided (2026-10-28): RPS130-RPS134, RPS150-RPS154"). What is deferred is `seq-and-transducer` (speed, eval).
  Read and print unchanged.
- **Java** (read 7,738 / 3 / 93 to 7,742 / 3 / 93; eval 1,683 / 325 / 1,312 to 1,848 / 285 / 1,189; AOT 1,869 / 181 /
  1,270 to 1,921 / 172 / 1,229; print 2,584 / 637 / 99 to 2,598 / 687 / 37):
  - the JLS programs JC4b and JC4c added, t08323 `BackEnds` and t08324 `BackEnds2`, pass the read and classes levels
    (read's 4 more passes);
  - JC4b ("As built: JC4b", JAVA-CONFORMANCE-SURVEY.md) removed `interp-default-method`, `interp-thread-local`,
    `class-init`, `local-class-names`, `record-pattern-null`, `bridge-order`, `j2g-outer-super`, `j2g-pattern-label`,
    shrank `interp-extends` (105 to 11; 42 more world classes extendable) and `interp-protected` (41 to 20), and moved
    `interp-synchronized` to the harness; the tests it let load either pass or fail on the world's classes (`threads`,
    `net`, `jrt-dates`, `jrt-streams`, `jrt-strings`, `system-properties`, `xml`), `interp-clone` or `thread-order`;
  - JC4c ("As built: JC4c") removed `j2g-capture-names`, `lambda-bridges`, `j2g-coercion` and `j2g-findings`, shrank
    `interp-extends` (to 1), `interp-protected` (to 19) and `j2g-reflection` (compiled, 15 to 2: 10 pass, the Nestmates
    field tests t07681 and t07691 stop at jrt's `Field.getInt` in `reflection`);
  - JN9f ("As built: JCS114 (a), JCS115 (a) in JN9f") removed `boxed-foreach` and `record-pattern-findings` (the last of
    JC4b's one-test classes; the second was added by JC4b and is in neither v1 nor v2);
  - RPS150 (b) with JCS123 (b) ("As built: RPS150 and JCS123 (b)") built the last two j2g kinds of `j2g-reflection`
    (t04530 and t05967 pass) and left the access checks out by design; 16f44307 put the class before `reflection`, so it
    holds t04863 (IllegalAccessInInvoke) at both levels, by design;
  - small leftovers B (RPS64, RPS86 (b)) and RPS151 (a) in JN9f split and emptied `print-forms` (64 deferred): `print-shapes`
    and `print-erasure` are new, by design (RPS152 (a)); print deferred 99 to 37 (t08324 in `print-type-arguments`);
  - the re-record with the fixed judge (1f0cd7b1): timeouts 86 in v1's record (91 at the draft) to 51 interpreted, 23 to 14
    compiled. GT6's CPU-time limits (GTS16 (a)) pass 38 and 7 of the draft's; t03832 DekkerTest fails in a new deferred
    class, `interp-volatile` (JCS127 (a)); t07649 and t07728 differ and fail in `memory-limit` (JCS99 (a)); t04272 differs
    in `environment` (unstable); `flaky-timeout` has no case at either level (8 and 1 in v1). The 65 timeouts left are by
    design only by `speed`'s catch-all (the caveat above);
  - JN9f's level `nread` added five classes (`nread-*`, 44 tests, deferred) beside the matrix: they are not a cell's source
    (JFS123 (b)); JFS133 (a) (36daa7ca) fixed the six `nread-differ` tests, so `check-nread.edn` now has 3,283 pass, 39
    fallbacks and 0 differ, the fallbacks being the next ports' list.
- **Go** (AOT 1,685 / 149 / 3 to 1,688 / 149 / 0): `printer-invalid` removed by RPS32 (a) ("As built: v2 small
  leftovers A"); the other cells are as at v1. Go's read, eval and print: unchanged.
- **Reclassified**: Clojure's `xml-stream` (deferred to by design, both levels); Java's `interp-synchronized` (to the
  harness, JC4b G).
- **Not a cell**: RPS102 (b) (a refused Go package is a build error), RPS95 (b), JCS76 (a), RPS80 (b) (the module table:
  `Class.getModule` in javac's tool world), JN9e, RPS97 (b) and RPS161 (b) (no recorded result changed), GT1-GT7.

### Landed since the draft

The draft stood on main `6ad08d82` (2026-10-29). Since:

- **The draft's finding resolved** (16f44307, the user's choice (b)): `j2g-reflection` comes before `reflection` in
  `test/java/divergences.edn`, so t04863 (IllegalAccessInInvoke, "Reflection access checks are disabled"), which
  `reflection`'s `:match` took first, is by design at both levels as JCS123 (b) decided: on the draft's records Java eval
  1,807 / 330 / 1,185 and Java AOT 1,915 / 181 / 1,226 (were 329 / 1,186 and 180 / 1,227).
- **GT7, the clean run** (doc/GATE-SURVEY.md, "As built: GT7 (tooling)", "As built: GT7's fix round"; the record
  `test/gate/clean-arbace-reaps-3-crops-v2.edn`): `bin/gate --full --clean --tag arbace-reaps-3-crops-v2`, every step in a
  fresh clone of the commit with empty caches, serial, audited, every part. A run that fails is followed by a rerun of the
  steps that failed or changed (`--only failed,changed`) at a commit where every other step keeps the key it passed at.
  The record's runs (the date is the run's end, UTC; the last column counts the steps whose clean pass the record keeps
  from that run):

  | run | commit | ended | seconds | selection | status | steps kept |
  |---|---|---|---:|---|---|---:|
  | 0 | `68b2bba6` | 2026-10-30 06:31 | 48,724 (812 min) | all | failed | 13 |
  | 1 | `cb01f62c` | 2026-10-30 20:07 | 38,416 (640 min) | failed,changed | failed | 22 |
  | 2 | `02c384e6` | 2026-10-30 23:41 | 9,805 (163 min) | failed,repr-java-parse.samples | failed | 0 |
  | 3 | `f2f168c5` | 2026-10-31 04:38 | 10,842 (181 min) | failed,changed | failed | 7 |
  | 4 | `814483c4` | 2026-10-31 07:34 | 10,459 (174 min) | failed,changed | passed | 26 |
  | 5 | `1f0cd7b1` | 2026-11-01 00:10 | 20,819 (347 min) | failed,changed | failed | 0 |
  | 6 | `b8872a52` | 2026-11-01 11:38 | 24,831 (414 min) | failed,changed | failed | 0 |
  | 7 | `07194e71` | 2026-11-01 19:09 | 26,725 (445 min) | failed,changed | passed | 18 |

  Runs 0 to 7 (the journal's run 1, run 2, rerun 3, rerun 5, rerun 6, rerun 7, rerun 8 and rerun 9; rerun 2 stopped at its
  selection and rerun 4 died with the disk full, neither recorded): 190,621 s in all, 86 steps (1 pre, 3 always, 2 builds, 80 checks), each
  passed clean, 83 audited without a finding (the three others, `pins`, `makefile` and `seed`, are not audited), on the
  gate's executables `d24c0b71` and javac's tool `63071998`. Between run 0 and run 1, GT7's fix round (4836664f): goi's
  per-program limits under ptrace, the audit's reducer and its watchdog, hashed-only reads, the undeclared reads declared,
  `--clean --only`, and records rewritten from the clean run (the baseline's `Range.ae`, jdk's round trip's `^Long` tag,
  t03447 TestFloatVect from `print-classes` to `print-shapes`, t08324 first in the print level's record, and Java's interp
  and compiled levels: see the next item). Rerun 3 found the watchdog taking a retry's strace for its own (fixed by device,
  inode and change time); rerun 5 passed repr-java-parse's 7 parts; rerun 6 passed goi's steps with
  `fixedbugs/issue16037_run.go` under its own limit (`test/goi/timeouts.txt`). The demonstrations (GTS42), in the record's
  `:demonstrations`: nothing changed, nothing runs (74 skip); a comment line in `test/java/divergences.edn`, 4 run (70
  skip); a comment line in `arbace/j2g/out.ae`, 33 run (40 skip).
  Runs 5 and 6 are the Java steps' reruns after the judge's fix (the next items), each failing in `java-judge` on timeouts
  under the audit (the item on the audited timeouts); the steps column counts, as the record's `:run` does, the steps
  whose clean pass is from that run, so the earlier rows shrink as a rerun replaces their steps. Run 7 (rerun 9,
  `07194e71`), the rerun after the audited timeouts' rule, passed: the Java steps again under the audit, `java-judge`
  with 0 regressions at every level and 13 timeouts held (the 13 of `audit-timeout`; t03686 passed). Before the tag the
  13 ran once outside the trace and passed, each at the interp level's second chance (twice the limit, JCS47 (a)), the
  largest at 193.6 s of CPU of the 200 s (journal 2026-11-01, "before the tag, the held tests untraced").
- **The judge bug, found and fixed** (journal 2026-10-31, "bin/java-check's two judges"; ba772ee5). GT5 (903b053e,
  2026-10-28) defined `bin/java-check --judge` as a function named `judge`, after the run's own `judge` (the status and
  stdout against the JDK's); bash keeps the last definition, so every interp and compiled run that loaded passed, whatever
  it printed. The records GT7's fix round rewrote (4836664f) had no interp or compiled failure (Java eval 2,065 / 221 /
  1,036, AOT 2,353 / 30 / 939: the load failures and refusals alone), and the fix round's reading of them, that GT6's
  CPU-time limits had turned 437 compiled and 253 interp timeouts into passes, was wrong. The draft's records (6ad08d82)
  predate GT5 and are honest; the clean record's passes of `java-interp`, `java-compiled-full`, `java-check` and
  `java-compiled` (run 1) were judged by the shadowed function, hence runs 5 and 6. The function is `judge_saved` now; no other
  function of `bin/`, `tools/` or `test/` is defined twice.
- **The re-record** (1f0cd7b1): `bin/java-check --levels interp|compiled --save` on the gate's executables, then
  `--judge --record`: interp 1,848 pass, 142 fail, 51 timeout, 23 differ, 1 flaky, 1,256 load-failed, 1 unread; compiled
  1,921 pass, 393 fail, 14 timeout, 23 differ, 2 flaky, 968 refused, 1 unread. Against the draft's records: GT6's limits
  pass 38 interp and 7 compiled timeouts (that much of the fix round's reading holds); four interp tests got worse: t03832
  DekkerTest (timeout to fail), t04272 (pass to differ, `environment`, unstable), t04327 (pass to flaky, `thread-order`,
  the known pair), t07649 (timeout to differ, `memory-limit`); compiled, t07649 and t07728 left `speed` for
  `memory-limit`, and the unstable tests rotate in `flaky` (t04819 for t04602). Every interp and compiled non-pass is in a
  class; `levels-known.edn` holds 84 disagreements, none new.
- **JCS127 (a)** (doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Decided (2026-10-31): JCS127"): t03832 DekkerTest fails only
  interpreted, the interpreter's volatile fields not being sequentially consistent; a deferred class, `interp-volatile`,
  the fix after the tag.
- **t07728** ReflectOutOfMemoryError joins `memory-limit` (JCS99 (a)) beside t07649: both allocate until the check's limit
  for want of a heap ceiling.
- **The audited timeouts** (b8872a52, 07194e71; journal 2026-11-01, "GT7's rerun 7, two judgment steps" and "GT7's rerun 8,
  and the audited timeouts as a rule"). Run 5 (rerun 7, `1f0cd7b1`) failed in `java-judge`: 13 interp tests that the
  unpaced re-record passed (t03235, t03314, t03513, t03627, t03628, t03720, t03744, t03756, t03796, t03797, t03798, t03836,
  t04819) ran out the interp limit under the audit (strace's ptrace costs system time), each passing compiled; and t04327,
  the thread-order pair's, differed. The classes file gained `audit-timeout` (harness, `:level :interp`, `:unstable true`,
  the 13 named, `levels-known.edn` holding them as disagreements) and `:unstable true` on `thread-order` (b8872a52). Run 6
  (rerun 8) failed on a 14th, t03686 TestCountedLoopPhiValue; the user decided (2026-11-01) a rule, not a list (07194e71):
  `bin/java-check --save` marks a run under a tracer (`DIR/audited`), `--judge` passes `--audited`, and a class with
  `:audited true` (`audit-timeout` now, with a `:rule`) holds, in a run so marked, every timeout of its level of a test
  whose compiled result passes or is flaky, as `:unstable` holds its `:tests`: no regression, its levels disagreement
  printed as held. No recorded result changed: `bin/reap` takes the first class that fits and `speed`, whose catch-all
  `^timeout ` comes first, takes an interp timeout, so `audit-timeout` and `thread-order`'s `:unstable` are the
  judgment's (`java-judge`), not the matrix's: no case moves, and the matrix above and the numbers are as before.

## REAP v3's divergences (2026-11-07; the tag `arbace-reaps-4-crops-v1`)

The milestone's record at the tag: read, eval, AOT and print for Clojure, Java 26 (jdk26u `baf63fbe`), Go 1.27.1 and,
since C8, C (C23 against gcc 15.2's testsuites and cc's ports, doc/C23-SURVEY.md §10, §11), on the host (linux/amd64),
forms only, modelled on "REAP v2's divergences". The rule is v1's and v2's: none fails, every non-pass in a recorded
class, by design or deferred and named, each citing where it was decided. `bin/reap` judges the matrix from the checks'
recorded results (`test/reap/cells.edn`, `test/reap/main.ae`, the record `test/reap/matrix.edn`); its output at the tag
is below, with v2's beside it: 16 of 16 cells checked, 0 problems, no class pending. The round is the third (the user,
2026-11-02: the section's title numbers the rounds, not the crops).

The tables between the markers are generated: `doc/v3-record/refresh.sh` (v2's `doc/v2-record/refresh.sh` with VM
report 095's hardening and report 151's four crops: C's four cells, C AOT's two classes files, a beside source named
with a colon; plain shell and awk, seconds, no builds; it fails rather than write on a bad input) reads `bin/reap`'s
output (`REAP_OUT=FILE` uses a saved one), the classes files it names and v2's generated tables as they stood at the tag
`arbace-reaps-3-crops-v2` (`V2_TAG`), with its hand-kept notes `doc/v3-record/changes.tsv` (a cell, or `Java *` and
`C *` for every level of a crop), and rewrites everything between `<!-- v3-record:begin -->` and
`<!-- v3-record:end -->`:

```
ARBACE_HOST_EXE=/path/to/stage0/arbace doc/v3-record/refresh.sh
```

Since 2026-11-29 (the user) `doc/v3-record/` lives only at the tag `arbace-reaps-4-crops-v1`, its section being frozen there: `git show arbace-reaps-4-crops-v1:doc/v3-record/refresh.sh` (and `changes.tsv`) gives it back.

Counts are cases, as in v1 and v2 (a case counted once per source naming it; a class only beside sources name, RPS16,
is marked "(beside)", counted in its table and not in the matrix). C's read cell counts each corpus file once over the
token and tree checks and leaves the tree check's mutants out (VM review 132 F3, the user's decision of 2026-11-02,
d8f82c1c), so its classes' cases sum past the cell's non-passes; C eval's annotations (`bin/ci annotations`, 4,806
files pass, 112 not) are beside it. "v2" is the count in v2's tables at the tag; "since v2" is computed (new, removed,
shrunk, grew, reclassified) and carries, from changes.tsv, what moved and the commit or decision that moved it. C's row
is new since v2: every C class is "new".

**Caveats.**

- **Java's timeouts, judged one by one since GTS208 (a)** (the user, 2026-11-03; v2 counted them by design by a catch-all,
  `^timeout `): `speed` (by design, 20 at eval) keeps the timeouts the lowered limits judge slow, `speed-hang` (deferred,
  28) those above 600 s of CPU, no slowness by design until shown otherwise, `speed-compiled` (by design, 2) the compiled
  ones that pass at the test's own limit (1f0cd7b1).
- **The record: a clean run of the four crops over GT8's compressed corpora** (the user, 2026-11-03, superseding the
  decision of 2026-11-02 that the tag stand on a keyed `--full` alone). v2's tag stood on a clean run of every part (190,621 s
  over eight runs for three crops); C's seven full checks add about 7 to 8 hours serial (doc/C23-SURVEY.md, "As built: C's
  full checks in the gate"). GT8 (doc/GATE-SURVEY.md) compressed the corpora (deduplication, coverage subsets for C, goi and
  Java's interpreted and compiled levels, the nightly rotation) and set the tiers (the user, 2026-11-04, GTS224-GTS226:
  essential at most 15 minutes, nightly 8 hours planned, clean one night of about 10 hours, two at most). Before it: the
  re-seed of 2026-11-05 (seed `d5548e72`, `bin/seed --verify`: stage 0 = G1 = G2 = G3, `d503777b`; the essential gate on
  it) and a keyed `bin/gate --full --concurrent` from 03:14 to 08:39: 201 steps passed, 9 failed on three causes, all fixed
  before the clean run (repr/clojure's test and `java-fixtures`' provenance after GT8.4; t05445 `memory-limit`'s; C's five
  steps, the parser's nesting bound). The clean run: `bin/gate --full --clean --tag arbace-reaps-4-crops-v1` (serial, under
  the big lock held once), recorded in `test/gate/clean-arbace-reaps-4-crops-v1.edn`: `:status :passed` at `99873f98`,
  234 steps, each passed clean and every audited step's audit ok (`pins`, `makefile` and `seed` unaudited, as in v2's),
  over three runs, 77,700 s in all: the first at `59f546ad` (2026-11-05 18:51 to 2026-11-06 05:43, 39,146 s: 10 h 52 min, within one
  night shift, nominally 12 hours from 19:00 to 07:00 UTC; GTS225: about 10 hours planned, two nights at most), then two `--only` reruns on the second night at `8d0bb009` (`failed,changed`, 15,459 s) and
  `99873f98` (`failed,changed,java-read`, 23,095 s), the fixes between them the audit's declarations (the JDK's home and
  parents, the crops' trees, gate-tests' `:jdk` and canary), goi's AOT check under the trace with Go's asynchronous
  preemption off (strace 7.2 aborted on its SIGURGs), two compcert programs' budget (30 s: 9.8 s under strace) and
  `embed-11.c`'s class (above); the second rerun names `java-read`, whose forms cache the Java levels read. 58 steps
  passed in the first run, 15 in the second, 161 in the third. The rotation was not required (`GATE_CLEAN_ROTATION=0`): at
  the tag `bin/gate --rotation-status` lists nine parts incomplete (the Java compiled subsets not yet run with their new
  lists, `java-interp.jdk-run`'s failed slices of 2026-11-05, compcert's two timeouts), the next whole night's.
- **C's `speed` class** (`test/c/divergences.edn`, by design, CS107 (a), GOI-SPEC §11.1's rule) takes every interpreted
  run beyond the check's 10 s (`^fail differ status timeout`): 9 programs of C eval, judged by the catch-all as Java's
  `speed` is, not one by one.
- **repr/c's round trip has a negative control at levels 3 and 4 only** (`test/c/controls.edn`'s `:roundtrip`,
  fannkuchredux.c against fasta-8.c): a run keeps neither the forms' text nor the `:full` print, so levels 1 and 2 are
  not crossed (queue 144's design). Their control (VM task 159, `mac/159-rt-control`) is held until after the tag (the
  user, 2026-11-02).
- **C's gate keys are coarse.** Every C full step declares the whole of `test/c/`, `test/repr/c/`, `bin/lib/ci/` and C's
  tools: any change there reruns all seven (about 7 to 8 hours). Narrowed inputs (VM task 163, `mac/163-c-keys`) merge
  after the tag (the user, 2026-11-02), confirmed by `bin/gate --audit` on the listed steps.
- **`:bad-specs-print` retired** (C print, 1 file, `gcc-bitint gcc.dg/bitint-1.c`): first deferred for this tag (the user,
  2026-11-03), then CS221 (a) with CS232 (a) built in the backlog (VM task 168: conflicting specifiers printed as written);
  the file passes and the class is gone (6f6dbf17), as is C eval's `:wide` (queues 154, 164).
- **CS268 (a) decided, built after the tag** (the user, 2026-11-03): the `--record` writers guess `:pp-errors` only when
  the differing errors are the preprocessor's, and never fall back to another check's classes. Not built for the tag:
  repr/c is embedded (in `gate_key`), so a change to it reruns the whole `--full` (VM task 167). The records at the tag
  were classified by hand (doc/C23-SURVEY.md, "As built: C9.2, the re-seed window"), so no guess of the old writer
  stands in them unreviewed.

**v2's section since its tag.** "REAP v2's divergences" above was regenerated after its tag by `doc/v2-record/refresh.sh`
on later `bin/reap` outputs (be3096f8, 2439507a: C's row and the post-tag numbers) and gained two paragraphs (818ff165:
`speed` decided again; `print-classes` narrowed); the comparison here reads v2's tables from the tag, not from this
file; its generated block was restored to the tag's (the user, 2026-11-03; `doc/v2-record/refresh.sh` frozen).

<!-- v3-record:begin (generated by doc/v3-record/refresh.sh from bin/reap's output of 2026-11-07; do not edit between the markers) -->

Now (`bin/reap`; pass / by design / deferred), with v2's beside it:

| | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,053 / 81 / 1 | 809 / 30 / 0 | 1,031+ / 0 / 0 |
| Java | 7,742 / 0 / 96 | 1,847 / 254 / 1,221 | 1,920 / 160 / 1,242 | 2,598 / 615 / 109 |
| Go | 12,158 / 204 / 0 | 1,664 / 173 / 0 | 1,690 / 147 / 0 | 2,584+ / 141 / 0 |
| C | 5,201 / 231 / 51 | 2,111 / 124 / 33 | 2,120 / 115 / 33 | 4,768 / 5 / 78 |

| v2 (the tag) | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 908 / 2 / 0 | 21,052 / 81 / 1 | 809 / 29 / 0 | 1,031+ / 0 / 0 |
| Java | 7,742 / 3 / 93 | 1,848 / 285 / 1,189 | 1,921 / 172 / 1,229 | 2,598 / 687 / 37 |
| Go | 12,158 / 204 / 0 | 1,618 / 219 / 0 | 1,688 / 149 / 0 | 2,584+ / 141 / 0 |

Its last line: `reap: 16 of 16 cells checked, 0 with no check yet; 0 problems`.

**Clojure read** (classes file `test/clojure/divergences-read.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `one-way-rules`: repr/clojure's one-way rules: a .cljc's conditionals, SecurityManager's spelling | by design | 2 | 2 | unchanged | doc/REPR-CLOJURE.md, "The one-way rules" |


**Clojure eval** (classes file `test/clojure/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `locales`: locale data: root and English only | by design | 42 | 42 | unchanged | the user, 2026-10-11; doc/go/JRT-NOTES.md, "Text and locales", TM4, TL5 |
| `out-for-good`: XML (SAX), gen-class, Java serialization, Swing/AWT, classes from jars | by design | 23 | 23 | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/EVAL-NOTES.md, "The suite's last fail... |
| `q1-boxed-prims`: the evaluator's fns are boxed (Q1): no primitive interfaces | by design | 5 | 5 | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `class-files`: class files: the Go build writes and reads none | by design | 2 | 2 | unchanged | doc/STANDALONE-SURVEY.md D13; doc/VENDOR-NOTES.md, hand change 23 |
| `main-since-v4`: main's divergences from the frozen reference (v4) | by design | 2 | 2 | unchanged | doc/STANDALONE-NOTES.md, "S4: the oracle's reference"; commit ac8b9718; the .ae rename (2026-10-11) |
| `javadoc-url`: java.javadoc's javadoc-url-test: java.sql.Connection is not in the Go build | by design | 1 | 1 | unchanged | doc/go/B1-PLAN.md D6; RPS55 (a): the java.sql assertion by design |
| `xml-stream`: javax.xml.stream (reflect's invoke-checks-accessibility) | by design | 1 | 1 | unchanged | RPS134 (b), doc/FULL-SUPPORT-SURVEY.md, Decided (2026-10-28) |
| `identity-hash`: identity hashes (not reproducible) | by design | 1 | 1 | unchanged | doc/go/EVAL-NOTES.md, phase 2B (as decided for #object printing) |
| `method-invoke-message`: a message's wording: Method.invoke on a receiver of another class | by design | 1 | 1 | unchanged | RPS19 (a), by design |
| `security-manager`: java.lang.SecurityManager not in the world | by design | 1 | 1 | unchanged | doc/VENDOR-NOTES.md, hand change 11 |
| `security-providers`: security providers: SUN and SunJCE only | by design | 1 | 1 | unchanged | doc/go/JRT-NOTES.md, "Security", SC4 |
| `serialization`: Java serialization | by design | 1 | 1 | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/ORACLE.md, Exclusions |
| `seq-and-transducer`: speed: transducers' seq-and-transducer (200,000 test.check trials) | deferred | 1 | 1 | unchanged | RPS5 (a), doc/FULL-SUPPORT-SURVEY.md (deferred: speed); doc/go/SPEED-NOTES.md, EC7 |


**Clojure AOT** (classes file `test/clojure/divergences-aot.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `out-for-good`: XML (SAX), gen-class, Java serialization, Swing/AWT, classes from jars | by design | 23 | 23 | unchanged | doc/go/B1-PLAN.md D6, "Not to be done (the user, 2026-10-10)"; doc/go/EVAL-NOTES.md, "The suite's last fail... |
| `interned-at-load`: compiled code interns the vars it names when its namespace's loader starts | by design (beside) | 4 | 4 | unchanged | RPS20 (a), by design as the JVM's AOT |
| `q1-compiled-prims`: compiled fns are primitive where the evaluator's are not (Q1) | by design (beside) | 3 | 3 | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `class-files`: class files: the Go build writes and reads none | by design | 2 | 2 | unchanged | doc/STANDALONE-SURVEY.md D13; doc/VENDOR-NOTES.md, hand change 23 |
| `q1-evaluated`: code the tests evaluate at run time: the evaluator's fns are boxed (Q1) | by design | 2 | 2 | unchanged | doc/go/EVAL-PLAN.md, Q1 (a) (the user, 2026-10-09) |
| `javadoc-url`: java.javadoc's javadoc-url-test: java.sql.Connection is not in the Go build | by design | 1 | 1 | unchanged | doc/go/B1-PLAN.md D6; RPS55 (a): the java.sql assertion by design |
| `runtime-source`: a source the test writes at run time loads from source | by design | 1 | - | new, by design: clojure/bad_def_test.clj, written at run time by compilation's CLJ-1184 test, loads from source (5249c0ba, 8f3d43c6); by design, the user's decision of 2026-11-02 (062de7d1) | by design (the user, 2026-11-02) |
| `xml-stream`: javax.xml.stream (reflect's invoke-checks-accessibility) | by design | 1 | 1 | unchanged | RPS134 (b), doc/FULL-SUPPORT-SURVEY.md, Decided (2026-10-28) |
| `compiled-loader-line`: Compiler/LINE in a compiled loader | by design (beside) | 1 | 1 | unchanged | RPS20 (a), by design |
| `identity-hash`: identity hashes (not reproducible) | by design (beside) | 1 | 1 | unchanged | doc/go/EVAL-NOTES.md, phase 2B (as decided for #object printing) |
| `shared-symbols`: symbols shared in a compiled class's constant pool | by design (beside) | 1 | 1 | unchanged | doc/FUTAMURA-SURVEY.md, F3.3 (a) (the user, 2026-10-17) |


**Clojure print** (classes file `test/clojure/divergences-print.edn`)

No class: nothing to record at this cell.


**Java read** (classes file `test/java/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | (by design in v2) | 0 | 3 | removed at this level: its 3 diagnostics tests (javac on Arbace crashing on a member jrt lacks) are diag-closed-world's since bf844109 (queue 012, report 003 finding 5; merged after v2's tag, 7d9c84d6): the world's and the design's classes are the run levels' | (removed) |
| `diag-release`: javac on Arbace: --release N, any N (no ct.sym in its platform) | deferred | 44 | 44 | unchanged | JCS50 (a), with (b) first: deferred, --release 26 as -source/-target 26, then the pinned ct.sym served as J... |
| `diag-processors`: javac on Arbace: annotation processors from class files ("Could not instantia... | deferred | 25 | 25 | unchanged | JCS51 (a): deferred, processors given as sources defined by the interpreter and handed to javac as instances |
| `diag-doclint`: javac on Arbace: -Xdoclint (compiler.warn.doclint.not.available) | deferred | 8 | 8 | unchanged | JCS52 (a): deferred, jdk.javadoc's doclint added to javac's world |
| `diag-file-manager`: javac on Arbace's file manager (jdk.internal.jrt.javac.FileManager, not javac... | deferred | 8 | 8 | unchanged | JCS53 (a): deferred, Arbace's Main calling javac's Main.compile with Arbace's file manager, file objects as... |
| `diag-closed-world`: javac on Arbace: a JDK class outside javac's closed world reached (java.lang.... | deferred | 4 | 1 | grew by 3: classloading's 3 at the diagnostics level (bf844109), javac on Arbace reaching a member jrt lacks; deferred, as JCS9 (b) ranks the world's classes | As built: JC3 (deferred, JCS9 (b): JC6 ranks the world's classes) |
| `diag-command-line`: javac on Arbace's command line (jdk.internal.jrt.javac.Main, javac's API unde... | deferred | 4 | 4 | unchanged | JCS53 (a): deferred |
| `read-platform`: javac on Arbace: options its platform lacks (--release N without ct.sym, the ... | deferred | 3 | 3 | unchanged | survey §5.5, JC3; JCS50 (a): --release N deferred |


**Java eval** (classes file `test/java/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `serialization`: serialization (ObjectInputStream, ObjectOutputStream, Externalizable) | by design | 168 | 168 | unchanged | J2G-SPEC §12 (2026-10-10) |
| `xml`: XML (javax.xml, the XML signature API, Properties in XML) | by design | 22 | 22 | unchanged | J2G-SPEC §12 (2026-10-10) |
| `speed`: speed: beyond the check's limit (20 s an action, the definition included, or ... | by design | 20 | 51 | shrunk by 31: GTS208 (a) (the user, 2026-11-03) removed the catch-all; the levels re-recorded with the fixed judge (1f0cd7b1): the interpreted timeouts above 600 s of CPU are speed-hang's (deferred), the rest stay by design | survey §6.1, JCS10 (a); GTS208 (a) (the user, 2026-11-03): the catch-all :match [#"^timeout "] removed, th... |
| `classfile`: java.lang.classfile, java.lang.constant | by design | 14 | 14 | unchanged | JCS9 (b), JC6; JCS95 (a): by design |
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | by design | 13 | 13 | unchanged | J2G-SPEC §12, loading classes from jars for good (the user, 2026-10-10); JCS9 (b): J2G-SPEC §12 stands |
| `foreign`: the foreign function and memory API (java.lang.foreign: Arena, MemorySegment;... | by design | 8 | 8 | unchanged | JCS95 (a): by design, FFM |
| `jdi`: the debugger interface (com.sun.jdi) | by design | 4 | 4 | unchanged | JCS97 (a): by design, no JVM to debug |
| `smartcardio`: javax.smartcardio (PC/SC smart card readers) | by design | 2 | 2 | unchanged | JCS97 (a): by design, no card reader in the sandbox |
| `desktop`: AWT, Swing (java.desktop) | by design | 1 | 1 | unchanged | J2G-SPEC §12, Swing/AWT for good (the user, 2026-10-10); JCS9 (b): J2G-SPEC §12 stands |
| `j2g-reflection`: reflection's access checks (Method.invoke, Field.get: the caller's class from... | by design | 1 | 1 | unchanged | JCS98 (a), JCS117 (a) built in JC4c; JCS123 (b): the two j2g ones built, the access checks left out by design |
| `zip`: the jrt: URL (the run-time image's file system; zip, jar and the jar: URL are... | by design | 1 | 1 | unchanged | JCS106 (a): by design, no run-time image |
| `security`: security (KeyStore, certificates, providers, permissions, key generators) | deferred | 361 | 361 | unchanged | JCS9 (b), JC6; JCS90 (b): deferred |
| `net`: networking (datagrams, multicast, NIO channels and selectors, URL protocols, ... | deferred | 233 | 233 | unchanged | JCS9 (b), JC6; JCS91 (b): deferred |
| `nio`: NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTim... | deferred | 93 | 93 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `reflection`: annotations and reflection's types and metadata (getAnnotation, getTypeParame... | deferred | 80 | 80 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred, its own amendment (it reverses J2G-SPEC's R16) |
| `management`: java.lang.management, JMX | deferred | 65 | 65 | unchanged | JCS9 (b), JC6; JCS95: java.lang.management's MXBeans deferred (b), JMX by design (a) |
| `tls`: TLS (javax.net.ssl, javax.net socket factories, HTTPS) | deferred | 58 | 58 | unchanged | JCS90 (b): deferred, providers into the closure first, then TLS over Go's crypto/tls |
| `invoke`: java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionExce... | deferred | 41 | 41 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `javac-api`: javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's ... | deferred | 39 | 39 | unchanged | JCS9 (b), JC6; JCS95: deferred (not run on arbace-javac before the milestone) |
| `logging`: java.util.logging, System.Logger | deferred | 28 | 28 | unchanged | JCS9 (b), JC6; JCS95: deferred (not built before the milestone) |
| `speed-hang`: interpreted timeouts above 600 s of CPU: no slowness by design until shown ot... | deferred | 28 | - | new | GTS208 (a) (the user, 2026-11-03): a test above 600 s of CPU or not finishing is not by design; deferred, e... |
| `threads`: threads and concurrency's members jrt lacks (thread groups, platform threads,... | deferred | 26 | 26 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `charsets-locales`: charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's alia... | deferred | 20 | 20 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `interp-protected`: a protected member of a world class that is not an extendable class's instanc... | deferred | 19 | 19 | unchanged | survey §6.1, JC4; JCS98 (a) built in JC4b, JCS112 (a) in JC4c (the protected static methods in the member ... |
| `references`: references, finalization, collection (PhantomReference, Cleaner, runFinalizat... | deferred | 16 | 16 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `jrt-dates`: jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behav... | deferred | 13 | 13 | unchanged | JCS96 (b): deferred |
| `scripting`: javax.script (ScriptEngineManager, ScriptEngine, Invocable) | deferred | 12 | 12 | unchanged | JCS97 (b): deferred |
| `util-classes`: java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, Propert... | deferred | 10 | 10 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `repl-sibling`: the REPL's model: a class of the do used before it is defined, a test's class... | deferred | 9 | 9 | unchanged | survey §6.1, JCS8 (b), JC4 |
| `stack`: StackWalker, stack traces and their line numbers | deferred | 9 | 9 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `naming`: JNDI (javax.naming: InitialContext, LdapName, Rdn, directory attributes) | deferred | 8 | 8 | unchanged | JCS91 (b): deferred, JNDI 1-2 days |
| `system-properties`: the JVM's identifying system properties (java.version, java.vm.specification.... | deferred | 7 | 7 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `random`: java.util.random (RandomGeneratorFactory and the algorithms by name) | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `memory-limit`: no heap limit: a test waiting for OutOfMemoryError (the JDK's -Xmx2g) allocat... | deferred | 5 | 1 | grew by 3: the re-recording of 1f0cd7b1 (t07728 and the tests waiting for OutOfMemoryError that the old catch-all hid as timeouts); deferred, JCS99 (a) | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `jrt-strings`: jrt's StringBuffer: its capacity, its synchronized methods and an append's bo... | deferred | 4 | 4 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `sql`: JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time) | deferred | 4 | 4 | unchanged | JCS97 (b): deferred |
| `identity`: stdout prints identity hash codes or traces (Object.toString, a stack trace t... | deferred | 3 | 3 | unchanged | As built: JC1; JCS17 (b): stdout's digest with identity hashes masked |
| `jvm-tools`: a JDK tool the test runs or its jtreg actions ran: the java launcher (java.ho... | deferred | 3 | 3 | unchanged | JCS103 (a): the JDK's own tools a test runs, a harness class |
| `text-data`: java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of oth... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `interp-clone`: the interpreter: clone() of an interpreted Cloneable class | deferred | 2 | 2 | unchanged | survey §6.2, JC4 |
| `jrt-streams`: jrt's own streams otherwise than the JDK's: a closed DataInputStream over a F... | deferred | 2 | 2 | unchanged | JCS101: jrt flushing its streams at exit by design (a); the other behaviours deferred with JCS96 (b) |
| `thread-order`: the order of two threads' output lines: a thread started and the starting thr... | deferred | 2 | 2 | unchanged | JCS104 (b): the two threads' output order recorded status-only |
| `url-headers`: URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap h... | deferred | 2 | 2 | unchanged | JCS105 (b): deferred with JCS96 |
| `interp-world-limits`: the interpreter's known limits: a run-time class extending java.io.StringRead... | deferred (beside) | 2 | 2 | unchanged | RPS21 (a), deferred, decided with JC6's ranking |
| `clock`: stdout names the run's clock (a file's last-modified time made by the run) | deferred | 1 | 1 | unchanged | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `environment`: the run's environment: temporary directory, canonical paths | deferred | 1 | 1 | unchanged | As built: JC1, JC2; JCS19 (b) |
| `identity-sum`: stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCo... | deferred | 1 | 1 | unchanged | As built: JC1 (:identity, JCS17 (b): hash codes after an @ masked); the sums cannot be masked; JCS99 (a), (c) |
| `interp-extends`: a superclass the Java forms cannot extend yet: a class of the world not liste... | deferred | 1 | 1 | unchanged | survey §6.1, JC4/JC6; JCS98 (a) built in JC4b, JCS111 (a) in JC4c |
| `interp-jls`: the interpreter: the JLS corpus's finding: finally's return swallowing an exc... | deferred | 1 | 1 | unchanged | As built: JC1, JC4, JC5 |
| `interp-synchronized`: two threads' interleaving in synchronized methods printed (Test8267042: read(... | deferred | 1 | 1 | unchanged | JCS98 (a): built in JC4b; the interleaving is JCS71 (a)'s kind |
| `interp-volatile`: the interpreter's volatile fields: no sequential consistency between threads ... | deferred | 1 | 1 | unchanged | JCS127 (a): deferred, a class now, the fix after the tag arbace-reaps-3-crops-v2 |
| `jrt-io`: jrt's FileInputStream.skip of a negative count | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jrt-math`: jrt's Math.pow at large exponents | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |


**Java AOT** (classes file `test/java/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `serialization`: serialization (ObjectInputStream, ObjectOutputStream, Externalizable) | by design | 117 | 117 | unchanged | J2G-SPEC §12 (2026-10-10) |
| `classloading`: class loading (ClassLoader's members, defineClass, ServiceLoader, modules, Cl... | by design | 18 | 18 | unchanged | J2G-SPEC §12, loading classes from jars for good (the user, 2026-10-10); JCS9 (b): J2G-SPEC §12 stands |
| `jforms-corpus-own`: diffcheck's exclusions: the Java forms compiler's corpus's own classes that f... | by design (beside) | 12 | 12 | unchanged | RPS27 (a): the corpus's own classes failing in both halves by design |
| `classfile`: java.lang.classfile, java.lang.constant | by design | 10 | 10 | unchanged | JCS9 (b), JC6; JCS95 (a): by design |
| `foreign`: the foreign function and memory API (java.lang.foreign: Arena, MemorySegment;... | by design | 6 | 6 | unchanged | JCS95 (a): by design, FFM |
| `xml`: XML (javax.xml, the XML signature API, Properties in XML) | by design | 4 | 4 | unchanged | J2G-SPEC §12 (2026-10-10) |
| `speed-compiled`: speed, compiled: beyond the check's limit compiled, passing at the test's own... | by design | 2 | - | new | GTS208 (a)'s rule (the user, 2026-11-03) at the compiled level: a test that finishes and passes under its l... |
| `desktop`: AWT, Swing (java.desktop) | by design | 1 | 1 | unchanged | J2G-SPEC §12, Swing/AWT for good (the user, 2026-10-10); JCS9 (b): J2G-SPEC §12 stands |
| `j2g-reflection`: reflection's access checks (Method.invoke, Field.get: the caller's class from... | by design | 1 | 1 | unchanged | JCS98 (a), JCS117 (a) built in JC4c; JCS123 (b): the two j2g ones built, the access checks left out by design |
| `zip`: the jrt: URL (the run-time image's file system; zip, jar and the jar: URL are... | by design | 1 | 1 | unchanged | JCS106 (a): by design, no run-time image |
| `speed`: speed: beyond the check's limit (20 s an action, the definition included) | (by design in v2) | 0 | 14 | removed | (removed) |
| `j2g-unresolved`: j2g: a class whose analysis stops at a type the world does not have (Cannot c... | deferred | 305 | 305 | unchanged | JCS69 (a), then (b): the world, until JCS44 (a)'s messages name the class, then the analysis failing at the... |
| `security`: security (KeyStore, certificates, providers, permissions, key generators) | deferred | 242 | 242 | unchanged | JCS9 (b), JC6; JCS90 (b): deferred |
| `net`: networking (datagrams, multicast, NIO channels and selectors, URL protocols, ... | deferred | 156 | 156 | unchanged | JCS9 (b), JC6; JCS91 (b): deferred |
| `j2g-world`: j2g: a JDK class outside the closed world named by the test whose package the... | deferred | 95 | 95 | unchanged | JCS9 (b), JC6; JCS44 (a): after the world classes |
| `nio`: NIO buffers, files and charsets' coders (direct buffers, FileChannel, FileTim... | deferred | 88 | 88 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `reflection`: annotations and reflection's types and metadata (getAnnotation, getTypeParame... | deferred | 74 | 74 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred, its own amendment (it reverses J2G-SPEC's R16) |
| `management`: java.lang.management, JMX | deferred | 45 | 45 | unchanged | JCS9 (b), JC6; JCS95: java.lang.management's MXBeans deferred (b), JMX by design (a) |
| `invoke`: java.lang.invoke (MethodHandle, MethodHandles, CallSite, LambdaConversionExce... | deferred | 36 | 36 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `charsets-locales`: charsets and locales (UTF-16LE's and UTF-32's coders, EUC-JP, US-ASCII's alia... | deferred | 22 | 22 | unchanged | JCS9 (b), JC6; JCS92 (b): deferred |
| `j2g-edge`: j2g: a JDK class's facts the edge does not record (generic signatures, enum c... | deferred | 22 | 22 | unchanged | survey §7.3, JCS9 (b), JC6 |
| `threads`: threads and concurrency's members jrt lacks (thread groups, platform threads,... | deferred | 21 | 21 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `javac-api`: javac's API (com.sun.tools.javac.Main, javax.tools, com.sun.source): javac's ... | deferred | 17 | 17 | unchanged | JCS9 (b), JC6; JCS95: deferred (not run on arbace-javac before the milestone) |
| `logging`: java.util.logging, System.Logger | deferred | 16 | 16 | unchanged | JCS9 (b), JC6; JCS95: deferred (not built before the milestone) |
| `jrt-dates`: jrt's dates: Date, Calendar, GregorianCalendar, TimeZone and DateFormat behav... | deferred | 13 | 13 | unchanged | JCS96 (b): deferred |
| `speed-hang-compiled`: compiled timeouts above 600 s of CPU or not finishing: deadlock, finalization... | deferred | 10 | - | new | GTS208 (a): not by design; deferred, each one's cause to be named and moved to its class (2026-11-04: t0371... |
| `references`: references, finalization, collection (PhantomReference, Cleaner, runFinalizat... | deferred | 9 | 9 | unchanged | JCS9 (b), JC6; JCS96 (b): deferred |
| `interp-protected`: a protected member of a world class that is not an extendable class's instanc... | deferred | 8 | 8 | unchanged | survey §6.1, JC4; JCS98 (a) built in JC4b, JCS112 (a) in JC4c (the protected static methods in the member ... |
| `stack`: StackWalker, stack traces and their line numbers | deferred | 8 | 8 | unchanged | JCS9 (b), JC6; JCS94 (b): deferred |
| `random`: java.util.random (RandomGeneratorFactory and the algorithms by name) | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `system-properties`: the JVM's identifying system properties (java.version, java.vm.specification.... | deferred | 6 | 6 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `memory-limit`: no heap limit: a test waiting for OutOfMemoryError (the JDK's -Xmx2g) allocat... | deferred | 5 | 2 | grew by 2: the compiled level re-recorded with the fixed judge (1f0cd7b1), as at eval: the timeouts that were memory-limit's under the old catch-all; deferred, JCS99 (a) | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `util-classes`: java.util and java.lang members jrt lacks: Scanner, Calendar.Builder, Propert... | deferred | 4 | 4 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jforms-namespace-body`: diffcheck's exclusions: Clojure in a class body naming the namespace's vars o... | deferred (beside) | 4 | 4 | unchanged | RPS27 (a): F2.4's kin deferred to REAP3 |
| `flaky`: flaky: the result depends on the threads' timing or a Random's draw; passed w... | deferred | 3 | 3 | unchanged | JCS71 (a) |
| `identity`: stdout prints identity hash codes or traces (Object.toString, a stack trace t... | deferred | 3 | 3 | unchanged | As built: JC1; JCS17 (b): stdout's digest with identity hashes masked |
| `jrt-strings`: jrt's StringBuffer: its capacity, its synchronized methods and an append's bo... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jvm-tools`: a JDK tool the test runs or its jtreg actions ran: the java launcher (java.ho... | deferred | 3 | 3 | unchanged | JCS103 (a): the JDK's own tools a test runs, a harness class |
| `text-data`: java.text's data jrt lacks: Bidi's (ICU's ubidi data), collation rules of oth... | deferred | 3 | 3 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `j2g-go`: j2g: Go that does not compile (a local class's captured values missing from i... | deferred | 2 | 2 | unchanged | JCS42 (b): fixed in JC5 |
| `j2g-pp-override`: j2g: a package-private method redeclared by a class of another package (Go wo... | deferred | 2 | 2 | unchanged | J2G-SPEC §4.4, As built: JC2; JCS118 (a): not built in JC4c, JCS122 |
| `jrt-streams`: jrt's own streams otherwise than the JDK's: a closed DataInputStream over a F... | deferred | 2 | 2 | unchanged | JCS101: jrt flushing its streams at exit by design (a); the other behaviours deferred with JCS96 (b) |
| `tls`: TLS (javax.net.ssl, javax.net socket factories, HTTPS) | deferred | 2 | 2 | unchanged | JCS90 (b): deferred, providers into the closure first, then TLS over Go's crypto/tls |
| `url-headers`: URLConnection's headers jrt answers otherwise: no MIME type (getFileNameMap h... | deferred | 2 | 2 | unchanged | JCS105 (b): deferred with JCS96 |
| `clock`: stdout names the run's clock (a file's last-modified time made by the run) | deferred | 1 | 1 | unchanged | JCS99 (a): as built, these tests' digests recorded as "-" (c) |
| `environment`: the run's environment: temporary directory, canonical paths | deferred | 1 | 1 | unchanged | As built: JC1, JC2; JCS19 (b) |
| `identity-sum`: stdout prints sums of identity hash codes (Test6909839's ((c) ? a : b).hashCo... | deferred | 1 | 1 | unchanged | As built: JC1 (:identity, JCS17 (b): hash codes after an @ masked); the sums cannot be masked; JCS99 (a), (c) |
| `j2g-deep-stack`: j2g: a StackOverflowError expected of unbounded recursion (LambdaTest5's a3 =... | deferred | 1 | 1 | unchanged | JCS98 (a), JCS118 (a): found in JC4c to be V1, not a limit |
| `jrt-io`: jrt's FileInputStream.skip of a negative count | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `jrt-math`: jrt's Math.pow at large exponents | deferred | 1 | 1 | unchanged | JCS96 (b): deferred (the small members batch not built before the milestone) |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |
| `sql`: JDBC beyond the Go build's java.sql (javax.sql.rowset, java.sql.Time) | deferred | 1 | 1 | unchanged | JCS97 (b): deferred |
| `thread-order`: the order of two threads' output lines: a thread started and the starting thr... | deferred | 1 | 1 | unchanged | JCS104 (b): the two threads' output order recorded status-only |


**Java print** (classes file `test/java/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `print-classes`: print: the printed Java's class files differ from the original's by what the ... | by design | 580 | 652 | shrunk by 72: the code differences test/java/print.ae does not name (and class files of one side only) moved to print-classes-unnamed (818ff165; VM audit 149 F1, the user's decision of 2026-11-02) | RPS9 (a): print's class files against the original's under bin/repr-java roundtrip's classes |
| `print-shapes`: print: the printed Java is read to another shape of the same Java (a when for... | by design | 18 | 18 | unchanged | RPS64 (a): restructurings by design, the temporaries' names with them |
| `print-erasure`: print: the printed Java is read to forms with the casts and tags of Java's ty... | by design | 17 | 17 | unchanged | RPS9 (a), RPS64 (a): type arguments are not in the forms until JFS75 (b)'s model carries them |
| `print-classes-unnamed`: print: the printed Java's class files differ from the original's by a code di... | deferred | 72 | - | new, deferred: print-classes' 72 unnamed code differences (818ff165), the kind of loss RPS65's overload cast was; to triage | the user, 2026-11-02 (VM audit 149, F1): print-classes narrowed to the named kinds, the rest deferred for t... |
| `print-type-arguments`: print: javac rejects the printed Java for want of Java's type arguments in co... | deferred | 33 | 33 | unchanged | RPS9 (a): deferred until JFS75 (b)'s model carries type arguments |
| `print-release`: print: javac on Arbace refuses --release N (no ct.sym in its platform), as fo... | deferred | 2 | 2 | unchanged | JCS50 (a) |
| `print-overload-cast`: print: the forms lose a cast that chooses an overload (v((Object) "s") read a... | deferred | 1 | 1 | unchanged | RPS65 (a): deferred to JC5, the converter keeping a cast that changes javac's overload choice |
| `read-failed`: not interpreted or compiled: the read level failed (the test's class at that ... | deferred | 1 | 1 | unchanged | As built: JC1 |


**Go read** (classes file `test/repr/go/divergences-read.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `parser-rejects`: files go/parser rejects | by design | 73 | 73 | unchanged | doc/go/GO-PARSER-SURVEY.md, GPS2 (b) (syntax errors from gc's syntax), GPS9 (b) ("Decided (2026-10-20)", th... |
| `goos-other-boards`: TamaGo's goos packages for other boards and architectures | by design | 67 | 67 | unchanged | doc/go/GO-PARSER-SURVEY.md, "As built: GP3"; GPS17 (a): the helper's failures dumped natively, reported as ... |
| `invalid-programs`: invalid programs the converter cannot convert (raw forms only) | by design | 64 | 64 | unchanged | GC47 (a); GPS9 (b): the invalid programs checked on their raw forms |


**Go eval** (classes file `test/goi/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `gc-flags`: gc's optimizer diagnostics and flags | by design | 98 | 111 | shrunk by 13: goi-classes (d038a39e): go build's flags in gc's reference, goi running the programs as written, the passing ones out of the class; Go eval re-recorded (d603d029) | §1.1, GC46 |
| `memory`: finalizer timing, escape analysis, memory statistics, heap profiles | by design | 17 | 17 | unchanged | §1.1 |
| `foreign-code`: assembly, cgo, go:linkname | by design | 9 | 9 | unchanged | §1.1 |
| `spellings`: message spellings, columns and lines the forms do not keep | by design | 9 | 9 | unchanged | GC49, SPEC.md §6.4, §10.1 |
| `gc-phases`: errors of gc's phases after type checking | by design | 7 | 13 | shrunk by 6: goi-classes (cfef5629): gc's type-size checks after noder's declaration checks; re-recorded (d603d029) | GC46, GPS41 (c) |
| `gc-std`: gc compiling std or the runtime | by design | 7 | 7 | unchanged | §1.1, GC46 |
| `speed`: speed: programs beyond the check's 10 s | by design | 6 | 6 | unchanged | §11.1, GR3's criterion |
| `race`: -race | by design | 5 | 5 | unchanged | §1.1, GC46 |
| `frames`: runtime.Caller, runtime.Callers, FuncForPC and traces at positions within a line | by design | 3 | 21 | shrunk by 18: goi-frames (bce86dca): runtime.Caller and gc's traces from the interpreted stack, 21 of the class's 24 programs pass or move; re-recorded (d603d029) | §1.1, §10.6, SPEC.md §10.1 |
| `gc-reference`: gc's own errors no longer pass the test | by design | 3 | 3 | unchanged | GR7b |
| `no-forms`: syntax errors gc's types2 reports on syntax's tree | by design | 2 | 4 | shrunk by 2: goi-classes (c48a6d8b): types2's go and defer check on syntax's tree; re-recorded (d603d029) | GC47, G1, GPS9, GPS43 |
| `std-out-of-scope`: standard packages out of goi's scope | by design | 2 | 1 | grew by 1: fixedbugs/issue68415.go imports unique, refused as weak is (GR8a), recorded once the run actions with go build's flags ran (d038a39e) | GR8a |
| `unsafe-layout`: unsafe layout and memory order gc decides | by design | 2 | 2 | unchanged | §1.1, §5.4 |
| `call-depth`: S23's call depth | by design | 1 | 1 | unchanged | S23 |
| `line-directives`: line directives | by design | 1 | 7 | shrunk by 6: goi-classes (f909fb7c): the errorcheck follows //line directives; re-recorded (d603d029) | GC46 |
| `toolchain`: the toolchain's root | by design | 1 | 3 | shrunk by 2: issue21317 and linkobj pass, run in Go's test driver's environment (1ebd4ee6, c430b01e) | §1.1, GR4 |


**Go AOT** (classes file `test/goi/divergences-aot.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `no-forms`: invalid programs without forms | by design | 137 | 137 | unchanged | GC47, G1, GPS9, GPS43 |
| `gc-reference`: gc's own errors no longer pass the test | by design | 4 | 4 | unchanged | GR7b |
| `positions`: positions mode :lines does not keep: expressions' line breaks, //line directives | by design | 3 | 3 | unchanged | RPS17 (a), SPEC.md §10.1 |
| `go-build-complete`: go build's -complete | by design | 1 | 1 | unchanged | RPS31 (a), by design |
| `spellings`: the forms of invalid programs that say another program | by design | 1 | 1 | unchanged | GC49, SPEC.md §6.4 |
| `toolchain`: the toolchain's root | by design | 1 | 3 | shrunk by 2: issue21317 and linkobj pass at both levels (1ebd4ee6, c430b01e) | §1.1, GR4; BUILD.md (-trimpath) |


**Go print** (classes file `test/repr/go/divergences-print.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `compile-only-dirtests`: directory tests that only compile: no run level | by design | 127 | 127 | unchanged | doc/go/ROUNDTRIP.md, "Directory tests"; test/repr/go/roundtrip-dirtest-known.edn |
| `tests-embed-sources`: TamaGo's tests embed their package's own sources | by design | 9 | 9 | unchanged | doc/go/ROUNDTRIP.md, "Known gaps"; test/repr/go/roundtrip-tests-known.edn |
| `empty-decl-group`: an empty declaration group (import ( ), a local var ()) | by design | 3 | 3 | unchanged | doc/go/PRINTER-NOTES.md, G2F6 (the user, 2026-10-17); doc/go/SPEC.md §10.2 |
| `unsafe`: unsafe has no export data or code | by design | 2 | 2 | unchanged | doc/go/ROUNDTRIP.md, "The corpus and the configuration" |


**C read** (classes file `test/c/divergences-read.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `gcc-syntax`: a construct cc's parser lacks or reads otherwise, which the port reads as gcc... | by design | 130 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS267 (a) (the user, 2026-11-03; CS131 (c), CS144 (a), CS194 (a); CS40 (a)'s rule: the reference is gcc) |
| `embed`: C23's #embed and __has_embed (6.10.4, 6.10.1), which cc lacks | by design | 46 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `pp-errors`: the trees equal, the errors not | by design | 21 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `va-opt`: C23's __VA_OPT__ (6.10.5.1), which cc lacks | by design | 10 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `dg-unsupported`: DejaGnu's UNSUPPORTED: a directive's selector is false on this target | by design | 8 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS195 (a); C8 |
| `u-prefix`: C11's u'x', U'x', u"x", U"x" (6.4.4.5, 6.4.5) | by design | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `trigraphs`: phase 1's trigraphs, which cc does not read and gcc does: the port follows gcc | by design | 4 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS50 (a); C8 |
| `ucn-identifier`: universal character names in identifiers, one identifier to gcc: the port fol... | by design | 3 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS50 (a); C8 |
| `error-test`: a file the reference rejects (gcc -E's status not 0, a dg-error test) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `has-c-attribute`: __has_c_attribute (6.10.1), which cc answers 0 (an identifier) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `xid-identifier`: an identifier holding a character from 0x80 that is not a letter (a combining... | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS63 (a); C8 |
| `assembler`: an assembler source (.S) gcc preprocesses as assembler-with-cpp, its lexing n... | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `c23-colons`: C23's :: punctuator (6.4.6), which cc's scanner lacks | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `cc-panic`: cc's preprocessor panics (the port's too, at the same place), where gcc reads... | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `digit-separators`: C23's digit separators in a #line's number, which cc's ParseUint refuses | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `has-gnu`: gcc's __has_attribute, __has_builtin, __has_feature and __has_extension | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `pp-known`: the preprocessed stream is known to differ from cc's (the token check's class) | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a); C8 |
| `wrong-reason`: the checker errs on the right line for another reason than gcc | deferred | 13 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS200 (a) |
| `read-refused`: the reader or converter refuses, times out or crashes | deferred | 10 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C7, CS264 (a) |
| `decl-diag`: declaration, type and constant-expression errors the checker does not give | deferred | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS92 (a) |
| `pp-diag`: preprocessor diagnostics the port does not give | deferred | 8 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS50, CS51 |
| `eval-depth`: the parse recurses deeper than the evaluator's 10,000 interpreted calls | deferred | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS60 (a); C8 |
| `parse-gap`: valid C23 (or an error test's other lines) the parser rejects | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS131 (c); C7 |
| `pedantic-diag`: pedwarns of -pedantic-errors the checker does not know | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS92 (a) |
| `absolute-name`: a string naming a testsuite file by its absolute name | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | the clean run of 2026-11-06 |
| `undiagnosed`: a file gcc rejects (a dg-error test) whose error the port's preprocessor does... | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS260 (a): deferred, the port's preprocessor to diagnose it; C8 |


**C eval** (classes file `test/c/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `by-design`: read and printed, out of eval (SPEC §14) | by design | 103 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §14, CS3 (a) |
| `gcc-rejects-at-options`: an error test gcc rejects at its dg-options or when it compiles, which the re... | by design (beside) | 30 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS265 (a) |
| `gcc-rejects`: gcc 15.2 rejects the file: an error test, whose annotations no reference makes | by design (beside) | 22 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS266 (a) |
| `pp-known`: the file's preprocessed stream differs from cc's by design | by design (beside) | 12 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS266 (a) |
| `speed`: speed: programs beyond the check's 10 s | by design | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS107 (a); GOI-SPEC §11.1's rule |
| `cc-layout`: cc's layout of a struct or union differs from the checker's, and gcc agrees w... | by design (beside) | 8 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `long-double`: long double is double (CS35) | by design | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS35, SPEC §12.5 |
| `cc-empty-init`: an array of unknown size with an empty initializer {} | by design (beside) | 3 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `item-placement`: an item cc places on another line or file than the forms | by design (beside) | 3 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `vector-types`: GNU's vector types, read and checked, out of eval and AOT by design | by design (beside) | 3 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS3 (a); C8 |
| `abi`: gcc's layout options the forms do not carry | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §12.3, CS264 (a) |
| `fenv`: floating-point exception flags and signaling NaNs are not modelled (C7) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C7 (write-ahead), CS130 |
| `ub`: undefined behaviour the reference's runs show (SPEC §13.2) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS10 (a), SPEC §13.2 |
| `cc-attr-mode`: GNU's mode attribute, which cc ignores (the checker gives gcc's type of that ... | by design (beside) | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `cc-preprocessor`: the file's stream differs from cc's | by design (beside) | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `enum-range`: an enumerator beyond long long's range in an error test | by design (beside) | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `gcc-builtin`: gcc's own semantics of a builtin a program redefines | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §7.9, CS264 (a) |
| `cc-c23-constants`: C23's nullptr, true and false | by design (beside) | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `cc-redeclared`: cc writes a redeclared array's or function's composite type at the earlier de... | by design (beside) | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a); C8 |
| `checker-gap`: a difference neither cc's known gaps nor the reference explain | deferred (beside) | 10 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS93 (a); C8 |
| `complex-int`: GNU's complex integer types (deferred) | deferred | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS105 |
| `vla`: variably modified types beyond a block's arrays (deferred) | deferred | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS106 |
| `read`: repr/c's reader's known gaps (deferred) | deferred | 7 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C3b.2, CS104; self-include CS261 (a) |
| `converter-gap`: the forms lose what the checker needs | deferred (beside) | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS83 (a); C8 |
| `layout-unjudged`: a layout cc and the checker part on that the judge could not ask gcc about | deferred (beside) | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS263 (a): deferred until the judge asks gcc about it; C8 |
| `checker`: the checker's own differences ci meets (deferred, CS93 (a)) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS93 (a) |
| `signals`: a signal delivered to the program's handler (review 006) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS191 (a); review 006 |
| `threads`: threads (deferred) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | §6.5, CS264 (a) |
| `complit-static`: compound literals with storage class specifiers: the builder's places (C7 fol... | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C7 follow-up, CS131 |
| `missing-builtin`: a builtin ci does not implement yet (deferred) | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | the user, 2026-11-02 (queue 122, F2) |
| `checker-layout`: the checker's layout differs from cc's and gcc's static assertions refuse the... | deferred (beside) | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS93 (a); C8 |


**C AOT** (classes files `test/c/divergences-aot.edn`, `test/c/divergences.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `by-design`: read and printed, out of eval (SPEC §14) | by design | 103 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §14, CS3 (a) |
| `long-double`: long double is double (CS35) | by design | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS35, SPEC §12.5 |
| `abi`: gcc's layout options the forms do not carry | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §12.3, CS264 (a) |
| `fenv`: floating-point exception flags and signaling NaNs are not modelled (C7) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C7 (write-ahead), CS130 |
| `ub`: undefined behaviour the reference's runs show (SPEC §13.2) | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS10 (a), SPEC §13.2 |
| `gcc-builtin`: gcc's own semantics of a builtin a program redefines | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | SPEC §7.9, CS264 (a) |
| `complex-int`: GNU's complex integer types (deferred) | deferred | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS105 |
| `vla`: variably modified types beyond a block's arrays (deferred) | deferred | 9 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS106 |
| `read`: repr/c's reader's known gaps (deferred) | deferred | 7 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C3b.2, CS104; self-include CS261 (a) |
| `checker`: the checker's own differences ci meets (deferred, CS93 (a)) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS93 (a) |
| `signals`: a signal delivered to the program's handler (review 006) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS191 (a); review 006 |
| `threads`: threads (deferred) | deferred | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | §6.5, CS264 (a) |
| `complit-static`: compound literals with storage class specifiers: the builder's places (C7 fol... | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | C7 follow-up, CS131 |
| `missing-builtin`: a builtin ci does not implement yet (deferred) | deferred | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | the user, 2026-11-02 (queue 122, F2) |


**C print** (classes file `test/c/divergences-print.edn`)

| class | kind | cases | v2 | since v2 | decision |
|---|---|---:|---:|---|---|
| `objects`: the print is the same program (levels 1, 2, 4) but gcc -O0's object code diff... | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS81 (a) for the rest (the user, 2026-10-30) |
| `reexpansion`: a macro invocation inside a larger one is printed expanded, and reexpanded by... | by design | 2 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS262 (a); C8 |
| `run-address`: the original and the print run differently though their objects are equal | by design | 1 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS262 (a); C8 |
| `objects-macro-body`: the print is the same program (levels 1, 2, 4) but gcc -O0's object code diff... | deferred | 26 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS81 (b) for the bodies an invocation made (the user, 2026-10-30; queue 122 F5) |
| `converter-gap`: a construct the converter does not write or writes losing a part | deferred | 12 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS83 (a); C8 |
| `cc-grammar`: the reference accepts the file, the port's parser (cc's, C3's trees) does not | deferred | 10 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS80 (a); C8 |
| `eval-limits`: the evaluated port's limits (CS60, CS78) | deferred | 7 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS60 (a), CS78 (a); C8 |
| `macro-context`: a recovered invocation or a printed expansion means another thing where the p... | deferred | 6 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS82 (b) in C5, (a) until then (the user, 2026-10-30): a fix planned; deferred (the user, 2026-11-02, queue... |
| `print-grammar`: the :lines print holds what cc's grammar (the reread) or gcc refuses though t... | deferred | 6 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS80 (a); C8 |
| `self-include`: the main file includes itself (#include __FILE__-like tests) | deferred | 6 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS261 (a): deferred, the converter to read the re-entered main file as an include of its own (the user, 202... |
| `split-declaration`: a declaration begins in one file and ends in another (SPEC §4.3's split-decl... | deferred | 5 | - | new: the row is new since v2 (C8, doc/C23-SURVEY.md, "As built: C8, the fourth row") | CS104 (a): the converter keeps such a declaration whole (C6); deferred as at eval (the user, 2026-11-02, qu... |

<!-- v3-record:end -->

### What changed since v2, in brief

The work since v2's tag (2026-11-01 to 2026-11-04): the merge window of the waiting branches (7d9c84d6: the gate's
branches and audits, the crops C23, net/http, OCaml, Scheme and C++23, JN10), the merge-fix round and `--full` at
504ab60d (2026-11-02), C8 (C's row, 8c61bd89) and C9 (C's crop embedded, the re-seed window, the seed `1fe1063f`).

- **Clojure** (eval 21,052 / 81 / 1 to 21,053 / 81 / 1; AOT 809 / 29 / 0 to 809 / 30 / 0): the oracle's `time_zones`
  form checks GMT-format names against the zone's raw offset, recorded again on the frozen jar (4acb1ee3; tzdb 2026b moved
  a standard offset on 2026-11-01), one case more passing; `runtime-source` (by design, the user, 2026-11-02):
  `clojure/bad_def_test.clj`, written at run time by the suite, loads from source (5249c0ba, 8f3d43c6, 062de7d1). Read and
  print unchanged.
- **Java** (read 7,742 / 3 / 93 to 7,742 / 0 / 96; print 2,598 / 687 / 37 to 2,598 / 615 / 109; eval 1,848 / 285 /
  1,189 to 1,847 / 254 / 1,221, AOT 1,921 / 172 / 1,229 to 1,920 / 160 / 1,242): GTS208 (a) (the user,
  2026-11-03) removed `speed`'s catch-all and the levels were re-recorded with the fixed judge (1f0cd7b1): the interpreted
  timeouts above 600 s of CPU the new deferred `speed-hang`, the compiled ones passing at the test's own limit
  `speed-compiled` (by design), `memory-limit` grown by what the catch-all hid; at the diagnostics level, javac on Arbace reaching a member jrt lacks is `diag-closed-world`'s (deferred),
  not `classloading`'s (bf844109, queue 012); `print-classes` (by design) takes only the differences `test/java/print.ae`
  names, the 72 others the new deferred `print-classes-unnamed`, to triage (818ff165; VM audit 149 F1, the user,
  2026-11-02). The dead classes `interp-private-call` and `interp-object-method` removed (b412c5f3, no case); every
  class's `:decided` cites its decision (724e8499). One pass fewer at eval and AOT: t05445 needs memory beyond the
  check's 24 GiB cap, `memory-limit`'s (the keyed `--full` of 2026-11-05; d0d9ba0e).
- **Go** (eval 1,618 / 219 / 0 to 1,664 / 173 / 0; AOT 1,688 / 149 / 0 to 1,690 / 147 / 0): issue21317 and linkobj pass
  at both levels, run in Go's test driver's environment (1ebd4ee6, c430b01e), `toolchain` 3 to 1; at eval goi's classes reduced (goi-classes: go build's flags in gc's reference, gc's type-size checks, `//line` directives, types2's go/defer check) and the frames class (goi-frames), 1,620 to 1,664 (d603d029). Read and print unchanged.
- **C** (new row; read 5,201 / 232 / 50, eval 2,111 / 124 / 33, AOT 2,120 / 115 / 33, print 4,768 / 5 / 78): C8 made the
  row (8c61bd89; doc/C23-SURVEY.md, "As built: C8, the fourth row"). Since: the classes audited and cited (queue 122,
  CS260-CS264, 121a873b, 6fd02a6e); `torture-execute-mirror` collapsed to its 101 files not in `torture-execute` (VM
  report 156, 1a385469: eval 3,457 / 195 / 109 to 2,049 / 124 / 87); the re-seed window's records (C9.2 steps 7 and 7a:
  the annotations, the token and tree checks, the round trip) written with their results files (CS240 (a)), so read and
  print count their passes (575+ and 0+ before), and classified (CS265, CS266, b7e8e8f6; the tree check's 276 files of
  C7's grammar, `gcc-syntax`, CS267 (a), 14873a86, d16ae499; 255c9d54); after the re-seed, the AOT record's stale pass of
  `20101011-1.c` corrected and `c23-float-6.c` passing (04947f0e: AOT 2,058 / 115 / 87); the backlog's ci work (queues 154, 164, 165: the overflow builtins, `_BitInt` wide values, variably modified types at run time; 10bb6a48, 3459abaf, d6882663) and `:wide` and `:bad-specs-print` retired (6f6dbf17): eval 2,111 / 124 / 33, AOT 2,120 / 115 / 33, print 4,768 / 6 / 82; after the keyed `--full` of 2026-11-05,
  the parser's nesting bound (808d08d6) and the round trip's five stale known entries removed (print 4,768 / 5 / 78,
  d0d9ba0e), and the clean run's `c-tokens.gcc-embed`: `embed-11.c`'s digest held the checkout's path, the deferred
  `absolute-name` until the digest writes `${srcdir}` after the tag (ac67a54c, 8d0bb009: read 5,201 / 231 / 51).
- **Reclassified**: none at a v2 cell (Java's `classloading` to `diag-closed-world` at the read level is a move between
  classes, by design to deferred).
- **Not a cell**: the merge window's gate work (GTS80-GTS103, GTS130-GTS143, GTS170-GTS173, GTS180; doc/GATE-SURVEY.md), Java 26
  from jdk26u's own build for the frozen jar (24585ae8, 1830be87), the re-seed's guards (CS255-CS259), C's full checks as
  `--full` steps and C's pins (1c78baee, bc4e4c5a).

## As built: RPS97 (b) (2026-10-28)

RPS97 (b), decided by the user: `bin/clojure-tests --aot` and `bin/java-check`'s compiled level call
`--build-program`'s functions as one library, `bin/lib/program.bash`, extracted from `bin/arbace-go`.

### What was built

- `bin/lib/program.bash`: the base (`program_base`, with `aot_key`, `aot_key_write`, `seed_aot`,
  `host_compiles`, `host_compile`, `host_arch`, moved unchanged from `bin/arbace-go`), the linker's flags
  (`link_flags`), and new: `program_aot_current AOTDIR` (the base's test: `packages.edn` and `AOTDIR.key` the
  checkout's `arbace_aot_key`; `program_base` and `--essential-compiled` both use it), `program_overlay`,
  `program_j2g EXE LOG OUT ARG...` (`bin/j2g --program ARG... --out OUT` on EXE, `$program_heavy` a prefix for a
  heavy slot) and `program_build_go EXE ARCH WORK OUT LOG PROG [ARG...]` (`bin/build-go` with the flags every
  program build shares: `--line-file`, repr/go's print cache, the overlay, `--root x509roots`; ARG... beside them).
  The base's functions use the caller's `$root`, `$dir`, `$programs`, `$discard`, `since` and `build`, as
  `bin/arbace-go` defines them (stated at the library's head); j2g's and build-go's need `$root` alone.
- `bin/arbace-go` sources it; `build_program`'s j2g and build-go runs are the two functions (its `--root "$src"` and
  `--go-flag` the ARG...). `bin/clojure-tests --aot`'s `aot_build` (j2g on the fixtures and the suite compiled,
  build-go for amd64) and `bin/java-check`'s `compiled_shard` and `essential_compiled` (their rounds, refusals,
  go-errors pass and runs stay theirs; `$heavy` as `program_heavy`) call them. The cache keys of the three
  harnesses and `program_key` now hash `bin/lib/program.bash`.
- `test/gate/steps.edn`: the `:build` group lists `bin/lib/program.bash` (the other steps read it through `:lib`),
  in a commit of its own.
- One difference, deliberate: `program_j2g` sets `REPR_GO_EXE` beside `J2G_GO_EXE` for every caller (the two
  harnesses already did; `--build-program` set `J2G_GO_EXE` alone). `bin/j2g` reads `J2G_GO_EXE` only and
  `REPR_GO_EXE` names the same executable build-go gets, so no output changes (the results below).

### Results

Behaviour unchanged, on the worktree of this change:

- `bin/clojure-tests --aot --essential`: 15 namespaces, 7,273 assertions, 7,270 passing, no regressions against
  the subset's reference. `bin/java-check --essential-compiled`: 423 of 423 pass.
- `bin/clojure-tests --aot` (the full suite): 78 namespaces, 20,580 assertions, 20,576 passing, no regressions
  against `test/arbace-go-aot-results.edn`.
- `bin/java-check --levels compiled` (no `--record`, JAVA_CHECK_AOT the gate's compiled namespaces): 3,321
  tests, 1,880 pass, 977 refused, 413 fail, 26 differ, 22 timeout, 2 flaky, 1 unread; against
  `test/java/check-compiled.edn` 3,312 as recorded, 0 regressions. The changed lines are timing, not the build:
  t03900 passed (recorded flaky), t05445 and t05565 flaky (recorded pass), t07649 `differ` (recorded `timeout`,
  an out-of-memory test under the host's load). The read level used the previous day's javac tool
  (`REPR_JAVA_STALE_OK=1`; the checkout's own was not built here).
- `bin/arbace-go --build-program --check`: 11 of 11 (every sample and the failing one). `make check-makefile`
  passes. The essential gate passed (17 steps run, 10m35s).

### Proposals (RPS160-RPS169)

- **RPS160 The sample builds' shared steps.**
  - Options: (a) as built: the three harnesses share the base and the two calls, and each keeps its
    own compile step (the suite's `compile` mode of the runner, `--build-program`'s generated `compile.ae`);
    (b) the compile step too as `program_compile` (the namespaces to compile, the `ARBACE_PATH` and the units
    filter as arguments); (c) the harnesses lay their corpora out as DIRs (RPS97 (c)).
  - *Recommended: (a)*: the two compile steps differ in what they load (the suite's embedded runtime after a
    prepare, against a program's `src/` first), and a shared function would take most of its body as arguments;
    (b) when a fourth harness needs it.
- **RPS161 The base for the harnesses.**
  - Options: (a) as built: `bin/clojure-tests --aot` uses the gate's executables and `bin/java-check` the
    gate's or `target/arbace-go/aot`, each by its own lookup; (b) both call `program_base` (the
    candidate order of `--build-program`, stage 0's compiled namespaces as a last base).
  - *Recommended: (b)*, in a change of its own: it would let a fresh clone run the compiled levels
    without a `--build`, but the suite also needs the gate's test build, and the lookups' errors are the
    gate's messages today.

## As built: RPS161 (b) (2026-10-28)

RPS160 (a) decided (the two compile steps stay separate); RPS161 (b) done inside v2.

- `bin/java-check`'s compiled level (`compiled_level`) and `--essential-compiled` set their compiled namespaces
  with `java_check_base`: `JAVA_CHECK_AOT` when set (an explicit override, kept), else `program_base`
  (`ARBACE_PROGRAM_BASE`, `target/arbace-go`, the gate's cache, stage 0's `target/seed`, the first whose `aot.key`
  and executable's runtime are the checkout's; else stage 0's compiled again; else a `--build`). The two private
  lookups (`target/arbace-go/aot`; the gate's, then `target/arbace-go/aot`) are gone, and so is the need
  for the `JAVA_CHECK_AOT` workaround on a worktree with a gate build only. `java-check` defines the few globals
  the base uses (`dir`, `programs`, `discard`, `since`, and `build` as `bin/arbace-go --build`).
- `bin/clojure-tests --aot` does not use a base's compiled namespaces as an input (it compiles the runtime's
  namespaces and the suite afresh on the gate's test build), so what it takes from the base is the test:
  after `--gate-build`, `program_aot_current "$exes/aot"` must hold (the build's compiled namespaces are the
  checkout's) or the run stops; `CLOJURE_TESTS_AOT_EXES` (an explicit executables directory) skips it.
  Its executables stay the gate's, since only the gate's directory holds the test build `arbace-tests`.

### Results

On the branch before and after merging main (GT6, the provenance fix): `bin/clojure-tests --aot --essential` no
regressions (7,273 assertions, 7,270 passing); `bin/java-check --essential-compiled` 423 of 423 (the base printed:
`target/arbace-go/aot`, key the checkout's); full `bin/clojure-tests --aot` 78 namespaces, 20,580 assertions,
20,576 passing, no regressions against `test/arbace-go-aot-results.edn`; full compiled level (no `--record`, the
base from `program_base`, no `JAVA_CHECK_AOT`): 3,313 as recorded, 1 now passing, 1 regression, t05445
(`HugeToString`, a timeout at 20 s and again at 40 s under the host's load; flaky in the previous run), which
passed alone (`--only HugeToString`: 1 of 1 as recorded); `--build-program --check` 11 of 11; the essential gate
(`.tmp/heavy bin/gate`, GT6) passed, 17 steps run, 1 skipped, 27m38s. The same compiled namespaces were used as
with `JAVA_CHECK_AOT`, so no result moved because of the base's choice. (An earlier gate run of this task was
killed: `flock big.lock .tmp/heavy` took the lock before a slot and deadlocked with other gates; the order is
slot first.)

### Proposals (RPS162)

- **RPS162 The suite's executables from the base.**
  - Options: (a) as built: the gate's executables (a test build is only there); (b) `program_base`'s executable
    as j2g's host, the test build beside it when present, else `--build-tests`.
  - *Recommended: (a)*: (b) would let a fresh clone run the suite's AOT level from stage 0 alone, but the
    suite needs the test build anyway, and a different host binary gains nothing.

## Decided (2026-10-29): RPS160-RPS162

The user's decisions:

- **RPS160 (a):** the sample builds' two compile steps stay separate.
- **RPS161 (b):** done inside v2. Java's compiled level and `--essential-compiled` take their base from
  `bin/lib/program.bash`'s `program_base`.
- **RPS162 (a):** as built. `bin/clojure-tests --aot` takes its executables from the gate's, where the test build is,
  and checks their compiled namespaces with `program_aot_current`.

## Decided (the user, 2026-11-08): RPS9 (a) reopened by JCV11 (b)

The user's decision of 2026-11-08 (doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Proposed (JCV10-JCV12)", JCV11): Java's
print cell passes on the round trip's own checks, the printer printing every file, javac on Arbace accepting the
printed Java, the printed Java read back to the same forms, and mode `:full` printed back byte for byte. The class
files' equality becomes a sub-level reported beside the pass, as `bin/repr-java roundtrip`'s classes level is. RPS9
(a) had made byte-identical class files part of the print level's pass. That part is reversed. The rest of RPS9 (a)
stands: `print` in `bin/java-check`, and the type-argument files deferred until JFS75 (b)'s model carries them.

- A test whose only failing step is the classes step passes, as long as every class file is the original's and every
  difference is one of the kinds `test/java/print.ae` names: a value's control flow, an increment's place, a local's
  initializer, a switch's arms, the constant pool's order, the code's order. The forms do not record these choices,
  so they are differences by design. The row keeps the classes step's reason as the pass's note.
- The classes step still counts against a test in three cases: an unnamed code difference, a class file present on
  one side only, or a class file that cannot be read. These stay `:print-classes-unnamed` (deferred, VM audit 149's
  F1).

## As built: JCV11 (b) (2026-11-08; branch `java-props`)

- **The judgment.** `test/java/print.ae` gains `class-kinds` (the named kinds' set) and `classes-note?`. `judge`
  passes a test whose only step not passing is classes when `classes-note?` takes that step's reason, and keeps the
  reason as the row's note.
- **The record.** It was re-judged from the committed record alone. `java.print`'s new verb `rejudge FILE` applies
  the same rule to `test/java/check-print.edn`'s rows (`arbace_tool -p test -m java.print rejudge
  test/java/check-print.edn`, 2 s): 582 rows went from `:differ "classes: ..."` to `:pass "classes: ..."`. 581 of
  them were `:print-classes`. The other one, t06357, was listed in `:print-erasure`'s `:tests`, but its row differed
  only by named kinds, so it leaves that list.
  - A row whose reason the record cut at 600 characters would stay a non-pass, and the next whole run would judge it
    from its steps. None of the 582 was cut.
- **The classes.** `:print-classes` stays in `test/java/divergences.edn`, with a comment: it describes the
  sub-level, and it would classify the row of a judge that did not apply the rule.
- **The matrix.** REAP's `:java-check` reader takes a source key, `:sub-level :classes` (on the print source in
  `test/reap/cells.edn`). It prints the sub-level in the source's detail, reported and not counted: "2600 of 3182
  passes with the original's class files byte for byte, 582 with class files that differ by what the forms do not
  record".
- **Proved, light.** `bin/java-check --only 't03218 |t03216 |t03220 |t03208 ' --levels read,print --jobs 1 --save`
  took 38 s, peak 1.5 GiB, on the gate executable `ad3066cf` and javac's tool `javac-c91cd0f6`.
  - t03218 and t03220 pass, with the classes note.
  - t03216 still differs at forms: the overload cast, "(also: classes)".
  - t03208 passes.
  - `bin/java-check --judge --partial` of those results: 4 of 4 as recorded, no regressions.
- **The numbers.** Java print went from 2,600 / 616 / 109 to 3,182 / 34 / 109, which is 78.2% to 95.7%. Java's
  completeness went from 72.85% to 77.23%, and from 78.93% to 79.11% without by design. `bin/reap --record` and
  `bin/crops-score --record` were run; `bin/reap` and `bin/crops-score --judge --strict` report 0 problems.

## REAP v4's divergences (2026-12-08; the tag `arbace-reaps-15-crops-v1`)

The milestone's record at the tag: read, eval, AOT and print for fifteen crops (Clojure, Java 26 at jdk26u `baf63fbe`, Go 1.27.1,
C, C++, Scheme, OCaml, Python, LLVM IR, Rust, Haskell, x86-64, arm64 and RISC-V assembly, WebAssembly), on the host (linux/amd64).
The rule is v1's to v3's, tightened: none fails, and **no cell holds a non-pass by design, deferred or pending**: every cell is at
100% completeness. A case a level cannot apply to is n/a, outside the denominator, and every n/a or budget class cites the user's
decision with its date (D625-2 (a), the user 2026-12-08: `test/crops/crops.edn`'s `:na-rules`, one entry a crop, checked by
`bin/crops-score --judge --strict`). The round is the fourth (the section's title numbers the rounds, not the crops).

**How the tag stands** (the user, 2026-12-07): no re-seed (the seed stays `c8aea390`, 2026-11-30) and no clean run; one essential
gate on the tagged commit. `bin/reap` judges the matrix from the checks' recorded results (`test/reap/cells.edn`,
`test/reap/main.ae`, the record `test/reap/matrix.edn`); `bin/crops-score --judge --strict` holds every crop at 100 completeness,
100 maturity and 100 independence (`test/crops/scores.edn`). Counts are cases, each in its check's unit, summed over the cell's
checks; "+" marks a check that records only its non-passes.

Every cell is at 100.0% completeness, and at 100.0% without by design too (no cell holds a by-design case). Passing cases per cell (`bin/reap` of 2026-12-08 on the line, `3aa1334c2`; by design, deferred and pending 0 in every cell; n/a and over budget outside the denominator):

| crop | read | eval | AOT | print |
|---|---|---|---|---|
| Clojure | 909 | 21,124 (5 n/a) | 834 (4 n/a) | 1,031+ |
| Java | 7,846 | 3,258 (68 n/a) | 3,274 (52 n/a) | 3,326 |
| Go | 12,295 (67 n/a) | 1,818 (20 n/a) | 1,697 (141 n/a) | 2,593+ (129 n/a) |
| C | 5,475 (8 n/a) | 2,355 (4 n/a) | 2,358 (1 n/a) | 4,854 (2 n/a) |
| C++ | 6,266 (265 n/a) | 81 (1 n/a) | 81 (1 n/a) | 3,890+ |
| Scheme | 1,371 | 2,837 (5 n/a) | 2,515 (3 n/a) | 1,364 |
| OCaml | 3,162 | 607 (69 n/a) | 607 (69 n/a) | 3,082 |
| Python | 3,736 | 43,882 (4,408 n/a) | 151 | 2,796 (4 n/a) |
| LLVM | 4,049 | 562 | 562 | 556 |
| Rust | 33,346 | 6 | 6 | 33,346 |
| Haskell | 2,690 | 952 (18 n/a) | 139 | 1,345 |
| x86-64 asm | 25,255 | 138 | 108 | 195,791 (723 n/a) |
| arm64 asm | 6,656 | 1,734 (5 n/a) | 3,173 | 12,671 |
| riscv64 asm | 18,626 (4 n/a) | 1,296 (5 n/a) | 29,601 (806 n/a) | 21,845 (2 n/a) |
| WebAssembly | 8,294 | 63,059 (61 n/a, 3 over budget) | 63,062 (61 n/a) | 2,937 |

**The n/a and budget rulings**, each crop's in `test/crops/crops.edn`:
- every crop: D625-2 (a) (the user, 2026-12-08), the classes' wording checked against pending work, a real gap never n/a;
- Rust: RFP53 (a) (2026-11-10); Haskell: HF10-P29 (a) (2026-11-11); OCaml: OC222 (a) (2026-11-10, ocamltest's skips); C++: CP333 (b)
  (2026-11-09), CP356 (a), CP401 (a) on RFP53 (a)'s rule; Java: JOP13 (a) on RFP53 (a)'s rule, and D629-1 (a) (2026-12-08: t05787
  ToolProviderTest's services at run time, outside GH4 (ii)'s closed registry);
- RISC-V assembly: RVS103 (a)-RVS106 (a) (2026-12-07: dynamic linking, Mach-O, lld's RV32 runs, the programs whose own build line
  excludes linux/riscv64); arm64 assembly: RVS104 (a) (2026-12-07);
- Scheme: D629-2 (a) (2026-12-08, `:suite-ill-formed`); WebAssembly: D629-3 (a) (2026-12-08, `:go-action`) and D625-3 (a) (its
  `:go-speed` by a list of measured programs: the 3 over budget, outside completeness's denominator);
- the measure's own rule: RVS110 (a) (2026-12-07), n/a and budget outside the denominator.

**Caveats.**
- **Rust's eval and AOT cells count six samples** (intrinsics, unwind, panics, vectors, threads, std), each run four ways (eval and
  AOT, with the pinned std and with the own std). Independence reached 100 on 2026-12-08: every sample's C1-C7 rows own (the front's
  facts native, N 0; core's bodies from no pack; std's IR built by Arbace). The pinned-std rows keep rustc's std IR by design: they
  are the reference the own rows are held to.
- **Java's AOT cell** counts the compiled level's tests; 622's two new tests (t05627 BadControlsTest, t08762 JB5Own) were recorded
  compiled on the tag's gate build (`be3d7933`) before the gate.
- **Not in the matrix:** MLIR (its row lands after the tag, queue 633, the sixteenth), the JVM class files crop (JV0-JV3 built, no
  row yet), JavaScript (surveyed). The Ghidra demo's results are its own repo's.
- **The heavy checks' records** were recorded by hand (`--record`) at the commits their journal entries name; the essential gate
  judges them, the full tier was not rerun for the tag (no clean run).
