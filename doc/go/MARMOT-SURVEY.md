# marmot — survey

Status: a survey for the user's decision, 2026-12-01 (branch `marmot-survey-1201`, at `mac/next` 7ee3e80f4). The user
asked what https://github.com/Gaurav-Gosain/marmot is and what it could bring to Arbace. Nothing here is built and
nothing is vendored. The repository was read from one shallow clone (`.tmp/prior-art/marmot`, commit below), from the
GitHub API (anonymous read-only queries), and four of its Go files went through `bin/repr-go syntax-errors --decls` on
stage 0 (§2.3). None of its code was built or run, and no module was downloaded.

It sits in doc/go/ because marmot is a Go toolchain: the Arbace parts it touches are goi (doc/go/GOI-SPEC.md), the build
of a Go program (doc/go/BUILD.md), the Go runtime Arbace runs on (doc/go/JRT-NOTES.md, `overlay/go/`) and the long-term
runtime design (doc/AGENDA.md, "Long term").

## 1. What marmot is

**Purpose.** marmot is a Go compiler that keeps Go's front end and replaces gc's back end with MLIR and LLVM. In its
README's words: "Keep your Go code and your `go.mod`, switch the compiler, and get small, fast native binaries and errors
that show you the fix." Its status line says "experimental ... not ready for production use". It also bundles a
go-command replacement: `build`, `run`, `test`, `check` (fmt, vet, lint, gopls, vuln and tidy in one cached pass), `fix`,
`fmt`, `watch`, `repl`, `bench`, `prof`, `size`, `generate`, `bind` (Go bindings from a C header), `mcp` (an MCP server
for coding agents), `explain` and `doctor`.

**The pinned state.**

| | |
| --- | --- |
| Repository | https://github.com/Gaurav-Gosain/marmot, branch `main` |
| Commit read | `2b5f838622d096c6d9c99053614e4d75cfcb6cb8` (2026-11-30 18:30 UTC, "tier0 arm64: x + c and x - c with c = -2^63 ...") |
| First commit | `b1b92f5343fed839b764d1389480af506c56f4fc` (2026-11-11 16:28 UTC, "Add spec, runtime core contract, and build skeleton") |
| Activity | 1,410 commits in 20 days, all by one contributor; no release and no tag; 114 stars, 1 fork; 4 issues, 1 open (#4: `reflect.makemap` and seven other runtime symbols missing at link time for a real program, dnscontrol) |
| License | **none**: no LICENSE file at the top level, and GitHub reports `license: null` (§1.1) |
| Platforms | macOS on Apple Silicon (the main one), Linux on x86-64 (tested); Linux on arm64 "builds, not yet run under test"; wasip1/wasm32 in progress; no Windows |

**Architecture** (docs/design.md, read against the code):

1. **Front end, in Go.** `go/packages` (which runs `go list`), the `go/types` checker and `golang.org/x/tools/go/ssa`
   turn source into SSA with generics expanded (`internal/loader`, 4.0k lines). `internal/codegen` (16.7k) writes each
   package as MLIR text: plain operations in MLIR's `llvm` dialect, Go's meaning in a small `go` dialect (`go.index`
   with its bounds check, allocation, interface calls, `defer`, string concatenation). `internal/specialize` (7.6k) and
   escape, region, lifetime and open-coded defer passes work at this level. `internal/mlir` (134 lines) only prints
   text: "It does no parsing and no validation".
2. **Back end, in C++** (`backend/`, 31.7k lines of C++, 6.3k of MLIR tests, a TableGen dialect): the `go` dialect, its
   passes (bounds-check elimination, devirtualization, loop versioning and parallelization), lowering to LLVM IR, LLVM 22's
   optimizer and code generation, in one process that the front end runs. `backend/tier0` is a direct code generator from
   the lowered `llvm` dialect to relocatable objects (x86-64 ELF and arm64 Mach-O) without LLVM, for dev builds' speed,
   with a per-function fallback to LLVM (backend/tier0/DESIGN.md).
3. **Runtime, in two layers.** `runtime/core/` (19.7k lines of C, 1.7k of headers, compiled to LLVM bitcode by clang and
   linked into every program): a stop-the-world, non-moving, partly conservative mark-sweep collector with parallel
   marking (`gc.c`, `gcpar.c`), an M:N scheduler with per-P run queues and stealing (`sched.c`), netpoll, timers, signals,
   profiling, OS layers for Linux, Darwin and WASI. `lib/src/` (32.1k lines of Go): the standard library packages tied to
   gc's runtime or written in assembly, replaced (runtime, sync, reflect, os, fmt, math, crypto, encoding, unique, ...);
   the rest of the standard library is Go's own source.
4. **Link** by the system linker through clang; cgo through `cmd/cgo` in gccgo mode with C types from clang's DWARF, a
   C call being a direct native call (`internal/cgo`).
5. **Checks** (`tests/`, `verify/`): every test program is built by marmot and by stock Go and their stdout, stderr and
   exit status compared; `verify/` holds Bend 2 and Lean 4 proofs of models of the riskier optimizer rules (bounds checks,
   loop parallelization, escape, regions, open-coded defers, tier0's division by constants) and explicit-state model checks,
   written as Go tests, of the runtime's scheduler, stop-the-world, concurrent GC, run queues, timers and channel ring, each
   model pinned to the hash of the tokens of the runtime functions it transcribes (`verify/model/pins.txt`, `TestPins`).

**Size** (4,836 files outside `.git`; `tests/world/`'s 848 files are vendored third-party modules and counted apart):

| Language | Lines | Where |
| --- | --- | --- |
| Go | 209,195 | `internal/` 81.2k, `lib/src/` 32.1k, `tests/` 72.6k (`tests/run` 50.3k, `tests/goroot` 12.5k), `verify/` 9.3k, `cmd/` 7.1k, `bench/` 4.9k |
| C++ | 31,731 | `backend/` (dialect, passes, driver, tier0) |
| C and headers | 25,359 | `runtime/core/` |
| MLIR | 6,565 | the back end's tests, `verify/` |
| Lean 4 | 2,456 | `verify/lean` |
| other | ~4,200 | shell 1.3k, JavaScript 1.2k (the playground's page), Python 0.8k, assembly 0.6k, TableGen 0.4k |
| `tests/world/` | 256,820 lines of Go | 43 directories, each a small module pinning one real open-source module (`vendor/` with its license) with a `main.go` driver and goldens |

**The tests' own numbers** (docs/support.md and support-matrix.md, from the author's runs, not checked here): 729 of 735
(support.md) and 751 of 755 (the matrix, dev build, 2026-11-13) pass against stock Go across ten tiers of `tests/run`
(core, gc, sched, std, opt, mem, layout, audit, apps, cgo: 650 Go files with `.out`, `.err` and `.exit` goldens), 106 of
108 programs taken from `$GOROOT/test`, and 36 of 36 real modules. `tests/known_failures.txt` lists 15 expected failures,
each with its reason. The README's benchmarks (an Apple M3 Pro, 2026-11-14) claim a 148 KB hello world (gc 1.68 MB),
a run-time geometric mean 1.6 times gc's over 43 programs, and builds somewhat faster than `go build`.

**Maturity.** A young, fast-moving, single-author project: 20 days old, a commit every 20 minutes on average, its tests
recorded against stock Go on macOS (the matrix is "generated ... from `tests/support/darwin.json`"), known gaps
(`reflect.MakeFunc`, the runtime's scheduler internals, plugins), and an open issue showing a real program failing to
link. The documentation and the verification are careful for its age: every known failure has a reason, every proof
states what ties it to the code and what it does not claim.

### 1.1 The license

The repository has **no license**. With none, the author keeps all rights: anyone may read it on GitHub, but nothing of
the author's own work may be copied, vendored or redistributed. Under LICENSE.md's practice (a vendored file's license
recorded with its full text) marmot's own code cannot enter Arbace at all.

The parts it carries under other authors' licenses keep them: `lib/src/` and `internal/rtexport/`, `internal/cgo/` hold
files derived from Go and `golang.org/x/tools` (BSD 3-Clause, `LICENSE-go`; marmot's changes to them are unlicensed),
`internal/fang/` is Charmbracelet's fang (MIT), `internal/check/unused/` Dominik Honnef's staticcheck (MIT), and
`tests/world/*/vendor/` the modules' own (MIT, BSD, Apache 2.0). Each of these has an upstream Arbace could take it from
directly, so marmot is never the right source for them.

## 2. What marmot needs, against Arbace's rules

### 2.1 To build and run marmot itself

| marmot needs | Arbace's rule |
| --- | --- |
| The host's Go 1.27 (the open issue shows `go1.27.4-X:nogreenteagc`); `go/packages` runs `go list` | Only TamaGo's go1.27.1, pinned by `seed/goroot.sha256` (`ARBACE_GOROOT`); "No build may use the host's `go`" |
| LLVM and MLIR 22.1.8 (about 2 GB, downloaded and pinned by its `scripts/llvm-release.sha256`), CMake, Ninja, a C++ compiler | Alpine's minimal package line (doc/ALPINE.md); the crops' host toolchains only in the oracle tier |
| clang for the runtime's bitcode, the link and cgo | No build uses cgo; no C step runs gcc; clang only as the oracle tier's |
| Modules outside the standard library: `golang.org/x/tools` (SSA, packages, analysis), `x/vuln`, `x/sys`, `x/mod`, `honnef.co/go/tools`, cobra and pflag, Charmbracelet's lipgloss, ultraviolet and x/term, BurntSushi/toml, yaml | goi's table (`go/arbace/gotable.edn`) lists the standard library and Arbace's own packages, none of these; `go mod download` is not part of any Arbace build |

marmot's own Go packages do not `import "C"` (only its tests' fixtures do), so its front end alone would build with
`CGO_ENABLED=0`, but nothing it produces runs without the C runtime and the LLVM back end.

### 2.2 What its output is

Every marmot executable links the C runtime (`runtime/core`) compiled by clang, an OS (Linux, macOS or WASI) beneath it,
and LLVM's code. Arbace's direction is the opposite: Arbace all the way down in forms, the Go toolchain itself as forms
(`tamago/cmd/`, S9), and a bare-metal guest under TamaGo with no OS (the box). marmot has no `GOOS=tamago` and no
freestanding target.

### 2.3 Does repr/go read it?

`bin/repr-go syntax-errors --decls` (gc's own parser and noder's declaration checks, the driver from goi's table) on
`internal/mlir/mlir.go`, `internal/codegen/defer.go`, `lib/src/runtime/ftoa.go` and `lib/src/sync/mutex.go`: no syntax
error and no declaration error, in 0.02 s. As expected for Go 1.27 source that gc compiles; it says nothing about types,
which would need marmot's modules (§2.1). A full native read (`bin/repr-go read --reader native`) was not tried: it runs
go list's part over the module and needs those modules present.

## 3. Where it could benefit Arbace

Ranked by fit. "Fit" weighs what Arbace would gain against what it would cost and against the license.

| # | Benefit | Fit | Relates to |
| --- | --- | --- | --- |
| B1 | `tests/run`'s 650 programs with gc goldens as a corpus for goi | technically good, **blocked by the license** | `bin/goi check`, doc/go/GOI-SPEC.md §11 |
| B2 | The "world" tier's idea: real modules pinned, a small driver each, goldens from gc | moderate, Arbace-side work, no marmot code | `bin/goi check --corpus`, `bin/arbace-go --build-program`, `test/nethttp/` |
| B3 | Prior art for Arbace's own runtime design: runtime/core's collector and scheduler and the model checks that found real bugs in them | moderate, as reading, when that design is taken up | doc/AGENDA.md "Long term" ("Open: the runtime's design, Go-inspired (scheduler, GC)") |
| B4 | Prior art for lowering Go to LLVM forms (the `go` dialect; tier0 as a direct emitter) | weak to moderate: gc as forms already is the path to the ISA | doc/llvm/LOWER.md, doc/cpp/CODEGEN.md, doc/asm/AMD64-SURVEY.md |
| B5 | Pins of transcribed functions by a token hash, failing when the upstream function changes | weak: Arbace's upstreams are pinned tags | the ports (repr/java's `parse`, repr/haskell's, repr/ocaml's typer), the jdk26u tier-1 sync |
| B6 | The playground's view of each stage tied to source lines; diagnostics with stable codes and fixes | weak | doc/wasm/WEB.md (the page, WA9), goi's messages |
| B7 | Vendoring any of it as Go forms | none: no license, and the value is in C++ and C | box/README.md, `bin/tamago-vendor` |
| B8 | marmot as a program for Arbace to run or build | none | goi, `--build-program` |
| B9 | Building Arbace with marmot (size, speed) | none | `bin/arbace-go --build` |
| B10 | A model for a parked item (the box, the Moshi-inspired GUI, the macOS UI, the iOS app) | none | doc/go/BOX-SURVEY.md, doc/IOS-REPL-SURVEY.md |
| B11 | Its REPL | none for the design (goi is ahead); one data point for goi's deferred GS2 (b) | doc/go/GOI-SPEC.md (GS2), doc/GO-FORMS-REPL-SURVEY.md |

**B1, `tests/run` as a goi corpus.** The ten tiers are small `package main` programs written to break a compiler where
`$GOROOT/test` is thin: evaluation order (`audit/evalorder_gaps`), struct layouts through every access path
(`layout/mix_01`...), slice lifetimes (`mem/`), `defer`/`recover` matrices (`audit/probe_defer_matrix`), NaN payloads,
integer edge constants, panics' texts, and 257 programs across the standard library (`std/`). Each has `.out` and `.err`
goldens (and `.exit` where non-zero) recorded with stock Go. goi interprets Go, so these are exactly its kind of risk
(GOI-SPEC's divergences are evaluation order, layout and runtime messages), and 650 programs from another author's view
would add to the 1,837 of `$GOROOT/test`. The work would be light (a corpus list, goi's check reading in place as Java's
check reads jtreg's tests at the platform's pin, the goldens re-recorded on linux/amd64 by TamaGo's gc in the oracle
tier because marmot's are macOS's): about 2 to 3 days. But without a license Arbace cannot commit these files, and even
reading them in place from a pinned clone to record results would rest on a use the author never granted. It needs the
author to add a license first.

**B2, a world corpus of real modules.** The idea, not the code: a pinned set of permissively licensed modules from
their upstreams (by SHA-256, as Rust's `test/rust/crates-2026-10-18.sha256`), a small driver of Arbace's own each, gc's
outputs as the goldens (recorded in the oracle tier), run by goi (eval, each module listed in a program's own goi table,
`bin/goi table --program-list`) and built by `--build-program` (AOT). It would test goi's checker and interpreter on
real third-party code, which only `test/nethttp/`'s programs and the standard library do today. About a week for 10 to
15 modules. It does not move the goal: Go's completeness and independence are at 100 (doc/AGENDA.md), and the cells are
`$GOROOT/test`'s.

**B3, the runtime.** Arbace runs on gc's runtime (patched by `overlay/go/`), and its own runtime design is an open
long-term item. runtime/core is a compact, readable Go runtime in C (a non-moving collector with conservative stack
scanning, which needs no stack maps; an M:N scheduler; a lock-free channel ring; open-addressing maps with fast paths),
and `verify/README.md` records what its explicit-state models found: two lost wake-ups in the scheduler, a deadlock
between runtime mutexes and the concurrent cycle, a double-GC hang, each fixed at a named commit. That table is worth
reading when Arbace designs its runtime; there is nothing to take before.

**B4, Go to LLVM forms.** Arbace already has a second producer of LLVM forms (`arbace.cpp.codegen`, C++'s native front
end, doc/cpp/CODEGEN.md), their interpreter llvmi, their lowering to C forms (doc/llvm/LOWER.md), and x86-64 and arm64
encoders and a linker made from LLVM's tables (the assembly crops). A lowering of goi's checked Go forms to LLVM forms,
marmot-style (a `go` dialect's meaning kept until bounds checks and escapes are decided), would give Go an AOT route
through Arbace's own crops instead of gc. But gc as forms (`tamago/cmd/`) already takes Go down to the ISA in Arbace's
own terms, Go's cells pass, and the route would need a runtime of Arbace's own (B3) before any program ran. marmot's
claims (smaller executables, faster loops) are the only gain, and they are claims of an LLVM back end Arbace would not
have.

**B5, pins of transcribed functions.** `verify/model/pins.txt` names each runtime function a model transcribes with a
hash of its tokens (comments and layout ignored); `TestPins` fails when one changes and the model is reread. Arbace's
ports (javac's lexer and parser, GHC's, OCaml's typer and Menhir's engine, cc's) are pinned to whole tagged sources that
do not move, so the check would never fire, except at a jdk26u tier-1 sync, which has found no drift so far (origin/master
`baf63fbe4` at the checks of 2026-11-29 and 11-30). An idea to keep, not a need.

**B6, the playground and the diagnostics.** `internal/play` is a stateless compile service showing a program at each
stage (SSA, MLIR, LLVM IR, machine code) with every line tied to its source line, plus a local page that runs it. Arbace's
page (doc/wasm/WEB.md) runs Arbace itself in the browser, a different aim; a view of Arbace's own stages (Clojure, Java
forms, Go forms) would be an idea of Arbace's own, not marmot's. marmot's error codes with `explain` and machine-applicable
fixes serve users of a product; goi reports gc's own messages by design (GOI-SPEC §3), which its checks compare.

**B7, vendoring.** Not possible (§1.1). Were it licensed, the Go front end depends on `x/tools`' SSA and `go/packages`,
which goi's table lacks and Arbace has its own counterparts for (goi's checker, repr/go's loader), and the compiler's
substance is the C++ back end and the C runtime, which repr/go does not read. The C runtime would be a C corpus for ci at
most.

**B8, marmot as a program for Arbace.** Its front end needs a dozen modules outside goi's table (§2.1) and drives LLVM,
clang and `go list` as processes; its back end is C++ against MLIR and LLVM headers, far beyond what cppi's corpora hold.
Even running, it would be one more large Go program, which B2 gives more cheaply and with licenses.

**B9, Arbace built by marmot.** Arbace's executable is gc's: `overlay/go/` patches gc's runtime (`proc.go`,
`runtime2.go`, `fs_tamago`), jrt and goi lean on gc's runtime and `reflect`, and the box needs `GOOS=tamago`. marmot
replaces the runtime wholesale and lists `reflect.MakeFunc` and the scheduler's internals as gaps, so the program would
not build without porting Arbace's runtime patches to a C runtime, and the build would break the TamaGo-only rule. A size
experiment by hand in the oracle tier is conceivable, not worth its cost.

**B10, the parked items.** marmot is hosted by Linux, macOS or WASI and has no freestanding target, so it says nothing
about the box. Its user interface is a terminal one (Charmbracelet's lipgloss) and a web playground: nothing for the
Moshi-inspired pure-Go GUI, the macOS UI or the iOS app.

**B11, the REPL.** `marmot repl` compiles and runs every entry as a whole program with the entries before it, so earlier
side effects repeat (docs/usage.md, "The REPL"). goi keeps the REPL's state in vars and interprets each entry
(GOI-SPEC §2). The one convenience goi lacks is marmot's import of a standard package by its name on first use
(`strings.ToUpper("a")` just works): goi's imports are explicit (`go/file`, `go/import`) by GS2 (a), and the automatic
import is GS2's option (b), "to reconsider after GR5" and still open. marmot shows the option is the expected behaviour
of a Go REPL; it adds no design.

## 4. Costs and risks

- **The license** blocks every use of marmot's own files: vendoring (B7), its tests (B1), its drivers for the world tier
  (B2 would write its own). Asking the author for a license is the user's call; Arbace cannot assume one.
- **Toolchain and rules.** Using marmot as a tool needs the host's Go, LLVM and MLIR 22, CMake, Ninja, a C++ compiler and
  clang (§2.1): all outside the gate's hosts, at best the oracle tier's, by hand.
- **Coverage gaps.** Its front end's modules are not in goi's table; its output needs a C runtime and an OS.
- **Volatility.** A twenty-day-old single-author project moving at about 70 commits a day: any pin would age within days,
  and its numbers (tests, benchmarks) are its author's, recorded on macOS.
- **Effort** of the only actions with any fit: B1 about 2 to 3 days once licensed; B2 about a week; B3 an afternoon's
  reading when the runtime design is surveyed; B4 a survey of its own, then weeks; B5 one to two days.
- **Maintenance.** None if nothing is taken (the recommendation); a corpus (B1 or B2) adds a record, a known file, its
  classes and a gate step, as every corpus does.

## 5. Recommendation

**No action now.** marmot is a serious, well-documented experiment, but it goes the other way from Arbace: it keeps Go's
front end and hands code generation to LLVM, a C runtime and an OS, where Arbace keeps the toolchain in forms down to
the ISA under TamaGo with no OS. It has no license, so nothing of it can enter the tree. What stays useful is as reading:
the runtime and its model checks (B3) when Arbace designs its own runtime, the `go` dialect (B4) if a Go-to-LLVM-forms
lowering is ever wanted, and two ideas Arbace can carry out with its own code and others' licensed modules if the user
wants them later (B2, B5). B1 is the one asset of marmot's own worth having, and only if its author licenses it.

## 6. Open decisions

**The user's decisions (2026-12-01):** MAS2 (a), no request to the author for a license; MAS7 (a), no change to goi's REPL
(GS2 (b) stays deferred). The other proposals (MAS1, MAS3-MAS6) recommend no action and were not put to the user: nothing
is done for them; they stay as recorded here, to revisit only if marmot gains a license or Arbace's runtime design is surveyed
(MAS5 (a): cite marmot there).

- **MAS1, vendoring.** (a) Nothing vendored; marmot is prior art to read, as this survey records. (b) Vendor the
  licensed third-party parts it carries (Go's and `x/tools`' files, fang, staticcheck's `unused`, the world tier's
  modules): pointless, as each comes from its own upstream. (c) Revisit if a license appears.
  *Recommended: (a)*, with (c) only if MAS2 (b) is taken.
- **MAS2, `tests/run` as a goi corpus (B1).** (a) No action. (b) The user asks the author to license the repository (an
  open-source license compatible with LICENSE.md's practice, BSD 3-Clause as Go's for instance); if granted, (c) a goi
  corpus read in place from a pinned clone in `.tmp`, its goldens re-recorded on linux/amd64 by TamaGo's gc in the oracle
  tier, goi's eval judged against them, its own classes (about 2 to 3 days).
  *Recommended: (a)*. Go's cells are at 100 and the goal is the other crops' (doc/AGENDA.md); (b) is a courtesy request
  that costs the user a message, worth it only if goi's coverage becomes a priority again.
- **MAS3, a world corpus of real modules (B2).** (a) No action. (b) Later, a corpus of 10 to 15 permissively licensed
  modules from their upstreams pinned by SHA-256, drivers of Arbace's own, gc's outputs recorded in the oracle tier, goi
  (eval) and `--build-program` (AOT) judged against them (about a week). (c) Now.
  *Recommended: (a) now, (b) kept as an idea* for when goi's or `--build-program`'s coverage of third-party code is
  wanted; it does not move a crop's score.
- **MAS4, a Go-to-LLVM-forms lowering (B4).** (a) No action: gc as forms is Go's path to the ISA. (b) A survey of its
  own, with marmot's `go` dialect and tier0 as prior art, if Arbace's own runtime design (B3) makes an AOT route of its own
  worth having. (c) A probe now.
  *Recommended: (a)*; (b) only after the runtime design.
- **MAS5, the runtime design's prior art (B3).** (a) When Arbace's own runtime is surveyed, cite marmot's runtime/core and
  `verify/` (this survey, §3 B3) among its prior art; nothing before. (b) No action.
  *Recommended: (a)*: it costs nothing now.
- **MAS6, pins of ported functions (B5).** (a) No action: Arbace's ported upstreams are pinned tags. (b) A check that
  lists the ported javac functions whose tokens changed at a jdk26u sync (one to two days).
  *Recommended: (a)*; (b) only if the jdk26u sync starts to drift.
- **MAS7, the parked items and the REPL (B10, B11).** (a) No action: marmot offers nothing to the box, the GUI, the macOS
  UI or the iOS app, and nothing to goi's REPL's design. (b) Take marmot's behaviour as a reason to revisit goi's GS2 (b),
  standard packages imported by name on first use at the REPL (a small change to `arbace.go.repl`, under a day, with its
  tests).
  *Recommended: (a)*; (b) is the user's taste in REPL ergonomics, not something marmot settles.
