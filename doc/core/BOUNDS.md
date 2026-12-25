# The core's bounds: time and memory, stage by stage

[PLAN.md](PLAN.md) §1, rule 4: each stage records the new path's time and peak memory against the crop's present machine on the same corpus. The
baselines are the clean record of the milestone, `test/gate/clean-arbace-reaps-18-crops-v1.edn` (PLAN.md §3, M4). Written 2026-12-24 (core-bounds-1224)
from what was recorded: **nothing was run for it.** A cell says "not measured" where no record was found.

How to read it:

- **Hosts.** A: the main host, amd64, 64 processors, 62 GiB. V: the arm64 VM, 8 processors. Both are shared, so a time is of a loaded host unless it says
  otherwise. An empty host is one the record does not name. A ratio is given only where both sides ran on one host in one series.
- **Peak** is the largest process, or the run's; a GOMEMLIMIT or a cap is not a peak and is not given as one.
- **Where**: the section of [SPEC.md](SPEC.md), or P and the section of [BACKEND-PILOT.md](BACKEND-PILOT.md), which has the run's commit where one was written down.
- §3 names the commands whose runs give the missing numbers.

## 1. The baselines (M4)

The crops' own steps in the clean record, host A, run 0 (039f5cc056, 2026-12-19) or run 1 (f94f94c1a9, 2026-12-21). The record as a whole has the
status failed; the steps here passed.

| crop | step | wall s | CPU s | peak GiB |
|---|---|---:|---:|---:|
| C | c-check-essential; c-aot-essential | 601; 291 | 725; 292 | 2.1; 1.9 |
| LLVM IR | llvm-essential; llvmi-aot | 147; 1,620 | 118; 4,086 | 1.3; 2.9 |
| Rust | rsi-essential | 2,933 | 6,748 | 4.3 |
| MLIR | mlir-roundtrip; mliri-check | 521; 1,010 | 1,117; 1,100 | 2.7; 2.5 |
| Wasm | wasm-essential; wasm-wast | 135; 152 | 155; 124 | 1.1; 1.1 |
| Scheme | si-essential; si-check.programs | 786; 196 | 326; 249 | 1.1; 1.1 |
| OCaml | oi-essential | 1,503 | 3,424 | 1.8 |
| Python | pyi-essential; pyi-aot-essential | 43; 363 | 27; 186 | 1.0; 1.3 |
| Haskell | hsi-essential; hsi-check, its two parts | 627; 4,672 and 2,668 | 237; 15,291 and 12,765 | 1.4; 10.3 and 7.8 |
| Go | goi-check | 523 | 2,700 | 8.8 |
| Java | java-check; suite-aot-essential | 79; 437 | 495; 2,270 | 1.0; 26.6 |
| JavaScript | jsi-check; jsi-lower | 307; 332 | 3,042; 599 | 1.6; 1.8 |
| class files | jvm-roundtrip; jvmi-essential | 224; 10 | 1,324; 11 | 1.1; 0.9 |
| assembly | rv64i-check; a64i-essential | 77; 589 | 86; 325 | 1.2; 1.4 |

A step judges more than its machine runs, so these are the bounds of a crop's check, not of a program. No stage of the core ran one of these steps' whole
corpus on host A with both sides timed, except where §2 says so.

## 2. The stages

| stage | the core's path | time | peak | the crop's machine on the same input | host, date | where |
|---|---|---|---|---|---|---|
| CR0 | the inventories' check | not measured | not measured | none: data, no path | | |
| CR1 | MLIR's 10,138 sections as units and back | 63 to 73 s; the step 110 s | 1.8 GiB | `repr-mlir roundtrip`, more levels: 373 s, 2.5 GiB | 2026-12-15 | §9 |
| CR2 | 8 of C's programs raised, judged and lowered | 50 s; with 35 controls 318 s | 4.2 GiB | ci's build of one node program: 15 s, 1.1 GB | 2026-12-15 | §10.5 |
| CR2 | the whole corpus, 2,359 programs | **not measured**; estimated 1.25 to 1.5 h | estimated 4.5 GiB | | | §10.5 |
| CR3, evaluator | compcert/fft; the other seven programs | 10.2 s; 0.05 to 0.24 s | 119 MB; 48 to 110 MB | ci: 4.4 s, 64 MB; 0.04 to 0.07 s, 30 to 44 MB. **2.3 times ci** | V, 2026-12-16 | §12.7 |
| CR3, compiler | musl's 1,330 units to Go forms | 341 s, 4 threads | 4.3 GB | cf2g in the same run | 2026-12-22 | §12.10 |
| CR3, compiler | bzip2; sqlite, musl in them | 9 s; 156 s | 5.5 GB | cf2g: 3 s; 42 s. **3 to 3.7 times** | 2026-12-22 | §12.10 |
| CR3, compiler | C++'s 15 programs, the runtime's linked part in them | 687 s | not measured | cf2g: 191 s. **3.6 times** | 2026-12-24, 641cb9230b | the report c-flat-retire-1223 |
| CR4a | `cstruct-sample` | 24 s | 1.15 GiB | not measured | V, 2026-12-22 | §37.8 |
| K2 | torture-execute, every 20th, 77 programs to Rust | 619 s, 8.0 s a program | 3.1 GB | none: C to Rust has no older machine | V | steps.edn, core-kernel-c2r-sample |
| K2, K3 | the printed Rust's own speed against C's | **not measured** | **not measured** | | | |
| K3 | a kernel file to Rust | 29 s (ctype) to 15 min (vsprintf) | 6.2 GiB (printk) | none | 2026-12-22, load 25 to 30 | the report k3-boot-1222 |
| CR4b | 123 stratified C tests to Go, judged | 952 s, 2 jobs | not measured | cf2g: not measured | V, 2026-12-16 | §14.10 |
| CR4b | `cgo-sample --controls`, 31 programs | 618 s | 3.2 GB | cf2g: not measured | V, 2026-12-16 | §14.10 |
| CR4b | C's `layouts-random.c` to Go: 174 functions, 544 members stored and hashed | 628, 455 and 460 s in three parts, each run ci's; whole, not done at 20 min; linear: about 3 s a member above 50 s a program | 4.9 GiB (limit 5) | cf2g: not measured | A, 2026-12-25 | the report cgo-vla-arg-1225 |
| CR5, composed | 549 LLVM modules | about 2.5 h, 2 threads | 4.3 GB | llvmi ran beside it, not timed apart | V, 2026-12-16 | §13.8 |
| CR5, runtimes | 28 programs native, with C++'s and Rust's libraries made (143 s and 279 s of it) | 1,593 s, 3 workers | 14.0 GB | the C path: not measured on the same input | 2026-12-23 | P §34.4 |
| CR6, encoding | 11,802 files' forms, 126.6 MB of text | decode 72.6 s, encode 190.2 s | 1.86 GB | the text's reader: 67.6 s. **1.07 times**; the bytes 91.3% | V, 2026-12-17 | §16.12 |
| CR6, unit keys | 3,399 managed programs | 42 s to 5 min 5 s a crop | 0.98 to 3.05 GB | none; the bytes 49.6% of the text | V, 2026-12-18 | §16.14 |
| CR7 | Scheme: ecraven's ack, cpstak, ntakl, small | 1.02, 5.56, 2.22 s | not measured | si: 1.21 to 1.36, 5.26 to 6.47, 2.52 to 3.07 s. **About 1.0** | V, 2026-12-17 | §19.8 |
| CR8 | bzip2's seven cases through the boundary | 262 to 4,091 ms | 174 MB | today's bridge: 132 to 2,159 ms. **1.7 to 2.0 times**, the evaluator's factor; on ci the same time | V, 2026-12-17 | §20.10 |
| CR9 | 2,772 units of 34 sources through the emitter | 143 s | not measured | c2j: 81 s. **1.8 times** | | §33.12 |
| CR9b, evaluator | 428 Java tests | 327 and 332 s | not measured | not timed on the same list; one short program 1.6 to 2.5 s against 0.3 s | V, 2026-12-17 | §24.3, §24.8 |
| CR9b, twin | `corejrt-build` | 1,556 s | 22.4 GiB | none | 2026-12-23 | the journal, 06:22 |
| CR9b, compiled | 27 mains, 364 bodies the core's | not measured | 11.8 GiB, the largest compile | j2g: not measured | 2026-12-22 | §24.27 |
| CR10 | torture-execute, 168 files attached | 31.3 s | 952 MiB and 726 MiB, two processes | in process: 27.2 s, 952 MiB. **1.15 times** | | §17.8 |
| CR10 | MLIR's core tier, 234 sections attached | 3.7 s | 1,469 and 723 MiB | in process: 1.37 s, 1,357 MiB. **2.7 times** | | §17.8 |
| CR10 | Python; Haskell; Go attached | 4.8; 1.9; 1.5 to 2 times in process | Go: 5.4 GB; the others in their tables | | | §17.11 |
| CR11, Wasm | five slices of the testsuite | 1.33 to 1.70 times | 1.08 GB (the round trip) | wai | V | §22.6 |
| CR11, Wasm flat | the speed script | evaluated 4.4 s; native 0.35 to 0.60 s | not measured | wai: 0.66 s | 2026-12-22 | §22.12 |
| CR11, OCaml | the testsuite, every 10th; the speed program | 74.2 s; 1.07 times | not measured | oi: 71.7 s | | §23.9, §23.13 |
| CR11, Go | 616 programs in three slices | 1.31 to 1.37 times | 2.31 GB, both sides | goi | 2026-12-22 | §28.11 |
| CR11, Python | the speed program; the essential list | 1.07 to 1.10 times; mean 0.74 | not measured | pyi's loop | 2026-12-22 | §31.8 |
| CR11, Haskell | Nfib; 61 short programs | 0.99 times; mean 2.11, worst 3.00 | 7.08 GB at the cap on Loop, out of memory | hsi: Loop 6.69 GB, passes | | §27.15, §27.20 |
| CR11, JavaScript | 1,037 essential runs | 3.9 s | not measured | jsi: 5.3 s. **0.73 times** | 2026-12-18 | §29.11 |
| CR11, MLIR | the flat road, `mlir-flat sample` | about 7 min | under 4 GiB | mliri: not measured on the same list | | §37.1 |
| CR11, compiled | Scheme nqueens; ctak | 9.5 s; 13.1 s | not measured | si's AOT: 10.3 s; 21.3 s | | §32.11 |
| CR11, compiled | OCaml's speed program; bdd | 0.68 s; 1.73 to 4.83 s | not measured | oi's interpreter: 2.50 s; 8.2 s. Its AOT: not measured | | §32.16 |
| CR11, compiled | Python's speed program | 429 ms | not measured | pyi's loop 515, its AOT 427 ms | load 25 | §32.23 |
| CR11, compiled | Haskell's Nfib; runtime-deep | 4.79 s; 4.13 s | not measured | hsi's AOT: 5.10 s; 23.13 s | load 25 to 32 | §32.32 |
| CR11, compiled | JavaScript's fib(27); sieve | 495 ms; 626 ms | not measured | jsi's AOT: 795; 723 ms | load 27 to 32 | §32.42 |
| CR12 | matmul; sieve; fft, native, allocator on | 255; 142; 183 ms | not measured | gcc -O0: 212; 67; 67 ms, loading (about 90) in ours | A, 2026-12-22 | P §32.7 |
| CR12 | binary-trees 12, allocator on; off | 1,114; 15,664 ms | not measured | the evaluator: 21,561 ms; ci: not measured | A, 2026-12-22 | P §32.7 |
| CR12 | a small C++ program with its runtime, sealed image | 0.11 s | 70 MB | the evaluator: 0.33 s, 176 MB | 2026-12-23 | P §35.4 |
| CR12 | `<iostream>`'s, sealed image | 0.47 s | 0.3 GB; the seal 13.4 s, 2.1 GB | the evaluator: 1.6 s, 0.8 GB | 2026-12-23 | P §35.4 |
| CRS23, class files | the frozen jar, 5,781 | 27 min, two shards at a time | 1.9 GB a shard | jvm-roundtrip, another corpus: §1 | V, 2026-12-22 | the report crs23-a4-1222 |
| CRS23, machine code | Lua's amd64 executable lowered | 3,647 s | 6.37 GiB | none | A, 2026-12-23 | §44.14 |
| CRS23, machine code | Lua's `closures` run by the evaluator | 626 s | not measured | the processor: 28 ms; x86i: not measured | A, 2026-12-23 | §44.14 |

What the table says:

- **The evaluators are inside CR11-16's factor 3** on every mean and on each crop's speed program. Programs of under 0.1 s, whose time is the units' reading,
  come nearest to it (Haskell's worst is 3.00).
- **Over the crop's machine by memory, known:** Haskell's Loop, which hsi passes at 6.69 GB and the core does not at the same cap.
- **The dearest paths are builds:** the Java twin (22.4 GiB) and C++'s and Rust's native runtimes (14.0 GB).
- **Machine code on the evaluator is no way to run a program:** four orders of magnitude from the processor on the one long case.
- **Memory is the gap.** For the managed crops hardly a peak was written down on either side.

## 3. What to time in the final proofs

These runs are owed anyway; each gives a number the table lacks, if its wall time **and its largest process** are kept (GNU time's `maxrss`, or the
step's `.mem` file). CK is `bin/core-kernel`, under `bin/heavy-lock` where the run is heavy.

| stage | command | gives |
|---|---|---|
| CR0 | `CK inventory` | time and peak |
| CR2 | `CK c --record` | the whole corpus, for the first time |
| CR3 | `CK flat --record`; `bin/ci check --aot` over the run corpora | the evaluator beside ci; the compiled route alone, since cf2g's own translation goes with c-flat-retire-1223 |
| CR4a | `CK cstruct` | whole |
| CR4b | `CK cgo --jobs 4 --record` | whole |
| K2 | `CK c2r --jobs 2 --record` | whole |
| K3 | `bin/run-k3 raise` over the 23 files | a time and a peak a file |
| CR5 | `CK llvm`; `CK llvm-direct`; `CK llvm-native --runtime` | whole, both roads and native |
| CR6 | `CK enc roundtrip` over the committed trees; `CK units c2j all` | again since the encoder changed |
| CR7, CR11 | `CK scheme --corpus check --run`; `CK ocaml`, `go`, `python`, `haskell`, `wasm`, each `--run --record` | the evaluators' peaks |
| CR9 | `CK clojure-emit --run DIR` | time and peak beside c2j's |
| CR9b | `CK java-emit compiled jls`; `bin/java-check --levels core --essential`, then the same with `--levels interp` | the core beside j2g and the interpreter |
| CR10 | `CK attach check`; `CK attach corpus go:std` | the verdict it had not in 1,200 s |
| CR11, MLIR | `CK mlir-flat run LIST ci` | beside mliri's step |
| CR12 | `CK native --corpus C`, with `CORE_KERNEL_REGS=loop` | C's corpora native |
| CRS23 | `CK asm-flat-amd64`; `CK jvm-eval` | the evaluator's cost on machine code and class files |

Not given by any run owed: the peak of a crop's own machine beside the evaluator's on one program (every managed crop), and the speed of cgo's Go and
c2r's Rust against the C they came from. Each needs a run of its own.
