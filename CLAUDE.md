# CLAUDE.md

Guidance for Claude Code when working in this repository: the contract. The layout in detail, as it was built, is
[doc/LAYOUT.md](doc/LAYOUT.md), a reference and not binding; where the two differ, this file and the code win.

## What Arbace is

Arbace is a Clojure derivative written entirely in symbolic expressions. Studying prior art and vendoring parts of it is always
allowed. The work is a derivation done once by hand, so it must stay reproducible from the record we keep.

Its purpose (the user, 2026-12-13): while an AI agent can already take any piece of software and make sense of it, Arbace intends
to be a more formal representation of the ideas the software culture has evolved over the last decades, which sooner or later may
serve as a framework for tools that make sense of any software at scale, with precision and with reproducibility, for the benefit
of humans and AI agents alike. Every crop, check and record serves one of the three: whole corpora read, run and printed (scale);
round trips byte for byte, each test judged by its own verdict, every non-pass in a recorded class with its evidence (precision);
every external pinned, the bootstrap a fixpoint, the journal and the clean run (reproducibility).

- The language is Clojure extended with idiomatic representations of other languages as forms (the Java forms, the Go forms,
  ...): the Arbace language, and the common representation its crops share (doc/CORE-SURVEY.md, CRS1 (c), CRS2 (b)).
- A crop is a language held through read and print interfaces on one runtime: read into forms, evaluated at the REPL, compiled
  ahead of time into the static executable, printed back to its source (REAP). Eighteen crops today (below).
- Long term: a standalone ecosystem, not binary compatible with Java (Java stays usable at the source level through repr/java),
  and a self-sustaining REPL inside a virtual sandbox, written in Arbace all the way down to the bare-metal ISA, in the way of Go
  plus TamaGo: /dev/kvm on amd64 (Alpine edge Linux host), Hypervisor.framework on arm64 (macOS host). Now: doc/AGENDA.md.
- Prior art: https://github.com/clojure/clojure (the language), https://github.com/openjdk/jdk26u (the JVM runtime),
  https://github.com/golang/go (a slimmer runtime, and a language projected into Arbace), https://github.com/usbarmory/tamago
  (Go on bare metal), https://github.com/candid82/joker (a Clojure dialect in Go).

## Where the history is

- This repository began with no history: its root commit is the tree of arbace-2026's tag `arbace-2026-final`
  (https://github.com/arbace/arbace-2026), byte for byte, and its second commit is the trim (the cut's entry in doc/JOURNAL.md
  at the tag `arbace-reaps-18-crops-v1`; doc/GREAT-GREAT-SURVEY.md). arbace-2026 keeps the whole history, the frozen branches
  `arbace-for-java-26` and `arbace-for-golang`, and every tag before the cut.
- A commit SHA cited in a kept document, record or comment names an arbace-2026 commit: read it at
  github.com/arbace/arbace-2026/commit/SHA or with `bin/arbace-2026 show SHA:PATH`. A cited path this tree lacks is listed in
  doc/ARBACE-2026.md.
- The tools read the old history by pin only (`bin/lib/arbace2026.bash`, `bin/arbace-2026 fetch|check|show|worktree|ancestors`),
  never from local tags.

## The bootstrap

- The seed is Arbace's Go program as Arbace printed it, `arbace-seed-go.tar.xz`: a release asset (`seed-<id8>`), never in git;
  git keeps its pin `seed/arbace-seed-go.tar.xz.sha256` and its places `seed/arbace-seed-go.tar.xz.url`. `bin/seed` fetches it by
  pin into the main checkout's cache `.tmp/seeds/SHA256.tar.xz` (a place is a hint, the pin the trust; `ARBACE_SEED_OFFLINE=1`
  never fetches) and builds stage 0 from it with Go's toolchain alone, `target/seed/<arch>/arbace` (a kept stage 0 never
  downloads).
- Stage 0 hosts Arbace's tools (`bin/lib/host.bash`; `ARBACE_HOST_EXE` names another). `bin/arbace-go --fixpoint` builds G1, G2
  and G3 and requires G2 = G3; `bin/seed --verify` prints the seed again from its commit, identical.
- Go's toolchain is TamaGo's go1.27.1, pinned by `seed/goroot.sha256` (`ARBACE_GOROOT`). No build may use the host's `go`, and
  no build uses cgo (`CGO_ENABLED=0` everywhere).
- Nothing builds or runs a JVM Arbace of the checkout: the JVM (Java 26 explicitly, `bin/lib/java26.bash`) runs only the frozen
  jar of `arbace-for-java-26-v4`, pinned by `test/oracle/frozen-jar.sha256`, for the oracle tier's records.

## Layout

One line a part; each points at its README, spec or survey. The detail: doc/LAYOUT.md.

- `arbace/`: Arbace's own code, namespaces `arbace.*`, all `.ae` (Clojure plus forms Clojure cannot evaluate): the vendored
  Clojure (doc/VENDOR-NOTES.md, doc/ARBACE.md), the Java forms' front end `arbace/classes/` (doc/classes/SPEC.md), c2j
  `arbace/c2j/`, j2g `arbace/j2g/` (doc/go/J2G-SPEC.md), goi `arbace/go/` (doc/go/GOI-SPEC.md), the bridges `arbace/repr/`, the
  build `arbace/build/` (doc/go/BUILD.md), and the crops' interpreters and checkers.
- `go/`: Go forms: jrt, the Java runtime on Go (`go/arbace/jrt`), goi's back end, the crops' Go back ends. `overlay/`: Go's
  runtime and JDK classes as Arbace patches them. `jdk/`: the JDK's Java forms and javac's (jdk/README.md).
- `bin/`: every command; `bin/lib/` their libraries. `Makefile`: a familiar interface, each target a script of `bin/` (`make
  help`); keep it in step with `bin/` (`make check-makefile`).
- `test/`: the checks, their records and known files, the gate's tables (`test/gate/`); `tools/`: helpers and oracles' dumpers.
- The crops' data: `c/` (Arbace's own C target, c/README.md), `cpp/`, `asm/`, `mlir/`, `scheme/`, `wasm/`, `js/`, `jvm/`
  (alliin's harvest), `x509roots/` (x509roots/README.md).
- `seed/`: the pins of the seed and of Go's toolchain and test tree. `tamago/`: entangled with the box (below).
- `doc/`: the agenda, the journal, the specs, notes and surveys, `doc/README.md` the way into them, `doc/MILESTONES.md` the milestones;
  `LICENSE.md`: every license.

## The crops' contract

There are eighteen crops (`test/crops/crops.edn`); the REAP matrix has eighteen rows, 72 cells since JS12 (`bin/reap`,
`test/reap/cells.edn`). A crop provides:

- a reader and a printer (`bin/repr-LANG read|print`), and its eval and AOT levels;
- its checks' records and the classes of every non-pass (`test/LANG/divergences*.edn`), each test judged by its own verdict where
  the user ruled it, no host toolchain at check time (host toolchains run only in the oracle tier, at their pins, never installed);
- its REAP row and its `crops-score` entry (`bin/crops-score`: completeness, maturity and independence, doc/CROPS-SCORE.md;
  `test/crops/scores.edn`);
- its gate fragment `test/gate/crops/LANG.edn` with negative controls, and its paths out of every key when no executable embeds
  them (`bin/lib/version.bash`'s `arbace_crop_paths`).

## The gate

- `bin/gate` is the check every change to main must pass. Its steps are data (`test/gate/steps.edn` and the crops' fragments); the
  planner keys each check by its declared inputs, never the commit, and skips one that passed at its key (the store of passes,
  the main checkout's `.tmp/gate-pass/`). `bin/gate --plan` prints each decision, `--why STEP` what changed.
- The tiers: the essential gate (the default), `--full`, `--nightly` and `--weekly` (`bin/night`), `--oracle` (the host
  toolchains, never in the others) and `--clean` (a fresh clone, audited, at a milestone).
- The essential gate is the core (makefile, markers, seed, stage0, go-build, go-smoke, diffcheck, suite-go, oracle-go,
  goi-check, goi-aot-essential, java-check, java-check-judge, java-compiled, suite-aot-essential, generated, jrt-deflate,
  jrt-derive, c2j-recur, repr-java-closure, provenance, j2g-edge, reap, crops-score, records-check, claude-md, caches-table,
  arm64-host, repr-go-carry, core-control, core-scheme-sample, core-wasm-sample, core-ocaml-sample, core-go-sample,
  core-python-sample, core-js-sample, core-kernel, core-kernel-cstruct-sample, core-cstruct-units-sample, core-flat-sample,
  core-flat-compile-sample, core-kernel-llvm-sample, core-units-managed, core-inventory, core-asm-sample,
  core-native-template-meaning, core-native-obj-sample, gate-tests-light, quiet-grep, silent-catches, silent-cases) and the
  crops' essential subsets, each run when its crop's paths changed. diffcheck, java-compiled and C's two run lists take a part of
  their cases that rotates (`:spread N`); the whole is the full tier's.
- Heavy steps run under the host's big-job lock (`bin/heavy-lock`); run a heavy command by hand as `bin/heavy-lock CMD`, or with
  `ARBACE_HEAVY_CMD="$PWD/bin/heavy-lock"`, an absolute path.
- Who runs which gate, and when, is the user's rule (doc/AGENDA.md, "Standing rules"). The mechanics: doc/GATE-SURVEY.md,
  doc/GATE-DIET-SURVEY.md and doc/LAYOUT.md.

## Data outside git, by pin

Each is a pin in git, a store in the main checkout's `.tmp/` (shared by the worktrees and the clean run's clones) and a fetch tool;
a place is a hint, the pin the trust:

- the seeds (`bin/seed`), jdk26u's sources and tests (`bin/jdk26u`, `bin/lib/jdk26u.bash`), go-whim's trees (`bin/go-whim`),
  arbace-2026's history (`bin/arbace-2026`), the oracle packs (`bin/oracle-records`), the frozen jar, the crops' corpora;
- the oracle toolchains (gcc and g++, LLVM, Clang and lld, GHC, rustc, Chez, Chibi, CPython, Chromium, the RISC-V GCC): pinned
  apks extracted into the main checkout's `.tmp/`, never installed.

## Parked and entangled

- Parked (the user, 2026-10-26): the box (Arbace as a TamaGo guest of its own monitor) and the UI experiments (the macOS UI, the
  iOS app). Both left at the trim (doc/ARBACE-2026.md) and will become projects of their own.
- Entangled, deferred (GGS14 (a); doc/GREAT-GREAT-SURVEY.md §4.3): what the core still uses of the box stays, its resolution to
  be discussed later: `tamago/goroot/` (goi's table, repr/go's native reader, `gate_key`), `tamago/cmd/` (gc's syntax and compile
  closure in `go/arbace/repr/go/internal/`, `arbace.go.gc`, RISC-V's rvgo), the store and spawn (`arbace.box`, `arbace.box.host`,
  jrt's store and spawn, `HostStore`, `HostSpawn`, crt's spawn), `arbace.box.plan` with `tools/goplan` and
  `bin/lib/repr-go/plan-check`, `arbace.box.convert` and `arbace.box.build` with `bin/tamago-vendor` and `bin/toolchain-vendor`,
  `bin/lib/box-overlay.bash`, and doc/go/BOX-NOTES.md.
- No new code may depend on `arbace.box.*` or `tamago/` beyond that list.

## Records

- `doc/AGENDA.md` holds the current state of the work. Keep it up to date: rewrite it freely so it always reflects where things
  stand and what comes next.
- `doc/JOURNAL.md` is append-only. Add a dated entry for every important decision or action: what was done, why, and what
  alternatives were considered. Name sources precisely, including repo, path and commit/tag for anything studied or vendored.
  Never edit or delete past entries; correct them with a new entry. Write it so the progress could be recreated from it. It
  started over at the cut; at each milestone it starts over again by the user's decision, the earlier journal kept at its tag.
- When vendoring code from prior art, record its origin (repo, path, revision) in the journal and next to the vendored code (for
  `arbace/`, which holds only `.ae` files: `doc/ARBACE.md`), and its license in `LICENSE.md`.
- `LICENSE.md` holds all licenses: their full texts and which files each covers. Licenses are stated nowhere else, apart from the
  notices source files came with, which stay. Extend it when vendoring from a new source.

## Working conventions

- Data and source formats target the Clojure reader (`read`), not strict EDN; where in doubt the Clojure reader wins.
- The tools' names: the bridges between a language's text and its forms are the `repr` family (read/print: repr/java, repr/go,
  repr/clojure, ...), and the translators are c2j (Arbace's namespaces → Java forms) and j2g (Java forms → Go forms); "AOT" names
  the whole compiled pipeline (doc/NAMING-SURVEY.md, in arbace-2026's records the older names).
- The tools run on the tools' Go host, stage 0 by default (`bin/lib/host.bash`, `bin/lib/tools.bash`); repr/java's read and javac
  on javac's tool executable.
- Put temporary and scratch files in `.tmp/`, which is gitignored. The scripts of `bin/` set `TMPDIR` to `.tmp/tmp` when it is
  unset (`bin/lib/tmpdir.bash`).
- The libraries of `bin/lib/` refuse a missing `$root`: sourced with `$root` unset, empty, relative, `/` or not the checkout, they
  print one line naming themselves and load nothing (`bin/lib/root-guard.bash`, queue 638, the user 2026-12-10), so set `root`
  to the checkout's absolute path before sourcing one by hand.
- Work branches go to the remote `mac`; GitHub's origin holds main (the frozen branches are arbace-2026's).
- Never create or modify anything under `.claude/`.
