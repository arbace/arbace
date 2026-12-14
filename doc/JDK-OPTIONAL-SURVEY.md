# jdk26u fully optional: survey and plan

Status: survey and plan, 2026-12-02, at the user's request ("The user's day plan", doc/JOURNAL.md): what it would take for Arbace
and its gate to need neither the jdk26u checkout (`/root/jdk26u`: its sources, its tests, its build tree
`build/linux-x86_64-server-release`, the image `images/jdk`) nor any system JDK. This is a design document only. No code under
`arbace/`, `go/`, `bin/`, `tools/` or `test/` changed. The only files written are this one, a journal entry and one AGENDA line.
Nothing here is adopted: the decisions are the user's, as proposals JDO1-JDO10 (§6). The milestones are JO1-JO5 (§5).

Base: branch `jdk-optional-survey-1202` from `mac/next` `a8b0a0073` (main `e89f5c3b5` plus journal entries). The work was reading
and light probes (each under 3 GiB, no lock, no fetch, scratch in the worktree's `.tmp/`):

- the scripts and the gate's table: every `bin/` script and `test/` file that names `/root/jdk26u`, `$JDK`, `JDK_SRC`,
  `bin/lib/java26.bash` or `bin/lib/frozen.bash`, or runs `java`, `javac` or `javap`; `test/gate/steps.edn` parsed (251 steps; the
  hosts, pins, parts and phases of each); `test/gate/plan.ae`'s `absent` rule; `bin/gate`'s `--pins` and `--outside-pins`;
- the audit of the last whole clean run (`.tmp/gate-clean/59f546ada4875891e48cb0198cb391ef7b6cf51c.logs/gate/*.paths`, 2026-11-06,
  every step under strace): 64 step logs read something of `/root/jdk26u`. That run predates the own platform (2026-11-17) and the
  JVM-free gate (2026-11-30/12-01), so its build-tree and `images/jdk` reads are history. Its reads of `src/`, `make/` and `test/`
  are still what the code reads, which the code confirms (§1);
- six probes on the gate's executable of next's key (`.tmp/gate-exe/cf7c396288186d1a505b`, built 12-02 00:05) and main's stage 0
  (`ARBACE_HOST_EXE`), with `JDK` and `ARBACE_FROZEN_JAVA_HOME` naming a directory that does not exist (P1-P6, §1.6);
- sizes measured on `/root/jdk26u` at `baf63fbe42b8` (tar and `xz -6`, §3.2).

## Summary

- **The essential gate is not jdk26u-free today.** The JVM-free work (2026-11-30/12-01) removed the JVM from it, but three essential
  steps still read the checkout. `jrt-derive` reads 108 source files: with no checkout it fails at once (P1). `java-check` and
  `java-compiled` each read two data files of jdk26u's `test/`: without them two essential tests fail (P3). Four essential steps also
  depend on the own platform's cache. That cache can be made only in the full tier, by `javac-tool`, from jdk26u's sources. Its
  ct.sym key hashes two jdk26u paths; without them the link is skipped with a warning and no failure (P2).
- **The full and weekly tiers read jdk26u in 22 steps.** Of those, 20 are full steps and 2 are weekly steps; the count leaves out the
  weekly parts of two full steps.
  - All but one need only jdk26u's **sources and tests**: `src/`, `make/` and `test/` at the pinned commit.
  - One full step, `javac-verify`, also reads the **build tree**: `spec.gmk`'s version strings and `support/gensrc` as its reference.
  - One full step, `gate-tests`, and the clean run's `--pins` need **a JDK 26** (P5, and §1.3).
  - The brief's "about 10 :jdk steps" is the table before the JVM-free gate. Today 2 non-oracle steps declare `:jdk`: `gate-tests`
    and `javac-verify`. The fixpoint reads nothing of jdk26u. 33 steps pin `jdk/javac/platform.sha256`, not 29.
- **The oracle tier holds the rest by design.** That is 8 steps: the frozen JVM's four, javac's class files against the JDK's, the
  own platform and ct.sym against the build tree, and the jtreg source sets against the JDK's record. The planner already makes a
  `:jdk` step `absent` where no JDK is found. Only `java-sources-oracle` would fail rather than be absent: its only host is `:stage0`.
- **Recommended definition: JDO1 (b).**
  - A host with no `/root/jdk26u` and no JDK passes the essential, full, nightly and weekly tiers and the clean run.
  - jdk26u's tree at the pinned commit is fetched once per host, by pin, into the main checkout's `.tmp/`. Its own git object ids
    are the pin, so the tools' existing commit checks keep working.
  - The build tree, the JDK image and the frozen JVM stay the oracle tier's reference, absent where they are not.
  - Committing the tree instead (JDO1 (c)) costs about 79 MB of xz in git (whole tree) or about 60 MB (a slice), and again at each
    jdk26u sync. Moving the readers to the oracle tier (JDO1 (a)) would take Java's conformance check and repr/java's corpora out
    of the gate.
- **Plan: JO1-JO5, about 5.5-7.5 working days plus two nights of proof.** By the arm64 calibration that is probably 2-3 calendar
  days with agents. Two of the changes move `gate_key` (one resolver library in `bin/lib`, `bin/lib/frozen.bash`). They wait for a
  change that moves it anyway (JDO10).

## 1. The measured inventory

Tiers: **E** essential, **F** full (with the nightly rotations), **W** weekly, **O** oracle, **H** by hand. What is read:
**src** (`src/*/{share,unix,linux}/classes`, `src/*/share/data`), **make** (`make/jdk/src/classes`, `make/langtools`,
`make/data`), **test** (jdk26u's `test/`), **build** (the build tree's generated files: `spec.gmk`, `support/gensrc`, exploded
modules, jmods, `images/jdk/lib/ct.sym`, the compile command lines), **JVM** (`images/jdk`'s `java`/`javac`, or the frozen jar on
it), **git** (`git -C $JDK rev-parse HEAD`/`status`: the pin check).

### 1.1 Essential tier

| # | Step | Reads | Why | Without jdk26u |
|---|---|---|---|---|
| E1 | `jrt-derive` (`bin/jrt-convert derive --check`) | src: 108 files of 13 modules (2.7 MB; P1's strace) | proves each derived overlay of `overlay/jdk/java.base` is jdk26u's file with its asserted replacements (`test/jrt/derive.ae`, `JDK` default `/root/jdk26u`) | **fails** at once (P1: `Net.java (No such file or directory)`) |
| E2 | `java-check` (`--essential`, interp from `test/java/forms/`) | test: `jdk/java/util/Properties/{Bug6609431.properties,input.txt}` read by the running tests; `TEST.ROOT` stat'ed up each test's tree (231 paths) for jtreg's `test.root` | the tests' own data files; jtreg's properties (`jtreg_props`) | **2 tests fail** (P3: t05583, t05592 `FileNotFoundException`; the other 426 pass, `test.root` falling back to the file's directory) |
| E3 | `java-compiled` (`--essential-compiled`) | test: the same two files (11-06 audit) | as E2 | the same 2 tests fail (from the audit and the code; not re-run: it builds a program) |
| E4 | `j2g-edge`, `java-check`, `java-compiled`, `jrt-derive` (pin `jdk/javac/platform.sha256`) | the own platform's cache `ARBACE_GATE_EXES/platform-PIN20` (no jdk26u when present); ct.sym's cache key hashes `make/langtools/.../CreateSymbols.java` and `src/jdk.compiler/share/data/symbols` (`test/javac-platform/ctsym.bash`'s `ct_sym_key`) | javac on Arbace's platform and its `--release N` | passes with the cache present (P2: `j2g-edge verify` 2 m 13 s, its control as it must); the ct.sym key differs, so the link is skipped with a warning. **On a cache miss the platform cannot be made in the essential tier at all**: `own_build` needs javac's tool (`javac-tool`, full) and jdk26u's sources |
| E5 | pre step `outside` (`bin/gate --outside-pins`) | git: jdk26u's tracked files clean | queue 023: the keys know jdk26u by its pin, so a local edit must not hide | no failure: "no checkout at $jdk" |

`oracle-go`, `suite-go`, `suite-aot-essential`, `diffcheck`, `repr-java-closure` and `provenance` read nothing of jdk26u. The
first three have needed no JDK since 2026-11-30/12-01; `repr-java-closure` and `provenance` passed under P4.

### 1.2 Full tier (and its nightly rotations)

| # | Step (parts) | Reads | Why |
|---|---|---|---|
| F1 | `javac-tool` (build) | on a miss of the own platform's cache: src, all 68 modules (15,393 files with the committed generated-source pack); of ct.sym's: make (CreateSymbols) and `src/jdk.compiler/share/data/symbols` | the own platform is jdk26u's 68 modules compiled by javac on Arbace (JOP1-JOP8); the own ct.sym is CreateSymbols over the symbols data (JCS50 (b)) |
| F2 | `javac-verify` (`:jdk`) | src (javac's world, `jdk/javac/sources.txt`'s 2,220 share files, doclint), make (`make/jdk/src/classes`, `make/langtools/tools`, the interim tzdb), git; **build**: `spec.gmk` (`VERSION_NUMBER`, `VERSION_STRING`, `VERSION_SHORT`) and `support/gensrc/jdk.compiler`, `jdk.javadoc` (the generated files' reference, `generate`'s `generated.edn`; `sources` fails without a build tree) | `jdk/javac/` is the conversion of the pinned sources, byte for byte |
| F3 | `jrt-convert` (`verify`) | src (`jdk/sources.txt`'s 4,016 lines over 10 modules, `src/java.base/share/data`), make (the generators, `make/data/cldr`: 937 files), git; no build tree with the own pin (JOP5) | `jdk/forms`, `jdk/data` are the conversion of the pinned sources |
| F4 | `java-read`, `java-interp`, `java-classes`, `java-print`, `java-compiled-full` (6 parts each: jdk-run, jdk-other, langtools-run, hotspot-compiler, hotspot-runtime, jls), `java-diagnostics` (langtools-diagnostics), `java-forms-verify`, `java-held` | test: the jtreg tests in place (the 11-06 audit's union: 5,945 files, 20 MB, 2.1 MB as xz), the golden files of langtools' diagnostics tests (3,200 paths), git (`check_pin`) | Java's conformance check reads the tests where they are (JC1) |
| F5 | `repr-java-parse` (jdk, javac, jdk26u, mutants, tests), `repr-java-attr` (jdk, javac), `repr-java-front` (javac), `repr-java-nojavac` (javac), `repr-java-roundtrip` (jdk) | src: the jdk corpus's originals (`bin/lib/repr-java/originals.bash`, rebuilt by jrt-convert's sources and generate steps, keyed by jdk26u's HEAD and status), javac's sources, all 68 modules (14,132 paths), 8,000 mutants of 4,000 files; test: every Java file of `test/` (51,512 paths at 11-06) | repr/java's native parser, attribution and printer against javac on Arbace over real code |
| F6 | `suite-aot`, `suite-go-xml` | src: java.xml (`bin/java-project`'s `:jdk-extra`, `jdk_sources`: the tree at the pin, clean in `src/java.xml`) | the suite's XML namespaces take java.xml as the program's world extension (round 53) |
| F7 | `java-project` (`bin/java-project test`) | src: java.xml (its `:jdk-extra` control) | A15's tests |
| F8 | `gate-tests` (`:jdk`) | **JVM**: `test/gate/frozen-test.bash` sources `bin/lib/frozen.bash`, which runs `arbace_use_java26` (`java -version`) when sourced | the frozen jar's path logic, tested on fabricated trees |
| F9 | the clean run's pre step `pins` (`bin/gate --pins`) | git (jdk26u at the platform's commit), the platform, **JVM** (`FAILED: no JDK 26 ... the reference javac`), the frozen jar's pin | §7 of GT7: what a clean run takes from outside its clone |

`repr-java`, `java-fixtures`, `repr-java-platform`, `programs` and `fixpoint` read no jdk26u today. The first two read `images/jdk` in
the 11-06 audit, before the JVM-free gate. The fixpoint was never on the list: `bin/arbace-go`'s header says "no JVM, javac or
jdk26u's checkout".

### 1.3 Weekly tier

| # | Step | Reads | Why |
|---|---|---|---|
| W1 | `javac-platform-rebuild` | make (the 16 modules' generators and `make/data`), src; then the platform again from src | JOP3 (a)'s weekly fixpoint of the own platform |
| W2 | `javac-ctsym-rebuild` | make (CreateSymbols), `src/jdk.compiler/share/data/symbols` | the own ct.sym made afresh, byte for byte the pin |
| W3 | the `:weekly` parts `repr-java-front.jdk`, `repr-java-nojavac.jdk` | src and make (the originals) | as F5 |

### 1.4 Oracle tier (by design)

| # | Step | Reads |
|---|---|---|
| O1 | `j2g-edge-jvm`, `javac-edge-jvm`, `oracle-go-jvm`, `repr-java-suite-jvm` (`:frozen :jdk`) | JVM: the frozen jar of `arbace-for-java-26-v4` on `images/jdk` |
| O2 | `javac-classes` (`:jdk`) | JVM (the JDK's javac), src |
| O3 | `javac-ctsym-oracle`, `javac-platform-oracle` (`:jdk`) | build: `images/jdk/lib/ct.sym`, exploded modules, jmods, `support/gensrc`, the command lines |
| O4 | `java-sources-oracle` (hosts `[:stage0]` alone) | git and test (`check_pin`; the source sets against the JDK's record). **Not absent where jdk26u is missing**: it would fail |

`test/gate/plan.ae` (ORS1 (a)) makes an oracle step absent where one of its hosts' identities is `none`. `:jdk` is `none` when
neither `java` nor `javac` resolves under `ARBACE_FROZEN_JAVA_HOME` or the image (`bin/lib/gate-run.bash`). O1-O3 are therefore
optional already; O4 needs a host of its own (JDO7).

### 1.5 By hand

Regenerating data jdk26u is the source of: `bin/jrt-convert update`, `casefolding`; `bin/javac-vendor convert`, `platform-own`,
`platform-pin`, `gensrc`, `descriptors`, `platform-build`, `platform-gensrc`, `ct-sym-build`, `xml-closure` (build tree),
`classes` (JDK javac); `bin/repr-java check --jdk` (68 modules, `test/repr/java/expected/jdk26u.sha256`), `read-jdk`; `bin/java-check
--record-ref` (the JDK's runs of the tests), `scan`, `verdicts`, `sources --record`; `bin/corpus-dedup`. Recording with the JVM:
`bin/oracle record`, `harvest`; `bin/j2g-edge update --jvm`; `bin/jrt testdata|manifest|standins|provides`, `bin/jrt deflate --record`,
`bin/jrt-coverage`; `bin/bytecode-check --record` (HotSpot's verifier); `bin/j2g-check`, `bin/j2g-evalproof`, `bin/net-check`;
`bin/clojure-tests`' baseline (Clojure's suite on the JVM). C++'s `hotspot` and `hotspot-x86-linux` corpora (`test/cpp/corpora.edn`,
`bin/repr-cpp roundtrip-corpus`, `hotspot-flags`): `src/hotspot` with the build tree's generated headers and compile command lines,
in no gate step. Building jdk26u itself takes the boot JDK `openjdk25-jdk` (doc/ALPINE.md). The frozen jar is built from its tag on
the JDK (`frozen_jar`).

Each of these is a recorder or an oracle; its output is committed (`jdk/`, `jdk/javac/`, `test/java/ref-jdk26.edn`,
`test/oracle/expected/`, `jdk/edge.edn`'s kept orders, `test/jrt/deflate-jdk26.edn`, `test/bytecode/expected.edn`,
`test/baseline-results.edn`, `test/repr/java/suite-jvm.edn`, `jdk/javac/platform-records/`). "Fully optional" leaves them where
they are: they need jdk26u, or a JDK, to record again, as the oracle tier does.

### 1.6 The probes

| | Command | Result |
|---|---|---|
| P1 | `JDK=/nonexistent/jdk26u bin/jrt-convert derive --check`; then under `strace -f -e trace=openat,execve` with the default | fails in 3.6 s naming `/nonexistent/jdk26u/src/java.base/share/classes/sun/nio/ch/Net.java`; with the checkout passes in 8.6 s reading 108 `.java` files (41 of java.base, 32 of java.management, 15 of java.net.http, ...) |
| P2 | `strace -e trace=%file` of `bin/j2g-edge verify` with `J2G_EDGE_ASKED` the gate build's two question files, `JDK` and `ARBACE_FROZEN_JAVA_HOME` nonexistent | passes (2 m 13 s, `jdk/edge.edn` the platform's answer, the control differing); the only jdk paths it tried were ct.sym's key inputs `.../CreateSymbols.java` and `.../symbols` |
| P3 | `bin/java-check --essential --jobs 4` under `strace -e trace=%file`, then `--only` five tests with `JDK=/nonexistent/jdk26u` | 428 tests in 524 s (426 pass, 2 differ, 1 fail; the fail an F6 test without javac's tool in the worktree); jdk26u opened: the two Properties files, and 231 `TEST.ROOT` stats; without jdk26u t05583 and t05592 fail with `FileNotFoundException`, t03208, t03568, t05585 pass |
| P4 | `bin/repr-java closure-check`, `bin/provenance-check` with `JDK`, `JDK_SRC`, `ARBACE_FROZEN_JAVA_HOME` nonexistent | both pass (24 s, 0.4 s) |
| P5 | `test/gate/frozen-test.bash` with `JDK` and `ARBACE_FROZEN_JAVA_HOME` nonexistent | "frozen-test: 2 failed" (passes with them) |
| P6 | sizes, §3.2 | |

Not probed: the full tier's steps (each needs javac's tool and minutes to hours at 3-45 GiB). Their reads are the code's and the
11-06 audit's.

### 1.7 Counts

| Tier | Steps that read jdk26u or run a JDK | Fail without them today |
|---|---|---|
| Essential | 3 read (E1-E3); 4 depend on a platform only the full tier can make (E4); 1 pre step reports (E5) | 3 (E1-E3) |
| Full | 20 steps (F1-F8: 11 parted, 50 parts), the clean run's `pins` (F9) | all 20, and the clean run |
| Weekly | 2 steps and 2 weekly parts (W1-W3) | all |
| Oracle | 8 (O1-O4) | 1 (O4); 7 are absent |
| By hand | about 25 commands (§1.5) | by design |

## 2. What "fully optional" can mean

- **(a) Move the readers.** Every step that reads jdk26u moves to the oracle tier (absent where jdk26u is). Cheap (about 1 day), but
  the full tier loses Java's conformance check (F4: the REAP Java cells' records), repr/java's corpora (F5), the verifies of `jdk/`
  and `jdk/javac/` (F2, F3), the platform's rebuild (W1) and the suite's java.xml (F6). Java's maturity and the cells' freshness
  then hang on a by-hand tier. The essential tier still fails on a fresh host (E1-E4).
- **(b) Fetch by pin.** A host with no `/root/jdk26u` and no JDK passes essential, full, nightly, weekly and the clean run.
  jdk26u's tree at the pinned commit is fetched once into the main checkout's `.tmp/`, shared by the worktrees and the clean clone,
  as Scheme's corpora and Rust's and C's tarballs are. The build tree, the JDK image and the frozen JVM stay the oracle tier's,
  absent where missing. The essential tier reads the fetched tree, or (JDO4 (b)) needs no fetch at all.
- **(c) Committed data.** As (b), but the tree, or the slice the gate reads, is committed: about 79 MB of xz for the whole tree
  (70,787 files, 712 MB), about 60 MB for a slice. No network, ever. The cost is the repository's size, 616 MB today of which the
  seed's tarballs are 412 MB (the user's "GitHub size and the seed": release assets "decide later"), and the same again at each
  jdk26u sync. LICENSE.md would cover jdk26u's text in the tree (GPL-2.0 with the Classpath Exception, as `jdk/`'s forms are).
- **(c')** Not even the sources as data: the checks that read them replaced by records (the platform shipped as class files, every
  test's forms committed, repr/java's corpora checks dropped). That loses what those checks prove, that the committed forms are the
  conversion of the pinned text. About 10-15 days, not recommended.

**Recommended: (b)**, with JDO4 (a) (the essential tier reads the fetched tree like the Scheme corpora).

## 3. The way out, item by item

### 3.1 The tree, fetched by pin (all of E1-E4, F1-F7, W1-W3, O2, O4)

One resolver, `bin/lib/jdk26u.bash`'s `jdk26u_root`. It returns, in this order:

1. `$JDK` when set;
2. `/root/jdk26u` when its HEAD is the platform's pinned commit;
3. the main checkout's `.tmp/jdk26u/<commit>` when it is there and verified;
4. otherwise it fails, naming `bin/jdk26u fetch`.

`bin/jdk26u fetch|check|path` does the fetch. JDO2 (a) is a shallow `git fetch --depth 1` of the pinned commit from
`https://github.com/openjdk/jdk26u` into a bare repository, then a work tree of it. Git's own object ids are the pin: the commit,
already in `jdk/javac/platform.sha256` and `provenance.edn`, and its tree id, to be recorded beside it. `check` recomputes the tree
id of what is there, so the same check works for a fetch, the local checkout, an archive or a mirror (JDO2 (b), (c)).

The 24 scripts that default `${JDK:-/root/jdk26u}` or `JDK_SRC` take the resolver. So do the three `.ae` defaults:
`test/jrt/derive.ae`, `test/jrt/standins.ae` and `test/gate/audit.ae`. The 16 `git -C "$jdk" rev-parse HEAD` checks stay as they
are, since the fetched tree is a git work tree at the same commit (JDO3 (a)).

The gate exports `JDK=$(jdk26u_root)` to the steps that pin the platform. `outside` and `--pins` check the resolved tree. The
audit's outside rules (`test/gate/audit.ae`) accept the resolved root. `test/gate/caches.edn` gets a row for `.tmp/jdk26u` (never
pruned while pinned).

- Measured: a shallow clone of the commit is 154 MB of `.git` here, so about 150 MB to download. The work tree is 712 MB.
- Estimate: 2-3 days, with a fake-tree test, CLAUDE.md, doc/ALPINE.md ("What apk does not provide").
- Risk: GitHub serves a shallow fetch of a reachable commit by its id. This is not verified here (no network allowed); JDO2 (b)'s
  archive is the fallback. Some `.tmp` key derivations change once: the jdk originals' key hashes the path and `git status`, so the
  originals rebuild once.

### 3.2 Sizes (P6)

| Part | Raw | xz -6 |
|---|---|---|
| the whole tree at the commit (`git archive`) | 712 MB, 70,787 files | 78.7 MB |
| src classes and data, `make/jdk/src/classes`, `make/langtools` | 214 MB | 26.1 MB |
| `make/` | 77 MB | 6.4 MB |
| `test/` | 308 MB | 28.1 MB |
| the jtreg files the Java levels read (11-06 union) | 20 MB, 5,945 files | 2.1 MB |
| `src/hotspot` (C++'s by-hand corpus) | 59 MB | 8.2 MB |
| E1's 108 files | 2.7 MB | 0.38 MB |

A slice (the gate's reads) would be about 60 MB of xz. The whole tree costs 19 MB more and keeps every directory whole. That matters
because tests list their own directories and C++'s hotspot corpus reads the tree whole. It also keeps the git checks unchanged
(JDO3).

### 3.3 Per item

| Item | Way out | Days | Risk |
|---|---|---|---|
| E1 `jrt-derive` | the fetched tree (§3.1) | in §3.1 | none beyond §3.1 |
| E2, E3 the two data files, `TEST.ROOT` | the fetched tree; with JDO4 (b): the two files and each essential test's `test.root` committed beside its forms (`test/java/forms/ID/`) | 0.5 (JDO4 (b)) | a test whose output names `test.root` (masked already: `mask_dirs`, `$jdktest/`) |
| E4 the ct.sym key | key the own ct.sym by the pin (the commit and tree id) and `ct-sym-build.edn`, not by reading two jdk26u paths; a platform miss in the essential tier fails with a message naming `javac-tool` (it cannot be built there) | 0.5 | the key moves once (a minute's ct.sym) |
| E5 `outside` | checks the resolved tree (its tree id) | in §3.1 | - |
| F1, W1, W2 the platform, ct.sym | the fetched tree | in §3.1 | none: they read src, make, symbols only |
| F2 `javac-verify`'s build tree | records in place of the live reference, as the edges went. The version strings from `jdk/javac/platform-gensrc.edn` (as `bin/jrt-convert` does with the own pin). The generated files judged against the own pin's `gensrc/jdk.compiler` line and the committed pack (as `platform-rebuild`'s `gensrc_judge_pin`), with jdk.javadoc's doclint bundles added to the pack or recorded. The build tree's comparison moved to the oracle tier (into `javac-platform-oracle`, or a step of its own). `:jdk` off the step | 1-1.5 | the pack holds only the 16 platform modules' generated sources: doclint's bundles need a record of their own (to verify) |
| F3 `jrt-convert` | the fetched tree | in §3.1 | - |
| F4 the Java levels | the fetched tree; `check_pin` unchanged | in §3.1 | records hold `$jdktest`-relative paths already (CSP5); a test reading a file's mode or mtime (git's checkout gives 644/755 and the fetch time, as today's checkout does) |
| F5 repr/java's corpora | the fetched tree (`judge_jdk_paths` on the resolver) | in §3.1 | - |
| F6, F7 java.xml | the fetched tree (`jdk_sources`' pin check unchanged) | in §3.1 | - |
| F8 `gate-tests` | `frozen-test.bash` gives `frozen.bash` a fabricated JDK, as it fabricates the jar; or `frozen.bash` checks Java 26 in `frozen_java`, not when sourced; `:jdk` off the step | 0.5 | `frozen.bash` is in `gate_key` (JDO10) |
| F9 the clean run's `pins` | jdk26u by the resolved tree's tree id; the JDK 26 and the frozen jar's pins only with `--oracle` | 0.5 | a clean run's record without `:system-jdk` (`test/gate/clean-*.edn`'s reader: to check) |
| O4 `java-sources-oracle` | a host `:jdk26u` in `:host-ids` (identity: the commit and the tree id; `none` when no tree resolves): absent, not failed | 0.25 | - |
| O1-O3 | unchanged: absent where `:jdk` is `none` | 0 | - |
| H | unchanged; they take the resolver's tree where they read sources | in §3.1 | - |
| doc/ALPINE.md | `openjdk25-jdk` and the jdk26u build only for the oracle tier and the recorders | in §3.1 | - |

## 4. What stays in the oracle tier, by design

- The frozen JVM (O1): the reference that records `test/oracle/expected`, `jdk/edge.edn`'s kept HotSpot orders and the suite's
  `suite-jvm.edn`.
- The JDK's javac (O2): javac on Arbace's class files byte for byte against it.
- The build tree (O3): the own platform and ct.sym against the build's, `platform-build.edn` and `platform-gensrc.edn` derived afresh,
  and (§3.3, F2) javac's generated sources against `support/gensrc`.
- The JDK's runs of the tests (`--record-ref`, `--judge --oracle`) and every other recorder (§1.5).
- Building jdk26u (boot JDK 25) and the frozen jar.

A host without them runs these as `absent`. The user's rule since ORS1 (a): no key, no run, no failure.

## 5. The plan

| Milestone | Work | Exit criteria | Days |
|---|---|---|---|
| JO1 the tree by pin | `bin/lib/jdk26u.bash`, `bin/jdk26u fetch\|check\|path`, the tree id beside the commit (`jdk/javac/provenance.edn` or a pin file), the resolver in the 24 scripts and 3 namespaces, the gate's `JDK` export, `outside`, the audit's rule, the caches row, docs | with `/root/jdk26u` hidden (bubblewrap: `--tmpfs /root/jdk26u`), the P1-P4 probes pass on a fetched tree; a fake-tree test (a wrong tree id refused); `bin/gate --plan`, `--full --plan` unchanged in decisions | 2-3 |
| JO2 the essential tier settled | E4's ct.sym key on the pin; a platform miss names `javac-tool`; with JDO4 (b) the essential data committed | P2 and P3 with jdk26u hidden: 428 essential tests as with it; `jrt-derive` passes | 0.5-1 |
| JO3 the build tree out of the full tier | F2 (records in place of `spec.gmk` and `support/gensrc`), the comparison in the oracle tier | `bin/javac-vendor verify` passes on a fetched tree with no `build/`; the oracle step finds the same files equal | 1-1.5 |
| JO4 no JDK outside the oracle tier | F8, F9, O4's host, doc/ALPINE.md | `test/gate/frozen-test.bash` and `--pins` pass with no JDK; `bin/gate --oracle --plan` lists O1-O4 absent with jdk26u and the JDKs hidden | 1 |
| JO5 the proof | in a bubblewrap namespace masking `/root/jdk26u`, `/usr/lib/jvm` and `/usr/bin/{java,javac,javap,jar,jshell}`: the essential gate, then `bin/gate --full --clean` and `--weekly` (nights); the audit's paths | every tier passes; no read of `/root/jdk26u`, a JDK path or `images/jdk` in any `.paths` of the clean run; the scores unchanged (`bin/crops-score --judge --strict`) | 1 (work) + 2 nights |
| **Total** | | | **5.5-7.5 days, 2 nights** |

JO1 comes first; JO2-JO4 are independent after it. Only JO1 (the resolver in `bin/lib`) and JO4 (`bin/lib/frozen.bash`) move
`gate_key`. Done together in one key window, that is one rebuild. With JDO1 (c) instead, add 1-2 days (the pack, its pin, LICENSE.md)
and 60-79 MB per jdk26u sync.

What the user gets:

- a second host (the Mac, a fresh VM) can run Java's whole gate with no 5 GB build tree and no JDK;
- the clean run no longer depends on this host's `/root/jdk26u`;
- the essential gate stops failing on a host that lacks it.

It does not make jdk26u removable from this host: the oracle tier and `/root/alliin` (its CLAUDE.md names `/root/jdk26u`'s image
and `src.zip`) still read it.

## 6. Proposals for the user's decisions

- **JDO1, the definition.** (a) move the readers to the oracle tier; **(b) fetch the pinned tree** (recommended); (c) commit it;
  (c') records only.
- **JDO2, the fetch's source.** **(a) a shallow git fetch of the pinned commit from github.com/openjdk/jdk26u, checked by its commit
  and tree id** (recommended); (b) GitHub's archive of the commit, checked by recomputing the tree id (GitHub's archive bytes are not
  stable, so the bytes are not the pin); (c) Arbace's own tarball as a release asset, pinned by SHA-256, decided with the seed's
  release assets. Any of them needs the user's go-ahead for the download (the rule for clones and downloads).
- **JDO3, what is fetched.** **(a) the whole tree at the commit** (recommended: the git checks unchanged, tests' directories whole,
  C++'s hotspot corpus included; 79 MB xz, 712 MB unpacked); (b) a slice made by a script (about 60 MB, its own digest, every reader
  held to it).
- **JDO4, the essential tier.** **(a) it reads the fetched tree, as Scheme's essential steps read their fetched corpora**
  (recommended); (b) it needs no fetch: the two data files and each essential test's `test.root` committed beside the forms, and
  `jrt-derive` moved to the full tier (or its 108 base files, 0.38 MB xz, committed). Either way a fresh host's essential tier needs
  the full tier's `javac-tool` once for the platform (E4).
- **JDO5, javac-verify's build tree.** **(a) records** (version strings from `platform-gensrc.edn`, the generated files against
  the own pin and pack, the build comparison in the oracle tier) (recommended); (b) keep `:jdk` and the build tree in the full tier.
- **JDO6, the JDK outside the oracle tier.** **(a) none**: `gate-tests` on a fabricated JDK, the clean run's JDK and jar pins under
  `--oracle` only (recommended); (b) keep.
- **JDO7, the oracle steps that read jdk26u's tree.** **(a) a host `:jdk26u`** so `java-sources-oracle` is absent where no tree
  resolves (recommended); (b) leave it failing.
- **JDO8, the proof.** **(a) bubblewrap on this host masking the checkout and the JDKs, a clean run and a weekly** (recommended;
  `bubblewrap` is installed); (b) a fresh second host (the Mac's VM, a new VM); (c) both.
- **JDO9, when.** (a) after the goal and the Ghidra demo, as the new crops are parked; **(b) JO1-JO4 as light day work beside them,
  JO5 at the next clean run** (recommended: no step above needs more than 3 GiB by day); (c) now, before anything else.
- **JDO10, the key window.** **(a) with the next change that moves `gate_key` anyway** (as JOP11 (a)); `bin/lib/jdk26u.bash` listed
  out of `gate_key` with the libraries no build reads (queue 111), so later edits rebuild nothing (recommended); (b) its own rebuild.

## As built: JO1, JO2 (2026-12-02)

Branch `jdk-optional-1202` from `c51bf4b40` (the survey and the user's decisions). Light day work (JDO9 (b)); the gate was not run,
only its `--plan` forms and the checks below as targeted commands.

### JO1, the tree by pin

- **The pin.** `bin/lib/jdk26u.bash` holds it as git's own object ids: `JDK26U_COMMIT` `baf63fbe42b8758448fee570a9d9bb914272d259`
  (the commit `jdk/javac/platform.sha256` names; `bin/jdk26u check` refuses the two out of step) and `JDK26U_TREE`
  `6620560f9141cd8d5f42152b03fa7232d720fc76`, its tree id. The tree id lives in the library, not in `platform.sha256`: a line there
  would change the platform's pin, so every provenance file's reader hash and the 37 steps that pin it.
- **The resolver.** `jdk26u_root`: `$JDK` when set; else the local checkout (`ARBACE_JDK26U_CHECKOUT`, default `/root/jdk26u`) when
  its HEAD is the pinned commit; else `jdk26u_store/COMMIT` when its stamp `COMMIT.verified` (written by `bin/jdk26u fetch` or `check`)
  names the commit and tree id and its HEAD is the commit; else status 1 naming `bin/jdk26u fetch`. `jdk26u_dir` is the quiet default
  of the scripts whose verbs read jdk26u only in part: the resolved tree, else the fetched tree's place. The store is
  `ARBACE_JDK26U_STORE`, else the main checkout's `.tmp/jdk26u`, which a worktree and a clean run's clone find by their path (as
  Scheme's corpora).
- **`bin/jdk26u fetch|check|path|test`** (`make jdk26u-fetch`, `jdk26u-check`). `fetch [--from SRC]`: `git init`, one `git fetch
  --depth 1 --no-tags` of the commit from `https://github.com/openjdk/jdk26u` (or a local repository or mirror, JDO2 (c)) into
  `COMMIT.part` under the store's lock, a detached checkout, moved to `COMMIT`, then checked and stamped. `check [DIR]`: a git work
  tree by its HEAD, its tree and `git --no-optional-locks status` (no lock, nothing written: `/root/jdk26u` is read-only); a directory
  without `.git` (an archive unpacked, JDO2 (b)) by the tree id of its files through a scratch index. `test`: the fake-tree test on a
  fabricated repository, no network (`test/gate/jdk26u-test.bash`, so `gate-tests` runs it): the fetch from a local repository, the
  resolver's order, an archive by its tree id, and the negative controls (a changed file in a work tree and in an archive, a wrong tree
  id, a stamp of another tree id, a wrong commit, a pin out of step with `platform.sha256`), 13 checks.
- **The fetch, done once here.** 2026-12-02, 49 s: commit `baf63fbe42b8`, tree `6620560f9141`, 143.9 MiB of pack (154 MB of `.git`),
  714 MB of files, 868 MB in all at `/root/arbace/.tmp/jdk26u/baf63fbe42b8758448fee570a9d9bb914272d259`. Against `/root/jdk26u`: the
  same 70,787 tracked files, the same `git ls-files -s` (paths, modes, blobs) and the same SHA-256 of every file's bytes; the tree ids
  equal. GitHub served the shallow fetch of the commit by its id (the survey's open risk).
- **The users converted** (the survey's 24 scripts and 3 namespaces, as the code stands): `bin/corpus-dedup` (its pin from the library,
  not `bin/java-check`'s text), `bin/java-check` (`pin=$JDK26U_COMMIT`), `bin/java-project`, `bin/javac-vendor`, `bin/jrt` (`standins`,
  `provides`), `bin/jrt-convert`, `bin/lib/repr-java/{originals,platform,judge}.bash` and the documented defaults of `check`,
  `parse-check`, `front-check`, `roundtrip`, `bin/lib/repr-cpp/pp-check` (only for the HotSpot corpora) and `hotspot-flags`, the
  casefolding and java-project tests, `bin/gate` (`outside`, the pins' fallback), `bin/lib/gate-run.bash` (the export). `jrt.derive`
  and `jrt.standins` no longer default to a path: their callers pass the resolved `JDK`, and they refuse to run without it.
  `test/gate/audit.ae` takes the exported tree. Left as they were: `bin/lib/java26.bash`, `bin/lib/frozen.bash` and the `:jdk` host's
  image path in `gate-run.bash` (JO4's), `bin/gate --pins`' jdk26u and JDK lines (F9, JO4's), the 16 `git -C "$jdk" rev-parse HEAD`
  checks (JDO3 (a): the fetched tree is a work tree at the commit), the serialization tests' Java comments, a docstring of
  `arbace/repr/java.ae`.
- **The gate.** `gate_env` exports `JDK` as the resolver gives it, once for every step and the audit (none resolved: left unset, the
  reading steps fail naming `bin/jdk26u fetch`). The survey said "to the steps that pin the platform"; every step gets it, the same
  path the tools would resolve themselves. The `outside` pre step holds the resolved tree to the pin's commit and tree id and to no
  change of its tracked files (no tree: reported, no failure). The audit's outside rule takes the exported tree; a read under the local
  checkout while the gate resolved another tree fails (`javac-platform-test.bash` section 8). `test/gate/caches.edn`: `.tmp/jdk26u`,
  `:keep`.
- **The keys (JDO10 (a)).** `bin/lib/jdk26u.bash` is out of `gate_key`, `gate_rest_key`, `arbace_javac_key`, `arbace_javac_rest_key`
  and the audit's host coverage (`:gate`, `:javac`, `:prog`, `:javac-prog`). `gate.plan` keys it with the pin
  `jdk/javac/platform.sha256` (a step that pins the platform gets a `pin ... bin/lib/jdk26u.bash` line), and the audit counts it as
  declared there. Two steps read it without that pin and declare it: `gate-tests` (with `bin/jdk26u` and `platform.sha256`) and the
  `:java-judge` group (`bin/java-check` sources it at its top). `bin/javac-vendor` and `pp-check` read it only when `JDK` is unset.

### JO2, the essential tier settled

- **E4, ct.sym's key on the pin.** `ct_sym_key` (`test/javac-platform/ctsym.bash`) hashes `jdk26u COMMIT TREE` and the two paths in
  place of reading `CreateSymbols.java` and the symbols' data: git's tree id names every byte of both. The key moves once. So that the
  essential steps do not lose `--release N` until the full tier's `javac-tool` makes the new key's file, `ct_sym` (the link, never the
  making or `ct-sym-own --check`) takes a made `ct-sym-*/ct.sym` of the cache whose SHA-256 is the pin's (`ct_sym_pinned`); the pin is
  the bytes, which `ct_sym` checks either way.
- **A platform miss names `javac-tool`.** `own_cache` (`test/javac-platform/own.bash`) fails at once where it cannot build (no javac's
  tool `JAVAC_EXE`, no jdk26u sources, or `JAVAC_VENDOR_PLATFORM_BUILD=0`): "the full tier's javac-tool step builds it once per pin".
  Before, the essential tier went into `own_build` and failed there, or ran it for 35-40 minutes where a tool happened to be.
- **JDO4 (a).** The essential steps read the fetched tree through the resolver and the gate's `JDK`; nothing is committed beside the
  forms.

### The exit criteria, as run

The checkout hidden by `bwrap --dev-bind / / --tmpfs /root/jdk26u`, `JDK` unset, so the resolver falls to the fetched tree. Probes
on main's stage 0 (`ARBACE_HOST_EXE`) and next's gate executable (`ARBACE_GATE_CACHE` `.tmp/gate-exe/cf7c396288186d1a505b`).

| | Command | Hidden | Present |
|---|---|---|---|
| P1 | `bin/jrt-convert derive --check` (E1) | 111 overlays, 0 not as derived; under strace 108 `.java` files of the fetched tree opened, none of `/root/jdk26u` | the same |
| P2 | `bin/j2g-edge verify` with the gate build's two `edge-asked.edn` | passed in 39 s, its control as it must; ct.sym linked through `ct_sym_pinned`, no warning; jdk paths touched: the fetched tree's `.git` and the resolver's stat of `/root/jdk26u/.git` | (the survey's P2) |
| P3 | `bin/java-check --essential --jobs 4 --save`, then `--judge --essential` | 428 of 428 pass (t05583 and t05592 among them), 428 as recorded, the three controls as they must, 90 s | (the survey's: 426, the two Properties tests failing without the tree) |
| P4 | `bin/repr-java closure-check`, `bin/provenance-check` | pass | pass |
| | `bin/jrt provides --check`, `test/gate/casefolding-test.bash`, the originals' and judges' resolution | pass; the fetched tree | pass; `/root/jdk26u` |
| | `bin/javac-vendor platform DIR` | the own platform linked, 68 modules the pin's, ct.sym linked | |
| | a platform miss (`ARBACE_GATE_EXES` empty, no tool) | fails at once naming the javac-tool step | |
| | `outside_pins` (extracted from `bin/gate`) | the fetched tree at the pin | `/root/jdk26u` at the pin; a tree at another commit (`JDK=`) FAILED |
| | `bin/jdk26u check` | the fetched tree's commit and tree id | `/root/jdk26u`'s |

Tests: `bin/jdk26u test` (13 checks), `judge-env-test` (the defaults now the resolver's), `judge-jdk-test`, `judge-front-test`,
`caches-test --coverage`, `claude-md-test`, `make check-makefile` pass. `javac-platform-test`'s three new audit checks pass; its
`own-pin?` check and `judge-parse-test`'s two checks of unrecorded counts fail at the base commit too (stale expectations: the
platform's own pin, `parse-check-diagnostics.edn` now recording `tests`), unchanged here.

The plans: `bin/gate --plan` and `--full --plan` (on a stage 0 of this seed copied from the `next` worktree), against the same plans of
the base commit `c51bf4b40` (a clone in the worktree's `.tmp/`, the shared store), both on the main checkout's store of passes. The
same steps (60 essential, 397 full), the same `absent` (arm64-host; with `--full` a64i-goroot too), the same 20 crop subsets deferred to
the night. What differs is only key movement: essential 1 run and 30 skipped at the base, 23 run, 1 after and 7 skipped here, and
`cpp-runtime` and `cpp-ppref` built because `cpp-essential` runs (C++'s crop paths); full 305 run and 30 skipped at the base, 321 run
and 7 skipped here, seven essential checks `covered` instead of run (c-dg-essential, cpp-check-essential, goi-aot-essential, goi-check,
java-compiled, programs, suite-aot-essential: their subsumers now run). No table error.

### Which keys move

- `gate_key` and `gate_rest_key` (`bin/arbace-go`, `bin/jrt`, `bin/lib/javac-key.bash`): the executables' builds, every check on
  `:gate` and `:prog`.
- `arbace_javac_key` and `arbace_javac_rest_key` (`bin/javac-vendor`, `bin/jrt`, `bin/arbace-go`, `bin/lib/javac-key.bash`): javac's
  tool, its checks on `:javac` and `:javac-prog`.
- Every step that pins the platform (the resolver's line), or declares `:lib`, or the edited scripts and tests (`bin/java-check`,
  `bin/jrt-convert`, `bin/lib/repr-java/`, `test/jrt/`, `test/javac-platform/`, `test/gate/`); the four steps that key `:env JDK`
  (`env JDK=/root/jdk26u` in place of `unset`); C++'s crop paths (`bin/lib/repr-cpp/pp-check`, `hotspot-flags`) wake `cpp-essential`,
  `cpp-check-essential` and `cpp-c2j`. Not `arbace_runtime_key`; not the epoch (the steps read the same tree as before).
- ct.sym's cache key, once (`ct_sym_pinned` bridges it until `javac-tool` makes the new key's file).

### Left for JO5's night proof

- The essential gate, then `bin/gate --full --clean` and `--weekly`, in a namespace masking `/root/jdk26u` (and, with JO4,
  `/usr/lib/jvm` and the JDK's binaries): `bwrap --dev-bind / / --tmpfs /root/jdk26u -- bin/gate ...`. Every full-tier reader (F1-F7,
  W1-W3) has only been converted, not run on the fetched tree: `javac-tool` with a platform miss (`own_build` from the fetched
  sources), `jrt-convert verify`, Java's levels over the jtreg corpora, repr/java's corpora, `suite-aot`'s java.xml.
- The clean run's `.paths`: no read of `/root/jdk26u`; the resolver's stat of `/root/jdk26u/.git` happens in `gate_env`, before the
  steps, not in them.
- With JO3 and JO4 merged: `javac-verify` without the build tree, `gate-tests` and `--pins` without a JDK, `java-sources-oracle`
  absent by its host.
## As built: JO3, JO4

2026-12-02, branch `jdk-optional-jo34-1202` from `c51bf4b40` (the survey and `mac/next`), light day work (JDO9 (b)), beside JO1-JO2
(branch `jdk-optional-1202`). No step was run by `bin/gate`; the proofs are the targeted runs below, the build tree and the JDKs
hidden by bubblewrap (`bwrap --dev-bind / / --tmpfs /root/jdk26u/build --tmpfs /usr/lib/jvm`, which also leaves `/usr/bin/java`
and `javac` dangling links; `--tmpfs /root/jdk26u` for the whole tree).

### JO3: the build tree out of the full tier (F2, JDO5 (a))

- **Two records replace `javac-verify`'s reads of the build tree.**
  - The version strings of `version.properties` (`spec.gmk`'s `VERSION_NUMBER`, `VERSION_STRING`, `VERSION_SHORT`) come from
    `jdk/javac/platform-gensrc.edn`'s value records, as `bin/jrt-convert` takes `COPYRIGHT_YEAR` there. That file is already the
    oracle tier's to check (`platform-gensrc --check`). The provenance's `:gensrc` path takes its `:build`.
  - The reference of the generate step is **`jdk/javac/generated.sha256`** (new): sha256sum's line of each of the 26 files of the
    build's `support/gensrc` the step makes (jdk.compiler's 21 `.java` and `version.properties`, jdk.javadoc's 4 doclint bundles).
    `bin/javac-vendor generated-record` derives it from the build tree; `generated-record --check` derives it afresh and compares.
  - `generate` compares each output's SHA-256 with the record (`gen_verdict`), so `WORK/generated.edn` keeps its shape and
    verdicts. `JAVAC_VENDOR_ORACLE=1` (and the bootstrap) compares with the build tree's files and reads `spec.gmk`, as before.
  - `sources` reads the build tree only for the files copied from it (`gensrc_build`, empty since JFS52 (b)).
- **Not the pack.** The survey proposed judging against the own pin's `gensrc/jdk.compiler` line and the committed pack. The pack
  holds `.java` files alone (no `version.properties`), its lines digest whole modules (no verdict a file), and it is the own
  pipeline's output rather than the build's; a record of the build's own files keeps the step's verdicts file for file and the
  live comparison's meaning, at 31 lines.
- **New verbs** of `bin/javac-vendor`: `generate` (convert's generate step alone, the light part of `verify`: about 15 s and
  0.5 GiB on javac's tool) and `generated-record [--check]`.
- **Steps** (`test/gate/steps.edn`): `javac-verify` loses `:jdk` (hosts `[:javac :stage0]`; both records are in its `:repr-java`
  inputs, `jdk/`). `javac-platform-oracle`'s command adds `generated-record --check` (the oracle tier's live comparison).
- **Exit criterion.**
  - With `build/` hidden, `bin/javac-vendor generate` on javac's tool of next's key (`.tmp/gate-exe/javac-9ca3867c0195...`,
    `REPR_JAVA_EXE`) passed: 26 of 26 generated files equal to the record.
  - With the build tree, `JAVAC_VENDOR_ORACLE=1 bin/javac-vendor generate` found the same 26 equal: `generated.edn`'s verdicts and
    the generated files identical to the record run's. `generated-record --check` passed (26 files).
  - Negative control, by hand: one hash of the record changed, `generate` failed on `FlagsEnum.java :different`.
  - **Not run: the whole `bin/javac-vendor verify`** (a `:heavy` step, 9 GiB, on a javac's tool of the branch's key, which these
    changes move). For the night, in the namespace that hides the build tree:
    `bwrap --dev-bind / / --tmpfs /root/jdk26u/build -- env REPR_JAVA_EXE=$GATE_JAVAC bin/heavy-lock bin/javac-vendor verify`,
    or the gate's `javac-verify` (JO5's clean run). Its other reads (the own platform's cache, the sources) read no build tree.

### JO4: no JDK outside the oracle tier (F8, F9, O4; JDO6 (a), JDO7 (a))

- **F8, `gate-tests`.** `test/gate/frozen-test.bash` runs its `frozen_jar` cases on a fabricated JDK (`ARBACE_FROZEN_JAVA_HOME`:
  a `java` that prints `openjdk version "26"`, a `javac`), as it fabricates the jars. `bin/lib/frozen.bash` is unchanged, so
  `gate_key` does not move for JO4 (the survey's other way, the Java check moved into `frozen_java`, would have moved it).
  `gate-tests` loses `:jdk` (hosts `[:stage0]`).
- **F9, `bin/gate --pins`.** The system JDK (the reference javac) and the frozen jar are checked only with `--oracle`
  (`bin/gate --oracle --pins`). Without it a JDK is reported when it is there, none is "no JDK 26 here" and no failure, and the
  frozen jar is "the oracle tier's alone"; the record's `:system-jdk` version is then `absent`, `:frozen-jar` `oracle` (no reader
  of the clean records reads either).
- **O4, the host `:jdk26u`.** `test/gate/steps.edn`'s `:host-ids` gains `:jdk26u [[:require-dir "bin/jdk26u" "path"] [:lines "git"
  "-C" "{dir}" "rev-parse" "HEAD" "HEAD^{tree}"]]`: the tree JO1's resolver finds, by its commit and tree id; none where no tree
  resolves. The new item `:require-dir CMD ARG...` (`bin/gate`'s `gate_host_id`, `test/gate/crops.ae`'s `ops`): none when the
  command fails or prints no directory, else `{dir}`, its path in no identity (the fetched tree and `/root/jdk26u` at the pin are
  one host). `java-sources-oracle`'s hosts are `[:stage0 :jdk26u]`. `test/gate/crops-test.bash` tests the item (none for a
  failing command and for no directory, one identity for two paths with the same items, another for a changed item).
- **doc/ALPINE.md**: `openjdk25-jdk` and the jdk26u build named the oracle tier's and the recorders'; a paragraph under JDK 26.
- **Exit criteria.**
  - `test/gate/frozen-test.bash` with `/root/jdk26u` and `/usr/lib/jvm` hidden and `ARBACE_FROZEN_JAVA_HOME` naming nothing:
    passed (the base commit's copy: "frozen-test: 2 failed").
  - `bin/gate --pins` with the build tree and `/usr/lib/jvm` hidden: no JDK or jar line fails ("no JDK 26 here", "the frozen jar:
    the oracle tier's alone"); its output is the one with the JDK present but for the JDK's line. The run's status is 1 in this
    worktree for reasons of the worktree and the host, alike with the JDK: the crops' pin verbs need a stage 0 of the worktree's
    own (`arbace_host_exe`), and `bin/repr-cpp pins check` finds the host's clang not 23.1.5. A clean run's clone has its stage 0.
  - `bin/gate --oracle --plan` (on a stage 0 of the branch's seed copied into the worktree, and a temporary `bin/jdk26u` shim of
    JO1's interface, not committed): with everything present O1-O4's eight steps run; with `/root/jdk26u` and `/usr/lib/jvm`
    hidden all eight are `absent` (`j2g-edge-jvm`, `javac-edge-jvm`, `oracle-go-jvm`, `repr-java-suite-jvm`, `javac-classes`,
    `javac-ctsym-oracle`, `javac-platform-oracle` on `:jdk`; `java-sources-oracle` on `:jdk26u`).

### What moves, what is assumed

- **Keys.** `bin/javac-vendor` and `jdk/javac/generated.sha256` are in `arbace_javac_key`: the `:javac` host moves, so javac's
  tool is rebuilt once and every step on `:javac` reruns (the full tier's). `gate_key` and `gate_rest_key` do not move (no file
  of theirs changed). `bin/gate` is in no key; `test/gate/steps.edn`'s changes rekey `javac-verify`, `gate-tests` (its hosts and
  `test/gate/` inputs: `crops.ae`, `crops-test.bash`, `frozen-test.bash`), `javac-platform-oracle` and `java-sources-oracle`.
- **JO1's resolver, assumed.** The host `:jdk26u` runs `bin/jdk26u path` (§3.1's interface: prints the resolved root, fails when
  none resolves). Until JO1 merges, `bin/jdk26u` is missing on this branch, so `:jdk26u` is none everywhere and
  `java-sources-oracle` absent even where `/root/jdk26u` is. `bin/javac-vendor` still reads `${JDK:-/root/jdk26u}` for the sources
  (JO1 puts the resolver there).
