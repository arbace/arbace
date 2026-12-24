# ML9's runner programs: test/mlir-runner on llvmi and mliri (as built)

Queue 633, R2. ML9's last exit item (MLIR survey §14): "the 23 `test/mlir-runner` programs on llvmi". The pinned tree
(llvmorg-23.1.5, `test/mlir/corpora.edn`) holds 23 programs under `mlir/test/mlir-runner/` (and two `lit.local.cfg`); mliri
runs the five `async*.mlir` since N4 (`test/mlir/mliri-files.txt`, eval's). This check runs the other 18
(`test/mlir/runner-files.txt`) and holds the directory to the two lists: a program in neither fails the check.

## The verb and the records

    bin/repr-mlir runner FILE [OPTION...]        Arbace's mlir-runner on a module in the llvm dialect (mlir-runner's options)
    bin/repr-mlir runner check [--record] [--only FILE,...] [--no-controls]
    make mlir-runner-check [RECORD=1]

`check` plans every RUN line of a file that has an `mlir-runner` stage (`arbace.mlir.corpus.runs`, lit's `%if` taking its
first branch, as eval's plan takes it), evaluates the file's REQUIRES and UNSUPPORTED (`arbace.mlir.lit.script`) over the
host's features (`test/mlir/lit-host-features.edn`) and the two `mlir-runner/lit.local.cfg` adds (`host-supports-jit`, the
runner's; `x86-native-target`, the native target of the amd64-like host; `X86/lit.local.cfg`'s `mlir_run_x86_tests` taken as
on, as eval judges Integration's X86 programs), runs each run on its file's path (below) and judges it by the file's own CHECK
lines with the line's FileCheck arguments (`arbace.filecheck`) and lit's status (`not`, `2>&1`): `arbace.mlir.mliri/judge-run`,
eval's judge, for both paths. The record is `test/mlir/runner-results.edn`, `{:runs [[ID RESULT REASON PATH] ...] :files
[[FILE RESULT REASON PATH] ...]}`: ID `FILE#LINE` (the RUN line's first line, FILE under `mlir/test`, as eval's ids), RESULT
`:pass`, `:fail`, `:unsupported` (lit's REQUIRES or UNSUPPORTED), `:refused` (what the port does not take, named) or `:unread`
(repr/mlir does not read the file), PATH `:llvmi` or `:mliri`; a file passes when every run does, else it carries its first
non-pass run's RESULT and REASON (`#LINE: ` before it). Every non-pass falls in a class of `test/mlir/divergences-runner.edn`
(goi's format); the controls are `test/mlir/controls-runner.edn`. A run fails on a row that differs from the record, an
unclassed non-pass, a control that does not behave, or a program of the directory in neither list. Work in
`.tmp/mlir-runner`.

## Decisions

### DECISION 633-R7: the runner programs are a verb of their own

(a) `bin/repr-mlir runner check [--record]`, a verb of its own with its own record, classes and controls (recommended, as
built): it uses Q's translation (`arbace.mlir.llvm/translate-section`), llvmi's lowering (`arbace.llvm.run/lower-one`) and ci
for the llvm dialect's programs, and eval's harness (`arbace.mlir.mliri`'s `prepare`, its driver, `judge-run`) for the others,
calling them as they are, so every record stays one track's. (b) A corpus of `translate`: rejected, `translate check` judges
the LLVM IR's text against the CHECK lines of `Target/LLVMIR` and runs nothing; a run is another verdict, and Q's files are not
this track's to change. (c) A corpus of eval: rejected, eval's file list and records are N's (`mliri-files.txt`,
`eval-results.edn`), and the six programs written in the llvm dialect are what the survey sends to llvmi (§14): mliri runs a
program at its own level, and `simple.mlir`'s `malloc`, `free` and `logbf`, `x86-varargs.mlir`'s `llvm.va_start` and the
constructors of `global-constructors.mlir` are LLVM IR's and libc's, which llvmi and ci have.

### DECISION 633-R8: a file's path

(a) A file takes `:llvmi` when its module is in the llvm dialect (every op of the module `llvm.*`) and no RUN line has an
`mlir-opt` stage before `mlir-runner`; any other takes `:mliri` (recommended, as built). The six `:llvmi` files are
global-constructors, simple, x86-varargs, invalid, verify-entry-point and verify-flags; the twelve `:mliri` files lower their
func/memref/vector/arith program through an `mlir-opt` pipeline that ends in `-convert-to-llvm`-style passes, which no port
here runs (ML8 is the passes' milestone): mliri runs them at the program's own level (MLS11 (a)), as eval runs Integration. (b)
Run the pipeline's output: no pass is ported. (c) Class the twelve: they run.

### DECISION 633-R9: the JIT's own options refused by name

`-march`, `-mcpu`, `-mattr`, `--debug-only` and `-host-supports-jit` are the
JIT's (its target machine, its debug output, whether the host can JIT): a run that gives one is refused with
the option's name, as `-link-nested-modules` (`tools/mlir-runner/mlir-runner.cpp`'s: nested modules linked into the top one
first; no program here gives it). `-O0`..`-O3` (the same output), `-shared-libs` (the runner utilities are always linked, and every run
that calls them names them), `-argext-abi-check` (s390x's, under `%if target={{s390x-.*}}`) change nothing an interpreter
prints and are taken. Until 633-D26 (a) `-dump-object-file` and `-object-filename` were refused too and
simple.mlir's two runs class `:object-file`, by design; since then they are taken (below, "The object file").

## Arbace's mlir-runner (the llvmi path)

`arbace.mlir.runner` ports `mlir/lib/ExecutionEngine/JitRunner.cpp`'s `JitRunnerMain` over Arbace's pieces in place of the
JIT, one run:

1. The input read by repr/mlir; with `--no-implicit-module` a top-level op that is no symbol table prints `Error: top-level op
   must be a symbol table.` and `could not parse the input IR` (status 1), as `parseMLIRInput`; since mlir-verify-road-1224 the
   module is verified after its read, as JitRunner.cpp:148 verifies it: `FILE:L:C: error: MSG` and `could not parse the input IR`
   (status 1; doc/mlir/VERIFY.md, "The roads"; `REPR_MLIR_VERIFY_OFF=runner`).
2. The entry's checks, in `compileAndExecute*`'s order, each printed `Error: MSG` (status 1): `entry point not found` (absent or
   external), `JIT can't invoke a main function expecting arguments`, `expected void function`, `only single i32|i64|f32
   function result supported`, `unsupported function type` (`-entry-point-result` none of void, i32, i64, f32). Defaults `-e
   main`, `-entry-point-result f32`.
3. ORC's `GlobalCtorDtorScraper` (`llvm/lib/ExecutionEngine/Orc/LLJIT.cpp`) and the engine's order: `llvm.mlir.global_ctors`
   and `llvm.mlir.global_dtors` each become calls in priority order (stable), the constructors before the entry
   (`ExecutionEngine::initialize`), the destructors after it and before the result is printed (the engine's destruction when
   `compileAndExecute` returns). A wrapper `main` in the llvm dialect's text, read by repr/mlir and added to the module (the
   module's own `main` renamed `_mlir_runner_main`), calls the constructors, the entry, the destructors, then
   `_mlir_runner_print_T` with the result.
4. The module translated to LLVM IR by Q's port (`translate-section`; an error prints `could not convert to LLVM IR`), lowered
   to C by llvmi's lowering (`arbace.llvm.run/lower-one`, the LLVM crop's, used and not changed), and run by `bin/ci run` with
   two more translation units: `utils.c` and `jit.c`.
5. The result printed as `llvm::outs() << res << '\n'`: an i32 or i64 in decimal; an f32 through `raw_ostream`'s `double`
   (`write_double`, `FloatStyle::Exponent`: `nan`, `INF`, `-INF`, else `%.6e`).

### How llvmi resolves the runner utilities

llvmi itself links only musl: `bin/llvmi run` lowers a module into one C unit and ci builds it against musl 1.2.6's C forms. An
external `llvm.func` (a declaration: `@printI64`, `@printNewline`, `@malloc`, `@logbf`) is a C declaration in the lowered unit,
spelled as the lowering spells the IR's types (`i64` `unsigned long`, `i32` `unsigned`, `ptr` `void *`). The runner adds
`arbace/mlir/runner/utils.c.ae`, a port of `mlir/lib/ExecutionEngine/CRunnerUtils.cpp`'s C ABI (the library
`-shared-libs=%mlir_c_runner_utils` names) as C forms printed by repr/c with the same spellings: `printI64`, `printU64`,
`printF32`, `printF64`, `printString`, `printOpen`, `printClose`, `printComma`, `printNewline`, `memrefCopy`, `printFlops`,
`rtclock`, `mlirAlloc`, `mlirAlignedAlloc`, `mlirFree`, `mlirAlignedFree`; and `arbace/mlir/runner/jit.c.ae`, the result's
print. ci links the three units as the JIT resolves a module's symbols in the `-shared-libs` and the process: a call of
`printI64` resolves in `utils.c`, one of `malloc` or `logbf` in musl's. A call of a function no unit defines is ci's link error,
the JIT's `Symbols not found`.

`mlir_runner_utils` (`RunnerUtils.cpp`: `printMemrefF32` and the other `printMemref*`, `verifyMemRef*`, C++ templates over
`StridedMemRefType` behind `_mlir_ciface_` wrappers) is not ported to C: no program of the llvmi path calls it. Every program
that calls `printMemrefF32` (copy, global-memref, memref-reinterpret-cast, memref-reshape, unranked-memref, utils,
sgemm-naive-codegen, bare-ptr-call-conv) is a func/memref program, on mliri, whose Go port of the runner utilities has them
(but one, below). Not ported of `CRunnerUtils.cpp` either: `rtsrand`, `rtrand`, `rtdrand`, `_mlir_ciface_shuffle` and the
`stdSort` family (`std::mt19937`, `std::sort`), which no program calls.

### What llvmi and mliri lack

- llvmi: nothing for the six programs of its path (every run that runs passes). The JIT's object code (`-dump-object-file`,
  `-object-filename`, simple.mlir's #13 and #18) is Go's since 633-D26 (a) (below).
- mliri (eval's, track N; reported, not changed here):
  - `memref.reshape` (memref-reshape.mlir#1: `mliri: unsupported operation 'memref.reshape'`): the shape from another
    memref's values, a new descriptor over the same buffer with an identity layout's strides.
  - `printMemrefVector4x4xf32` (utils.mlir#4: `mliri: unsupported runtime function printMemrefVector4x4xf32`):
    `RunnerUtils.cpp`'s `_mlir_ciface_printMemrefVector4x4xf32`, a memref of `vector<4x4xf32>` printed as rows of 4x4 vectors.

## Classes

| Class | Kind | Rows | Where |
|---|---|---|---|
| `:asserts` | n/a | 3 | verify-flags.mlir#2, #3 and the file: `REQUIRES: asserts` (`-debug-only=jit`'s output) |
| `:mliri-op` | deferred (N) | 2 | memref-reshape.mlir#1 and the file |
| `:mliri-runtime-function` | deferred (N) | 2 | utils.mlir#4 and the file |

The class `:object-file` (by design, 633-R9: simple.mlir#13, #18 and the file) is closed by 633-D26 (a): our JIT's object file is
Go's (below).

## The object file (633-D26 (a))

The user's ruling 633-D26 (a) (2026-12-09): simple.mlir#13 (`cp %s %t`, `mlir-runner %t -dump-object-file | FileCheck %t`,
`ls %t.o`, `rm %t.o`) and #18 (`mlir-runner %s -dump-object-file -object-filename=%t.o | FileCheck %s`, `ls %t.o`, `rm %t.o`) run,
and `-dump-object-file` writes the module's real object as Arbace compiles it. **Our JIT's object file is Go's** (633-D26 (a), the
user 2026-12-09).
- Where: JitRunner.cpp:211-214 at the pin, after `lookupPacked` and before the entry is called, `dumpToObjectFile` to
  `-object-filename`, else the input file's name and `.o` (the option's description, JitRunner.cpp:96-103); for #13 the input is
  `%t`, so `%t.o`. `arbace.mlir.runner/object-path`.
- What: the run's C (the module's lowering with the runner's two units, as the JIT links the module with its `-shared-libs`) linked
  with musl's forms into its node program (`bin/ci nodes`), translated by cf2g (`arbace.c.cf2g translate`, ci's AOT, CS13 (a)) into
  the Go package `arbace/progs/mlirobj` over `go/arbace/ci` and `go/arbace/crt`, compiled by TamaGo's go: the package's archive (Go's
  object: `!<arch>`, `__.PKGDEF`, `_go_.o`), about 7 MB, is the file written (`bin/lib/repr-mlir/runner.bash`'s `runner_object`).
  No placeholder: the file is the compilation's own output. It is Go's object format, not LLVM's ELF: nothing at the pin reads it
  (the tests only `ls` it).
- The check runs the program linked from that package too (a `main` calling it) and judges its output as the run's: the run
  passes when the interpreted run (ci) and the compiled one both pass, and when each file of the `ls` RUN lines after it exists.
  lit's `%t` is a directory of the run's own under `.tmp/mlir-runner/t/` (no other run's object can answer its `ls`); the `cp`
  RUN lines before a run are done, and `%t` in its FileCheck arguments substituted. The `rm` lines are not run (the work directory
  is removed by the next check).
- Controls: `no-dump-object` (#18 with the dump muted: no object written, its `ls` judged) must fail; `positive-dump-object`
  (#13) must pass.

## Controls

13, all behaving (GTS81 (a)): positive global-constructors.mlir#2 and simple.mlir#1 (llvmi), copy.mlir#1 (mliri); swap-check
(the subject's output judged by another run's CHECK lines and status, must fail while the subject passes)
global-constructors#2 by simple#1's, simple#3 (`-e foo`, NOMAIN) by simple#5's (INT32MAIN), copy#1 by global-memref#1's;
broken (a rule of `arbace.mlir.runner/*broken*`, must fail) `:dtor-order` (the destructors before the entry: 1 3 2) on
global-constructors#2, `:entry-checks` (the result type unchecked) on verify-entry-point#3; c-mutate (a runtime unit's C
changed) `printI64`'s value plus 3 in `utils.c` on global-constructors#2 (4 5 6), the result's `%.6e` made `%g` in `jit.c` on
simple#1 (8); break (mliri's driver, `--break memref.copy`) on copy#1; no-dump (633-D26 (a): the object not written, the
`ls` judged) on simple#18; positive simple#13 (the object dumped).

Since queue 633's D-math (doc/mlir/MLIRI.md §18) two more, kind `:math-off`: math-polynomial-approx.mlir#1 and
test-expand-math-approx.mlir#1 run again on their module without the math pass mliri's prepare runs (the module as read), which must
fail (13 of 13 then). The classes `:math-approximation` and `:math-expansion` are closed: mliri's prepare runs
`-test-math-polynomial-approximation` and `math-expand-ops` as the RUN lines name them (`arbace.mlir.math-approx`,
`arbace.mlir.math-expand` on the shared greedy driver `arbace.mlir.greedy`), and both runs pass (2026-12-09).

## DECISION 633-R4 as built in R2: DataLayout::parse ported

doc/mlir/IMPORT.md, "DECISION 633-R4" and "Measured (R2)": option (b), `llvm/lib/IR/DataLayout.cpp`'s validation and its
messages, LLParser's error at the string constant printed as `SMDiagnostic::print` prints it, and `convertDataLayout`'s own
`cannot translate data layout: TOKEN` in place of the refusal; import-failure.ll#19 and its file pass.

## Measured

On the arm64 VM, stage 0 `ARBACE_HOST_EXE=.../q620/target/seed/arm64/arbace`, each run through `.tmp/mlir2/run.sh`; times
from `date -u`.

The curve (runs passing of 35, files of 18):

| At | Runs | Files | What came in |
|---|---|---|---|
| 16:01:51Z | | | by hand: global-constructors.mlir prints 1 2 3 (393.77 s, 2,675,444 KB: ci's first musl read, its forms then shared by key) |
| 16:05:50Z | 27 | 12 | the first check (62.94 s, 1,556,320 KB): 9 unclassed, controls 10 of 11 (int32_main and int64_main both print 42) |
| 16:07:48Z | 27 | 12 | recorded (54.41 s, 1,510,380 KB): 0 unclassed, controls 11 of 11 |

The proofs after merging mlir2-1208 89a108b3f (D5, P3, Q3, S, track R and L6; no conflict, merge bcaa88aaa):

| Command | At (date -u) | Exit | Wall | Peak RSS |
|---|---|---|---|---|
| `bin/repr-mlir runner check` (27 of 35 runs, 12 of 18 files as recorded; 0 unclassed; controls 11 of 11) | 16:52:04Z | 0 | 47.14 s | 1,514,472 KB |
| `bin/repr-mlir import check` (373 of 375, 66 of 67, controls 21 of 21) | 16:52:54Z | 0 | 37.49 s | 1,796,900 KB |
| `bin/repr-mlir translate check` (track Q's, as its record: 359 of 707, 119 of 285, controls 35 of 35) | 16:53:32Z | 0 | 1 m 3.17 s | 1,665,776 KB |
| `make check-makefile` | 16:54:38Z | 0 | 0.05 s | 4,352 KB |
| `bin/markers-check` | 16:54:38Z | 0 | 1.15 s | 78,816 KB |
| `bash test/gate/gate-key-crops-test.bash` | 16:54:40Z | 0 (PASS) | 22.67 s | 6,416 KB |

A run's cost: ci builds each llvmi run's three units against musl's forms, shared by key (`.tmp/shared/ci-musl-forms/`, read
once a host: the by-hand run that read them took 393.77 s and 2,675,444 KB); with them, the eleven llvmi runs and the mliri
driver's fifteen take under a minute together, the largest process under 1.6 GB.
