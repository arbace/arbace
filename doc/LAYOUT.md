# Layout: the reference (not binding)

This is the detail CLAUDE.md held before the fresh repository's trim (GG4, GGS17 (a), doc/GREAT-GREAT-SURVEY.md §5.2): the
as-built layout of the code, the tools, the gate and the crops, moved here verbatim but for the box's paragraphs (the box left at
the trim). **It is a reference, not the contract**: CLAUDE.md is binding, this file is not, and where they differ CLAUDE.md and the
code win. It describes; it does not instruct. Keep it in step with the code where cheap (test/docs/claude-md-test.bash checks its
lists against the code), and prefer each tool's header, README or spec, which it points at.

## The milestones before the cut (CLAUDE.md's "Direction", as of arbace-2026's final tag)

Direction:
- Two states of the art are frozen, each on a well-known branch advertised in the README, which
  takes fixes only (tags `-v2`, `-v3`...):
  - the JVM: `arbace-for-java-26` (tag `arbace-for-java-26-v1`, 2026-10-08), Arbace on Java 26,
    binary compatible with it;
  - Go: `arbace-for-golang` (tag `arbace-for-go1.27.1-v1`, 2026-10-11), Arbace as one static
    executable for Linux, its runtime and the part of jdk26u it needs translated into Go.
- The box, Arbace built with TamaGo as a guest of its own monitor (vendored from go-whim, a pilot
  Arbace no longer depends on), is two milestones on main
  (not freezes: no branch): on amd64 with /dev/kvm (tag `arbace-box-amd64-v1`, 2026-10-12) and
  on arm64 (tag `arbace-box-arm64-v1`, 2026-10-12): KVM/arm64, checked in an emulated aarch64
  VM, and Hypervisor.framework on an M2 Max (the bundle of arbace-2026's `bin/box-mac-bundle`, 42 of 42).
  `tools/mac-first/` is a program of its own beside it: two small guests on Hypervisor.framework, built and judged on Linux
  (`tools/mac-first/build.sh`), run by hand on a Mac.
- The standalone Arbace (doc/STANDALONE-SURVEY.md, D1-D13 decided), S1-S9 done, two milestones
  on main (tags, not freezes): the Go-hosted bootstrap (S1-S4): the seed is Arbace's Go program
  as Arbace printed it, the Go executable rebuilds itself, and the JVM stays only as the oracle's
  reference (the frozen v4 jar) and repr/java's front end (`arbace-seed-is-go-v1`, 2026-10-13; since
  JN6, 2026-10-21, repr/java needs no JVM: javac on Arbace); the box
  rebuilding Arbace inside itself (S5-S8), its namespaces compiled to Go (S6), byte for byte on
  amd64, in the emulated arm64 VM and on the Mac (`arbace-inside-itself-v1`, 2026-10-15); then S9, Go's
  toolchain as forms (`tamago/cmd/`, 2026-10-15).
- goi, the interpreter of Go forms at the REPL, complete for Go 1.27.1 (GR1-GR10), a milestone on
  main (tag `arbace-interprets-go1.27.1-v1`, 2026-10-20): `$GOROOT/test`'s programs against gc,
  1,471 of 1,837 pass at the tag (1,764 in `test/goi/check-linux-amd64.edn` at 2026-11-19), none fail, the rest in the recorded classes of `bin/goi divergences`
  (doc/go/GOI-SPEC.md, "v1's divergences"); the same in the box on amd64 and in the emulated arm64
  VM. Then REAP, read, eval, AOT and print for Clojure, Java and Go, a milestone on main (tag
  `arbace-reaps-3-crops-v1`, 2026-10-27): the matrix of `bin/reap`, 12 of 12 cells checked, none failing,
  every non-pass in a recorded class (doc/FULL-SUPPORT-SURVEY.md, "REAP v1's divergences"). Then its second round, a
  milestone on main (tag `arbace-reaps-3-crops-v2`, 2026-11-01): the same matrix, 12 of 12 cells checked, none failing,
  every non-pass in a recorded class (doc/FULL-SUPPORT-SURVEY.md, "REAP v2's divergences"), with the efficient gate
  (doc/GATE-SURVEY.md, GT1-GT7), its clean run in a fresh clone recorded in
  `test/gate/clean-arbace-reaps-3-crops-v2.edn`. Then REAP for four crops, C joining (doc/C23-SURVEY.md, C8, C9), a
  milestone on main (tag `arbace-reaps-4-crops-v1`, 2026-11-07): the matrix's 16 of 16 cells checked, none
  failing, every non-pass in a recorded class (doc/FULL-SUPPORT-SURVEY.md, "REAP v3's divergences"), on the seed that
  embeds C (`d5548e72`, verified 2026-11-05) and an audited clean run of the four crops over GT8's compressed corpora
  within its budget (doc/GATE-SURVEY.md, GT8), recorded in `test/gate/clean-arbace-reaps-4-crops-v1.edn`. Then REAP for
  fifteen crops, a milestone on main (tag `arbace-reaps-15-crops-v1`, 2026-12-08): the matrix's 60 of 60 cells at 100%
  completeness, none failing, none by design, deferred or pending, the n/a and budget classes outside the denominator on the
  user's rulings (doc/FULL-SUPPORT-SURVEY.md, "REAP v4's divergences"), every crop at 100 completeness, maturity and independence
  (`bin/crops-score`, `test/crops/scores.edn`); no re-seed and no clean run, by the user's decision (2026-12-07): one essential
  gate. Parked (the user,
  2026-10-26): the box, the macOS UI, the iOS app (the box and the UI's survey left at the fresh repository's trim, GG4; repr/haskell and repr/rust parked then too, unparked by the user
  2026-11-03: crops in progress again, as OCaml, Scheme and C++; Python surveyed). Now: doc/AGENDA.md.
- Long term: Arbace is a standalone ecosystem, not binary compatible with Java. Java stays
  usable at the source level through repr/java. The language is Clojure extended with an idiomatic
  representation of Java (the Java forms), and later of Go: the Arbace language. The goal is a
  self-sustaining REPL inside a virtual sandbox, written in Arbace all the way down to the bare
  metal ISA, in the way of Go plus TamaGo. Targets: /dev/kvm on amd64 (Alpine edge Linux host),
  and Hypervisor.framework on arm64 (macOS host).


## Layout

- The seed of the bootstrap, `arbace-seed-go.tar.xz`: Arbace's Go program as the Go-hosted
  fixpoint printed it (j2g's translation printed by repr/go, the module `go build` compiles, with Go's
  runtime as `overlay/go` patches it; since S6 the program with its namespaces compiled to Go,
  doc/STANDALONE-NOTES.md, "S6: the compiled build as the default"), one deterministic tar.xz pinned by
  `seed/arbace-seed-go.tar.xz.sha256`; the Go toolchain that builds it (TamaGo's go1.27.1) pinned
  by `seed/goroot.sha256` (doc/STANDALONE-NOTES.md, "S4: the Go-source seed", "S4: the JVM
  removed"). Since GG1 (doc/GREAT-GREAT-SURVEY.md §2, "As built: GG1"; GGS3-GGS9 (a)) the archive is out of git: a release
  asset per seed (tag `seed-<id8>`, asset `arbace-seed-go.tar.xz`, published by hand on the user's word: `bin/seed
  --publish-commands` prints the `gh` and mirror commands, no script runs them), its places in order in
  `seed/arbace-seed-go.tar.xz.url` (the Mac's mirror's orphan branch `seeds`, `mirror mac seeds arbace-seed-go/SHA256.tar.xz`, then
  GitHub's release URLs), fetched by its pin (`ARBACE_SEED_GO`, else the main checkout's cache `.tmp/seeds/SHA256.tar.xz`, else the
  places; `ARBACE_SEED_OFFLINE=1` never fetches; a place is a hint, the pin the trust: bytes of another SHA-256 discarded);
  `bin/seed --check` checks the pin and the places file, and the archive when it is in the cache (no fetch; the gate's `seed`
  step), `--fetch` fetches it, `--published` checks every place holds it (`bin/night` before a push to GitHub), `--mirror [--push]`
  commits it on the mirror's `seeds` branch; `--build` builds stage 0 from it with Go's
  toolchain alone, fetching it only when it builds (a kept stage 0 never downloads) (`target/seed/<arch>/arbace`, and when its runtime is the checkout's the checkout's namespaces compiled by it into `target/seed/aot`, `--no-aot` not); `--make` packs a build into the cache and pins it (the last `bin/arbace-go --build` by default; a seed to commit
  is the fixpoint's G3, `ARBACE_SEED_GO_BUILD=target/arbace-go/fixpoint/g3`, rarely: a re-seed; it writes the pin and the places and
  prints the publishing); `--verify [REV] [--where]` prints it again from its commit (the fixpoint from
  the seed's own stage 0; a commit of the old history from arbace-2026's, below) and requires the same tar and stage 0 = G1 = G2 = G3.
  Since GG1 the describe takes `--match 'arbace-*'` (the release tags `seed-*` never a version). Until S4 the seed
  was a jar (`arbace-for-java-26-v1`'s), and before that the frozen reference tree `clojure/`
  (upstream Clojure and ASM): both on the branch `arbace-for-java-26`. The tools take what they
  need of that tree as data (repr/java's corpus, the baseline of Clojure's suite) from the tag,
  extracted into `.tmp/frozen/` by `bin/lib/tools.bash`. Since GG2 (doc/GREAT-GREAT-SURVEY.md §3, "As built: GG2"; GGS10-GGS12 (a))
  the old history is read by pin, as jdk26u's tree is: `bin/lib/arbace2026.bash`'s pins (the frozen tags `arbace-for-java-26-v1`
  and `-v4`, and the commit the seed before the present one, c8aea390, was printed from; the present seed 13f38bee was printed from a commit of this repository, b7e9ae05d0; each pin a commit and its tree id) fetched shallow into the main checkout's
  `.tmp/arbace-2026.git` (`bin/arbace-2026 fetch|check|show|worktree|ancestors`; the places: this repository when it holds the commit,
  the Mac's mirror, then GitHub's `arbace/arbace-2026` and, until the rename, `arbace/arbace`; `ARBACE2026_REPO` one place,
  `ARBACE2026_OFFLINE=1` no URL), read by `frozen_clojure`, `frozen_jar`, `bin/gate --pins`, `bin/seed --verify` and
  `bin/gate-unit-keys seed-units`; heavy-lock-test's old versions vendored as `test/gate/fixtures/heavy-lock-*` (GGS11), and the
  rotation's arbace-2026 commits listed in `test/gate/ancestors-arbace-2026.txt` (GGS12, `bin/arbace-2026 ancestors --write`);
  `bin/gate --clean --from URL` clones from URL, not `--shared` (no old tag at hand).
  The essential clean run takes the own platform and ct.sym by their pins, not built (`test/javac-platform/fetch.bash`; `--renew` renews the pins).
- Stage 0 hosts Arbace's tools (`bin/lib/host.bash`'s `arbace_host_exe`: `ARBACE_HOST_EXE`, else
  the checkout's own stage 0, `target/seed/<arch>/arbace`, built when missing or when the
  seed changed by `bin/seed --build`, which also compiles the checkout's namespaces into `target/seed/aot` (RPS95 (b),
  about 3 minutes beyond the Go build, under no heavy lock (a per-checkout `.tmp/seed-build.lock` only keeps two tools from building at once); in a linked worktree its own when `bin/seed --kept` keeps it,
  else the main checkout's hard-linked into it when its pins line is the worktree's (`bin/seed --link`), else a refusal:
  `ARBACE_SEED_BUILD=1` builds, GTS82 (a), review 001's fixes; in a worktree set `ARBACE_HOST_EXE` to the main checkout's stage 0
  to skip all of it; `bin/gate` unsets it and uses the checkout's stage 0, built `--no-aot`, and `gate_key` hashes the
  bytes of `ARBACE_HOST_EXE` when set, so a `bin/arbace-go --gate-build` by hand under it misses the gate's builds;
  `ARBACE_SEED_GO` names another seed for the host as for `bin/seed`): c2j, j2g, repr/go, repr/clojure, the suite's runner,
  compiled into it (S6, SA133), a namespace of a tool or of goi (`arbace/go/`;
  RT.toolSource) whose source in the checkout differs from the embedded copy loaded from the checkout instead, evaluated (`bin/lib/tools.bash`'s
  `arbace_tool`, `ARBACE_PATH`; since tokcast-1230, 2026-12-30, so is a namespace that requires such a one, directly or not:
  `bin/lib/whole-load.ae`, for what `arbace_tool` starts). The JVM (Java 26 explicitly, the JDK of the jdk26u checkout's own build, `${JDK:-/root/jdk26u}/build/linux-x86_64-server-release/images/jdk`, or `ARBACE_FROZEN_JAVA_HOME`, never the system default: `bin/lib/java26.bash`) runs only the frozen jar of `arbace-for-java-26-v4` (built from its tag,
  pinned by `test/oracle/frozen-jar.sha256`; `bin/lib/frozen.bash`, its tools' namespaces from the
  checkout as `.clj` links before the jar, repr/java's not among them since JN6): the oracle's
  reference (its recording, `bin/oracle record`; its check's runner on stage 0 since 2026-11-30, the frozen JVM's runner,
  `bin/oracle check --jvm`, the oracle tier's `oracle-go-jvm`: doc/go/ORACLE.md, "As built: the runner on stage 0"), the back end of `bin/repr-java check --suite` (the converted baseline compiled by the
  jar's own compiler, Clojure's suite run on it; the oracle tier's `repr-java-suite-jvm` since 2026-12-01, its pass the record
  `test/repr/java/suite-jvm.edn` that the full gate's plain `bin/repr-java check` requires to name the current `baseline.sha256`:
  doc/classes/REPR-JAVA-SUITE-SURVEY.md, "As built: option A"), the edges' JVM recordings (`bin/j2g-edge --jvm`, the oracle tier's since
  2026-11-30: HotSpot's orders of `getDeclaredMethods` and the frozen jar's Arbace classes, which the own recorder keeps;
  `bin/javac-vendor edge --jvm` and `edge-verify --jvm`, the oracle tier's `javac-edge-jvm` since 2026-11-30 likewise) and the data generators (`bin/jrt testdata|manifest|standins`,
  `jrt-coverage`; since JBS56 (a), doc/go/JAVA-BASE-SURVEY.md, "As built: JB5", `bin/jrt manifest --api` writes the same files on
  the tools' host from the platform's class files and the order the JVM's run records, `test/jrt/manifest-order.edn`); a JDK is the reference javac `bin/javac-vendor classes` compares javac on Arbace
  with. Nothing of repr/java starts a JVM (JN6, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built:
  JN6"), and since JN7 ("As built: JN7") nothing of `bin/jrt-convert` either: the JDK build's
  tools of its generate step run as Java forms on javac's tool
  executable (jdk/javac's `buildtools`, with java.xml's SAX parser), and its edge step
  (`jrt.jrt-edge`) on the tools' host, reading class files with `jrt.classfile`, Arbace's own reader;
  since JFS48 (b) ("As built: JFS48 (b)") jdk.compiler's generated sources are generated likewise,
  by the build's langtools tools on the tool (`bin/javac-vendor convert`), since JFS52 (b) ("As built:
  JFS52 (b)") `FlagsEnum` too, flagsgenerator compiling `Flags.java` through javax.tools' API on javac
  on Arbace (`jdk.internal.jrt.javac.SystemCompiler`): no generated source is copied.
- `bin/clojure-tests` runs Clojure's upstream test suite against a Clojure, by default the
  frozen baseline on the JVM (`test/baseline-results.edn`; the JDK its alone since 2026-11-30), or with `CLOJURE_TESTS_GO` the Go
  build's test executable (`test/arbace-go-results.edn`; repr/clojure's translation and the report on the
  tools' host); `--aot` (REAP3, doc/FULL-SUPPORT-SURVEY.md, "As built: REAP3"): Clojure's AOT level, the
  suite and its libraries compiled by c2j with the runtime's namespaces on the gate's test build, j2g and
  `bin/build-go` making their program with the Java fixtures (`.tmp/clojure-tests/aot/aot-build`, cached
  by key), each namespace loaded through its compiled loader (`test/suite_aot_hook.ae`), against
  `test/arbace-go-aot-results.edn` (classes `test/clojure/divergences-aot.edn`), the two levels'
  disagreements listed (`bin/gate --full`'s `suite-aot`).
- `bin/reap` (and `make reap`; REAP1, doc/FULL-SUPPORT-SURVEY.md, RPS3, RPS13): the REAP matrix,
  read, eval, AOT and print for Clojure, Java, Go, C, C++, Scheme, OCaml, Python, LLVM IR, Rust, Haskell, x86-64 assembly, arm64 assembly, RISC-V assembly, WebAssembly, MLIR, JVM .class and JavaScript (eighteen rows, 72 cells since JS12, 2026-12-12, doc/js/ROW.md,
  doc/js/JS-SURVEY.md; seventeen rows, 68 cells since JV9, 2026-12-11, doc/classes/CLASSFILE-CROP-SURVEY.md;
  sixteen rows, 64 cells since ML11, 2026-12-09, doc/mlir/ROW.md; fifteen rows, 60 cells since the RISC-V line, `asm-rv-1207`, 2026-12-08, doc/asm/RISCV64-SURVEY.md; fourteen rows, 56 cells since WA2,
  2026-11-13, doc/wasm/WASM-SURVEY.md; thirteen rows, 52 cells since AX10, 2026-11-10; ten rows, 40 cells since merge plan
  batch 2, 2026-11-07, llvm-90's and rust-row's rows; eight rows, 32 cells since batch 1, the rows' branches merged: four rows, 16 cells since C8, doc/C23-SURVEY.md §10; C++'s since CX10,
  doc/cpp/CPP-SURVEY.md, "As built: CX10 (write-ahead)", "As built: cppi-check": C++'s read the token check's `test/repr/cpp/pp-check-known.edn` with its results
  `pp-check-results.edn` (`:c-known`'s `:id-sep "/"`) and CX9's dg record, eval and AOT CX8's `test/cpp/check{,-aot}-linux-amd64.edn` and the sampling's
  `check{,-aot}-every-25-linux-amd64.edn` (cppi-check; the lowering's `test/cpp/lower-results.edn` beside, reader `:cpp-lower`), print the round trip's `test/repr/cpp/roundtrip-results/`
  and known file (reader `:cpp-roundtrip`), classes `test/cpp/divergences{,-read,-aot,-print,-dg,-lower}.edn`), judged from the
  checks' recorded results alone (no runs): the cells and their sources in `test/reap/cells.edn`, the judging in
  `test/reap/main.ae`, each level's classes in `test/goi/divergences.edn`'s format
  (`test/clojure/divergences{,-read,-aot,-print}.edn`, `test/repr/go/divergences-{read,print}.edn`,
  goi's, `test/java/divergences-diffcheck.edn`; C's: `test/c/divergences{,-aot,-dg,-read,-annot,-print}.edn`, over the
  records `test/c/check{-linux-amd64,-aot-linux-amd64,-dg-linux-amd64}.edn` and the known files of `test/repr/c/`, the reader
  `:c-known`; Go's read numbers `test/repr/go/native-check-results.edn`,
  `bin/reap record-native-check`); the C known files' results files (`test/repr/c/{pp-check,parse-check,annot,roundtrip}-results.edn`,
  CS240 (a)), written by the full runs' `--record` since C9.2's window (2026-11-02), give C's read and print cells their passes; a cell whose check
  is not recorded yet prints "no check yet".
  Scheme's row since SM9 (doc/scheme/SCHEME-SURVEY.md, "As built: SM9 (write-ahead)"): its records one map a case
  (`test/scheme/check{,-aot,-r7rs,-srfi,-chibi-tests,-ecraven,-mats}-linux-amd64.edn`, the reader `:scheme`, the class an item records
  held to the matrix's), repr/scheme's read and print records `test/scheme/{check-read,roundtrip}-results.edn` (`bin/repr-scheme check
  --record`, `roundtrip --record`, whole runs), classes `test/scheme/divergences{,-aot,-corpora,-read,-print}.edn`; the mats and Chibi's
  own (chibi test) beside; the row counts as many rows as `cells.edn` has.
  OCaml's row since O8 (doc/ocaml/OCAML-SURVEY.md, "As built: O8 (write-ahead)"): the reader `:ocaml` (rows
  `[ID RESULT REASON ...]`, RESULT a string), eval `test/ocaml/check-oi.edn` and `check-suite-oi.edn` (oi against ocamlc's recorded
  runs), AOT `check-aot.edn` and `check-suite-aot.edn` (the light level, OC87 (a)), read and print `test/ocaml/{read,print}-results.edn`
  (repr/ocaml's round trip over the 16 corpora against ocamlc's own parser, `bin/repr-ocaml roundtrip --record-results`, a corpus's rows
  replaced, from a passing run), classes `test/ocaml/divergences{,-suite,-aot,-suite-aot,-read,-print}.edn` (`:corpus` by design,
  `:light` deferred).
  Python's row since PY10 (doc/python/PYTHON-SURVEY.md §10.1, "As built: PY10"; the Mac VM's line): read repr/python's `:lines`
  round trip and the native reader's token and tree checks (`test/python/{roundtrip,lex-check,parse-check}-known.edn` with their
  results files), eval `bin/pyi check` over Lib/test (`test/python/check-lib-test-linux-amd64.edn`, against CPython 3.14.10's
  `ref-cpython314-lib-test*.edn`, reader `:results` with `:py-ref`) and pyi's compiled loop, AOT `bin/pyi check --aot`
  (`check-aot-linux-amd64.edn`, reader `:pyi-aot`), print the `:full` round trip; eval and AOT "no check yet" until Python's amd64
  records night writes them.
  Its oracle, CPython 3.14.10 (`tools/pydump/PYTHON_VERSION`), at its pin since queue 637 (the user's (b) on report 635, 2026-12-10), never
  installed: `tools/pydump/python-apks.sha256`'s apk extracted into the main checkout's `.tmp/python-3.14.10/root` with the wrapper
  `bin/python3` (its libpython by `LD_LIBRARY_PATH`; `bin/repr-python oracle fetch|take|which`, `bin/lib/repr-python/python-pin.bash`
  over `bin/lib/crops/apk-pin.bash`, the apks in the main checkout's `.tmp/pinned-apks`, dl-cdn then mirror.latigo.net), first on the
  crop's scripts' PATH and named by `ARBACE_PYTHON` for the host `:python`; a python3 of another build that host absent.
  The assembly rows since AX10 (doc/asm/AMD64-SURVEY.md, "As built: AX10"): read and print `bin/repr-asm`'s round trips, eval and AOT x86i's and a64i's
  runs (`test/asm/*-results-{amd64,arm64}.edn`, classes `test/asm/divergences*.edn`), judged by the tests' own verdicts.
  MLIR's row since ML11 (doc/mlir/ROW.md, write-ahead; doc/mlir/MLIR-SURVEY.md; landed 2026-12-09): read `bin/repr-mlir roundtrip` and
  `diag check --verify` (`test/mlir/{read,diag}-results.edn`, the lexical level beside), eval `bin/repr-mlir eval` (mliri) with eval's
  synthetic corpus (`bin/repr-mlir synth eval`) and the runner's programs (`bin/repr-mlir runner check`, read through `bin/repr-mlir
  reap-rows`' `test/mlir/runner-reap.edn`), AOT `eval --aot` (m2g), print the round trip's print side, `print-check` and the bytecode
  level (the user's oracle record of llvm 23.1.7 beside the print cell, its `:expected-error` rows n/a, 633-D19 (a)), classes
  `test/mlir/divergences*.edn`, judged by the tests' own verdicts; no MLIR tool. Its gate steps are `test/gate/crops/mlir.edn`'s: the
  crops tier's `mlir-essential`; nightly `mlir-units`, `mlir-roundtrip`, `mlir-print-check`, `mlir-bytecode`, `mliri-check`,
  `mliri-aot` (rotated, `test/mlir/subsets.edn`), `mlir-translate`, `mlir-filecheck`; weekly `mlir-diag`, `mlir-read`,
  `mlir-bytecode-weekly`, `mlir-tables`, `mliri-synth-aot`.
  JavaScript's row since JS12 (doc/js/ROW.md; doc/js/JS-SURVEY.md §13.3, §14; the Mac's line, landed 2026-12-12): read `bin/repr-js check`
  (test262 in the goals its flags name, QuickJS's files, Arbace's own cases, and TypeScript's compiler and conformance cases by their
  error baselines' verdict, JSS41 (a)), counts read through `bin/repr-js reap-rows`' `test/js/{read,print}-reap.edn`; eval `bin/jsi check`
  (`test/js/check-eval.edn`; jsi selfcheck beside) and Bun's own tests on Arbace's Bun driver, `bin/jsi bun check` (`test/js/check-bun.edn`,
  in the cells by the user's ruling of 2026-12-12); AOT `bin/jsi check --aot` (js2g) and `bin/jsi bun check --aot`
  (`test/js/check{,-bun}-aot.edn`); print the round trip's print side and TypeScript's strip; classes `test/js/divergences*.edn`, each
  test judged by its own verdict (test262's metadata and harness, QuickJS's asserts, bun:test's), no engine and no tool at check time;
  out-of-scope cases not recorded (`test/js/features.edn`; Bun's parked APIs, the survey's §10.2). Its gate steps are
  `test/gate/crops/js.edn`'s: the crops tier's `js-essential`, `jsi-page-essential`, `jsi-bun-essential` and `jsi-bun-aot-essential`;
  the full gate's `jsi-check`, `jsi-aot`, `jsi-bun-tests`, `jsi-bun-aot` and the rest; weekly `jsi-ucd`. The browser host `:browser`
  (JS8.4's oracle stream, the oracle tier alone): Chromium's headless shell 159.0.8154.58 at its pin, never installed:
  `tools/js/chromium-apks.sha256`'s apks extracted into the main checkout's `.tmp/chromium-159.0.8154.58/root` with a wrapper
  (`bin/jsi chromium fetch|take|which`, `bin/lib/jsi/chromium-pin.bash`, `ARBACE_CHROMIUM`), WebGPU on SwiftShader headless (probed
  on this host, 2026-12-12).
  `bin/clojure-tests --divergences [RESULTS]` judges a suite run per test against the Clojure classes.
- `bin/crops-score` (and `make crops-score`; doc/CROPS-SCORE.md): each of the eighteen crops' completeness (the REAP cells'
  pass / (pass + by design + deferred + pending) from a tree's `test/reap/matrix.edn`), maturity (a checklist measured on the
  tree: cells recorded, none unclassed, negative controls, gate steps, a REAP row, records without a host path) and
  independence (per stage, read, eval, AOT, print and judge, the reviewed facts of `test/crops/independence.edn`
  cross-checked with the tree's gate steps' toolchain hosts), from the records alone: the checkout, `--ref REF` (git show)
  or `--newest` (each crop's newest held branch on the remote mac); `crops.score` (`test/crops/score.ae`), its crops
  `test/crops/crops.edn`; the scores of the checkout recorded in `test/crops/scores.edn` (`--record`; any difference fails),
  completeness also without by design (CSP4); the essential step `crops-score` (`--judge --strict`, beside `reap`; CSP1 (b),
  the user, 2026-11-06).
- `bin/homogeneity` (and `make homogeneity`): the share of a commit held in Arbace's forms, source, commands, checks and (from ELF files named) machine code; classes and records in `test/homogeneity/`, no gate step.
- `c/`: Arbace's own C target, x86_64-linux-musl (c/README.md; doc/C23-SURVEY.md, "As built: C's own target"): `c/include/`
  (Arbace's headers, clean-room from C23 and the AMD64 ABI) and `c/target/` (the description repr/c reads: predefined macros
  and `__has_` answers made by `test/c/target.ae` from `abi.edn` and `dialect.edn`, `bin/repr-c target gen|verify|oracle`),
  with musl 1.2.6's headers from its tarball, assembled into a sysroot by `bin/lib/repr-c/sysroot.bash` (`ARBACE_C_SYSROOT`,
  read by repr/c's preprocessor and tools/ccdump); the default (`ARBACE_C_TARGET=gcc`: gcc's recorded `test/c/host/` and the
  host's headers, the oracle tier's; since the user's ruling of 2026-12-10 gcc and g++ 15.2.0 at their pin, never installed:
  `tools/gcc/gcc-apks.sha256`'s apks extracted into the main checkout's `.tmp/gcc-15.2.0/root`, `bin/repr-c gcc fetch|take|which`,
  `bin/lib/repr-c/gcc-pin.bash`, the wrappers' `--sysroot` the tree, first on the C and C++ scripts' PATH and named by `ARBACE_GCC`
  and `ARBACE_GXX` for the hosts `:gcc` and `:cxx`, the pinned clang's sysroot too; the system gcc builds everything else). C's
  checks judge each test by its own verdict (the user, 2026-11-07; `test/c/selfref.ae`,
  `bin/ci selfref`; `ARBACE_C_JUDGE=gcc`: gcc's runs and records, by hand); no C step runs gcc.
- `jvm/alliin/`: alliin's decompiler (github.com/arbace/alliin at `6b82f937`, a Vineflower 1.12.0 derivative, inferred:
  `.class` to `.java` and to `.clj` at a self-decompilation fixpoint; doc/classes/CLASSFILE-CROP-SURVEY.md, JVS4 (a)), harvested
  2026-12-08 before the user retires /root/alliin and /root/jdk26slim: its 281 sources byte for byte as a deterministic tar.xz
  pinned by `alliin-decompiler-6b82f937.sha256`, and `provenance.edn` (the commit, every artifact's digest, every path of alliin's
  tree accounted for); its Java forms, JV5's, in `jvm/alliin/java/` (doc/ARBACE.md). `doc/jvm/alliin/`: alliin's own record as of that commit, unchanged (its
  CLAUDE.md as `ALLIIN-CLAUDE.md`, RULES, NOTES, DEAD-ENDS, DIALECT, the censuses, the harness as a tar.xz): alliin's text, not
  Arbace's rules. `test/jvm/alliin/`: its ambiguity probes, repros, corpora and recorded results as data. Out of every key (no
  key's roots hold them). The recompiler (javac) and Cloiure (Clojure) are not vendored; their deviations are recorded there.
- `LICENSE.md` holds all licenses: their full texts and which files each covers. Licenses are
  stated nowhere else, apart from the notices source files came with, which stay (the Java forms repr/java makes have none). Extend it when
  vendoring from a new source.
- `arbace/` holds Arbace's own Clojure code, namespaces `arbace.*`, all `.ae` (Arbace's source
  extension: Clojure plus forms Clojure cannot evaluate; the loaders take `.ae`, then `.clj`, then `.cljc`):
  - the vendored Clojure, renamed from `clojure.*` (`arbace.core`, `arbace.lang` and the rest;
    the Java parts are Java forms). It is hand-maintained source; its derivation is recorded in
    `doc/VENDOR-NOTES.md` (replayable on `arbace-for-java-26`). Since S4 it has no bytecode back
    end, no ASM and no class loader (on `arbace-for-java-26`, with the JVM's three-stage
    bootstrap, the jar, its AOT cache, the jlink image and `bin/arbace-j`): the Go build
    translates it. The Go build's variants of `RT`, `Main` and `Compiler` are merged into their
    bases (SA150); `arbace/lang/go/` keeps the generated ones (`CompilerNodes.ae`,
    `CompilerAOTFn.ae`, regenerated by `test/c2j/gen_nodes.ae`, `test/c2j/gen_fns.ae`;
    `CompilerNodes.ae` holds the evaluator's half of the node kinds `arbace.c2j.emit` defines with
    `defnode`, `arbace.c2j.node`, Futamura F7). The divergences this makes
    (gen-class a no-op, no class files, ...) are recorded in doc/VENDOR-NOTES.md and
    doc/STANDALONE-NOTES.md (D13).
  - `arbace/classes/`: the Java forms' front end (spec `doc/classes/SPEC.md`): parse, lower,
    analyze, env, types, native, the access flags (`opcodes`), `go`, the interpreter (`interp`);
    `jvm`, env's class-file reading, only for the frozen jar.
  - `arbace/c2j/`: c2j, the back end compiling namespaces to Java forms (`arbace.c2j.*`;
    standalone S6, doc/STANDALONE-NOTES.md, "S6: Arbace compiled to Go"): the analyzed units of
    a program's prepare run, `Compiler`'s `Expr` trees, become classes j2g translates like the
    runtime's (the compiled pipeline, AOT: c2j, j2g, repr/go's print, Go's compiler).
  - `arbace/repr/`: the bridges between a language's source text and its forms, each one
    namespace with its parts below it and one command with the verbs `read` and `print`:
    `arbace.repr.java` (`arbace/repr/java{.ae,/}`), Java → Java forms (`bin/repr-java read`,
    `check`, `check --jdk`: jdk26u's 68 modules) on javac's tool executable (javac on Arbace, the
    reader compiled into the tool; JN4-JN6, doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN4",
    "As built: JN5", "As built: JN6"; its only host since JN6, `REPR_JAVA_EXE`, the tool's key
    beside it, `arbace-javac.key`, `bin/lib/javac-key.bash`, named by the provenance files it writes,
    `bin/lib/repr-java/host.bash`; the frozen JVM's read, `REPR_JAVA_HOST=jvm`, and `host-check`
    left with JN6); `bin/repr-java javac`: javac's command line on javac on Arbace; `bin/repr-java
    declarations`: the runtime's declarations, javac's class path for the suite's fixtures; since JN8
    the native parser, `arbace.repr.java.parse` with its lexer `arbace.repr.java.lex`: Java 26's lexer
    and parser in Arbace, ports of javac's, giving javac's trees as data (tags, positions with javac's
    start and end, stored end positions, doc comments, every field), `bin/repr-java parse` (on the
    tools' host, evaluated from the checkout; `--javac`: javac on Arbace's tree, `arbace.repr.java.jtree`,
    on the tool; `--time`: the speed); `bin/repr-java parse-check`: the tree level, every file of the
    samples, the baseline, the jdk corpus's and javac's sources and jdk26u's 68 modules, 8,000
    mutants (javac's error recovery) and jdk26u's tests parsed by both, the trees equal, against `test/repr/java/parse-check-known.edn`;
    doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JN8"); since JFS66 (b) the converter reads the tree through
    `arbace.repr.java.tree` (javac's JCTrees or the native trees as data) and asks javac's attribution through
    `arbace.repr.java.attr` (for the native trees by position: each native node paired with javac's attributed
    node of its tag and position), `read --front javac|native|both` (`--split`: the attribution facts asked and
    what each output list needed, `arbace.repr.java.split`); `bin/repr-java front-check`: the samples, the
    baseline, the jdk corpus and javac's sources (`--corpus all`: jdk26u's 68 modules) converted from both
    trees, the forms equal byte for byte, the split summed ("As built: JFS66 (b)"); since JN9a a native
    attribution provider behind `attr` for the scope and declarations tiers, `arbace.repr.java.nattr` over
    `arbace.repr.java.decls` (classes, members, flags, declared types, names, annotation values: Enter,
    TypeEnter, MemberEnter, Resolve's lookups, ConstFold, Annotate; the platform's class files read by
    `arbace.repr.java.classfile`, no javac) and `arbace.repr.java.scope` (locals, pattern bindings, jump
    targets), `read --front native|both --attr native`, each native answer checked against javac's;
    `bin/repr-java attr-check` (front-check `--attr native`): the facts equal fact by fact and the forms
    still javac's trees', against `test/repr/java/attr-check-known.edn` ("As built: JN9a"); since JN9b the
    members and types tiers too (`arbace.repr.java.expr`, `arbace.repr.java.types`: names in code, every
    expression's type; the known file's `:bridges`, "As built: JN9b"); since JN9c the overload tier
    (`arbace.repr.java.overload`: Resolve's three phases and most specific, every call that needs no
    inference; `attr.md` sums the declines by reason, "As built: JN9c"); since JN9d the inference tier
    (`arbace.repr.java.infer`: Infer's inference with InferenceContext, DeferredAttr's and ArgumentAttr's
    poly arguments, lambdas, method references, diamonds, signature polymorphic calls; the switch facts;
    the symbols' type in `arbace.repr.java.sym`; `REPR_JAVA_INFER_TRACE` traces it, "As built: JN9d"); `bin/repr-java
    check --jdk` compares jdk26u's forms with their hashes, `test/repr/java/expected/jdk26u.sha256`
    (`--update` rewrites them, JFS72 (b)), and Java forms → Java (`print`, `arbace.repr.java.print`; the
    `.ae` writer is `arbace.repr.java.layout`) on the tools' host, with its round trip Java →
    forms → Java → forms at the levels forms, ae (the converted text) and classes (javac's, byte
    for byte; `bin/repr-java roundtrip`, corpora baseline, samples and jdk, references in
    `test/repr/java/roundtrip/`; doc/classes/PRINTER-NOTES.md; mode `:full`, `read --full`,
    keeps the Java text, printed back byte for byte: `roundtrip --text`); `arbace.repr.go`
    (`arbace/repr/go{.ae,/}`), Go as Go forms and back (spec `doc/go/SPEC.md`; mode `:full` keeps
    the text: comments, spellings, layout, printed back byte for byte; helpers `tools/godump`, `tools/gocmp`;
    `bin/repr-go read`, `print`, `roundtrip`, `check`, `test`, `carry-comments` (a re-read's lost `;` comments carried back, `arbace.repr.go.carry`, doc/go/SPEC.md §10.1); `read` reads natively since GP5 (GPS7; doc/go/GO-PARSER-SURVEY.md): Go's go/parser and the dumper, `go/arbace/repr/go/godump` (generated from go/ast's forms, committed), GP1, compiled since GP7 (go/parser, go/scanner, go/ast, go/token and the dumper listed in goi's table; on an executable whose table does not list them, run by goi from the digest and the checkout; stage 0's table has listed them since the re-seed that carried GP7), the loader `arbace.repr.go.load` with go list's part in `arbace.box.plan`, GP2, raw forms (the decisions that need types left open, GP3; `read --reader native --raw`), goi's checker in its resolve mode answering them as go/types does, its answers written into the native dumps as go/types' annotations by `arbace.repr.go.annotate`, GP4, converted as the helper's dumps are: no helper and no go command; `read --reader helper` (or `REPR_GO_READER=helper`): the helper `tools/godump`, the oracle; `read` writes `OUT.tsv`, the summary in the helper's format, the vendoring tools' and goi's; `read --reader native --trees`: the native dumps alone; `native-check`: each dump read once, E-tree, the raw forms resolved by the final ones, E-ann, E-forms (the `.ae` text of both readers byte for byte in modes `:lines` and `:full`); `native-check --headers`: the loader's headers alone; `syntax-errors`: syntax errors in gc's words, gc's own parser `cmd/compile/internal/syntax` (its renamed copy `go/arbace/repr/go/internal/syntax`, from `tamago/cmd`'s forms) by the driver `go/arbace/repr/go/gcsyntax`, listed in goi's table since GP7, `arbace.repr.go.syntax`, GP6, also the native read's message for a file go/parser rejects; since GPS41 (c) the driver ports gc's noder's pragma handling, its errors among the parse's, and `--decls` adds the declarations' checks of noder's writer; a listed driver of another `Revision` than the checkout's is replaced by the checkout's, interpreted), on the tools' host
    (`REPR_GO_EXE` names another executable); `arbace.repr.haskell` (`arbace/repr/haskell{.ae,/}`),
    Haskell as Haskell forms and back (spec `doc/haskell/SPEC.md`, notes
    `doc/haskell/HASKELL-NOTES.md`; helper `tools/hsdump` on GHC 9.14.1, pinned by
    `tools/hsdump/GHC_VERSION`; since the user's ruling of 2026-12-10 at its pin, never installed: `tools/hsdump/ghc-apks.sha256`'s
    apk extracted into the main checkout's `.tmp/ghc-9.14.1/root`, the apk's own wrappers re-rooted into `.tmp/ghc-9.14.1/bin`
    (`bin/repr-haskell ghc fetch|take|which`, `bin/lib/repr-haskell/ghc-pin.bash`), first on `bin/repr-haskell`'s and `bin/hsi`'s
    PATH and named `ARBACE_GHC` for the host `:ghc`, a ghc of another version that host absent; the two scripts run themselves in a mount namespace where the tree is `/usr/lib/ghc-9.14.1`, the records' paths (`ghc_pin_ns`); `bin/repr-haskell read`, `print`, `roundtrip` (`--iface`: GHC's
    interfaces too; `--text`: mode `:full` printed back to the original text, byte for byte;
    `--layout`: printed by Haskell's layout rule, as a person writes it), `test`; corpus GHC
    9.14.1's boot libraries, `test/haskell/corpus-ghc-9.14.1.edn`; the helper's verbs `cpp`, `errors`, `flags`,
    `stg`, `core`, `rn`, `iface`, `tc`), evaluated from the checkout, not embedded; its native reader
    (doc/haskell/NATIVE.md; the round trip's and `read --corpus`'s default since haskell-90, `REPR_HASKELL_READER=helper`
    the oracle's): GHC's lexer and parser ported (`lex.ae`, `parse.ae` over the generated `tables.ae`, `bin/repr-haskell
    tables --check`), unlit ported, the C preprocessor `cpp.ae` a clean-room implementation of GCC's traditional mode
    (no GPL code: the GPL port of `haskell-pp`, 53794ed6, never entered the history), the driver's header phase
    `fileargs.ae` and GHC's parse messages (`errors.ae`, `pprhs.ae`, `doc.ae`; `native-check --errors [--count N --seed S]`
    with mutants), mode `:full` natively; `native-check` with its negative controls (`test/haskell/native-controls.txt`);
    hsi, the STG evaluator (`bin/hsi`, `go/arbace/hs`, doc/haskell/HASKELL-EVAL-SURVEY.md; `check --aot [--opt O1]`, `--front
    native`; out of every key); `arbace.repr.rust` (`arbace/repr/rust{.ae,/}`), Rust as Rust forms and back
    (spec `doc/rust/SPEC.md`, notes `doc/rust/RUST-NOTES.md`; helper `tools/rsdump`, a
    `rustc_private` driver on the pinned rustc, `tools/rsdump/RUSTC_VERSION`, built
    against `rustc-dev` fetched as an apk into `.tmp/` and pinned by `tools/rsdump/apks.sha256`; since RIND11 (a)
    (2026-11-18, doc/rust/RUST-NOTES.md, "The pinned rustc") the rustc is Alpine's rust 1.99.1-r0 with its cargo and LLVM 23.1.3,
    apks pinned by `tools/rsdump/rustc-apks.sha256`, extracted into the main checkout's `.tmp/rust-1.99.1/root`, never installed
    (`bin/repr-rust rustc fetch|take`): `bin/lib/repr-rust/rustc-pin.bash` puts it first on PATH and names it `ARBACE_RUSTC` for the
    host `:rustc`, a rustc of another version that host absent;
    `bin/repr-rust read`, `print`, `roundtrip` (rustc's trees and lines; `--iface`: rustdoc's JSON
    of the crates, without spans; `--text`: mode `:full` printed back to the original text, byte
    for byte; `--pretty`: the forms without positions in the pretty layout, their trees), `test`;
    corpus std's five crates of `rust-src` 1.99.1, `test/rust/corpus-rustc-1.99.1.edn`, and since
    RR4 the rest of `library/`, the compiler and a pinned crate set (`-library`, `-compiler`,
    `corpus-crates-2026-10-18.edn`, its `.crate` files pinned by `test/rust/crates-2026-10-18.sha256`;
    `roundtrip ... all`), and since RR5 rustc's UI suite (`corpus-rustc-1.99.1-ui.edn`, from
    `rustc-1.99.1-src.tar.xz` pinned by SHA-256); `--run`: the behaviour level, the UI suite's
    run-pass programs built and run from the originals and from the printed files; `--std`: std
    built from its printed files, the same programs run against it; since RR6 `--code`: the
    lowered and code levels, the HIR, MIR and objects of the library corpora's crates and of the UI
    suite's programs built by the helper as rustc from the originals and from the printed files;
    `include!`'s expression files as `(rs/expr e)` forms), evaluated from the checkout,
    not embedded; `arbace/repr/c/` (`arbace.repr.c.*`: `lex`, `pp`, `host`, `parse`, `tree` and the checks), C's bridge
    (doc/C23-SURVEY.md, CS1-CS63; spec doc/c/SPEC.md): ports of cc's lexer, preprocessor and parser, checked
    token for token against cc run by the helper `tools/ccdump` over `test/c/corpora.edn` and against gcc
    (`bin/repr-c check`, `parse-check`; the parse level's reference is gcc's acceptance, CS61; the Makefile's
    `repr-c-*`), embedded and compiled with the program since C9 (CS100 (b), doc/C23-SURVEY.md "As built: C9 (preparation)"), with ci's `arbace/c` and
    `arbace.lang.CInterp`, so in `gate_key` (the seed embeds them compiled since C9.2's re-seed, `1fe1063f`: a change to them reruns
    the whole `--full`, and stage 0 evaluates a changed one from the checkout until the next re-seed); `arbace/repr/c/` also holds `convert`, `print`, `layout` and
    `annot` (`bin/repr-c read`, `print`, `roundtrip`). ci, C's eval (doc/C23-SURVEY.md §6; `bin/ci`: `run`, `check`, `check --aot`, `dg`,
    `annotations`, `repl-session`, `c2j-check`, `cinterp-check`, `judge-test`; `arbace/c.ae` and `arbace/c/`: the checker, the builder,
    musl 1.2.6 as C forms, cf2g's Go; `go/arbace/{ci,cinterp,crt}`, its back end; `tools/cirun`, the light path; the Makefile's `ci-*`).
    C's essential subsets are gate steps (C8, CS19:
    `c-dg-essential`, `c-check-essential`, `c-aot-essential`, `c-c23` and `c-c2j` (C9 preparation: `bin/ci c2j-check`,
    ci's and repr/c's namespaces compiled by c2j alone) in the essential gate's crops tier, `c-judge-test` in `--full`; the
    subsets `test/c/essential-{dg,check,aot}.txt`) and its row of `bin/reap` is judged by the `reap` step. C's full runs (`bin/ci check`,
    `check --aot`, `dg`, `annotations`, `bin/repr-c check --tokens`, `parse-check`, `roundtrip`) are heavy `--full` steps since 2026-11-02,
    which judge the records and never `--record`: the records are recorded by hand (`--record`), and `bin/reap` judges them.
  - The other crops, repr/ocaml (`bin/repr-ocaml`, `bin/oi`), repr/scheme (`bin/repr-scheme`, `bin/si`), repr/cpp and repr/llvm
    (`bin/repr-cpp`, `bin/repr-llvm`, `bin/cppi`), repr/python and pyi (`bin/repr-python`, `bin/pyi`; doc/python/PYTHON-SURVEY.md, the
    Mac VM's line, merged with batch 1): since the re-seed window W2 (doc/W-WINDOW.md; CP180 (a), SC230 (a), PYS28 (a), W-D1 (a))
    repr/scheme's, repr/cpp's, repr/llvm's and repr/python's namespaces, `arbace/scheme/`, `arbace/cpp/` and `arbace/python/` are
    embedded and compiled with the program (RT.toolSource reloads a changed one from the checkout), so in `gate_key` and the javac
    keys, and their Go forms si's `go/arbace/{scm,scminterp}`, oi's `go/arbace/oi`, pyi's `go/arbace/py` and the `go/arbace/libm` port
    are copied into the program and listed in goi's table, out of `arbace_runtime_key` alone (`bin/lib/version.bash`'s
    `arbace_runtime_not`, W-P3 (a)); repr/ocaml's namespaces stay evaluated from the checkout, not embedded (`arbace/j2g/embed.ae`'s
    exclusions). Out of every key: since the keys commit (PYS30 (a), the user 2026-11-04; batch 1, 2026-11-07) one list,
    `bin/lib/version.bash`'s `arbace_crop_paths` (the namespaces no executable embeds: repr/haskell, repr/rust, repr/ocaml, rsi's
    `arbace/rust`, llvmi's `arbace/llvm`, repr/asm, `arbace/asm/`, the shared TableGen `arbace/tablegen.ae` (MLS6 (a)), repr/wasm, `arbace/wasm/`, repr/jvm, `arbace/jvm/`, repr/mlir,
    `arbace/mlir/`, `arbace/filecheck`, the core `arbace/kernel`, `arbace/attach`, `arbace/c/btf.ae`, repr/js, `arbace/js/` (JS0, queue 658), and C++'s oracle check tools
    `arbace/repr/cpp/{ncheck,tcheck}.ae` and `arbace/repr/llvm/{mutate,expect}.ae`, W-P4 (a); the Go forms `go/arbace/{oicapi,expat,
    pyexpat,hs,coreworlds,coreunits,corecheck,x86i,x86m,a64m,twin,emu,mliri,rv64i,js,jsi,a64i,wai,cix86,corewasm,coreocaml,corepy,corehs,hscompiled}`, pyi's lazy modules `go/arbace/{pyssl,pysqlite3}` (`go/arbace/{pybz2,pylzma,pyzstd}` listed in goi's table since py-speed-1126,
    out of `arbace_runtime_key` alone by `arbace_runtime_not`), OCaml's
    `jdk/ocaml/`, `bin/lib/kernel-*`, the crops' script libraries `bin/lib/{attach,oi,repr-cpp,cppi,rsi,hsi,si,pyi,repr-haskell,repr-rust,repr-ocaml,repr-scheme,repr-python,repr-llvm,crops,repr-mlir,mliri,rv64i,rv64i-torture,repr-js,jsi,core,repr-wasm,wai}`), is left out by `gate_key`,
    `gate_rest_key`, `arbace_runtime_key`, `arbace_embedded_sources`, `arbace_javac_key` and `arbace_javac_rest_key`, and the audit's
    hosts take it (`test/gate/audit.ae`'s `crop-rules`; `test/gate/gate-key-crops-test.bash`): a crop's commit under it moves none of
    the keys.
    Since batch 1, C++'s, Scheme's and OCaml's steps are in the gate (GT9, doc/GATE-SURVEY.md, "As built: GT9 (write-ahead)",
    GTS210-GTS223, GTS240-GTS247): spliced into `test/gate/steps.edn` from their fragments `test/gate/crops/{cpp,scheme,ocaml}.edn`
    (`gate.crops splice`, `test/gate/crops.ae`; `gate.crops check`: every new crop's step declares `:mem-gib`, its essential checks
    at most 3 GiB, every check a negative control in `:controls` or a waiver), their hosts as data (`:host-ids` `:cxx :chez :chibi
    :ocaml`, beside `:gcc`; `bin/gate`'s `gate_host_id`), their pins `:crop-pins` (`bin/gate --pins`), their light `:full` chains
    beside the serial run (`:night-concurrent`, GTS216; `bin/gate --plan` names them), their budgets `:new-crops` and `:shares`
    (`bin/gate --costs`); the rotations take GT9's verbs (`--only-list`, `--cmi-only`, `--no-expect`; test/{ocaml,cpp}/subsets.edn).
    Since batch 2 (2026-11-07) LLVM IR's and Rust's too: llvm-90's eight steps (LL9a, doc/llvm/LLVM-CROP-SURVEY.md: the chains
    `llvm-essential` and `llvm-full`, on `:stage0` and `:go` alone: no LLVM tool at check time, each module judged by its own verdict, else
    opt's and lli's records; clang, llvm-as, opt and lli only by hand, `REPR_LLVM_JUDGE=live`, `LLVMI_JUDGE=lli`), llvmi (`bin/llvmi`,
    `arbace/llvm/`, in `arbace_crop_paths`) on C's own target; Rust's from `crops/llvm-rust.edn` and `natives.edn` (`rust-read-essential`,
    `rust-front-essential`, `rust-core-essential`, `rsi-shim-essential` in the crops tier; `--full` the chains `rust-full`, `rsi-runtime` (the lowered std, since gate-split
    2026-11-20) then `rsi-essential` its first, `rsi-check`'s weekly slices each a chain of its own, and `rust-aot`, on stage 0 and Go; the host `:rustc` only the oracle tier's, `rust-native-essential` among its steps).
    One fragment step is not in the table: `llvm-rust.edn`'s `llvm-roundtrip`, which waits for its verb (test/gate/crops-test.bash lists it).
    Since gate-steps-2-1224 (the user, 2026-12-24) `python-night.edn`'s are (python-roundtrip, pyi-check-aot-goi and pyi-check in the full
    tier; pyi-check-whole, Lib/test whole in thirteen parts, and pyi-clib-verify, the C libraries' committed node programs built afresh, weekly), and C++'s and OCaml's native readers against the hosts' own
    (`cpp-native`, `ocaml-native`) in the oracle tier.
    C++'s since CX10 (doc/cpp/CPP-SURVEY.md, "As built: CX10 (write-ahead)"), on stage 0 (the host's g++
    and clang++, the host `:cxx`, only the oracle tier's steps' since cpp-indep and cpp-90; `bin/gate --pins` runs `bin/repr-cpp pins check` and `host check`, `:crop-pins :cpp`):
    essential `cpp-essential` (since the crops tier, 2026-11-17, one step of the three subsets: the read, `bin/repr-cpp pp-check --essential`, `test/cpp/essential-read.txt`; `--only FILE`, CORPUS/NAME a line,
    `--record-results`; the print, `bin/repr-cpp roundtrip-corpus gxx-dg-essential --judge own` and `samples --judge own`: a recorded list made by its
    key, `test/cpp/essential-print.txt` held to `roundtrip-results/own/gxx-dg-essential.edn`; since cpp-90 judged by the round trip's own levels 1 and 5 on the
    native parser, no clang, `--judge clang` the oracle tier's; the run checks by each test's own verdict, `test/cpp/selfref.ae`, `CPPI_JUDGE=gxx` g++'s runs; the lowering, `bin/cppi lower-essential`,
    `test/cpp/essential-lower.txt`), about 2 minutes warm, and since 2026-12-24 `cpp-forms-loss` (`test/cpp/selftest/forms-loss.sh`: a program's print says what its source says); `--full` `cpp-selftest`, `cpp-tokens`, `cpp-roundtrip` and `cpp-lower` (`bin/cppi
    lower-corpus KEY`), a part a recorded list; `make cpp-essential`. Since cppi-check (2026-11-05; "As built: cppi-check") CX8's run checks too:
    (by hand `bin/cppi check --only test/cpp/essential-check.txt`, the essential `cpp-check-essential` until 2026-12-24), `--full` `cpp-check` and
    `cpp-aot`, parts the recorded corpora samples and runtime (`test/cpp/check{,-aot}-linux-amd64.edn`) and the sampling `--sample 25` of gxx-dg-run
    (`test/cpp/check{,-aot}-every-25-linux-amd64.edn`: a `--sample N` run is held to and `--record`ed into its own record), against g++ 15.2's runs
    `test/cpp/ref-gxx15.edn` (reap's `:ref-corpora`); CX9's `cpp-dg` (`bin/repr-cpp dg`), `cpp-runtime` (the lowered runtime, a build step), `cpp-roundtrip-dg` (rotated) and `cpp-c2j` with GT9's fragment.
    Since cpp-indep (2026-11-07; doc/cpp/CPP-SURVEY.md, "As built: cpp-indep", CP240 (a), CP241 (b)) the run checks and the runtime's build
    read clang's IR from the packs `cpp-ir-samples` and `cpp-runtime-ir` (`test/cpp/records/`, mac/oracle-records-cpp2's tooling
    `test/oracle-records/`, `bin/oracle-records`; `bin/cppi record-ir` by hand, `CPPI_LIVE=1` live, no gcc unless `CPPI_GCC=1`), and the readers
    read libstdc++'s headers and gcc's include directory as `test/cpp/target.ae` makes them from the pinned gcc tarball and `cpp/target/`
    (`bin/repr-cpp target tree|answers|oracle`, with musl's headers from its tarball: `bin/lib/repr-cpp/sysroot.bash`, `REPR_CPP_HEADERS=arbace|libstdcxx|host`);
    since cpp-target (2026-11-08; "As built: cpp-target", CP244 (b)) the token check's predefined macros, option deltas, `__has_` answers and
    search list are Arbace's own C++ target's, `cpp/target/host` made by `test/cpp/predef.ae` from C's `c/target/abi.edn` and `cpp/target/dialect.edn`
    (`bin/repr-cpp target gen|verify|host-oracle|option-lists`; `REPR_CPP_TARGET=gxx`: g++'s recorded `test/cpp/host`, the oracle tier's), and the
    dg check's dg-error part (clang's Sema) and the round trips' clang levels are the oracle tier's (`cpp-dg-oracle`, `cpp-roundtrip-oracle`; ORS31 (a));
    the live parts are the oracle tier's, spliced from `test/gate/crops/cpp-oracle.edn`.
    repr/cpp's native parser (doc/cpp/NATIVE.md, CX11): `read --reader native`, `bin/repr-cpp native-check LIST WORK` against clang's
    AST (`--tree`: the tree level, `arbace.repr.cpp.tcheck`, `test/repr/cpp/native-tree-known.edn`; its controls
    `test/repr/cpp/native-controls.edn`), the skim cache `REPR_CPP_SKIM_CACHE`; the print cell's oracle rejections read natively
    and judged at levels 1 and R (CPR1-CPR4, doc/cpp/PRINT-DESIGN-REVIEW.md; `roundtrip --record-known-rejected`).
    Scheme's since SM9: repr/scheme against Chez 10.3.0's dumps, recorded (`test/scheme/records/`, SCS2 (a); Chez live, the host `:chez`, only the oracle tier's
    `scheme-records-verify`), and si's light driver
    (`go/arbace/scm` built alone by TamaGo's go, not Arbace's executable) against Chez's and Chibi's recorded runs, the corpora fetched
    by pin into the main checkout's `.tmp/scheme/corpora` (a worktree's and the clean clone's too); `--corpus ID` (`bin/repr-scheme
    check`, `roundtrip`) and `--only LIST` (`bin/si check`, `ecraven`, `mats`) select parts, a partial run judged on what it ran.
    Since queue 637 Chez 10.3.0 is at its pin, never installed: `tools/schemedump/chez-apks.sha256`'s apk extracted into the main
    checkout's `.tmp/chez-10.3.0/root` (`bin/repr-scheme chez fetch|take|which`, `bin/lib/repr-scheme/chez-pin.bash`), the `CHEZ`
    the scripts run and the host `:chez` names, its boot files the tree's; a chez of another version that host absent.
    Since the user's ruling of 2026-12-10 LLVM, Clang and lld 23.1.5 are at their pin too, never installed: `tools/llvm/llvm-apks.sha256`'s
    nine apks extracted into the main checkout's `.tmp/llvm-23.1.5/root` with a wrapper a command (`bin/repr-llvm llvm fetch|take|which`,
    `bin/lib/repr-llvm/llvm-pin.bash`; the tree's libraries by `LD_LIBRARY_PATH`, clang's configuration directory the tree's), the
    `REPR_LLVM_BIN`, `REPR_ASM_MC`, `REPR_ASM_TBLGEN`, `ARBACE_CLANGXX` and `ARBACE_LLD` the scripts run and the hosts `:llvm`, `:cxx`
    and `:llvm-mc` name, `clang`, `clang++` and `ld.lld` first on the scripts' PATH; the host's llvm23, clang23 and lld23 follow edge.
    Since the user's ruling of 2026-12-10 Chibi-Scheme 0.12.0 and the bare-metal RISC-V GCC 16.2.0 with newlib are at their pin too, never installed:
    `tools/schemedump/chibi-apks.sha256`'s apk extracted into the main checkout's `.tmp/chibi-0.12/root` with a wrapper (`bin/repr-scheme chibi
    fetch|take|which`, `bin/lib/repr-scheme/chibi-pin.bash`), the `CHIBI` the scripts run and the host `:chibi` names (its identity unchanged);
    `tools/riscv/gcc-apks.sha256`'s three apks into `.tmp/riscv-none-elf-gcc-16.2.0/root`, relocatable, its `usr/bin` first on `bin/rv64i-torture`'s
    PATH (`bin/rv64i-torture gcc fetch|take|which`, `bin/lib/rv64i-torture/riscv-gcc-pin.bash`, `ARBACE_RISCV_GCC`); the host's follow edge.
    OCaml's since O8: repr/ocaml against the host's OCaml 5.5.0 (the host `:ocaml`: ocamlc, ocamlopt, compiler-libs,
    the oracle `tools/ocdump` built live) and oi's light driver (`go/arbace/oi` built alone by TamaGo's go) against ocamlc's and
    ocamlopt's recorded runs, the corpora fetched by pin into the checkout's `.tmp/repr-ocaml`; `--corpus ID` (`bin/repr-ocaml
    roundtrip`; `opam`, `all`) and `--only-list FILE` (`bin/oi check [--aot]`, `suite check [--aot]`) select parts. Since the
    typer line's merge (OC180 (a), the user 2026-11-07; doc/ocaml/OCAML-SURVEY.md, "As built: the typer line's merge") the steps
    run on no `:ocaml` host, their commands native (`repl-check --native`, `own-verdicts --check`, `roundtrip --text [--types]`,
    `menhir --check`, `judges-test --fixtures`); ocamlc's and ocdump's levels (`roundtrip --cmi`, `dumps`, `native-check`,
    `stdlib-check`, `typer-check`'s fresh dumps, `suite expect`) are the oracle tier's `ocaml-dumps` and `ocaml-oracle`
    (`test/gate/crops/ocaml-oracle.edn`, spliced into the planner's `:phase :oracle` at batch 4: `bin/gate --oracle`); the native library (`bin/oi stdlib`) types unix,
    threads, str and compiler-libs' units too (`libs_native`; compiler-libs' `lexer.ml` by the native ocamllex, `arbace/repr/ocaml/ocamllex.ae`,
    `bin/repr-ocaml ocamllex`, `ocamllex-check`, OC186 (a); `OI_OCAMLLEX=host` the host's), and the
    suite's native path keeps a unit's signature as data (`NAME.cmi.ae`, OC184 (a)).
    repr/ocaml reads natively (doc/ocaml/OCAML-SURVEY.md, "As built: the native reader"; the default of `read` and `roundtrip`
    since 2026-11-07, "As built: the crop's independence"; the helper `tools/ocdump` the oracle's, `--reader helper`): `arbace/repr/ocaml/menhir.ae` builds parser.mly's LALR(1) automaton as Menhir does into the
    generated `tables.ae` (`bin/repr-ocaml menhir`, `--check` against Menhir's own tables in the tarball, `--verify`), `lex.ae`,
    `docstrings.ae`, `actions.ae` and `parser.ae` port lexer.mll, docstrings.ml, parser.mly's actions and MenhirLib's engine;
    `bin/repr-ocaml read --reader native`, `native-check` (the dumps against the helper's, byte for byte). oi's native front end
    (doc/ocaml/TYPER.md): `arbace/repr/ocaml/typer/` ports typing/ (with Typemod, Includemod, Mtype, Subst: the module
    system) and lambda/'s Translcore, Matching, Translmod, Simplif and Tmc, the native Parsetree typed and translated to
    Lambda without ocamlc (`bin/oi run-native`; `bin/oi typer-check`: test/ocaml/typer/'s samples' signatures, raw and
    simplified Lambda against the oracle's dumps committed in `test/ocaml/typer/oracle/` (verified fresh when ocdump is
    present), their runs on oi against the toplevel's; `bin/oi stdlib-check`: the stdlib's units typed natively against
    `bin/oi stdlib`'s Lambda); since 2026-11-07 the native path is `bin/oi check`'s, `check --aot`'s and `suite check`'s default
    (TY24 (a); `--ocdump` the oracle's), and each run program is judged by its own verdict as ocamltest gives it (the header's exit
    status, the `.reference` or no output; `bin/oi own-verdicts`, exceptions `test/ocaml/own-verdict.edn`), the rest by the recorded run).
  - The assembly crops, repr/asm (`bin/repr-asm`, `bin/a64i`; doc/asm/AMD64-SURVEY.md, doc/asm/ARM64-SURVEY.md): `arbace/repr/asm{.ae,/}`,
    `arbace/asm/` and `asm/`, x86-64 and arm64 assembly as forms and back, with the encoder, decoder and linker made from LLVM's tables by Arbace's TableGen
    (`arbace/tablegen.ae`, `arbace.tablegen`, shared with MLIR's crop since MLS6 (a))
    and x86i's and a64i's CPU runs (light drivers, `go/arbace/{x86i,a64i,emu}`); judged by the tests' own verdicts, no host assembler (llvm-mc only in the
    oracle tier); their gate steps are `test/gate/crops/asm.edn`'s (AX10).
  - The kernel work (its limits: doc/core/LIMITS.md, "The kernel's C"; a check that needs its sources or a finished build is run by hand):
    `arbace/kernel/c2r{.ae,/}`, kernel C printed as Rust (doc/core/SPEC.md §15; doc/core/KERNEL-IDIOM-SURVEY.md, KERNEL-RUST-RULES.md; `bin/lib/core/c2r-*`, the ABI's probe `tools/abiprobe/`);
    `arbace/kernel/native{.ae,/}`, C units through our own back end into objects for amd64, arm64 and i386 (doc/core/KERNEL-NATIVE-SURVEY.md; `bin/lib/core/native-obj*`, `test/core/native-obj/`);
    `arbace/asm/`, a build's tools: the linker with scripts and `ld -r` (`gld`, `gld_arm64`, `gldr`, `dyn`, `ldscript`), assembler sources as gcc takes them (`gccas`), `objcopy`, objtool's part
    (`objtool`, `orc`, `regions`), BTF (`btf`, with `arbace/c/btf.ae`; doc/core/BTF.md), exports' versions (`symver`), the guard's place (`guard`), the build without make (`makefile`, `kmake`, `kunits`,
    `kbuild`, `recorded`, `shell`, `said`, `made`, `gentext`, `genmake`), the last link (`vmlinux`, `linux`) (doc/core/KERNEL-LINK-SURVEY.md, KERNEL-HOST-SURVEY.md, doc/asm/KERNEL-OBJTOOL-SURVEY.md),
    with what the tools answered in `asm/{kbuild,amd64,arm64}/` and `c/target-{aarch64,i386}/`; `bin/lib/kernel-{build,link,objects,objtool,hostprog,gcc-objects,modpost-check,xz}`, by hand (`tools/kernel-link/xz.c`);
    the machines `go/arbace/x86m` and `go/arbace/a64m` (its devices, for any processor: `go/arbace/a64m/board`) and the comparison of two kernels' runs `go/arbace/twin` (doc/asm/KERNEL-EMU-SURVEY.md); the programs above a kernel: doc/core/KERNEL-USERLAND-SURVEY.md.
  - `arbace/repr/clojure{.ae,/}`: `arbace.repr.clojure`, Clojure's bridge (`doc/REPR-CLOJURE.md`;
    `bin/repr-clojure read`, `print`, `roundtrip`, `check`): Clojure source into Arbace's, the
    names of the vendored Clojure, `.clj`/`.cljc` into `.ae`, a table of rules for the dialects'
    divergences, and back (`print`, each rule reversed, none one-way since CDR13 (a) and CDR14 (a), 2026-11-22: every
    read records a `.cljc`'s conditionals in a comment block at the `.ae`'s end, `read --full`'s record, printed back
    as the `.cljc`, and `SecurityManager` is a default import again),
    Clojure → Arbace → Clojure byte for byte over the frozen `clojure/`, the suite and its
    libraries (`check --roundtrip`, `test/repr/clojure/roundtrip-known.edn`); `bin/clojure-tests`
    translates Clojure's suite with it.
  - `arbace/build/`: `arbace.build.go`, the build of a program held as Go forms: printed by
    repr/go into a module with its overlay, then `go build` (`bin/build-go`, `doc/go/BUILD.md`).
  - `arbace/go.ae`, `arbace/go/`: goi, the interpreter of Go forms (spec `doc/go/GOI-SPEC.md`):
    `arbace.go` (the table's namespaces, GR1; the macros of Go forms, GR3), the checker
    `arbace.go.check` (§3, GR2; `bin/goi annotations`, `test`), Go forms type-checked after
    go/types, the converter's annotations verified, and its resolve mode (§3.10, GP4: repr/go's raw
    forms, their open decisions answered by position, go/types' spellings kept); the builder `arbace.go.build`, the REPL's
    state `arbace.go.repl` and program runs `arbace.go.run` (GR3; `bin/goi run`, `check`, `test`; `divergences`, GR10: every program of the check that does not pass in a recorded class, `test/goi/divergences.edn`; its reference gc's build and run of the originals since REAP2 (RPS12); `check --aot`, REAP2, Go's AOT level: the same corpora's forms built by `arbace.build.go` (the lines layout, the action's flags: `--go-flag`) and run, directory tests as modules, errorcheck programs printed from mode `:full` and compiled by gc, against gc on the originals, `test/goi/check-aot-linux-amd64.edn`, its classes `test/goi/divergences-aot.edn`, `divergences --aot`; its corpora and the table's linux std read natively since GP5, the error tests' go/types errors from the helper, the oracle, GPS33; since GP6 the error tests judged on gc's syntax errors when one is a syntax error or go/parser rejects the file, and the invalid programs the converter cannot convert on their raw forms, `arbace.go.run --errorcheck --raw`; since GPS41 (c) every error test with gc's front end's errors beside the checker, `--gc-front`: gc's syntax's branch checks in place of goi's own, noder's pragmas', then its writer's declaration checks),
    all embedded (the table's generator `arbace.go.table` runs on the tools' host). Its back end is
    `go/arbace/goi` (hand-written Go forms; the operators' nodes and the factories' registry
    generated by `test/goi/gen_nodes.ae`); Go forms' API to Arbace is the package `arbace`
    (`go/arbace.ae`, listed in the table, GR5); repr/go's native reader's packages are go/'s too (`go/arbace/repr/`, listed, GP7); goi's cross-dialect oracle cases
    (`test/oracle/forms/go.ae`) are recorded by goi (`bin/oracle record --goi IMPL`); `bin/goi check --corpus nethttp`
    runs `test/nethttp/`'s programs (a module, a package main each) the same way.
  - `arbace/j2g/`: the Java forms → Go forms translator (spec `doc/go/J2G-SPEC.md`; `bin/j2g`),
    on the tools' host (`J2G_GO_EXE`), its classes translated in parallel (`J2G_JOBS`, default at
    most 16) with the sequential output byte for byte; the resources compressed by
    `arbace/j2g/zlib.ae` (SA21); `bin/j2g-check` (the oracle's class scripts translated, built for amd64 and arm64
    and compared with the JVM's recorded steps), `bin/j2g-evalproof` (the evaluator boundary's proof, doc/go/EVAL-PLAN.md) and
    `bin/net-check` (the socket server against the JVM's) are its older differential harnesses, in no gate step.
- The Go build (B1a, `doc/go/B1-PLAN.md`): Arbace as a static Go executable. j2g translates
  the runtime (with the generated Go-build variants in `arbace/lang/go/`), and jrt, the Java runtime on Go (`go/arbace/jrt`, hand-written Go forms;
  `overlay/jdk/`, its own Java and variants of JDK classes; `jdk/`, the JDK's Java forms and
  resource data committed (repr/java's output from jdk26u and `overlay/jdk/java.base`, provenance in
  `jdk/provenance.edn`; `bin/jrt-convert update` regenerates them, `verify` checks them, the vendoring tools reading
  without javac by default since JN9f (`bin/lib/repr-java/host.bash`'s `repr_java_vendor_read`; `REPR_JAVA_VENDOR_READ=javac`
  the old read; `bin/repr-java read --no-javac`); standalone S1); `jdk/edge.edn`, the JVM's answers j2g needs, so j2g uses no JVM reflection or ASM
  (`bin/j2g-edge update`, `verify`, `trace`; S2, doc/STANDALONE-NOTES.md; since 2026-11-30 recorded without the JVM: each j2g run
  writes what it asked of its edge, `OUT/edge-asked.edn`, which `test/j2g/edge_own.ae` answers from the platform's class files,
  A8c's declarations, doc/go/J2G-SPEC.md "As built: the own recorder"; `--jvm` the frozen JVM's record); `bin/jrt`); `overlay/go/` patches Go's runtime.
  `jdk/javac/`: javac's Java forms (jdk26u's jdk.compiler with its generated sources,
  java.compiler, `CommandLine` and the java.base classes javac's world needs, unpatched; jrt's
  own Java and j2g variants for that world in `overlay/jdk/javac/`; since JN7 also the JDK build's
  tools `bin/jrt-convert`'s generate step runs on the tool, `make/jdk/src/classes/build/tools` as
  module `buildtools`, with java.xml's SAX parser and the JDK classes they need beyond the
  program's, `overlay/jdk/javac/closure.txt`, and jrt's zlib ports (`Deflater` since JN7, in the shipped world since JC6b with `Inflater`); since JFS48 (b) the
  langtools tools `make/langtools/tools/{compileproperties,propertiesparser}`, which generate
  jdk.compiler's resource bundles and `CompilerProperties`/`LauncherProperties` on the tool in
  `convert`'s generate step, compared with the build tree's (since JO3 by its record, `jdk/javac/generated.sha256`, the build
  tree the oracle tier's: doc/JDK-OPTIONAL-SURVEY.md, "As built: JO3, JO4"), and since JFS52 (b) `flagsgenerator`,
  `FlagsEnum`, through javax.tools' API: `ToolProvider`'s tool-world variant returns javac on
  Arbace's `JavaCompiler`, `SystemCompiler`, JavacTool's tasks over its file manager as a standard
  one, against the platform), its source list, provenance
  and edge (`jdk/javac/edge.edn`: what javac's world asks beyond `jdk/edge.edn`), made by
  `bin/javac-vendor convert`: since JN5 read by javac on Arbace (the fixpoint: javac's tool reads
  javac's own sources into these forms; javac's read left to the cases `--no-javac` falls back on, JN9f), the edge recorded without the JVM
  since 2026-11-30 (the questions of javac's tool build's j2g run, its `edge-asked.edn`, kept beside the tool by `bin/javac-vendor tool`,
  answered by `test/j2g/edge_own.ae`'s `javac-record` less `jdk/edge.edn`; `edge`, `edge-verify` with its negative control;
  doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: javac's edge on the own recorder"; the frozen JVM's `edge --jvm`) (`verify` byte for
  byte, no JVM, `check`: j2g translates javac's world; doc/classes/JAVA-FRONTEND-SURVEY.md, JN2, JN5); the input of javac's tool build,
  `bin/arbace-go --build-java` (`target/arbace-go/<arch>/arbace-javac`, not shipped). javac runs on
  it (JN3) through its command line on Arbace, `jdk.internal.jrt.javac.Main` with an Arbace file
  manager (jrt's own Java in `overlay/jdk/javac/jdk.compiler`), against the platform: the JDK build
  tree's exploded modules with their jmods' module descriptors (since JN6 all 68 of the image, as
  the JVM's javac sees them; the provenance files' `:jdk` names the platform by its pin), pinned by
  `jdk/javac/platform.sha256` (`bin/javac-vendor platform-pin`), and `--release N` served from the platform's own ct.sym (JCS50 (b),
  `jdk.internal.jrt.javac.ReleasePlatforms`): made by the JDK build's CreateSymbols interpreted on javac's tool over jdk26u's symbols data
  and the own platform, byte for byte the build's (`bin/javac-vendor ct-sym-own`, `test/javac-platform/ctsym.bash`), pinned by
  `jdk/javac/ct-sym.sha256` (`# kind: own`), kept in the own platform's cache and linked into the platform; `bin/javac-vendor classes`
  compiles the baseline, the samples and java.base's closure (`-g:none`) by javac on Arbace and by
  the JVM's javac and compares the class files byte for byte (`java.base`: java.base as the JDK
  build compiles it, against the build's classes). repr/java's reader runs on the tool (JN4; the
  default since JN5): `--build-java` embeds `arbace/repr/java` and compiles it by c2j on a
  first tool build (`target/arbace-go/aot-reader`, kept by key; j2g's `--embed`); `read-jdk`'s
  `--patch-module` against the same platform. `bin/arbace-go` builds
  (`--build`, `--build-tests`, `--pgo`, by the tools' host; the test build's Java
  fixtures committed as forms in `test/java-fixtures/`, `bin/clojure-tests --java-fixtures update`,
  `verify`), smoke-tests and runs it; `--build-program DIR` (REAP7, doc/go/BUILD.md, "A user's
  program"; `make program DIR=...`) builds a user's program: `DIR/program.edn`'s entry (`:main NS`, its
  `-main`; `:main-class CLASS`, its `main`; neither: `go/` a Go program, `arbace.build.go` alone),
  `src/`'s namespaces compiled by c2j and embedded (its `.clj` and `.cljc` translated into `.ae` by
  repr/clojure first, REAP7b), `java/`'s Java forms and the compiled namespaces translated by j2g with
  the shipped build's compiled namespaces (the shared library `bin/lib/program.bash`, RPS97 (b); its `program_base` takes the first of `ARBACE_PROGRAM_BASE`, `target/arbace-go`, the gate's build at the checkout's key (`ARBACE_GATE_EXES/KEY20/amd64`, computed as the gate does by `bin/lib/gate-cache.bash`'s `arbace_gate_cache`; `ARBACE_GATE_CACHE` overrides) and stage 0's `target/seed`, which `bin/seed --build` makes, whose `aot.key` is the checkout's: `aot.runtime` beside it names their runtime; else stage 0's compiled again, else a
  `--build` first; j2g's `--entry`, `--entry-arg`, `--resources`, `--java-namespaces`: the packages'
  namespaces no-op loaders), `go/`'s Go packages compiled (a package goi's checker refuses is a build error, RPS102 (b); REAP7b: listed in a goi table of the
  program's own, `bin/goi table --program-list FILE --program-root DIR`, and printed into the module by
  `bin/build-go --root DIR`, a package outside the module `arbace` a module of its own under
  `_modules/`), into
  `target/arbace-go/programs/NAME/ARCH/NAME`, cached by key; `--build-program --check` (`make
  programs-check`) builds and runs the samples of `test/programs/` (Clojure, Java forms, Go forms,
  mixed) against their runs (`bin/gate` the `mixed` sample and `bad-go`, the one that must not build, `make programs-essential`; `--weekly` all, `programs-full`). Its namespaces are compiled to Go (`ARBACE_AOT=1`, the
  default since S6; `ARBACE_AOT=0`: evaluated from the image of prepared namespaces, as before):
  by the host when its runtime (`bin/lib/version.bash`'s `arbace_runtime_key`: `arbace/lang`,
  `go`, `overlay/jdk`, `jdk` but j2g's edge, `jdk/javac/`, `jdk/provenance.edn`, `jdk/platform/`, `overlay/jdk/javac/`, `arbace_crop_paths` and `arbace_runtime_not`'s embedded crops' Go forms) is the checkout's, one j2g run, after the host
  compiles them (since 2026-11-20, doc/go/BUILD.md, "The build in bounded steps": one stage's process at a time, the
  printer gone before `go build`, which runs under `bin/lib/go-build.bash`'s policy, the print in chunks; until then j2g started
  as the host compiled them, SA160, `ARBACE_BUILD_CHUNKS=0`), about 2.5 to 3 minutes; else by a first build of the program, two runs, about
  5.5 minutes (after a change to the runtime). The test build reuses the shipped build's compiled namespaces when made from the same sources and
  runtime (`target/arbace-go/aot.key`); `bin/build-go` keeps a cache of printed packages
  (`--print-cache`, `.tmp/repr-go-print-cache`); `--fixpoint` builds G1 by the host, G2 by G1, G3 by G2 into
  `target/arbace-go/fixpoint/` and requires G2 = G3. The oracle (`bin/oracle`, `test/oracle/`,
  `doc/go/ORACLE.md`) checks it against the frozen JVM Arbace (the v4 jar's expected results,
  `test/oracle/expected`), against its known mismatches `test/oracle/known-go-amd64-frozen.edn`; the runner
  on stage 0 since 2026-11-30 (no JVM: the expected files read and printed back byte for byte first), the
  frozen JVM only recording them.
  Notes in `doc/go/`.
- The box (B1b, `doc/go/BOX-NOTES.md`; arbace-2026's doc/go/BOX-SURVEY.md): Arbace built with TamaGo (`GOOS=tamago`) as a
  guest of its own monitor, parked 2026-10-26, left at the fresh repository's trim (GG4; doc/ARBACE-2026.md): `box/`, the scripts
  `bin/box-*`, `tamago/goos/`, the box's records, `tools/chrootrun`, `tools/elfsyms`, jrt's `GOOS=tamago` files, `overlay/go/syscall`,
  `arbace/box/{elf,print,rebuild}.ae`, `bin/arbace-go --build --box` and `bin/goi check --box` are arbace-2026's. Its seven arm64
  `.s` files are the assembly crop's corpus `test/asm/corpora/a64-box/`. What stays, entangled with the core and deferred (CLAUDE.md,
  "Parked and entangled"): `tamago/goroot/` (TamaGo's runtime and standard library as Go forms, GOROOT/src's layout: goi's table,
  repr/go's native reader, `gate_key`) and `tamago/cmd/` (Go's toolchain as Go forms, S9: the 105 packages of GOROOT/src/cmd that
  `compile`, `link` and `asm` build from, the source of `go/arbace/repr/go/internal/`), converted by `bin/tamago-vendor` and
  `bin/toolchain-vendor` (`convert`, `verify`; their `check`s and `tamago-vendor`'s goos module name parts that left with the box);
  the store (S3): blobs and refs in a host directory (`ARBACE_BOX_STORE`), the namespace `arbace.box` over it natively, with
  `arbace.box.host`, jrt's store and spawn; `arbace.box.plan` (go list's part of repr/go's loader), `arbace.box.build` and
  `arbace.box.convert`; `bin/lib/box-overlay.bash`, `tools/goplan`; doc/go/BOX-NOTES.md.
- `test/java/`, `bin/java-check`: Java's conformance check (doc/classes/JAVA-CONFORMANCE-SURVEY.md,
  JC1-JC8, "As built: JC1", "As built: JC2"), as goi's `bin/goi check` is Go's: jdk26u's jtreg tests read in place at the
  platform's pin (corpora by area and category, `test/java/corpora.edn`: `jdk/java/*` but AWT and beans,
  since JC6 ("As built: JC6") the rest of `jdk/` but its desktop parts and `hotspot/jtreg/runtime`,
  `langtools/tools/javac`, `hotspot/jtreg/compiler`'s plain, `@compile` and JIT-option runs) and Arbace's
  own JLS programs (`test/java/jls/`), each test's files put in a package of their own (`package tNNNNN; `
  before the first line), the JDK's runs recorded as data (`test/java/ref-jdk26.edn`, `--record-ref` with
  the system's JDK, `--only` keeping and checking every other line; the check needs no JVM), the levels `read` (repr/java on javac's tool executable), `nread` (JFS123 (b), outside the gate: the read without javac, `bin/repr-java read --no-javac`, its forms against `read`'s byte for byte, `test/java/check-nread.edn`, `make java-check-nread`),
  `interp` (each package required file by file as the REPL loads it, `--load do` the one-`do` mode, and
  `main` run on the executable, `test/java/run.ae`; since JCV1 (the user's decision of 2026-11-07, "As built: JCV1")
  a test `test/java/verdicts.edn` marks `:status` (`bin/java-check verdicts`: its source set can fail by itself, or it prints
  nothing) judged by its own verdict, jtreg's (status 0, no other thread's exception uncaught), the rest (`:stdout`) by
  status and stdout's digest, also with identity hash codes masked, against the JDK's), `compiled` (JC2, "As built: JC2": the tests translated by j2g in
  shards of programs, `bin/j2g --program` with the build's compiled namespaces (`program_base`'s, RPS161 (b); `JAVA_CHECK_AOT` overrides) and `bin/build-go`, a
  test j2g refuses or whose Go does not compile taken out, each `main` run on its program) and `classes`
  (javac on Arbace's class files against the JDK javac's; since JCV1 javac's acceptance, the digest the oracle tier's), results
  against `test/java/check-LEVEL.edn` (`--record`; the JDK's record's judgment, rows `LEVEL.jdk`, is the oracle tier's, by hand at a tag:
  `bin/java-check --judge --oracle [--latest-saved]` against `test/java/oracle/`),
  every test not passing in a class of `test/java/divergences.edn` (`--stale-reasons LEVEL`, D356-2 (a): a record's rows whose
  reason cites a class or member the world now holds, no run, with its controls); the namespace `java.check`
  (`test/java/check.ae`) on the tools' host; the essential subset's forms committed in `test/java/forms/`
  (`--forms verify|update`); `diagnostics` (JC3, "As built: JC3"): langtools' golden-diagnostics tests
  (compile-fail-ref, the corpus `langtools-diagnostics`), run in place by javac on Arbace as jtreg runs
  them, the output against the golden file line by line (`test/java/check-diagnostics.edn`); `print` (REAP5,
  doc/FULL-SUPPORT-SURVEY.md, "As built: REAP5"): each test's forms printed back to Java by repr/java's
  printer (`test/java/print.ae`), javac on Arbace accepting it, read again to the same forms, mode `:full`
  printed back byte for byte, its class files against the original's (`test/java/check-print.edn`; since JCV11 (b), 2026-11-08, a sub-level reported beside the pass, not counted: a test whose class files differ only by what the forms do not record passes, the difference its row's note).
- `doc/README.md`: the way into the pages of `doc/`, for a first reader; `doc/MILESTONES.md`: the milestones until 2026-12-08 with
  their numbers (the old README's).
- `doc/core/GUIDE.md`: a first reading of the core (the common representation, `arbace/kernel/`, `bin/core-kernel`): what it
  is, a map of doc/core/SPEC.md, where the code lies, ten commands to run by hand, its words.
- `doc/core/OWN-FILES-SURVEY.md`: `bin/arbace run|check|build FILE...`, a person's own files in several languages as one program
  (`arbace/kernel/own.ae`, the runner `tools/ownrun/`; its programs `test/core/own/`, run by `bin/core-kernel own-sample`).
- `doc/core/LIMITS.md`: what the core refuses by name, answers otherwise or leaves unchecked, a table a source language.
- `doc/core/BOUNDS.md`: the core's time and peak memory a stage, against the crops' machines, and what is not measured.
- `doc/ALPINE.md`: the host's Alpine packages as one minimal `apk add` line (`bin/alpine-env
  world`, `check`, `simulate`), the subset Arbace uses, and what apk does not provide (jdk26u,
  TamaGo's Go, Go's module cache: only `bin/gate --full`'s vendoring checks need it). jdk26u's sources and tests by its pin
  (JO1, doc/JDK-OPTIONAL-SURVEY.md): `bin/lib/jdk26u.bash`'s resolver, `$JDK`, else `/root/jdk26u` at the pin, else the tree
  `bin/jdk26u fetch` fetched shallow into the main checkout's `.tmp/jdk26u/COMMIT` and verified by its commit and tree id
  (`bin/jdk26u check`); the gate exports it as `JDK`. go-whim's sources (`crefactor/`, `whiml/`, `whimsical/`, which the C, OCaml and Scheme readers
  read in place) come in by their pin the same way, the checkout at `/root/go-whim` retired from the host (the user, 2026-12-10):
  `bin/lib/crops/gowhim.bash`'s resolver (`$GOWHIM`, else `../go-whim` at the pin, else the tree `bin/go-whim fetch` fetched shallow into the main
  checkout's `.tmp/go-whim/COMMIT`, verified by its commit and every pinned tree id; `bin/go-whim path|check|test`; `bin/gate --pins` checks it;
  in `arbace_crop_paths`' libraries, so out of every key). No build
  uses cgo (`CGO_ENABLED=0` everywhere, 2026-10-16).
- `Makefile`: a familiar interface for newcomers, nothing more (`make help`): each target runs a
  script of `bin/`, which holds the logic. Keep it in step with `bin/`: when a script's name or
  options change, or a script becomes an objective of the repo, update its target and `##` line;
  `make check-makefile` (the essential gate's first step) checks the scripts it runs exist.
- `bin/gate` is the check every change to main must pass. Since GT1-GT3 (doc/GATE-SURVEY.md,
  "As built: GT1-GT3") its steps are data, `test/gate/steps.edn` (each step's command, the steps it
  needs, its declared inputs: files, hosts, pins, environment), and after stage 0 the planner
  `test/gate/plan.ae` (on stage 0) keys each check over them, never the commit, and skips one that
  passed at its key in the store of passes (`ARBACE_GATE_STORE`, default the main checkout's
  `.tmp/gate-pass/`, shared by the worktrees: each pass with its commit, worktree, date, seconds,
  peak memory, log); the builds (`go-build`, `javac-tool`) run when a check that runs needs them;
  a check's key also holds what its shell scripts source (`test/gate/sourced.ae`: a change to `bin/lib/tmpdir.bash` or
  `host.bash` runs nearly every check again, doc/GATE-SURVEY.md, "As built: the planner follows `source`");
  `bin/gate [--full] --plan` prints each step's decision and why, `bin/gate --why STEP` what changed
  since its latest pass, `--rerun` runs every check; since batch 4 (doc/ORACLE-RECORDS-SURVEY.md, ORS1 (a), ORS8 (a)) `bin/gate --oracle` (alone,
  or `--full --oracle` beside `--full`'s) runs the oracle tier, the `:phase :oracle` steps that run a host toolchain (gcc, clang++ and g++, Chez,
  GHC, rustc, OCaml) on Arbace's output or against the records and packs (`bin/oracle-records`, `test/*/records/`), one after another, a step
  whose host's identity is none here `absent` (no key, no run, no failure); never in the essential gate, `--full` or the clean run; since GT4-GT6 (doc/GATE-SURVEY.md, "As built: GT4, GT6")
  `bin/gate --audit [STEP...]` runs a check under strace and fails on a file of the checkout it reads
  that its declared inputs do not cover (the declarations are the audit's; `make gate-audit`), one skipped
  light check (the oldest pass) reruns each gate as the canary (`GATE_CANARY=0` not), `--prune` trims the
  store (the last 5 passes and 30 days per step) and the executables' directories but the newest 3, when older than a day, the planner fails on a table that names no file, step or
  host, a step over three times its latest passes is flagged, the `:heavy true` steps (measured peaks above
  8 GiB, `:mem-gib`) run each under `GATE_HEAVY_CMD` (default `bin/heavy-lock`: the host's big-job lock
  `ARBACE_HEAVY_LOCK`, by default the main checkout's `.tmp/big.lock`, taken in turn, a FIFO of tickets in
  front of the flock that plain `flock big.lock` users still exclude; GTS32 (a), `make gate-queue`; since 2026-11-23 (the
  user) two slots, `big.lock` and `big.lock.2`, a job beside another admitted only when its `HEAVY_MEM_GIB` (default 24; the
  gate's steps their admission, `--concurrent`'s run `all`) fits MemAvailable less 2 GiB less what the other holder declared
  and has not reached, the head that does not fit waiting, a later ticket that fits passing it only to run beside a holder: backfill, 2026-11-24; since 2026-11-25 (the user, after an OOM) one slot by the file `big.lock.slots` (`HEAVY_LOCK_SLOTS` over it), the second
  slot taking only a job declared at most `HEAVY_LOCK_SMALL_GIB`, else the file `big.lock.small_gib`, else 8; 16 since
  2026-11-26, the user; since the evening of 2026-11-26 (the user) two slots again, each job in a cgroup v2 group of its own whose
  memory.max is 125% of its declaration (`HEAVY_LOCK_CAP_PCT`), the memory rule counting every job at its cap; the cgroup2 mount is by hand,
  for the boot, `HEAVY_LOCK_CGROUP=0` without; since 2026-11-29 (the user: "more lock slots") N slots, `big.lock.K` for K of 2..N, N
  `HEAVY_LOCK_SLOTS`, else `big.lock.slots` (4 on the host), else 2, read on every look, the lowest free slot taken, a job alone only when
  every other slot is free, backfill and the memory rule over every holder, one look at a time under `big.lock.admit`, the two-slot
  version's waiters (a state, no `.v-` mark) able to over-admit beside slots 3..N until they run out; doc/GATE-SURVEY.md, "As built: N
  slots") and the
  gate itself does not (a caller that holds the lock sets `GATE_HEAVY_CMD=env`, else the gate waits for it),
  the `:heavy :inner` ones not: their tools take the lock around their heavy process alone (since GT5,
  GTS31 (b), `bin/lib/heavy.bash`: `bin/j2g`, repr/go's native reader and converter, repr/java's corpus
  reads, under `ARBACE_HEAVY_CMD` unless `ARBACE_HEAVY_HELD`; outside the gate `ARBACE_HEAVY_CMD` is unset and the tools take
  no lock: run a heavy command by hand as `bin/heavy-lock CMD`, or with `ARBACE_HEAVY_CMD="$PWD/bin/heavy-lock"`, an absolute path, as the tools run it from their own directory), their light work beside the other steps;
  since GT5 (doc/GATE-SURVEY.md, "As built: GT5") the inner keys: a step's `:parts` are one check each
  (native-check and repr/java's tree checks per corpus, `NAME.CORPUS`; the parked sub-projects' corpora
  `:clean-only`, run with `GATE_ALL_PARTS=1`), a step's `:outputs` (`GATE_OUT`) are kept with its pass and put
  back when it is skipped, a step's `:uses` (`GATE_OUTS`) put its producers' outputs' digests in its key (an
  early cutoff, decided once they ran: the plan's `after`), Java's check is one step per level with its
  judgment apart (`bin/java-check --save DIR`, `--judge RESULTS...`: a classes file reruns the judgment
  alone), the program hosts `:prog` and `:javac-prog` know the gate's executables and javac's tool by the
  units of the program j2g made (`bin/lib/prog-units.bash`, `units.tsv` beside the build) less a step's
  `:never-loads` (`arbace.j2g`: a j2g change that leaves the translations alone reruns only j2g's steps), the
  builds all run before the checks and the plan is made again after them, `bin/gate --audit` records the
  namespaces a step loads (`ARBACE_LOADED_LOG`, RT.load) and fails on one of its `:never-loads`, its reducer
  `tools/gateaudit` (Go, GTS30 (a)), and every `--full` ends with `--prune` (GTS34 (a)); since GT7
  (doc/GATE-SURVEY.md, "As built: GT7 (tooling)") `bin/gate [--full] --clean [--tag TAG] [--only STEP,...|failed|changed]` (`make
  gate-full-clean`, `make gate-full-clean-only`: a selection of steps rerun and merged into the tag's record) is the clean run at a tag: a fresh `git clone --shared` of HEAD's commit in
  `.tmp/gate-clean/SHA` with its own empty `.tmp/`, `target/` and `GOCACHE`, stage 0, the executables and
  javac's tool built fresh, no pass read, serial, every step run under the audit, every part, Java's levels
  on the read's cache forced (`JAVA_CHECK_FORMS_ONLY=1`), the externals checked by their pins first (`bin/gate
  --pins`), the record `test/gate/clean-TAG.edn` written into the invoking checkout and the passes (marked
  `:clean`) and the builds published into the shared store and executables' directory (a pass there that is empty or
  does not read replaced, GTS80 (a); `record_pass` writes each file through a temporary name); `--clean --only
  STEP,...|failed|changed` reruns some steps into the record, a program host not built compared by its build's key
  (GTS79 (b)), and a clean run that stops before its end still writes its record so far from its EXIT trap (`:stopped`; the
  user's ruling 3 of 2026-12-15, `test/gate/clean-resume-test.bash`), and goes on past a failed build, the steps that need it
  recorded `:not-run :behind` it (GM-3 (b), 2026-12-17); since GTS81 (a) each check family has a negative control, a case's run judged against another case's
  reference by the family's own judge, that must fail (`test/java/controls.edn`, `test/goi/controls.txt`,
  `test/clojure/controls.edn`, `test/oracle/controls.edn`, `test/diffcheck/controls.edn`): one that passes fails the
  step (doc/GATE-SURVEY.md, "As built: GTS72, GTS79-GTS82 (write-ahead)"; since GTS84-GTS86 also Java's diagnostics and
  print levels and goi's errorcheck and directory tests, every control judged from its subject's own run: "As built:
  GTS83-GTS87 (write-ahead)"; since GTS91 (a) also the read level's forms at `bin/java-check --forms verify`); `--full
  --concurrent` runs the chains at once under the big lock held once, the heavy steps on a lock of the
  gate's own (GTS37 (a)), since GTS227 (a) in memory lanes; since 2026-11-08 (the user) every other gate admits its steps by
  the essential memory lane (`bin/gate-lane`'s free mode: a step's `:mem-gib` against the host's MemAvailable less 2 GiB,
  the running steps' declarations not yet taken held back, two big steps at once when they fit, never none while one
  waits; then the heavy lock as before; `GATE_MEM_LANE=0` off; a peak over its declaration flagged in the summary;
  doc/GATE-SURVEY.md, "As built: the essential memory lane"; since GTS249 (a) `--full --concurrent`'s lanes on the same free
  rule, `GATE_LANE_RULE=budget` GTS227 (a)'s budget, the clean run's the budget until its first run in the lanes, GTS249 (b);
  GTS248 (a), write-ahead: `GATE_LANE_SHARED=1` keeps the free lane's state for the host in the main checkout's
  `.tmp/gate-lanes/` beside the store, the earlier gate's steps first, off by default until a night proves the lane: "As
  built: GTS248, GTS249"); `bin/gate-demos` repeats GTS42 (a)'s two demonstrations as plans (`bin/gate
  --full --plan --builds`); the executables and javac's tool are kept by key in
  `ARBACE_GATE_EXES` (default the main checkout's `.tmp/gate-exe`), shared by the worktrees;
  the programs of goi, Java's interpreted level, the suite and the oracle run under CPU-time limits with
  a wall cap and a quiet retry (`bin/lib/limit.bash`); the runner's logic is `bin/lib/gate-run.bash`, in
  every key with the planner and `bin/gate`'s header and summary not; the essential step `provenance`
  (`bin/provenance-check`) compares the provenance files' reader hash with repr/java's; each step's wall and CPU seconds and peak RSS
  (busybox `time -v`) in `.tmp/gate/NAME.mem`, a 5 s memory sampler's `.tmp/gate/mem.tsv`. The
  steps: the Makefile's scripts (`make check-makefile`) and `bin/`'s help against its header (`test/bin/help-header-test.bash`, queue 729), no git conflict marker in a tracked file (`bin/markers-check`, queue 559), the seed's pin and places (its hash when cached; GG1), stage 0 built from
  it (`bin/seed --build --no-aot`, kept by the seed's and Go's pins and its scripts' digest, GTS53 (a); under the heavy lock
  at its `:mem-gib` only when it builds, `bin/seed --kept` deciding, queue 655; in a linked worktree
  without a current one of its own the main checkout's when its pins are the worktree's, `bin/seed --kept`, hard-linked into
  the worktree's `target/seed`, `bin/seed --link`, GTS83 (a)), the executable and the test build by stage 0 (`bin/arbace-go
  --gate-build`, cached by key in `ARBACE_GATE_EXES/KEY20` (`KEY20` the first 20 characters of `bin/arbace-go --gate-key`; the one function `bin/lib/gate-cache.bash`'s `arbace_gate_cache` computes it for the gate and for the scripts run by hand; `ARBACE_GATE_CACHE` overrides, and a miss replaces only a directory of its own making, built beside it and swapped in under a lock, so a second run waits and then hits), and keyed by a hash of what they are built from,
  `gate_key`: `arbace/` less the namespaces no executable embeds (`bin/lib/version.bash`'s `arbace_embedded_sources`:
  repr/java and `arbace_crop_paths`' namespaces; repr/scheme, repr/cpp, repr/llvm, repr/python and theirs are in it since W2) and `arbace_embedded_resources` (si's `scheme/psyntax/psyntax.pp.ae`), `go/` less the crops' Go forms (`arbace_crop_paths`'; ci's, cinterp's and crt's are in it since C9, and since W2 oi's, si's `scm` and `scminterp`, pyi's `py` and `libm`: j2g copies them into the program), `overlay/` and `jdk/` less
  javac's world, `jdk/platform/`, OCaml's `jdk/ocaml/` and the provenance files, `x509roots/`, the fixtures' forms,
  `bin/lib` (less the repr checks', C's `ci/`, `arbace_crop_paths`' libraries (the core's `core/` among them since proofs-1226), `gate-run.bash`, `cover.bash` and since JO1 `jdk26u.bash`, keyed with the pin `jdk/javac/platform.sha256`, and since GG2 `arbace2026.bash`, its pins its content; queue 111: no build
  reads them), since GT7 `tamago/goroot` and `tools/godump` (goi's table), the build's scripts, the
  seed's and Go's pins, Go's `VERSION` and `ARBACE_HOST_EXE`'s bytes when set; seconds when unchanged, else two Go-hosted builds, about 3 to 4 hours (13,179 s at
  `be3d7933`, 2026-12-08, the test build 4,696 s of it): the test build reuses the executable's compiled namespaces), then
  concurrently the smoke test, the per-form differential check (`bin/diffcheck`, Futamura F2, since
  2026-10-17 in the essential gate: the oracle's forms evaluated against compiled by c2j, the Java
  forms interpreted against translated by j2g, against `test/diffcheck/known.edn`; since
  2026-12-24 the Java forms whole and a seventh of the oracle's files, which rotates, the whole in `--full`; run by hand, `bin/diffcheck`, `bin/generated-check` without EXE and `bin/clojure-tests --aot` without
  `CLOJURE_TESTS_AOT_EXES` call `bin/arbace-go --gate-build` themselves and take its executables from that same
  `ARBACE_GATE_EXES/KEY20`, a hit after a gate run of the checkout's key, else two Go-hosted builds), Clojure's suite on the test build (`test/arbace-go-results.edn`),
  the oracle against the frozen reference (its runner on stage 0 since 2026-11-30: no JVM), and goi's essential check (`bin/goi check
  --essential`: `$GOROOT/test`'s programs of `test/goi/essential.txt` interpreted against gc), Java's
  essential check (`bin/java-check --essential`: the jtreg tests of `test/java/essential.txt`
  interpreted from their committed forms against the JDK's recorded runs), and the generated variants'
  check (`bin/generated-check`, F7.3: `arbace/lang/go/CompilerNodes.ae` and `CompilerAOTFn.ae`, and
  since GP7 repr/go's generated Go forms, the dumper `go/arbace/repr/go/godump` and the renamed copy of gc's
  syntax `go/arbace/repr/go/internal/syntax`, regenerated and compared with the committed files), and since 2026-10-24 `bin/j2g-edge verify`
  (j2g's edge recorded afresh: an embedded namespace's new JDK class makes `jdk/edge.edn` stale; on the frozen JVM until
  2026-11-30, since on stage 0: the gate build's two j2g runs' questions, `KEY20/amd64/{j2g,j2g-tests}/edge-asked.edn`, answered from
  the platform's class files, with its negative control; the JVM's record the oracle tier's `j2g-edge-jvm`; since queue 848 followed
  by `bin/j2g-unit`, j2g's unit tests, on the gate's executable and that platform, and since 2026-12-22 by `bin/j2g-check order --controls`,
  Java's order of evaluation in j2g's Go, J2G-SPEC §7.2), and `bin/reap` (REAP1: the REAP matrix judged from the checks' recorded results, seconds), and since REAP8 the new levels' essential subsets (doc/FULL-SUPPORT-SURVEY.md, "As built: REAP8"): `bin/goi check --aot --essential` (`test/goi/essential-aot.txt`), `bin/java-check --essential-compiled` (the essential tests that pass compiled, one program cached by key) and `bin/clojure-tests --aot --essential` (`test/clojure/essential-aot.txt`'s namespaces compiled alone, cached by key), and since REAP7b, in `--full` since 2026-12-24, `bin/arbace-go --build-program --check mixed` (a user's program of the three languages, its Go package compiled through its own goi table, built on the gate's executable, cached by key, and run; `--weekly` all of `test/programs/`), and since SM9 Scheme's essential subsets, about 1.5 minutes in two chains (`si-essential`: `bin/si unit`, `test --si`, `check --only test/scheme/essential-check.txt` with the negative controls, `r7rs`, `srfi`, then `check --aot --only test/scheme/essential-aot.txt`, si-aot-essential's before the crops tier; `scheme-read-essential`: repr/scheme's read check and round trip over every corpus but whimsical, `spec-check`, `bin/si corpora files`; on stage 0 and Go alone, Chez's dumps of the essential corpora from `test/scheme/records/essential/`, SCS2 (a); the hosts `:chez` and `:chibi`, `test/gate/steps.edn`'s `:host-ids`, the oracle tier's), and since O8 OCaml's essential subsets, about 1.5 minutes in two chains (`oi-essential`: `bin/oi test`, `repl-check`, `check --only-list test/ocaml/essential-check.txt`, OC67 (a), with the negative control, then the four judgments of the records, OC160 (a), oi-divergences' before the crops tier; `ocaml-read-essential`: `bin/repr-ocaml corpus check`, `roundtrip --text samples stdlib`, `menhir --check`, `embed-check`, `ocamllex-check`, `ocamlyacc-check`, `own-read --check`; no AOT step, OC95 (a); on stage 0 and Go alone, the host `:ocaml` the oracle tier's), the heavy steps, the whole-program j2g runs among them, one at a time under the heavy lock. Since the crops tier (the user, 2026-11-17;
  doc/GATE-DIET-SURVEY.md, "As built: the crops tier") the essential gate is the core (makefile, markers, seed, stage0, go-build, go-smoke,
  diffcheck, suite-go, oracle-go, goi-check, goi-aot-essential, java-check, java-check-judge, java-compiled, suite-aot-essential,
  generated, jrt-deflate, jrt-derive, c2j-recur, repr-java-closure, provenance, j2g-edge, reap, crops-score, records-check, claude-md,
  caches-table, arm64-host, repr-go-carry, core-control, core-scheme-sample, core-wasm-sample, core-ocaml-sample, core-go-sample,
  core-python-sample, core-js-sample, core-kernel, core-kernel-cstruct-sample, core-cstruct-units-sample, core-flat-sample,
  core-flat-compile-sample, core-kernel-llvm-sample, core-units-managed, core-inventory, core-asm-sample,
  core-native-template-meaning, core-native-obj-sample, gate-tests-light, quiet-grep, silent-catches, silent-cases): a crop's essential subset (`:essential-when-changed CROP`, its own paths the table's `:crop-paths CROP`:
  namespaces, Go forms, scripts, records, fragment) runs in it only when those paths, its declaration or its environment changed since
  its latest pass, else it is deferred to the night's gate (the plan's and the summary's `night`, "deferred: no change to the crop's
  paths"; no run, no failure, no pass; a step that runs wakes a deferred one it needs; `--rerun` and `GATE_CROP_DEFER=0` defer
  nothing; `--nightly`, `--weekly`, `--full` and the clean run key them as before), the crops' small subsets one step a crop's chain
  where their keys agree (`asm-amd64-essential`, `asm-arm64-essential`, `a64i-essential`, `wasm-essential`, `llvm-essential`,
  `cpp-essential`, `si-essential`, `oi-essential`, `rust-read-essential`, `mlir-essential`; a merged step's `:controls` a vector, one entry a check;
  `gate.crops check`: a new crop's essential check in the tier). Since the cover (GDS21-GDS26 (a), the user 2026-11-17; on next since the 11-20 audit;
  doc/GATE-DIET-SURVEY.md, "The cover and unit keys", "As built: the 11-20 audit") a full-tier check's `:subsumes [STEP ...]` (unkeyed) names
  checks of a lower tier it checks every case of (the essential goi-check, goi-aot-essential, suite-aot-essential, programs, java-compiled,
  diffcheck, c-aot-essential and c-dg-essential; the `:full` rsi-essential under the `:weekly` rsi-check; since GDS28 (a), the
  user 2026-11-20, the crops' subsets whose other checks moved into the full tier: si-essential, scheme-read-essential,
  ocaml-read-essential (the step ocaml-read), oi-essential (oi-unit) and llvm-essential): in
  `--full`, `--nightly` and `--weekly` such a check (each part of a parted one) is `covered` (no run, no failure, no pass; a need that
  holds) when every subsumer runs whole in that run (not skipped; a rotated subsumer only when its `:subsumes-cases` names the
  subsumed step's cases and its run's lists hold them all, the rotation's subsets keeping the essential lists); the essential gate,
  `--rerun`, the clean run and `GATE_SUBSUME=0` run it. Since gate-budget-2-1224 (the user, 2026-12-24) an essential check of many cases
  runs a part of them that rotates, `:spread N` (diffcheck 7, java-compiled 3, c-check-essential and c-aot-essential 5): the planner
  picks slice K of N (the one whose latest run failed, else one that never ran, else the least recently run; an empty store: by the
  key), names it in the key (a line `spread K/N`: a pass holds for what ran) and in the plan, gives it to the command
  (`"$GATE_SLICE"`; the scripts' `--slice K/N`, `bin/lib/slice.bash`), and the runner notes it in the store's `_rotation/`, so that N
  keys that pass are the whole; the whole is also a full-tier step's (`test/gate/spread-test.bash`). Two limits: when a step's N
  changes, a failure still open under the old N is forgotten, so whoever changes an N looks at the step's open failures first; and a
  failure on a commit later amended or rebased, or on a dirty tree, does not count for the next choice. `bin/gate-unit-keys`
  measures which checks of a finished gate unit-level keys would have rerun (`test/gate/unitkeys.ae`, GDS26, GDS27). `bin/gate --full` adds, one after another (concurrently by chain with
  `GATE_FULL_PARALLEL=1`): javac's tool (`bin/javac-vendor tool`, built once per `arbace_javac_key`
  and kept by that key in `ARBACE_GATE_EXES/javac-KEY`, j2g on the gate's executable) and javac on Arbace (`bin/javac-vendor
  check --from`: the tool build's own j2g run, javac's world translated once; `verify`:
  javac's forms read afresh by javac on Arbace, `classes baseline samples jdk java.base`), then
  repr/java's checks on the tool (JN5, JFS9): `bin/repr-java
  check` (no JVM since 2026-12-01: the forms against their hashes and the oracle tier's suite record), `bin/repr-java roundtrip --corpus {part} --text` per corpus part (then mode `:full`
  printed back to the original Java, byte for byte; the classes level by javac on Arbace),
  `bin/jrt-convert verify` (`jdk/` converted afresh, byte for byte), `bin/clojure-tests
  --java-fixtures verify` (the verifies compare the provenance but its host, which names the tool
  that wrote it, JFS32), `bin/repr-java parse-check` (the native parser's trees equal to javac on
  Arbace's, JN8), `bin/repr-java front-check` (the converter's forms from the native trees equal to
  javac's trees', JFS66 (b)), `bin/repr-java attr-check` (the native provider's facts equal to javac on
  Arbace's, JN9a), `bin/repr-java nojavac-check` (since JN9f: the corpora read with no javac, every answer native,
  the forms equal to javac's; these four by corpus since GT5), `bin/java-check --levels L --save` for each of
  read, interp, classes, diagnostics, compiled and print (Java's conformance check, every corpus, a step a level
  since GT5), then `--forms verify` (the essential tests' forms read afresh) and `bin/java-check --judge` (the
  levels' results against the classes; its essential step `java-check-judge` too); then
  `bin/arbace-go --fixpoint --g1 "$GATE_CACHE"` (G1 the gate's build, `ARBACE_GATE_EXES/KEY20`, G2 and G3 built; `GATE_FRESH_G1=1`: G1 built afresh; a `--g1` directory not at the checkout's `gate_key` builds G1 too, three Go-hosted builds), then `bin/clojure-tests --aot` (Clojure's suite compiled, REAP3), then `bin/arbace-go --build-program --check` (every sample, REAP7b; this and the fixpoint `--weekly`'s since GD3, below); repr/go's round trips (`bin/repr-go roundtrip amd64`, `linux/amd64`, and
  `--text amd64`, each again with `--dirs`: mode `:full` printed back to the original text, byte for byte; then `bin/repr-go native-check --fresh`: the native reader's headers and trees equal to the helper's over every corpus, its raw forms resolved by the final ones, and the final forms of its dumps annotated by goi's checker equal to the helper's, as data and as `.ae` text in both modes), `bin/x509roots-vendor verify`, `check` (in the `repr-go` step); goi (`bin/goi
  annotations`, `test --gc`, `check --jobs 8`, then `check --aot --jobs 8`, after repr/go's round trips); then repr/clojure's
  (`bin/repr-clojure check`, `--suite`, `--roundtrip`); and last C's: `bin/ci judge-test`, then since 2026-11-02 its full checks as heavy steps, a part a corpus, judged against the records and never `--record` (`bin/ci check` on the gate's executable, `check --aot`, `dg`, `annotations`, `bin/repr-c check --tokens`, `parse-check`, `roundtrip`; doc/C23-SURVEY.md, "As built: C's full checks in the gate"; C's pins, gcc's and musl's tarballs and `test/c/host/`, in `bin/gate --pins`); then Scheme's (SM9, light, about 25 minutes nightly and 55 whole): `scheme-read`, `scheme-roundtrip` a part a corpus (the scans and whimsical; the probes, the R6RS, R7RS and SRFI corpora one part `corpora`, with `spec-check`), `si-check` (with `bin/si test`, `test --si`, `unit`, `fixpoint`, `check-suite`, `vendor verify`, `boot --check` on Chez), `si-aot` (`check --aot` rotated, `srfi --aot` and `r7rs --aot` whole), `si-corpora` (R7RS's, the SRFIs, Chibi's tests on Chibi, `corpora files|controls-test|divergences`), `si-ecraven` (`SI_TIMEOUT=300`) and `si-mats`, these two with GT8.4's `:rotate` over `test/scheme/subsets.edn`. Then OCaml's (O8, light, the chain `ocaml-full`): `ocaml-read` (the stdlib's and samples' round trips, `--text --types`, and ocaml-read-essential's other checks), `ocaml-roundtrip` a part a corpus (`--text`: the trees and `:full` byte for byte, natively; the opam set one part), `oi-check` (with `suite check`, `suite rollup`), `oi-unit` (oi-essential's tests, REPL check and judgments), `oi-aot` and `oi-suite-aot` (the light level, GT8.4's `:rotate` over `test/ocaml/subsets.edn`), `ocaml-judges` (`bin/oi judges-test`: OC120 (b)'s tests, OC130 (b), OC112 (b)'s expect check). Parked by the user, 2026-10-26, and out
  of `--full` (kept as they are, run by hand with their scripts and Makefile targets, revisited later
  piece by piece): the box (left at the trim, GG4: arbace-2026's),
  `tamago/` and `tamago/cmd/` (`bin/tamago-vendor verify`, `bin/toolchain-vendor verify`, `check`); repr/haskell
  and repr/rust (`bin/repr-haskell`, `bin/repr-rust` round trips), unparked 2026-11-03, are in `--full` again (`haskell-roundtrip`,
  `rust-roundtrip` and their crops' chains). Run it when the Java forms'
  front end, repr/java, repr/go, j2g or jrt change (after a change to `overlay/jdk/java.base`, jrt's closure
  or repr/java, `bin/jrt-convert update` first; after a change to what j2g asks of its edge,
  `bin/j2g-edge update`, after a gate build of the change). `--full` is serial by default since GT3 (GTS13 (a); at once its chains overload a 62 GB host:
  REAP9's runs, 2026-10-26). Since GD1 (doc/GATE-DIET-SURVEY.md, GDS1-GDS20 decided 2026-11-13, "As built: GD1") the night
  runs `bin/night` (its header the contract: a clean checkout at its upstream, the disk at most 85%, one gate, a pass
  fast-forwarding `--ff DIR`): `bin/gate --nightly` (GT8.4's subsets and slices; since GD2 every rotated subset by one rule, `bin/gate-subsets`; since
  GDS31 (a), the user 2026-11-20, also the big nightly checks with records by case, `bin/gate-subsets crops`: llvmi-check, llvm-read's verify-rt
  and verify-rt-heldout, c-dg, si-aot's check, wasm-roundtrip (`bin/repr-wasm roundtrip --only-list`) and haskell-lib-stg, every case once in
  seven nights, the subset every night), on the
  night that starts on Saturday `bin/gate --weekly` (since GD3 `--full` with the `:phase :weekly` steps and parts: the jdk corpora
  of repr/java's front and nojavac checks, cpp-roundtrip's libstdcxx-testsuite-every-40, rsi-aot's samples, javac-platform-rebuild, javac-ctsym-rebuild,
  rsi-check, si-ecraven-aot, haskell-target-probe, llvmi-aot, ocaml-typer-repros, ocaml-ppx-expect, RISC-V's rv64i-goroot and rv64i-torture (RV9+), core-asm-libc-arm64 (musl's aarch64 libc.a through our arm64 round trip, either host; libc-arm64-roundtrip-1224), on an arm64 host core-native-exe-arm64 (native-exe's six programs a64i cannot run, by the processor; skips-1224), the native emitters' templates judged whole core-native-template-meaning-whole (doc/core/SPEC.md §48; its sample is the full gate's), the JVM .class crop's jvm-classfile, jvmi-java-whole, javad-check, jvm-aot, jvmi-aot-b2j and jvm-source-weekly (JV9; the nine modules, the user 2026-12-12), JavaScript's jsi-ucd (JS12), the core's core-kernel-flat (C's run corpora on CR3's evaluator, doc/core/SPEC.md §37, recommended), core-kernel-fp-flags (the floating exceptions of a program that asks for them, on every road, §12), the tests no tier ran before 12-23, each its own step: c2j-tests (its recur test the essential `c2j-recur` since 2026-12-31), core-resume, goi-retry, java-runner, mliri-aot-cache, c-musl-lock and repr-go-controls (doc/GATE-SURVEY.md; the user 2026-12-23), core-jvm-jar (the frozen jar's class files lowered to units and back, in four shards) and core-ocaml-o24-sample (OCaml's effects on the core's fibers; both gate-steps-2-1224), Python's pyi-check-whole and pyi-clib-verify,, the fixpoint and programs-full, these two also
  on a night whose changes touch their `:also-changed` files; the parked `:clean-only` parts the clean run's alone); since GD3
  every key holds the epoch `test/gate/epoch` in place of the runner's and planner's text, and an audited step's arbace/ files are
  its load closure, `test/gate/loads.edn` (`bin/gate --loads-update`); `gate-tests`
  is a `--full` step but for its quick tests of the core's and the crops' judges, the essential `gate-tests-light` (gate-light-1223), CLAUDE.md's own test the essential `claude-md`; each C level's steps key its own records (`:c-records-*`).
  Since GD4 ("As built: GD4") the gate owns the disk and the memory: before each step a free-disk floor (`GATE_DISK_FLOOR`, 25 GiB,
  plus its `:disk-gib`; since 2026-12-31, the user, `GATE_DISK_FLOOR_SMALL`, 8 GiB, for a step whose passes recorded at most 1 GiB
  written, plus that and what the running steps may still write), below it the cheap prune, a wait shared by the run, then the step `deferred` (retried at the end; a run left
  with one is INCOMPLETE, exit 3), "No space left on device" in a step's log or outputs a failure; each step admitted by the larger of
  its `:mem-gib` and 1.1 x its recorded peak (the plan prints UNDER), that figure its `GATE_STEP_MEM_GIB`, under which
  `bin/gate-policy mem` caps the tools' `GOMEMLIMIT` defaults, and `ARBACE_DISK_POLICY=gate`, under which their disk guards yield;
  a big step (16 GiB or more) starts only in the memory that the running small ones may not still take (`GATE_LANE_STRICT=0` off; the
  ordinary gate's too since 2026-12-31, the user);
  the memory sized from one number, the host's RAM floor (`bin/lib/mem-floor.bash`: 56 GiB; the budget, `GATE_MEM_BUDGET_GIB`,
  52, `bin/heavy-lock`'s `HEAVY_MEM_GIB=all` 54, a cgroup cap of its own at that figure, one process killed past it, GM-1 (b); never the live MemTotal or MemAvailable, which the host's balloon moves: the
  user's ruling of 2026-12-15, doc/GATE-SURVEY.md, "As built: the memory floor"), a step that may run and declares more than
  the budget refused at plan time (`gate.plan`'s REFUSED lines);
  `bin/gate --nightly --concurrent` runs (`bin/night --concurrent`); `test/gate/caches.edn`, every cache with its rule, read by
  `bin/gate --prune [--dry-run] [--cheap] [--worktrees]` (the cheap rows at every gate's start; the essential `caches-table` holds
  every `.tmp` name of `bin/` to a row); musl's forms shared by key in the main checkout's `.tmp/shared`; the essential
  `records-check` (`bin/records-check`: each results file against its known file, `test/records/`; `make hooks` its opt-in pre-commit hook).
  Logs in `.tmp/gate/`. Go's build cache follows one rule, by hand and in the gate (`bin/lib/gocache.bash`'s `gocache_cap_kib`
  and `caches_go_busy`, `test/gate/caches.edn`'s `{gocache}` row; `test/gate/gocache-trim-test.bash`): the least recently used
  trimmed to 40 GiB, less when keeping it would leave under 35 GiB free, never under 8, nothing while a Go build runs and nothing
  while the cache is under its cap (no age-based wipe while there is disk to spare). A build of Arbace's holds the cache from its first
  step to its last (`gocache_held`, the lock `GOCACHE/arbace-build.lock`; `test/gate/gocache-held-test.bash`), and no trim runs beside it.
  Every `bin/arbace-go --build` first applies the rule to a cache inside the checkout or its main checkout, never to the user's own
  (`gocache_trim`; `ARBACE_GOCACHE_KEEP_MIN`, default 90, the gate's Go's own five days: no entry used within that many minutes
  removed), and the gate before its steps (8 GiB before 2026-11-19, which started each gate's builds cold; until then the builds
  by hand removed every entry unused for 90 minutes). No build may use the host's `go`: only TamaGo's (`ARBACE_GOROOT`).
  A landing on main runs `bin/landing-check [--dry] [BASE]`: the steps of the essential gate's plan changed
  since BASE that need no build and take under two minutes, by `bin/gate --steps`.
