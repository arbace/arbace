# The core: one program representation for every crop — survey

Status: survey, 2026-12-08, at the user's request: the ultimate goal the user set that day, a definitive Arbace language on which
eval and AOT work for every crop, the crops reduced to read and print. This is a design document only. No code under `arbace/`,
`go/`, `bin/`, `tools/` or `test/` changed; the only file written is this one. Nothing here is adopted. The decisions are the user's,
as proposals CRS1-CRS24 (§4); the stages are CR0-CR12 (§5). The user will refine the direction step by step, and this survey is
meant as the first step's material, not as a plan to start.

Updated 2026-12-12 for the eighteen crops (the user's request): the section "Update, 2026-12-12: eighteen crops" after the summary,
the four new rows of §1.1's table, and the word "crop" below. The rest of the survey is as of 2026-12-08, and its counts are as of
`24aeb29ac`. Added 2026-12-13 (the user's request): the section "Values immutable, places explicit" at the end, an input to
CRS2, CRS3 and CRS6; nothing in it is decided. Added 2026-12-14 (the user's request): "The program as a graph: what go-whim
measured", the last section, an input to CRS2, CRS13, CRS16, CRS20 and CRS21; nothing in it is decided either.

The plan made from this survey (the user's request, 2026-12-15): doc/core/PLAN.md, its first stage CR0 (CRS22 (a)) started
beside GG5's clean run.

Base: branch `core-survey-1208` from `main` `24aeb29ac`. The work was reading and light counting (`wc -l`, `grep`):

- CLAUDE.md, every crop's SPEC.md and survey (doc/go, doc/c, doc/C23-SURVEY.md, doc/cpp, doc/llvm, doc/rust, doc/scheme,
  doc/ocaml, doc/python, doc/haskell, doc/wasm, doc/asm, doc/classes, doc/jvm), doc/FUTAMURA-SURVEY.md, doc/STANDALONE-SURVEY.md,
  doc/go/SPEED-NOTES.md, doc/go/EVAL-SPEED.md, doc/go/BUILD.md, doc/mlir/MLIR-SURVEY.md, doc/js/JS-SURVEY.md,
  doc/classes/CLASSFILE-CROP-SURVEY.md, doc/asm/RISCV64-SURVEY.md;
- three branches of the remote `mac`, read with `git show` only: `mac/kernel-demo-survey-1207` (doc/KERNEL-DEMO-SURVEY.md),
  `mac/rf14a-compiled-front` (`RF14A-NOTES.md`), `mac/asm-rv-1207` (RISC-V), and the log of `mac/mlir-1208`;
- the gate build of 2026-12-08 (`jb5-host-1208`, key `321c57ec0931`): its log and its outputs in the main checkout's
  `.tmp/gate-exe/321c57ec093123cef791/amd64/`, listed and sized (`ls`, `du`);
- primary sources on the web for the prior art (§3), each cited by URL. Nothing was cloned or downloaded.

No Arbace executable was built or run. No lock was taken. Counts are `wc -l` over `.ae` files (comments and blank lines included)
unless a row says otherwise; a count from a heuristic (heads by grep) is marked **estimate**. A fact read from memory and not
confirmed from a fetched page is marked **to verify**.

Words used throughout:

- **a crop**: one of the languages Arbace reads, evaluates, compiles and prints: the eighteen rows of `test/reap/cells.edn`
  (Clojure, Java, Go, C, C++, Scheme, OCaml, Python, LLVM IR, Rust, Haskell, x86-64, arm64, RISC-V, WebAssembly, MLIR, the JVM's
  class files and JavaScript; 72 cells). On 2026-12-08 there were fourteen rows, with RISC-V and the class files beside the
  matrix and MLIR and JavaScript the candidates.
- **crop forms**: a crop's own forms, the output of its reader (Go forms, C forms, Rust forms, ...), each specified in its SPEC.md.
- **the core**: the program representation this survey is about: one data structure for a program of any crop or of several,
  on which one evaluator and one compiler work. The user calls the language it represents **the definitive Arbace language**.
  The survey uses "core forms" for its data.
- **a lowered representation**: what an evaluator actually runs, when it is not the crop forms (Scheme's core forms, OCaml's
  Lambda, Haskell's STG, C's node program, ...).
- **the managed world**: values that Go's garbage collector owns (Clojure's, Java's, Go's, Python's, Scheme's, OCaml's,
  Haskell's). **The flat world**: a byte-addressed address space (`go/arbace/crt`'s `Mem`, x86i's and a64i's `emu`, wai's linear
  memory), where a pointer is an integer and an object is its bytes (C, C++, LLVM IR, Rust, the assembly crops, Wasm's memory).
- **a semantic dialect**: a set of core operations with one meaning (MLIR's word, §3.1): a dialect for flat memory, one for
  managed objects, one for control, and so on (CRS1).

## Summary

- **The user's direction, condensed**: the crops become read and print modules, preferably attached to the one Arbace REPL at
  run time; eval and AOT work on the definitive Arbace language, crop-agnostic, able to represent every crop, mixed sources
  included, in one data structure. Readers are the project's main takeaway; printers are what funds it (transpilation). Two more
  crops, then none for a while; then the common representation, speed and space, and the bridges between the core and the
  crops' native formats.
- **There is no common representation today, but there are three hubs** (§1.4):
  - **C's node program** is the evaluator and compiler of four crops: C, C++, LLVM IR and Rust all end in `arbace.cpp.lower`
    (LLVM forms → C forms), `arbace.c.build` (C forms → node program) and ci or cf2g. Haskell's, OCaml's and Python's runtimes
    also call C through it (`go/arbace/hs/cprog.ae`, `go/arbace/oicapi`, `go/arbace/clib`).
  - **Java forms** carry three crops to Go: Clojure (c2j), Java, and OCaml (o2j, Lambda → Java forms), all through j2g.
  - **Go forms** are the sink of every AOT route but the assembly crops' (which write ELF themselves): j2g, cf2g, Scheme's,
    Python's and Haskell's AOT emit Go forms, and wai's w2g emits Go text.
- **Fourteen crops run on about ten different lowered representations** (§1.3): Clojure's `Code` nodes, Java's `CF` nodes, Go
  forms, C's node program, Scheme's core forms (10 heads), OCaml's Lambda, Python's IR (about 80 ops), Haskell's STG (about 36
  heads), wai's internal code and machine code. Each has its own machine in Go forms; together the machines and their runtimes
  are about 243,000 lines of Go forms (§1.1), most of it Python's runtime.
- **The crop forms are syntax, not semantics.** C forms reuse Go forms' vocabulary and C++ forms extend C forms (doc/c/SPEC.md
  principle 1, CS6 (a); doc/cpp/SPEC.md, CP10), but inside a C declaration `+` means C's `+`: the same head has a different
  meaning per context. What each evaluator knows that its forms leave implicit (§1.2) is large for C++ and Rust (all of Sema, trait
  resolution, monomorphisation, layout), moderate for Go, C, OCaml, Python and Haskell, and small for LLVM IR, STG and Wasm. **The
  core's first job is to make semantics explicit**, where the crop forms only have to round-trip.
- **Mixing exists in three shapes and none is one data structure** (§1.5): Java forms are special forms of Clojure's compiler (one
  value model); Go and C forms are macros that hand their quoted forms to a per-crop REPL state (Go values cross by Go type, C
  values do not cross at all: only the exit status); mixed programs are separate trees linked at build time through `IFn` and
  goi's table.
- **The costs that motivate "speed and space" are measured** (§1.6): the gate build of 2026-12-08 took 13,434 s (3 h 44 min), two
  j2g runs of 3,496 s and 3,265 s among it; j2g's closed world is 47,665 classes (209,233 methods reached) and the executable is
  858 MB. The Rust front is 55,050 lines evaluated, 81% of its time in the evaluator; c2j makes 11,898 classes (69 MB of Java
  forms) of it.
- **Prior art (§3)** teaches four things that fit Arbace: MLIR's multi-level IR (one generic shape, many dialects, progressive
  lowering, locations); Truffle's message-based interop and its managed C (Sulong); the WebAssembly component model's shared-nothing
  boundaries with lifting and lowering; Racket's languages as libraries and Nanopass's many small passes. It also warns: the CLR's
  common type system and the JVM bend every language to one object model, and each single-language IR (GHC Core, Lambda, MIR, SIL,
  Go SSA) is good because it is specific.
- **The recommendation in one paragraph** (§4): a multi-level core, not one level (CRS1 (c)): crop forms at the top (unchanged, the
  readers' and printers' data), Go forms at the bottom (unchanged, the back end's input and goi's), and between them a small
  kernel of generic operations with regions, in MLIR's shape as Clojure data (CRS2 (b)), carrying semantic dialects (flat memory,
  managed objects, control, numerics, laziness) that each crop lowers into, two memory worlds with explicit boundaries (CRS3 (b)),
  delimited control as the one control primitive (CRS7 (b)), and per-crop interpreters kept as the oracles of the core's
  evaluator (CRS17 (c)). Start from the hub that exists (C's node program, which already serves four crops) and the transpilation
  pair that is funded and planned (C → Rust, the kernel-demo's c2r), and grow the core by raising existing lowerings into it, one
  crop at a time, each step proved byte for byte against the crop's recorded verdicts (§5).
- **Decide first** (§6): CRS1 and CRS2 (the core's level and shape), because MLIR's forms (`doc/mlir/SPEC.md`, ML1, being written)
  and c2r (K1-K2 of the kernel-demo) are the two pieces of work in progress that could become the core's kernel and its first pass,
  or two more one-off representations.

## Update, 2026-12-12: eighteen crops

Four crops joined the matrix after this survey was written. That makes eighteen rows and 72 cells. The user ruled on 2026-12-08
that MLIR, JavaScript and the class files all count as crops, and RISC-V's line landed that same day. With these four, the "two
more crops" of §0 (5) are done: the next languages (Swift, Lean 4, Mojo) are ideas only, with no work planned. What §0 calls the
shift (the common representation, speed and space, the bridges) starts after the milestone `arbace-reaps-18-crops-v1`, in the fresh
repository.

### The scores

Taken from `bin/crops-score`'s record (`test/crops/scores.edn`) on the JavaScript line's head `619ff1af9`. The columns are
completeness, maturity and independence, then the cases the four cells judge.

| crop | completeness | maturity | independence | cases judged |
|---|---|---|---|---|
| Clojure, Java, Go, C, C++, OCaml, Scheme, Haskell, Rust, LLVM IR, Python | 100% | 100% | 100% | 5,126 to 66,704 each |
| x86-64, arm64, RISC-V assembly | 100% | 100% | 100% | 221,297; 24,234; 71,368 |
| WebAssembly | 100% | 100% | 100% | 137,352 |
| MLIR | 100% | 100% | 100% | 36,096 |
| JVM class files | 100% | 100% | 100% | 226,783 |
| JavaScript | 98.4% | 100% | 100% | 441,183 |

- JavaScript's last 1.6% is Bun's own test suite in the eval and AOT cells. Its gaps are being closed in slices, and its records
  are taken again once (JS11.4).
- Every cell judges a test by the test's own verdict, or by a recorded oracle where none exists. No oracle tool runs at check time.

### What the four add to the picture of §1

- **MLIR is the first crop whose forms already have the core's proposed shape.**
  - Its forms are generic operations with regions, blocks and attributes, the shape CRS2 (b) proposes for the kernel.
  - Its evaluator, mliri, runs those operations directly. Its AOT, m2g, emits Go forms.
  - Its TableGen is shared with the assembly crops (`arbace.tablegen`, MLS6 (a)).
  - So the kernel's syntax can be tried on a crop that is already written in that syntax. The 2026-12-12 notes (the end of this
    survey) place MLIR among the memory worlds.
- **The JVM class files join the Java-forms hub (§1.4) from below.**
  - repr/jvm reads a class file into forms of its format and prints them back byte for byte. javad (alliin's decompiler,
    harvested and built as an Arbace program from 131,272 lines of Java forms) gives `.java`.
  - Eval is the executable's own loader: `arbace.lang.Bytecode`, about 4,900 lines, defines classes through jrt's `defineClass`,
    then verifies and interprets them.
  - AOT is b2j (3,131 lines): bytecode → Java forms → j2g → Go forms. Bytecode is now a third way into the Java-forms hub, beside
    Clojure (c2j) and OCaml (o2j).
- **JavaScript brings a lowered representation of its own** and the largest runtime after Python's.
  - The path: parser → AST → `lower` (4,747 lines) → `ir` (1,032) → a machine over `rt` (43,637).
  - Its AOT (`aot`, 811 lines) compiles the same operations to Go forms that call the same `rt`. So stacks, positions and errors
    are equal at eval and AOT by construction.
  - It has three hosts on one engine: test262's plain host; a page world (6,974 lines, with WebGPU recorded and a virtual clock);
    and Bun's host (17,857 lines of Go forms and about 23,000 lines of the Bun and Node layer in TypeScript and JavaScript), with
    its own sandbox, event loop and HTTP engine.
  - For the core this is the first crop whose semantics are mostly in its runtime library, not in its forms. Its forms are close
    to ESTree, and what the evaluator knows beyond them (§1.2) is the realm's built-ins and the job queue.
- **RISC-V** is a third CPU on emu (rv64i, 4,383 lines), beside x86i and a64i. It changes nothing in the core's picture.

### Ten lowered representations, then twelve

§1.3's list gains two: MLIR's operations, run directly as Go's forms are, and JavaScript's IR. Bytecode joins as a third entry to
the Java-forms hub, not as a new machine. The case for the core in the summary is unchanged by this. If anything it is stronger:
each new crop brought its own machine, and only MLIR came in the kernel's shape.

### The decisions since

- **CRS1 (c) and CRS2 (b)** (the user, 2026-12-08): a multi-level core whose kernel borrows MLIR's shape of operations and
  regions, without being identical to it.
- **The inputs of 2026-12-12**, for CRS3 and after, are the sections at the end of this survey:
  - Futamura's lessons;
  - the memory worlds (managed, flat and a third);
  - where MLIR stands;
  - ownership as distinct from compile-time garbage collection.
- **The inputs of 2026-12-13 and 2026-12-14**, also at the end: values immutable and places explicit; the program as a graph, from
  go-whim's measurements.
- **D1-D4 since** (the user, 2026-12-15 and 2026-12-17; "Decided" below): CRS3-CRS15, CRS17-CRS21 and CRS23 ruled, the paragraph
  below kept as written.
- **CRS3-CRS24 stay open.** The user's sequence: the milestone first (the eighteen crops at 100%, tagged), then the fresh
  repository's refocus on the common representation (doc/AGENDA.md, "after the milestone"). The own native-ISA back end (the long
  term) comes after that.

## 0. The request

The user's foundation concepts (2026-12-08, condensed in the brief, the user's words where quoted):

1. The crops "ought to become, effectively, read and print modules only, preferably dynamically attached to the single Arbace
   REPL runtime".
2. Eval and AOT work on "the definitive Arbace language". It is crop-agnostic as much as possible and can represent all the crops,
   from possibly mixed sources, in a single data structure: **the program representation**.
3. Constructing that language needs a deep understanding of programming paradigms in general: that is why so many languages were
   vendored or reimplemented, for academic value, practicality and popularity.
4. Readers (parse, represent, eval, AOT) are the project's main takeaway. Printers are more valuable for funding, because
   transpilation is popular.
5. Two more crops join soon, then no more for a while. Then the emphasis shifts to the common representation, to speed and space,
   and to the bridges between the core and the crops' native formats.
6. The user will refine this step by step. Nothing is decided yet.

This survey reads (1) and (2) as two separable goals. Read-and-print modules is about **where the crop ends** (its forms are the
boundary; its evaluator is no longer the product). The single representation is about **what is below** that boundary. The first
can be approached crop by crop; the second needs a few early decisions that are expensive to change (§6).

## 1. Where things stand (measured)

### 1.1 The crops at a glance

Heads are the crop forms' distinct head symbols, counted from the SPEC's tables or the converter's emitted symbols (**estimates**,
±15%). "Machine" is the evaluator's back end in Go forms (`go/arbace/...`), lines by `wc -l`; the analysis in Arbace (`arbace/...`)
is listed apart where it is large.

| crop | forms (heads) | read | what eval runs | machine (lines) | AOT route | print |
|---|---|---|---|---|---|---|
| Clojure | 25 special forms (+13 of the Java forms, `Compiler.ae`'s `specials`) | `LispReader` 1,291; repr/clojure for `.clj` | `Expr` trees closure-compiled to `Code` nodes at first call | the core's `Compiler.ae` 14,280 + generated `CompilerNodes.ae` 11,525 | c2j → Java forms → j2g → Go forms → gc | `pr`; repr/clojure byte for byte |
| Java | 13 special forms, 19 macros (`doc/classes/SPEC.md` §9.5) | native parser + converter, `arbace/repr/java` 27,801 | analyzed nodes → `CF` nodes (`arbace.classes.interp`) | in `Compiler.ae` (CF, about 2,500) + `arbace/classes` 9,471 | j2g → Go forms → gc | `:full` byte for byte; javac's class files byte for byte |
| Go | about 107 (`doc/go/SPEC.md` §13.5) | native (go/parser compiled as Go forms) | **the Go forms themselves**, checked, as typed closures | goi 8,996 (+ `arbace/go` 21,091) | repr/go print → gc | `:full` byte for byte |
| C | about 115, Go forms' vocabulary + 71 `c/` symbols | native port of cc, 13,064 | C forms → checker → **node program** → closures over `crt` memory | ci, cinterp, crt 8,124 (+ `arbace/c` 10,337) | node program → cf2g → Go forms | `:full` byte for byte |
| C++ | C's + about 70 `cpp/` heads (`doc/cpp/SPEC.md`) | native parser 10,463 (repr/cpp 30,108) | **LLVM IR** (clang's recorded packs, or the own `sema`/`codegen`) → C → node program | ci (+ `arbace/cpp` 42,115 without tables) | → cf2g | `:full` byte for byte |
| LLVM IR | about 85 (22 top-level + opcodes) | native, `read.ae` 1,380 (+ verifier 5,031) | `arbace.cpp.lower` → C forms → node program | ci (+ `arbace/llvm` 711) | → cf2g | `:full`; clang's objects byte for byte |
| Rust | about 25 `rs/` item heads + about 40 inside (estimate) | native, repr/rust 12,178 | **rustc's IR** (recorded packs) → C → node program; the own front (MIR → LLVM forms) in progress | ci (+ `arbace/rust` 41,329, `front/` 35,378) | → cf2g | `:full` byte for byte |
| Scheme | 6 escapes; a program is data. Core forms: 10 heads | native, 3,669 | psyntax's expansion → **core forms** → nodes over a heap continuation | si 18,320 | core forms → Go forms (`arbace/scheme/aot.ae`) | `:full` byte for byte |
| OCaml | about 108 (Parsetree, `doc/ocaml/SPEC.md` §12) | native, Menhir's automaton built (repr/ocaml 29,865) | native typer (14,165) → **Lambda** → closures | oi 16,582 (+ oicapi 2,364) | Lambda → **Java forms** (o2j, 1,687) → j2g | `:full` byte for byte |
| Python | 112 (`Parser/Python.asdl`, `doc/python/SPEC.md` §13) | native, pegen's grammar, 8,208 | `scope` + `compile` → **pyi's IR** (about 80 ops) → frame machine | py 141,741 (130,519 without tables; mostly the runtime) | IR → Go forms (`arbace/python/aot.ae`) | `:full` byte for byte |
| Haskell | about 30 `hs/` top heads (+ expressions); STG: about 36 | native, GHC's lexer and parser ported (repr/haskell 49,091) | **STG** (GHC's dumps, or the native front: rename, typecheck, desugar, simplify, CoreToStg) → eval/apply machine | hs 14,637 | STG → Go over hsi's machine (`go/arbace/hs/aot.ae`) | `:full` byte for byte |
| WebAssembly | 15 items + 493 instructions (generated `ops.ae`) | native, 3,648 | **the bytes**: wai's own decoder and validator → flat internal code | wai 14,393 | w2g → **Go text** (not forms) | `:full` byte for byte |
| x86-64 asm | open: a head per directive and mnemonic, from LLVM's tables | native, 6,017 (with arm64) | **machine code** of a static ELF (x86i) | x86i 6,304 + emu 1,770 | own encoder, linker, ELF/Mach-O/COFF writers (no Go) | `:full` byte for byte |
| arm64 asm | as x86-64 | as above | machine code, or the forms lowered to `Inst` (a64i) | a64i 12,101 | as above | as above |
| RISC-V asm (2026-12-08) | as x86-64 | as above | machine code on emu (rv64i) | rv64i 4,383 | as above | as above |
| MLIR (2026-12-09) | generic operations with regions, blocks and attributes, per dialect | native, repr/mlir 47,498 | **the operations themselves** (mliri) | mliri 22,342 (+ `arbace/mlir` 43,766) | m2g → Go forms | `:full` byte for byte; the bytecode format |
| JVM class files (2026-12-11) | the class-file format's structures and the JVM's opcodes (`ops.ae`) | native, repr/jvm 3,073; javad (alliin's decompiler on Arbace) to `.java` | **bytecode**, defined through jrt's `defineClass`, verified and interpreted (`arbace.lang.Bytecode`) | in `arbace/lang` (Bytecode* 4,909) | b2j (3,131) → Java forms → j2g | byte for byte |
| JavaScript (2026-12-12) | ESTree-like (estimate: about 70 node kinds), TypeScript stripped to JavaScript | native parser in `go/arbace/js` (11,051 with the scanner and TypeScript's grammar; repr/js 3,116) | AST → `lower` → **its IR** → a machine over `rt` | `go/arbace/js` 90,589 (rt 43,637; Bun's host 17,857; page 6,974) + jsi 9,802 | `aot` → Go forms over the same `rt` | `:full` byte for byte |

The machines in Go forms sum to about 243,000 lines (goi 8,996, ci/cinterp/crt 8,124, si 18,320, oi 16,582, py 141,741, hs 14,637,
wai 14,393, x86i 6,304, a64i 12,101, emu 1,770). With RISC-V (`mac/asm-rv-1207`: rv64i 4,383) and repr/jvm the picture does not
change: RISC-V is a third CPU on emu, repr/jvm reads and prints only.

Runtime libraries, by crop:

| crop | library | as what |
|---|---|---|
| Clojure, Java | `arbace/lang` (57,789), jrt (`go/arbace/jrt` 52,136, hand-written Go forms), `overlay/jdk` (122,447), `jdk/forms` (696,705 lines of Java forms, 4,283 files) | translated by j2g; jrt's strings are UTF-16 |
| Go | Go's standard library, compiled, listed in goi's table (`go/arbace/gotable.edn`, about 117 packages, estimate); its declarations embedded as a digest (about 18 MB) | compiled Go; some generic packages interpreted |
| C, and C++, LLVM IR, Rust | musl 1.2.6 as C forms (1,538 files, 62,557 lines of C); `crt`'s natives (syscalls, setjmp, signals) | C forms, interpreted or cf2g'd |
| C++ | libstdc++ 15.2 and libsupc++: 198 units compiled to IR by clang once, about 38 MB of IR, lowered | LLVM forms → C forms |
| Rust | std of rust-src 1.99.1: 110 units built to IR by Cargo, about 51 MB of IR, 94 lowered; compiler_builtins as ci's ports | LLVM forms → C forms |
| Scheme | `scheme/lib` (61 files, 11,407 lines: R6RS, R7RS, SRFIs, Chibi's), psyntax (476 KB) | Scheme text, expanded at load |
| OCaml | the stdlib, typed natively; 444 externals ported to Go (`go/arbace/oi/ext_*`); real C stubs on ci (oicapi) | Lambda; Go; C on ci |
| Python | CPython 3.14.10's `Lib/` compiled at import; the C modules re-implemented in Go (113 `builtins_*` files, `pyexpat`, `pyssl`, `pysqlite3`, ...); C libraries (bzip2, xz, zstd, sqlite) as ci node programs (`go/arbace/clib`) | IR; Go; C on ci |
| Haskell | the boot libraries' STG (ghc-prim, ghc-bignum, ghc-internal, base, ...), GHC's dumps packed; the RTS in Go (`rts.ae`, `cbits.ae`); a program's C on ci | STG; Go; C on ci |
| WebAssembly | WASI preview 1 in Go (`wasi.ae` 1,060), a headless JS world for Go's `js/wasm` | Go |
| asm | no libc: system calls to emu's kernel, then `crt`'s | Go |

### 1.2 What each evaluator knows that its forms leave implicit

| crop | implicit in the crop forms, known to the evaluator or its front | where the knowledge lives |
|---|---|---|
| Clojure | reflection on unhinted calls, boxing and primitive channels, overflow checks in `Numbers`, var indirection, class init guards | `Compiler.ae`, `Numbers`, `Reflector` |
| Java | the converter writes names, declared types, overload tags, erasure casts, evaluation-order temporaries (`doc/classes/SPEC.md` §7); still implicit: class init order (JLS 12.4.2), wraparound, `finally` with jumps, a lambda's target type | `arbace.classes.analyze` re-resolves (JLS 15.12.2, erased) |
| Go | written as annotations from go/types: constant values, type arguments, embedded paths, `:=`'s new or reuse, init order, some expression types (`doc/go/SPEC.md` §11.1); derived: method sets, layout, implicit `&` and `*`, interface conversions | `arbace.go.check`, which also verifies the annotations |
| C | types, promotions and the usual arithmetic conversions, layout by the SysV psABI as gcc lays it out, linkage, constant expressions, `_Generic` | `arbace.c.check` |
| C++ | all of Sema and CodeGen: lookup, overloads, implicit conversions and members, templates (kept as written, instances as facts beside), vtables, RTTI, Itanium layout and mangling, cleanups, exceptions | clang (the packs) or `arbace.cpp.sema` 22,765 + `template` 10,015 |
| Rust | macro expansion (the forms are unexpanded), name and trait resolution, inference, monomorphisation, drop elaboration, layout, const evaluation | rustc (the packs) or `arbace/rust/front` (layouts still the helper's `layout_of`) |
| LLVM IR | little: the IR is typed and explicit; the data layout must be clang's x86-64 | `arbace.cpp.lower` |
| Scheme | hygiene and phases (resolved before si sees code); tail calls, call/cc, dynamic-wind, handlers belong to the machine | psyntax; si |
| OCaml | types (erased into Lambda), pattern compilation, labelled and optional arguments, functors, unboxing decisions | the native typer, Translcore, Matching, Translmod |
| Python | scopes (local, cell, free, global), comprehension inlining, deferred annotations, `__class__` cells; the object model (slots, descriptors, MRO, metaclasses); CPython's hashing | `arbace.python.scope`, `compile`; `go/arbace/py` |
| Haskell | instance selection, defaulting, deriving, fixity, layout, `Typeable` evidence; in STG laziness and dictionaries are already explicit | the native typecheck (7,828) or GHC |
| WebAssembly | stack types and heights (recomputed at decode), label targets | wai's decoder and validator |
| asm | instruction semantics (the tables give syntax and encoding only), implicit register effects, undefined flag bits | x86i's `sem*` families, a64i's exec, fp and simd files |

The pattern: **the forms record syntax faithfully (every crop prints back byte for byte) and the semantics sit in a per-crop
front and machine**. Only three crops' forms are close to their meaning: LLVM IR, Wasm and Go (with its annotations).

### 1.3 The lowered representations that exist

| representation | of which crops | heads or ops | made by | run by | compiled by |
|---|---|---|---|---|---|
| `Expr` / `Code` nodes | Clojure | 56 `Expr` kinds (estimate), 41 + 43 `Code` kinds; c2j's `defnode` 6 kinds | `Compiler` | the closure compiler | c2j → Java forms |
| `CF` nodes | Java forms | typed `eval`, `evalJ`, `evalD`, `exec`, `test` | `arbace.classes.analyze`, `interp` | `Compiler$CF` | j2g |
| Go forms (checked) | Go; the sink of most AOT | about 107 | repr/go; j2g, cf2g, Scheme's, Python's AOT | goi | gc |
| C's node program | C, C++, LLVM IR, Rust; C libraries of Python, OCaml, Haskell | commands `fn native static data at alias fnalias start code init` | `arbace.c.build` | ci | cf2g |
| LLVM forms | LLVM IR; C++ and Rust on their way to C | about 85 | repr/llvm; `arbace.cpp.codegen`; `arbace.rust.back.codegen` | (lowered to C first) | (lowered to C first) |
| MIR forms | Rust's own front (in progress) | doc/rust/MIR.md | `arbace.rust.front` | (lowered to LLVM forms) | |
| Scheme core forms | Scheme | 10 | psyntax | si | `arbace.scheme.aot` |
| Lambda | OCaml | Lambda's constructors | the native typer, or ocamlc | oi | o2j → Java forms |
| pyi's IR | Python | about 80 ops | `arbace.python.compile` | pyi's frame machine | `arbace.python.aot` |
| STG | Haskell | about 36 | the native front, or GHC | hsi | `go/arbace/hs/aot.ae` |
| wai's internal code | Wasm | flat `Ins` with stack heights | wai's decoder | wai | w2g (Go text) |
| machine code | the assembly crops | the ISA | the own encoder and linker | x86i, a64i, rv64i | (it is the output) |

Ten evaluated representations for fourteen crops, five AOT routes (j2g, cf2g, a crop's own emitter of Go forms, w2g's Go text, the
own native back end), four of them ending in Go. None of the lowered representations is shared between a managed crop and a flat
one; one (the node program) is shared among the four flat crops.

### 1.4 The graph today

```
 MANAGED WORLD (Go's GC)                                   FLAT WORLD (crt's byte-addressed memory)

 Clojure ─c2j─┐                                            C ──────────────check, build──┐
 Java ────────┼─► JAVA FORMS ─j2g─┐                        C++ ─clang packs / own codegen─┐   │
 OCaml ─typer─► Lambda ─o2j──┘    │                        Rust ─rustc packs / own MIR───► LLVM FORMS ─cpp.lower─► C FORMS
                                  │                        LLVM IR ──────────────────────┘                        │
 Go ─────────────────────────────►├─► GO FORMS ─repr/go─► gc ◄──cf2g── NODE PROGRAM ◄─────────────────────────────┘
 Scheme ─psyntax─► core forms ────┤        ▲                              │ ▲
 Python ─compile─► pyi IR ────────┤        │ goi                          ci │ Python's clib, OCaml's oicapi,
 Haskell ─front─► STG ────────────┘                                          │ Haskell's cprog: C called from the managed machines
 Wasm ─decode─► wai code ─w2g─► Go text ─► gc                              (identity words for managed objects, cprog.ae)
 x86-64, arm64 ─own encoder, linker─► ELF (no Go)            x86i, a64i on emu's memory; hsi's asm.ae uses x86i
```

Three hubs, then: **Java forms** (the JVM's object model, for Clojure, Java and OCaml's AOT), **C's node program** (the flat model,
for C, C++, LLVM IR and Rust, and the managed machines' C), and **Go forms** (everything's back end). The flat hub is the most
general today: four crops and three runtimes' foreign calls go through it, and it already has the parts a core needs (a checker, a
builder, an interpreter, a compiler, a REPL, a printer back to source).

### 1.5 Mixing today

| shape | how | what crosses | limits |
|---|---|---|---|
| Java forms in a Clojure namespace | special forms of Clojure's compiler (`class*`, `label*`, ...); a fn using them compiled whole by `arbace.classes` | one value model: Java objects and `IFn` | none at the boundary; it is one language |
| Go forms in a Clojure namespace (`arbace/go.ae`, 368 lines) | macros hand the quoted form to `arbace.go.repl`, which checks and defines it as a var of `go.<path>` | by Go type: `int` → `Long`, `string` → `String`, results as vectors, everything else an opaque `GoValue`; an Arbace fn passed to Go becomes a Go func; Go calls Arbace through the package `arbace` | Java forms and Go forms meet only through `IFn` |
| C forms in a Clojure namespace (`arbace/c.ae`, 51 lines; `test/c/repl/letters.ae`) | macros declare units into `arbace.c.repl`; `(c/run-main 'ns)` links with musl and runs `main` | argv strings in, the exit status out | no call of a C function from Clojure, no C value visible |
| a mixed program (`test/programs/mixed`, `bin/arbace-go --build-program`) | separate trees `src/`, `java/`, `go/`, compiled separately and linked by `go build` | Clojure → Java by static calls, Clojure → Go through goi's table's vars, Java → Clojure through `IFn` | no Go → Java except through Arbace objects; no C |
| a managed machine calling C (hsi `cprog.ae`, oi `oicapi`, pyi `clib`) | a node program loaded into ci over the machine's own `crt` memory | integers, floats and addresses; a managed object as an "identity word" (a pinned byte array's address, else a unique unmapped address) | per crop, hand-written each time |

No source mixes two foreign crops, and no mixed program is one data structure: the mixing is by linking, by `IFn`, or by a
per-crop foreign-call bridge into ci.

### 1.6 Costs (speed and space)

| what | measured | source |
|---|---|---|
| the gate build (stage 0 → both executables) | **13,434 s** (3 h 44 min): first build j2g 1,737 s + `go build` 1,553 s; c2j 1,292 s; shipped build **j2g 3,496 s** + `go build` 682 s; test build 4,433 s (**j2g 3,265 s**, `go build` 1,038 s) | `jb5-host-1208`'s `.tmp/gate-build.log`, 2026-12-08, key `321c57ec0931` |
| j2g's closed world | 47,665 classes, 209,233 methods reached | `.tmp/gate-exe/321c57ec…/amd64/j2g/report.edn` |
| j2g's output | 592 MB (`gen`) + 733 MB (`prog`) of Go forms; `aot/` 289 MB | `du` of the same directory |
| the executable | **858,185,888 bytes** (tests 868,454,560) | `ls -l` |
| the Rust front | 57 files, 55,050 lines, evaluated; **81%** of the mutator's samples under an evaluator frame | `mac/rf14a-compiled-front:RF14A-NOTES.md` |
| the Rust front compiled by c2j | 56 units, 11,898 classes, **69 MB of Java forms**, 5 min 10 s, peak 8.1 GiB | same |
| the evaluator against compiled | compiled namespaces 3.2× faster than evaluated; the closure compiler 12.8× faster than the old tree walker; the evaluator 54× slower than HotSpot (geometric means) | doc/FUTAMURA-SURVEY.md §3.3; doc/go/SPEED-NOTES.md |
| the Java forms' interpreter | 14 to 40× faster than the Clojure evaluator on the same work | doc/FUTAMURA-SURVEY.md §3.4 |
| `go build` of jrt and lang (2026-11-20) | jrt 92 MB of Go, 332 s; arbace/lang 67 MB, 349 s; j2g peak 27.5-29.0 GiB | doc/go/BUILD.md, "The build in bounded steps" |

Two observations. The expansion is large at each step of the compiled pipeline: 55,050 lines of Rust front become 69 MB of Java
forms, and the program's j2g output is 1.3 GB of Go forms for an 858 MB executable. And the cost is whole-program: j2g translates
the closed world in one run, so a change to one namespace pays about an hour of j2g twice in the gate build. Both are what CRS20
and CRS21 address.

## 2. The paradigm axes

For each axis: what the crops need, how each does it today (from §1 and the specs), and what the core must provide. The tables
group crops that do the same thing.

### 2.1 Evaluation strategy

| strategy | crops | how today |
|---|---|---|
| strict, applicative order | all but Haskell | each machine |
| strict with explicit laziness | Clojure (lazy seqs, `delay`), OCaml (`Lazy`, `caml_lazy*`), Scheme (`delay`, `force`), Python (generators), Rust (iterators: library) | library values |
| lazy by default (call by need) | Haskell | STG: thunks, update frames, eager blackholing, `<<loop>>` (hsi) |
| evaluation order specified | Java (JLS left to right), Go (spec's order), OCaml (unspecified, right to left in practice), C (unsequenced: UB) | the converter writes temporaries (Java), the checker orders (Go) |

**The core needs**: strict evaluation with an explicit `thunk`/`force` pair and update semantics (GHC's STG, the model, §3.7), and
an explicit sequencing rule: core forms evaluate in a defined order, and a crop whose order is unspecified chooses one when it
lowers (as Java's converter already writes temporaries).

### 2.2 Control

| mechanism | crops | how today |
|---|---|---|
| exceptions with unwinding | Clojure, Java (Go panics, `jrt.Catch` + `recover`), Python (exception tables in the IR), OCaml (panics of `*Exn`), Haskell (`catch#` frames, masking, asynchronous exceptions), Scheme (R6RS conditions, `raise-continuable`), Go (panic/recover) | each machine's own; Go panics in most |
| exceptions in flat code | C++, Rust (panics), LLVM IR (`invoke`, `landingpad`) | a pending flag after every call that may unwind (`arbace/cpp/rt/eh.c.ae`, `arbace/rust/rt/eh.c.ae`): no host unwinding |
| non-local jumps | C (`setjmp`/`longjmp`: a native that unwinds ci's frames), `goto` into blocks (ci's labels as codes) | ci |
| first-class continuations | Scheme (multi-shot `call/cc`, O(1) capture of a heap frame list, dynamic-wind) | si's heap continuation; not across a Go primitive's callback (`go/arbace/scm/eval.ae:205`) |
| effects and one-shot continuations | OCaml 5 (effect handlers) | a goroutine per fiber, one-shot (`Continuation_already_resumed`) |
| generators, coroutines, async | Python (generators and coroutines as frame objects; AOT as state machines), C++20 coroutines (`cpp/co-await`, lowered by clang), Rust async (lowered by rustc to state machines) | per crop |
| green threads | Haskell (a run queue, 20,000-node slices), Go (real goroutines) | hsi's scheduler; Go's |
| OS threads | Java, Clojure, C, C++, Rust, OCaml domains, Python threads | goroutines everywhere (under a lock in OCaml and Python) |
| tail calls | Scheme (required), Haskell (by construction), OCaml (self calls as loops in o2j, general in oi), Wasm (`return_call`), Clojure (only `recur`) | the machines; compiled Go has none |

**The core needs** one general control primitive and its cheap special cases. The general one is **delimited continuations**
(prompts and control operators, or effect handlers): exceptions, generators, async, OCaml's effects and Scheme's `call/cc` are all
expressible in them. The special cases (unwinding, a loop, a tail call, a one-shot resume) are what the compiler must make cheap.
On Go the implementation choices are few and known (CRS7): an explicit heap stack (si, hsi, pyi's frames: multi-shot, slow), a
goroutine per fiber (oi: one-shot, cheap enough), Go's runtime coroutines (`runtime/coro.go`'s `newcoro`/`coroswitch`, which
`iter.Pull` uses: one-shot; Arbace already patches Go's runtime in `overlay/go/runtime`), or a CPS or state-machine transform
in the compiler (Python's and Scheme's AOT, rustc's async).
*Corrected (D4's brief, 2026-12-17):* `iter.Pull` reaches the runtime's coroutines without a patch; jsi runs its generators and
async bodies on it (go/arbace/js/rt/coro.ae). CRS7's note.

### 2.3 Memory

| model | crops | how today |
|---|---|---|
| garbage-collected objects | Clojure, Java, Go, Python, Scheme, OCaml, Haskell, Wasm's GC types | Go's collector: the machines' objects are Go values |
| a flat byte-addressed space | C, C++, LLVM IR, Rust, Wasm's linear memory, the assembly crops | `crt`'s `Mem` (slabs, 8 MiB stack, musl's `malloc`); emu's pages with R/W/X; wai's byte slice of 64 KiB pages |
| ownership and borrowing | Rust | checked by rustc (or the own front's passes), erased before IR |
| pointers into managed memory | Go (`unsafe.Pointer`, real cells: `(addr x)` is a real `*T`), Haskell (pinned byte arrays moved into crt's space on request), Python's ctypes | per crop |
| manual memory in managed code | Go's `unsafe`, Java's `Unsafe` (jrt), OCaml's `Obj` | jrt; oi |
| layout under the program's control | C, C++, Rust (`repr(C)`), Go (struct layout), LLVM IR (data layout) | ci's checker, the IR's layout, Go's |

**The core needs** two worlds, both first class: managed objects (Go's GC) and flat memory (an address space of bytes with
layout), and explicit operations between them: pin or copy a managed byte array into flat memory, give a managed object an
identity word in flat memory (as hsi does), wrap a flat region as a managed view. Ownership is a front's check and a printer's
attribute, not a core semantics (CRS3).

### 2.4 Typing

| discipline | crops | how today |
|---|---|---|
| dynamic | Clojure, Python, Scheme | runtime tags |
| static nominal, erased generics | Java | analyzed types; generics only in declarations |
| static structural interfaces, generics by instantiation | Go | `arbace.go.check` |
| static, layout-bearing | C, LLVM IR, Wasm (validated stack types) | the checkers |
| Hindley-Milner with modules and functors | OCaml | the native typer (14,165 lines), erased into Lambda |
| HM with type classes, type families, GADTs | Haskell | the native typecheck (dictionary passing), erased into STG |
| templates and concepts | C++ | Sema and template instantiation, erased into IR |
| traits, monomorphisation, lifetimes | Rust | rustc or the own front, erased into IR |
| none (registers and widths) | the assembly crops | |

**The core needs** types at two strengths: the **representation types** every core operation is checked against (integer widths,
floats, pointers, managed references, aggregates with layout, function signatures: what the compiler must know), and the **source
types** as attributes, kept for the printers and for transpilation (a Rust lifetime, a Haskell class constraint, a Java generic
signature), not checked by the core. Every typed crop already erases its types before its machine runs; the core keeps them
beside the code instead of dropping them (CRS8).

### 2.5 Dispatch

| mechanism | crops | how today |
|---|---|---|
| virtual methods (vtables) | Java (inline caches in `CF`), C++ (vtables in the IR) | per machine; data in flat memory for C++ |
| interfaces (itables, dynamic type) | Go (inline caches by dynamic type), Java | goi; j2g |
| protocols and multimethods | Clojure | the runtime (three calls a protocol call in the evaluator) |
| traits (vtables for `dyn`, monomorphic otherwise) | Rust | in rustc's IR |
| type classes (dictionaries) | Haskell | dictionary passing, explicit in STG |
| duck typing with descriptors and MRO | Python | type slots, C3 MRO |
| method tables on objects | OCaml objects (`caml_get_public_method`) | oi |
| first-class functions only | Scheme, C (function pointers), Wasm (`call_indirect`, `call_ref`) | |

**The core needs** direct calls, indirect calls through function values, and a table lookup (a vtable, an itable or a
dictionary is a record of functions); the source's dispatch kind kept as an attribute so the printer can write a trait, a class or
a protocol back. Dynamic lookup by name (Python, Clojure's reflection) is a library operation of the managed dialect, with inline
caches as the evaluator's optimisation (CRS17).

### 2.6 Modules and linking

| model | crops |
|---|---|
| namespaces of vars, late-bound at the REPL | Clojure; Go and C at the REPL (calls through cells) |
| packages and classes, a closed world at build | Java (j2g's closed world), Go |
| translation units linked by symbol (static linking, sections, relocations) | C, C++, LLVM IR, Rust (crates as IR units), the assembly crops (ELF, Mach-O, COFF) |
| phased libraries with an expander at run time | Scheme (R6RS through psyntax) |
| structures, signatures and functors, first-class modules | OCaml |
| modules with interfaces, lazily loaded by name | Haskell (STG units by name) |
| imports at run time, executed modules | Python |
| imports and exports, instantiation | Wasm |

**The core needs** one unit (a module of core forms with imports and exports by name, and a content key), linked statically for
AOT and late-bound through cells at the REPL, as Go and C already are. Functors, phases and Python's executed imports lower to
code that runs at link or load time. The unit is also the cache's unit (CRS21).

### 2.7 Numerics

| semantics | crops |
|---|---|
| fixed width, wrapping | Java, Go, Wasm, OCaml (63-bit `int`), Rust in release builds, C's unsigned |
| fixed width, overflow is UB | C's and C++'s signed arithmetic, LLVM IR's `nsw`/`nuw` (poison) |
| fixed width, checked (trap or promote) | Clojure (`long` with overflow checks), Rust in debug builds (panics) |
| arbitrary precision | Python's `int`, Scheme's exact integers and rationals, Clojure's `BigInt` and `Ratio`, Haskell's `Integer` (bignat) |
| IEEE 754 | all; strictness differs: jrt keeps `Math` as `StrictMath` (class GJ2, the Ghidra demo's `Math.log`), x87's `long double` (C, `x86_fp80`) is computed as `double` by ci (CS35) |

**The core needs** fixed-width integer operations with the overflow behaviour as part of the operation (wrap, trap, or "may assume
none" for C's UB: LLVM's `nsw` flags, MLIR's `arith` overflow flags), arbitrary-precision integers as a managed type, and IEEE
operations with an explicit strictness and rounding mode.

### 2.8 Strings and encodings

| representation | crops |
|---|---|
| UTF-16 code units | Java, Clojure (jrt's strings) |
| UTF-8 bytes, not validated | Go, Rust (validated), Haskell's `Text` (UTF-8 since text-2) |
| code points (with lone surrogates: WTF-8 in pyi) | Python, Scheme (runes) |
| bytes | C, C++, OCaml, Wasm, the assembly crops |
| lists of characters | Haskell's `String` |

**The core needs** bytes and a few string representations side by side, not one string type: converting Java's UTF-16 or Python's
code points to one representation at every call would change their complexity (indexing) and their identity. At a boundary
between crops, one interface type (a sequence of Unicode scalar values, as the component model's `string`, §3.4) with explicit
transcoding (CRS10).
*Corrected (D4's brief, 2026-12-17):* the interface type is WTF-8, with bytes beside it, not scalar values (CRS10's note).

### 2.9 Concurrency and memory models

| model | crops | how today |
|---|---|---|
| Go's memory model (data-race-free programs are sequentially consistent) | Go | Go itself |
| the Java memory model | Java, Clojure | jrt over goroutines; `volatile` as atomics; non-volatile interface fields can tear (J2G-SPEC V7) |
| C11 atomics and orderings | C, C++, Rust, LLVM IR | ci over musl's primitives and `futex` natives |
| a global lock | Python (the GIL), OCaml (domains under one lock, released when blocking and every 4,096 steps) | pyi; oi |
| green threads, MVar, STM | Haskell | hsi, one transaction at a time |
| one thread | Scheme, Wasm (atomics as plain accesses), x86i | |

**The core needs** threads as goroutines, atomics with C11's orderings as operations (LLVM's and MLIR's), and a per-crop lock as a
library choice (a crop that needs a GIL takes one). A data race keeps its source language's meaning only as far as Go's memory
model allows; that is a recorded divergence class already (J2G-SPEC V7), and stays one.
*Corrected (D4's brief, 2026-12-17):* the C11 row's "how today" leaves out that crt runs C's threads one at a time on a
deterministic baton (go/arbace/crt/sched.ae); CRS11's note.

### 2.10 Undefined behaviour

| policy | crops |
|---|---|
| the machine's behaviour at gcc `-O0` where it defines one, traps for what the checked mode detects, UB-free corpora, an `-O0`/`-O2` disagreement compared on status (CS10 (a)) | C, and through the lowering C++, LLVM IR, Rust |
| everything defined; a trap is an error value | Wasm (`*Trap` with the spec's messages), Java, Go (panics) |
| none in the language; errors are exceptions | Python, Scheme, OCaml (but `Obj.magic`), Haskell (but `unsafeCoerce`) |
| undefined bits modelled, an unmodelled instruction is SIGILL, never a silent result | x86i, a64i |

**The core needs** an explicit position, because it is the one axis where an evaluator and a compiler may legitimately disagree.
The choice that fits Arbace's judges (byte-for-byte outputs, per-test verdicts) is CS10's generalised: **the core's evaluator gives
every operation one defined result or a trap**, the flags that license an optimiser (`nsw`, `inbounds`, `noalias`) are kept as
attributes and checked by the evaluator in a checked mode (as Miri checks Rust, §3.7), and the compiler emits the same defined
result (CRS9).

## 3. Prior art

Each item says what it is, what it teaches for Arbace, and where it falls short for Arbace's constraints: a static Go executable
without cgo, data as Clojure forms, byte-for-byte judges. The URLs are the pages read on 2026-12-08. A claim marked **to verify**
comes from memory or from a page that did not load.

### 3.1 MLIR and ClangIR

- **What**: a compiler infrastructure whose only structural unit is the operation: an op has a name, operands, results,
  attributes, successors and nested regions, and a region holds blocks with arguments in place of phi nodes. Dialects are
  namespaces of ops, types and attributes; any number coexist in one module, and an unregistered op still round-trips in the
  generic form ([LangRef](https://mlir.llvm.org/docs/LangRef/), [Rationale](https://mlir.llvm.org/docs/Rationale/Rationale/),
  Lattner et al., [arXiv 2002.11054](https://arxiv.org/abs/2002.11054)). Ops are declared once in ODS (TableGen), and
  mlir-tblgen generates their classes, verifiers, parsers, printers and docs
  ([Operations](https://mlir.llvm.org/docs/DefiningDialects/Operations/)). The dialect conversion framework lowers
  progressively: a target marks ops legal, illegal or dynamically legal, patterns chain, and a partial conversion may leave
  unknown ops behind ([DialectConversion](https://mlir.llvm.org/docs/DialectConversion/)). The bytecode is versioned per dialect,
  with lazily decoded sections, a string table and a textual fallback for any attribute
  ([BytecodeFormat](https://mlir.llvm.org/docs/BytecodeFormat/)). Locations (file, line, column; fused; call sites) are attached
  to every op (LangRef). ClangIR is a C and C++ dialect between Clang's AST and LLVM IR, motivated by what SIL and MIR give
  Swift and Rust; it can attach AST nodes to its ops, and it is being upstreamed
  ([ClangIR](https://llvm.github.io/clangir/)). Flang's FIR is a Fortran dialect with Fortran's types and ops
  ([FIR](https://flang.llvm.org/docs/FIRLangRef.html)).
- **For Arbace**: the closest prior art to the user's direction. One generic shape for every level, dialects for semantics,
  regions that keep structure (a loop stays a loop until a pass flattens it, which is what an idiomatic printer needs), a
  table of op definitions from which the verifier, the evaluator's dispatch and the printer are generated (Arbace already
  evaluates TableGen, `arbace/tablegen.ae`, and the MLIR crop's ML2 builds `mlir/ods.edn` from MLIR's `.td` files: 317 of 343
  files equal to llvm-tblgen's dump, `mac/mlir-1208` 62ba42c30), partial conversion for mixed programs, and locations for
  provenance. The MLIR crop's forms (`doc/mlir/MLIR-SURVEY.md` §4.2: `(op [%0] arith.addi [%a %b] ...)`, regions and blocks as
  forms) are already a sketch of such a kernel written as Clojure data.
- **Falls short**: MLIR is structure and machinery, not semantics. It has no evaluator, no GC, no value model shared by two
  dialects; each dialect brings its own meaning. Its standard dialects (`arith`, `scf`, `cf`, `memref`, `llvm`) cover the flat
  world well and the managed world not at all (closures, dynamic types, GC'd objects, laziness, continuations). The
  implementation is C++; Arbace would reuse the data model and the method, not the code.

### 3.2 GraalVM Truffle, the Polyglot API and Sulong

- **What**: languages written as self-specialising AST interpreters; Graal compiles a hot root by partial evaluation of the
  interpreter (Futamura's first projection), with deoptimisation back to the interpreter
  ([Truffle](https://www.graalvm.org/latest/graalvm-as-a-platform/language-implementation-framework/),
  [PartialEvaluation](https://www.graalvm.org/latest/graalvm-as-a-platform/language-implementation-framework/PartialEvaluation/),
  [Optimizing](https://www.graalvm.org/latest/graalvm-as-a-platform/language-implementation-framework/Optimizing/)). Interop is a
  fixed vocabulary of messages any value answers (`isNumber`, `fitsInInt`, `readMember`, `invokeMember`, `hasArrayElements`,
  `execute`, `isPointer`, `toNative`, ...): each language keeps its own object representation, and values pass between
  languages in one heap without copying ([InteropLibrary](https://www.graalvm.org/latest/graalvm-as-a-platform/language-implementation-framework/InteropMigration/),
  [Polyglot](https://www.graalvm.org/latest/reference-manual/polyglot-programming/)). Sulong runs LLVM bitcode (C, C++,
  Fortran) on Truffle ([Sulong](https://github.com/oracle/graal/tree/master/sulong),
  [compatibility](https://docs.oracle.com/en/graalvm/enterprise/21/docs/reference-manual/llvm/Compatibility/)); its "managed
  mode", C on a GC'd heap without native memory, is **to verify** (its page 404'd).
- **For Arbace**: the interop model. A message protocol over values is how mixed managed crops can share values without one
  object model, and it is close to what Clojure already is (protocols over host objects; Go values already answer field and
  method interop as `GoValue`, GOI-SPEC §5.6). Sulong shows LLVM IR as one more guest beside dynamic languages, which is what
  Arbace's flat hub is. Self-specialising nodes with inline caches are what goi's interface calls and Java's `CF` virtual calls
  already do.
- **Falls short**: the speed comes from a JIT on the JVM. A static Go executable has no Graal; partial evaluation becomes ahead of
  time (Futamura F1 (a), staged `defnode`), as doc/FUTAMURA-SURVEY.md concluded. Native Image's closed world (no class loading
  at run time, reflection registered at build) is Arbace's situation too
  ([Native Image metadata](https://www.graalvm.org/latest/reference-manual/native-image/metadata/)).

### 3.3 The .NET CLR's common type system

- **What**: ECMA-335 ([ECMA](https://ecma-international.org/publications-and-standards/standards/ecma-335/)) defines one type
  system for every language on the CLI: value and reference types, classes, structs, enums, interfaces, delegates, single
  inheritance ([CTS](https://learn.microsoft.com/en-us/dotnet/standard/common-type-system)), and the CLS, a smaller profile that
  a library's public surface must keep to for every language to use it: no unsigned integers in public signatures, no pointers,
  no varargs, exceptions derived from `System.Exception`
  ([CLS](https://learn.microsoft.com/en-us/dotnet/standard/language-independence)).
- **For Arbace**: the split between what a language may do inside and what it may show at a boundary. An Arbace boundary profile
  (CRS4) plays the CLS's role, and each crop keeps its richness behind it.
- **Falls short**: the CTS is one object model, and everything is a class or a struct; C, assembly and Scheme sit outside it or
  on top of it, and the CLS excludes exactly what the flat crops need (unsigned types, pointers). Higher-kinded types are absent
  (**to verify** from a primary source). Arbace should not bend fourteen crops to one object model.

### 3.4 The WebAssembly component model, WasmGC, exceptions and stack switching

- **What**: components with typed imports and exports, linked shared-nothing: a call between components copies its arguments
  and results between their memories, lifted and lowered by the canonical ABI (`canon lift`, `canon lower`, with options for the
  memory, the allocator and the string encoding: UTF-8, UTF-16 or Latin-1+UTF-16); resources cross as `own` and `borrow` handles
  into a per-instance table; WIT describes the types
  ([Explainer](https://github.com/WebAssembly/component-model/blob/main/design/mvp/Explainer.md)). WasmGC adds managed structs and
  arrays with iso-recursive types, `i31ref` and checked casts, the engine owning layout and collection
  ([MVP](https://github.com/WebAssembly/gc/blob/main/proposals/gc/MVP.md)). Exceptions are tagged with `try_table` and `exnref`
  ([Exceptions](https://github.com/WebAssembly/exception-handling/blob/main/proposals/exception-handling/Exceptions.md)); stack
  switching adds typed one-shot continuations with `suspend`, `resume` and handlers, for generators, async and green threads
  ([stack switching](https://github.com/WebAssembly/stack-switching/blob/main/proposals/stack-switching/Explainer.md)).
- **For Arbace**: the worked example of a typed boundary between worlds that keep their own memory: exactly the flat ↔ managed
  boundary (CRS3, CRS4, CRS6). Its string type with an explicit encoding per side is CRS10. Stack switching's one-shot
  continuations with handlers is the control primitive CRS7 recommends, specified for an engine without stack copying. wai already
  implements WasmGC, `try_table` and tail calls (WAI.md §1), so Arbace holds a tested implementation of two of these.
- **Falls short**: copying at every boundary rules out shared mutable structures between crops (a Clojure map passed to Python
  is copied); recursive value types are not allowed yet; the ABI's allocator protocol has known limits (Explainer). Inside the
  managed world Arbace can do better than copying: one Go heap, Truffle's way.

### 3.5 The JVM as a polyglot target

- **What**: `invokedynamic` links a call site on its first execution through a bootstrap method returning a `CallSite` over a
  `MethodHandle`, which gave dynamic languages their own dispatch on the JVM
  ([java.lang.invoke](https://docs.oracle.com/en/java/javase/21/docs/api/java.base/java/lang/invoke/package-summary.html));
  virtual threads unmount at blocking calls ([virtual threads](https://docs.oracle.com/en/java/javase/21/core/virtual-threads.html)).
- **For Arbace**: Arbace has lived this: its first product was Clojure on the JVM, its Java forms are the JVM's model, and OCaml's
  AOT goes through Java forms today. A per-site linker (an inline cache with an explicit link function) is the dispatch hook the
  core's evaluator needs for dynamic crops.
- **Falls short**: everything must be a class and a method; no guaranteed tail calls and no value types (Valhalla's status **to
  verify**: openjdk.org refused the fetch). Arbace's own measurements say the same: OCaml's o2j turns self tail calls into loops
  and leaves the rest to the stack, and the Haskell survey rejected "STG to Java forms" (Eta's route; doc/haskell/HASKELL-EVAL-SURVEY.md
  §7). **Java forms should not be the core.**

### 3.6 Racket's languages and Nanopass

- **What**: in Racket a language is a reader plus an expander's starting point (`#lang`); macros expand every language into one
  small fully-expanded core (`#%plain-lambda`, `case-lambda`, `if`, `begin`, `let-values`, `letrec-values`, `set!`, `quote`,
  `with-continuation-mark`, `#%plain-app`, ...), and a language's meaning is its binding of the core's names, so languages share
  modules ([languages](https://docs.racket-lang.org/guide/languages.html),
  [syntax model](https://docs.racket-lang.org/reference/syntax-model.html); "Languages as Libraries", Tobin-Hochstadt et al.,
  PLDI 2011, [PDF](https://www-old.cs.utah.edu/plt/publications/pldi11-tscff.pdf), its body **to verify**). Racket CS runs it on
  Chez Scheme (Flatt et al., "Rebuilding Racket on Chez Scheme", ICFP 2019, **to verify**). Nanopass writes a compiler as many
  small passes over many intermediate languages, each language defined as a difference from the previous one (Keep and Dybvig,
  "A Nanopass Framework for Commercial Compiler Development", ICFP 2013, cited by the
  [framework's README](https://github.com/nanopass/nanopass-framework-scheme); its mechanics **to verify**); Chez Scheme's compiler
  is written in it.
- **For Arbace**: "a language is a reader and a printer" is Racket's `#lang` minus the expander. The core's dialects as
  differences of one another (a dialect adds and removes ops from its parent) is Nanopass's, and it makes many small,
  separately checkable lowerings cheap: the right granularity for Arbace's proofs (each pass checked byte for byte, CR steps).
  Arbace's Scheme crop already runs psyntax, the expander Racket's descends from.
- **Falls short**: every Racket language is a Racket program in the end, which suits Clojure and Scheme and not C or assembly;
  phases and scope sets are a cost a non-Lisp crop does not need.

### 3.7 The IRs of single languages

| IR | what it teaches | where it stops |
|---|---|---|
| GHC Core (System FC) and STG | a small typed lambda calculus with coercions, then an untyped one where allocation (`let`), evaluation (`case`) and update are explicit (**to verify**: the wiki and the STG paper did not load; hsi's STG-SPEC is Arbace's own reading) | laziness and dictionaries made explicit: what the core's thunk and dispatch ops must express; types gone in STG |
| OCaml's Lambda and Flambda | an untyped functional IR after pattern compilation and module lowering; Flambda's inlining and specialisation ([manual](https://ocaml.org/manual/flambda.html)) | oi already evaluates Lambda; it shows how far a typed language erases before running |
| Rust's MIR | a CFG of statements and terminators, nested expressions flattened, drops and overflow checks explicit, borrow checking on it ([RFC 1211](https://rust-lang.github.io/rfcs/1211-mir.html), [dev guide](https://rustc-dev-guide.rust-lang.org/mir/index.html)) | the model for the flat world's middle level; Arbace's own front already produces MIR forms (doc/rust/MIR.md) |
| Go's SSA | values with an op, a type, args and `aux`; memory threaded as a value; lowering by generated rewrite rules ([README](https://raw.githubusercontent.com/golang/go/master/src/cmd/compile/internal/ssa/README.md)) | the back end Arbace's AOT already relies on, through gc |
| Swift's SIL | SSA with block arguments; raw SIL with dataflow errors made canonical by mandatory passes; ownership SSA checked until lowered ([SIL.md](https://github.com/swiftlang/swift/blob/main/docs/SIL/SIL.md)) | the raw → canonical split is a good model for "crop forms raised into the core, then checked" |

Each is good because it is specific: MIR bakes in drops and unwinding, SIL its ownership, Go's SSA Go's memory. None is a
core for fourteen crops; each is a model for one dialect.

### 3.8 LLVM IR, CompCert and K

- **LLVM IR** ([LangRef](https://llvm.org/docs/LangRef.html), [UB](https://llvm.org/docs/UndefinedBehavior.html)): immediate UB
  for what traps, deferred UB as `poison` (and the deprecated `undef`), `freeze` to stop it; pointer provenance separate from
  the address; an axiomatic memory model with C++'s orderings. It is the flat world's lingua franca and already Arbace's for
  C++, Rust and LLVM IR. It erases everything the managed crops and the printers need (structure, closures, GC, dispatch).
- **CompCert** ([doc](https://compcert.org/doc/index.html), [Memory](https://compcert.org/doc/html/compcert.common.Memory.html)):
  a chain of eleven small languages (CompCert C, Clight, Csharpminor, Cminor, CminorSel, RTL, LTL, Linear, Mach, Asm) each pass
  proved; a block-based memory where a pointer is a block and an offset and an access out of range has no meaning. For Arbace:
  many small levels, each with a defined semantics, is how a chain stays checkable; a block-and-offset memory is how a checked
  mode can detect what C's UB hides (ci's checked mode, CS10). It is C only, and its proofs are Coq's.
- **The K framework** ([kframework.org](https://kframework.org/)): a language defined once as rewrite rules over configurations;
  the interpreter and the verifier derived from it (KEVM, [evm-semantics](https://github.com/runtimeverification/evm-semantics)).
  Its definitions of C, Java and Python are **to verify** (the home page did not list them). For Arbace: the ideal of "one
  definition of semantics" behind Futamura F1, and a warning: K's interpreters are slow, and Arbace's judges need full
  conformance runs.

### 3.9 Smaller items

| item | lesson | source |
|---|---|---|
| Miri | an interpreter of MIR as a UB detector: out-of-bounds, use-after-free, uninitialised reads, invalid values, data races, aliasing models | [rust-lang/miri](https://github.com/rust-lang/miri) |
| c2rust | C → Rust that "preserves functionality" and gives unsafe, unidiomatic Rust; safety left to a refactoring tool, an LLM postprocessor and cross-checks | [immunant/c2rust](https://github.com/immunant/c2rust) |
| DARPA TRACTOR | a funded programme to translate legacy C to Rust of a skilled Rust developer's quality, by static and dynamic analysis with LLMs; MIT Lincoln Laboratory evaluates | [darpa.mil](https://www.darpa.mil/research/programs/translating-all-c-to-rust) |
| wazero | a WebAssembly runtime in pure Go, no cgo, whose compiler turns a module into native code for amd64 and arm64 when it is compiled and runs it in process (it marks its code segment read and execute only, `PROT_READ` and `PROT_EXEC`, `internal/platform/mmap_unix.go`); an interpreter elsewhere | [wazero](https://github.com/tetratelabs/wazero), [mmap_unix.go](https://raw.githubusercontent.com/tetratelabs/wazero/main/internal/platform/mmap_unix.go) |
| Go's `plugin` | dynamic loading of Go code exists only with cgo (`plugin_dlopen.go` builds only on linux, darwin or freebsd with cgo) and an identical toolchain | [plugin](https://pkg.go.dev/plugin), [plugin_dlopen.go](https://raw.githubusercontent.com/golang/go/master/src/plugin/plugin_dlopen.go) |
| Go's runtime coroutines | `newcoro` and `coroswitch`: "extra concurrency without extra parallelism", a goroutine handed control directly, used by `iter.Pull`; a resume continues once (no copy of a continuation) | [runtime/coro.go](https://raw.githubusercontent.com/golang/go/master/src/runtime/coro.go) |
| Cranelift's IR | SSA with block parameters, functions compiled independently; a fast back end's IR | [ir.md](https://raw.githubusercontent.com/bytecodealliance/wasmtime/main/cranelift/docs/ir.md) |
| SPIR-V | a binary IR of self-sized, skippable instructions and named extended sets | [spec](https://registry.khronos.org/SPIR-V/specs/unified1/SPIRV.html) |
| Haxe | one source to many targets as source: the targets drift into tiers of quality, and a least common API returns | [targets](https://haxe.org/documentation/introduction/compiler-targets.html) |

### 3.10 What the prior art says, together

1. **Kernel plus dialects** (MLIR, Nanopass, CompCert's chain): one generic shape, semantics in dialects, many small
   lowerings. No single-level IR serves source-faithful printing and machine-level evaluation at once.
2. **No universal object model** (the CLR's and the JVM's lesson): interop by messages over native representations in one heap
   (Truffle) and by typed, copying boundaries between memories (the component model).
3. **One definition of each operation, several consumers** (ODS's generated code, K, Truffle's partial evaluation, Arbace's own
   `defnode`): the evaluator and the compiler derived from one table, or at least checked against one.
4. **Delimited, one-shot control** is the primitive that engines without stack copying converge on (Wasm stack switching,
   OCaml 5's effects, Go's coroutines); multi-shot continuations stay an interpreter's feature.
5. **Transpilation that is safe is a funded problem with no complete answer** (TRACTOR, c2rust): translating behaviour is
   solved; idiomatic, safe output is not, and it is judged by test suites.

## 4. Design questions (CRS1-CRS24)

Each question gives its context, the options and a recommendation with the reason. None is decided; the user refines them step
by step (§0). §6 orders them.

### 4.1 The core's level and shape

- **CRS1 The level of the core.**
  - (a) **High level only**: one core of a few special forms that every crop expands into, as Racket's fully expanded programs
    (§3.6) or Clojure's 25 special forms. Good for printing and for the managed crops; C, LLVM IR and assembly would emulate
    their memory and control in it.
  - (b) **Low level only**: one SSA or CFG IR every crop lowers into, as LLVM IR or C's node program. Good for the flat crops and
    for speed; it erases what the printers and the managed crops need (structure, closures, dynamic types, laziness), so
    transpilation would have to raise everything back.
  - (c) **Multi-level**: a small kernel (a generic op shape with regions, types, attributes and locations) carrying **semantic
    dialects** (flat memory, managed objects, control, numerics, laziness, structured control) that crops lower into
    progressively; crop forms above it, unchanged; Go forms below it, unchanged, as the back end's input.
  - *Recommended: (c).* §1.3 shows ten lowered representations already, at different levels for good reasons (STG for laziness,
    the node program for flat memory, Lambda after pattern compilation); a single level would force most of them to be
    re-derived. (c) lets each existing lowering become a dialect and a pass, which is how the work can proceed one crop at a time
    with each step proved against that crop's records (§5). It is also what MLIR, Nanopass and CompCert converge on (§3.10, 1).
- **CRS2 The kernel's data shape.**
  - (a) **Clojure-style special forms**, a fixed set of heads with fixed meanings, extended per need (as the Java forms extended
    Clojure's compiler with 13).
  - (b) **MLIR's generic shape as Clojure data**: every core form is an op with a name (dialect-qualified), results, operands,
    attributes, regions of blocks with arguments, and a location; readable by the Clojure reader (no data readers). The MLIR
    crop's forms (`doc/mlir/MLIR-SURVEY.md` §4.2, ML1's SPEC in progress) would be the same data, so MLIR's standard dialects
    (`func`, `scf`, `cf`, `arith`, `memref`, `llvm`) are available as core dialects with their verifiers from ODS (ML2's
    `mlir/ods.edn`), and MLIR's text is a printer of the core for free.
  - (c) **Go forms extended**: the AOT sink as the core, since every route ends there and goi evaluates them.
  - *Recommended: (b)*, on one condition: that the MLIR crop's forms are designed knowing they double as the kernel's (one
    question to settle in ML1 now, §6). (a) grows by accretion and gives no generic machinery (every pass must know every
    head). (c) puts Go's semantics (its integers, its interfaces, its GC) at the core's top and has no regions for structure the
    printers need. The cost of (b) is verbosity: an op form is longer than a special form. Crop forms stay the human surface, and
    CRS20's encoding makes size a non-issue for storage.
- **CRS3 The memory worlds.**
  - (a) **One managed world**: flat memory as managed byte arrays everywhere (crt's `Mem` already is Go slices), pointers as
    (array, offset) pairs (Sulong's managed mode, CompCert's blocks).
  - (b) **Two worlds with explicit boundary operations**: managed objects on Go's heap; flat memory as address spaces of bytes
    with layout; ops to cross (pin or copy a byte array, a handle for a managed object, a managed view of a flat region).
  - (c) **One flat world**: managed objects allocated in flat memory with Arbace's own collector.
  - *Recommended: (b).* It is what exists (§1.4) and what each side needs: the flat crops' records depend on addresses and layout
    being gcc's and clang's (CS9, CS120), the managed crops' on Go's GC. (a) is already true inside one address space but does not
    serve integer-pointer casts and assembly. (c) belongs to the ISA horizon (an own back end that can keep a collector's
    invariants), not to the core's first stages. The two worlds explained, and the third options (one world, or lifetime and
    capabilities as a second axis): "The memory worlds: managed, flat and a third" below (2026-12-12).

### 4.2 Interoperation

- **CRS4 The value model at boundaries.**
  - (a) A **common type system** every crop maps onto (the CLR's, §3.3).
  - (b) **Messages over native representations** inside the managed world (Truffle's interop, §3.2: a value answers "is it a
    number, a string, callable, indexable, a member map"), and **typed, copying boundaries** between worlds and at a program's
    edges (the component model's interface types, §3.4), the interface types written as core forms.
  - (c) **Per-pair adapters**, as today (`GoValue` and Go-typed conversions, `IFn`, hsi's identity words).
  - *Recommended: (b).* Clojure already works this way over Java objects and Go values (interop by protocol, not by conversion),
    so the managed world needs a protocol made explicit, not a new object model. The flat world cannot share Go's heap, so it
    needs a boundary that copies or hands out handles. (a) is the lesson not to repeat; (c) is N² as crops multiply.
- **CRS5 The calling convention.**
  - (a) Every cross-crop call through a boxed `invoke` (Clojure's `IFn`).
  - (b) **Core signatures in representation types** (integer widths, floats, references, handles, aggregates by value or by
    address): each crop's lowering produces core functions with such signatures, and an adapter per crop (N), generated from the
    signatures, wraps them for the others; `IFn` is the managed dialect's dynamic case.
  - (c) Hand-written per pair.
  - *Recommended: (b).* Today's three conversions (Clojure ↔ Java, Clojure ↔ Go, managed machine ↔ ci) become three instances of
    one generator; the compiler can call directly when both sides' signatures are static.
- **CRS6 GC and manual memory across a boundary.**
  - (a) **Handles**: flat code holds an index into a per-boundary table of managed objects (the component model's resources, a
    JNI reference); the table keeps them alive; freeing a handle is explicit.
  - (b) **Identity words and pinning**: a managed object is a unique word in flat memory, a byte array pinned into the flat space
    (hsi's `cprog.ae`).
  - (c) Copy everything.
  - *Recommended: (a) as the rule, (b)'s pinned byte arrays as the zero-copy case for bytes.* A Go pointer stored only in a
    flat slab is invisible to Go's collector (the slab is bytes), so the object can be freed under the flat code; a handle table
    is a root. hsi's identity words are handles in all but name.
  - *Corrected (D4's brief, 2026-12-17):* hsi's identity words are handles that are never released: each object gets "an address
    of an unmapped region, one per object, kept for the run" (go/arbace/hs/cprog.ae, about lines 351-377), so they are handles
    in all but name and release. D4 ruled (a) with two kinds of handle, `own` (freed explicitly) and `borrow` (released when the
    call returns, as pyi's C API proxies already are).

### 4.3 Semantics in the core

- **CRS7 Control.**
  - (a) Exceptions in the core, every other control mechanism in its crop's machine.
  - (b) **Delimited, one-shot control as the core's primitive** (prompts and handlers, as Wasm's stack switching and OCaml 5's
    effects): exceptions, generators, async, coroutines and effects are its special cases, the compiler makes the common ones
    cheap (unwinding to a handler, a loop, a self tail call); one-shot resumption compiled to a goroutine handoff, or to Go's
    runtime coroutines (`newcoro`, `coroswitch`, §3.9) exposed through Arbace's own runtime patch (`overlay/go/runtime`); Scheme's
    multi-shot `call/cc` in the evaluator (heap frames, as si) and, compiled, as a CPS-transformed dialect or a recorded class.
  - (c) CPS for everything.
  - *Recommended: (b).* oi's goroutine per fiber already runs OCaml's effects; pyi's AOT already compiles generators to state
    machines; si already captures multi-shot continuations in heap frames. (c) would slow every call of every crop and break
    calls into Go.
  - *Corrected (D4's brief, 2026-12-17):* no runtime patch is needed for Go's coroutines. jsi already runs every generator and
    async body on `iter.Pull`, the public API over `newcoro` and `coroswitch`, with release by `runtime.AddCleanup` and a stop at
    safe points (go/arbace/js/rt/coro.ae). D4 ruled (b) with one-shot compiled on `iter.Pull`, a `:control` mark on the
    operations' definitions, and the shots an attribute of `dc/capture`; only Scheme and Haskell are multi-shot (the inventory's
    report counted OCaml's and C++'s captures as multi-shot until its axes were corrected the same day: doc/core/INVENTORY.md).
- **CRS8 Types in the core.**
  - (a) Untyped, as Clojure: types only as hints.
  - (b) **Representation types checked** (what the compiler needs: widths, floats, pointers, references, handles, layouts,
    signatures), **source types carried as attributes** (a Rust lifetime, a Haskell constraint, a Java generic signature), kept
    for printers and transpilation, not checked by the core.
  - (c) A full typed core (a System F with higher kinds) checking every crop's types.
  - *Recommended: (b).* Every typed crop erases before its machine runs (§2.4); the crops' own checkers (goi's, ci's, OCaml's
    typer, Haskell's typecheck, the Rust front) stay the judges of their type systems. (c) is a research programme per crop.
- **CRS9 Numerics and undefined behaviour.**
  - (a) LLVM's model in the core (poison, `undef`, `freeze`), UB exploited by the compiler.
  - (b) **Every core operation has one defined result or traps** (CS10 (a) generalised): overflow behaviour is part of the
    operation (wrap, trap, or "assumed absent" for C's signed UB), the UB-licensing flags (`nsw`, `inbounds`, `noalias`) are
    attributes the evaluator checks in a checked mode (Miri's role, §3.9) and the compiler ignores, emitting the defined result.
  - (c) Per crop.
  - *Recommended: (b).* Arbace's judges compare outputs byte for byte; an evaluator and a compiler that may disagree on UB would
    make every difference a debate. gc does not exploit UB anyway, so (a) would buy nothing on the current back end. The checked
    mode makes the core's evaluator a UB detector for C, C++ and Rust's unsafe code: a capability worth stating to funders.
- **CRS10 Strings.**
  - (a) One core string type (UTF-8), converted at every crop's entry.
  - (b) **Several representations in the managed dialect** (UTF-16 code units, UTF-8, code points, bytes) with their own
    indexing, and **one interface type at boundaries** (Unicode scalar values) with explicit transcoding (the component model's
    `string-encoding`).
  - *Recommended: (b).* (a) changes Java's and Python's indexing complexity and identity, which their conformance records would
    see.
  - *Corrected (D4's brief, 2026-12-17):* Unicode scalar values cannot be the interface type. `jdk/forms` hold lone surrogates
    (`EUC_TWMapping.ae`, `GB18030.ae`), which is why CR6's string table is WTF-8 (doc/core/SPEC.md §16.4); pyi keeps Python's
    strings as WTF-8 (§2.8); and Go's strings are unvalidated bytes. D4 ruled (b) with the boundary's string type WTF-8, a
    separate bytes type, and a defined trap when a crop that requires scalar values (Rust's `&str`) receives a lone surrogate.
- **CRS11 Concurrency and memory models.**
  - (a) **Threads as goroutines, atomics with C11's orderings as core ops, a per-crop global lock as a library choice**; a data
    race keeps its language's meaning only as far as Go's memory model allows (a recorded class, J2G-SPEC V7).
  - (b) One global lock for the whole core.
  - *Recommended: (a).* It is what the crops do today (§2.9); (b) would serialise Go's and Java's threads.
  - *Corrected (D4's brief, 2026-12-17):* this and §2.9 leave out crt's baton. crt runs every C thread as a goroutine, but one
    at a time, the baton passed at waits and preemption points in a fixed round-robin so that a run is deterministic, musl's
    atomics plain loads and stores (go/arbace/crt/sched.ae); that covers C, C++, Rust and LLVM IR on ci, and the C records depend
    on it. pyi (the GIL), oi (its lock) and wai (one thread) serialise too; only goi and jrt (Go, Java, Clojure) and hsi with
    `-N` above 1 run in parallel, so the argument against (b) holds for those alone. D4 ruled (a) with boundary operations that
    declare the locks they hold and release (oicapi's rule made general), and a place shared by two crops under Go's model.
- **CRS12 Laziness.** (a) A `thunk`/`force` pair with update and blackholing in the managed dialect, STG's case and let as
  ordinary core ops (hsi's machine as its model); (b) Haskell kept on its own machine. *Recommended: (a)*, late in the order
  (CRS23): STG is already small (about 36 heads) and explicit, so the dialect is a translation of hsi's machine, not a design.

### 4.4 Fidelity, transpilation and printing

- **CRS13 Source fidelity and provenance.**
  - (a) Core forms carry their crop forms as attributes.
  - (b) **Core ops carry locations** (crop, unit, a path into the crop forms or a span; fused when passes combine ops, as MLIR's
    locations), and the crop forms stay the source of truth: printing unchanged code prints the crop forms (mode `:full`, byte
    for byte as now), and only transpiled or rewritten code is printed from the core.
  - (c) No provenance.
  - *Recommended: (b).* (a) doubles every program's size; (c) loses error messages, debugging and the link a transpiler needs to
    carry comments across.
- **CRS14 How transpilation is built.**
  - (a) **Pairwise translators** (today: j2g, cf2g, o2j; planned: c2r): each can be idiomatic, there are N² of them.
  - (b) **Through the core**: A is raised into the core's structured dialects, B's crop forms are produced from them, B's
    printer prints; idiom comes from structure kept long (regions, named types, source-type attributes).
  - (c) **Hybrid**: pairwise translators written as core passes, sharing the core's passes (goto structuring, integer
    semantics, layout, naming), their A-specific and B-specific parts shrinking as the core grows.
  - *Recommended: (c) now, (b) as the aim.* c2r's own survey lists its hard parts (KERNEL-DEMO-SURVEY §5: inline asm, sections,
    goto structuring, bit-fields, symbols, constant initialisers, integer semantics, builtins); at least four of them (goto
    structuring, integer semantics, layout, symbols) are the same passes C → Go and LLVM IR → C need. Written once as core passes,
    they serve every pair from the flat world.
- **CRS15 The first transpilation pairs.**

  | pair | exists | cost (estimate) | value | judge |
  |---|---|---|---|---|
  | C → Rust | c2r designed (kernel-demo K0-K8) | large: unsafe Rust first, safe later | the most fundable (TRACTOR, §3.9); the kernel boots | the boot transcript; C's corpora's verdicts on the Rust build |
  | C → Go | cf2g (machine-level Go, not idiomatic) | medium: structure from the C forms instead of the node program | the cheapest proof of the core's structured level; Go is the house language | goi's checker accepts, gc builds, C's records per test |
  | Java → Go | j2g (whole-program, jrt-bound) | medium to large for idiomatic output | a huge corpus (jdk26u's tests) already judged | Java's records per test |
  | LLVM IR → C | `arbace.cpp.lower` | small: it exists | decompilation (the Ghidra demo's neighbourhood) | llvmi's records |
  | Python → Go or Rust | none | large (dynamic semantics) | popular (speed) | Lib/test per test |
  | OCaml → Java | o2j | exists | little on its own | oi's records |

  *Recommended:* C → Rust first, because it is planned, funded in kind and the hub's crop; C → Go second, as the core's own test
  (most of its semantics are already Arbace's and the judges exist); then Java → Go made idiomatic. Measure idiom, not only
  behaviour: for Rust the share of `unsafe` and raw pointers, for Go `gofmt` and `vet`, a recorded count per corpus.
- **CRS16 Printing from the core.** (a) A printer per crop from the core directly; (b) **core → crop forms → the crop's
  existing printer** (the "raiser" of B). *Recommended: (b)*: the printers are the crops' most tested parts (every one byte for
  byte), and a raiser to crop forms is judged by the crop's own checker before anything is printed.

### 4.5 Eval and AOT

- **CRS17 One evaluator.**
  - (a) A core evaluator replaces every crop's machine at once.
  - (b) **goi as the one evaluator**: everything lowered to Go forms, then interpreted (cf2g's, j2g's and the crops' AOT outputs
    run by goi).
  - (c) **A core evaluator built from staged definitions** (Futamura F1 (a), `defnode`: each core op defined once, the
    evaluator's node and the compiler's template generated from it), checked per test against each crop's machine (F2's
    differential method), each machine kept as the crop's oracle until the core passes its records, then off the hot path and
    kept as the reference and the source of semantics.
  - *Recommended: (c).* (a) throws away 243,000 lines of tuned, judged machines at once. (b) is worth a one-day measurement (does
    goi run cf2g's output of C's essential corpus, and how fast?) because it is free if it works, but Go forms are too low to
    keep structure, provenance or the source's dynamic semantics, and goi pays Go's static checks on generated code.
    What doc/FUTAMURA-SURVEY.md measured for (c), and why the core gains more from it than Clojure's compiler did: "Futamura's
    lessons for the core" below (2026-12-12).
- **CRS18 One compiler.**
  - (a) **Core → Go forms**: one emitter, replacing cf2g, Scheme's, Python's and Haskell's emitters and o2j progressively, gc
    below it.
  - (b) Core → Java forms → j2g (Clojure's route today).
  - (c) Core → machine code through the assembly crops' encoders and linker (the own back end).
  - *Recommended: (a) now, (c) as the ISA horizon.* (b) puts the JVM's model under every crop (§3.5) and pays j2g's
    whole-program cost (§1.6). j2g stays the translator of the Java forms' world (jrt, javac) until the managed dialect absorbs
    Java (CR9). With staged definitions (CRS17 (c)), (c) is one more template per operation, not a third implementation:
    "Futamura's lessons for the core" below.

### 4.6 Attachment, speed and space

- **CRS19 How a crop attaches to the running REPL.** Go cannot load Go code at run time without cgo (`plugin`, §3.9), and
  Arbace's builds are `CGO_ENABLED=0`.
  - (a) **Evaluated namespaces**: a crop's reader and printer are namespaces loaded from source on `require` (today's
    `arbace_crop_paths`): dynamic, but slow (the Rust front: 81% in the evaluator).
  - (b) **Compiled into the executable** (W2's embedded crops): fast, static; the executable grows (858 MB) and every crop's
    change moves the keys.
  - (c) **Separately compiled crop programs, attached as processes** that speak forms over a pipe (`(attach :rust)` starts it;
    `read` and `print` are requests with text in and forms out). RF14a is the build half (a whole Arbace executable with the
    front compiled, called by the CLI with files); the protocol half does not exist yet.
  - (d) **An own code loader**: crop code compiled by Arbace's own back end into machine code and run in process; wazero (§3.9)
    shows pure Go can do it for code that keeps to its own memory (flat-world code), not for code that holds Go pointers.
  - (e) The box's tool guests (S7): each crop a guest image.
  - *Recommended: (c) for readers and printers, (a) kept for development, (b) for the core and its evaluator, (d) as research
    after the own back end.* A reader is a function from text to forms and a printer its inverse: a process boundary costs one
    serialisation, which CRS20's encoding makes cheap, and it brings crash isolation, a memory cap per crop (the heavy lock's
    cgroups) and keys that move only the crop's own program. The helpers (`tools/*dump`) already work this way as oracles.
- **CRS20 A compact encoding of forms.**
  - (a) Text only, as now.
  - (b) **A binary encoding** after MLIR's bytecode (§3.1): a string and symbol table, varints, back-references for shared
    subtrees, per-unit sections decoded lazily, a version per dialect; the text stays the canonical, printable form, and text ↔
    binary round-trips byte for byte.
  - (c) An off-the-shelf format (CBOR, Transit, Fressian).
  - *Recommended: (b).* It is the wire format of CRS19 (c) and the store format of CRS21; (c) would not know symbols, metadata
    and positions the way the Clojure reader does, and Arbace's rule is that formats target the Clojure reader.
- **CRS21 Incremental caching per unit.**
  - (a) Whole program, as now (j2g translates 47,665 classes in each of two runs of about an hour).
  - (b) **A content key per unit at every stage** (a namespace's c2j output, a class's or package's j2g output, a unit's core
    forms, a printed Go package: the print cache exists; gc's cache exists), the whole-program analyses replaced by per-unit
    summaries.
  - (c) Also structural sharing in memory (interned symbols and types, hash-consed subtrees).
  - *Recommended: (b), then (c).* §1.6's numbers say where the time goes: two hour-long j2g runs in a 3 h 44 min build, because
    j2g's analysis needs the closed world. A per-unit summary of what j2g needs from a class (its edge, its reached methods) is
    what makes (b) possible; the core inherits the rule from its first stage instead of retrofitting it.
    go-whim built and measured such a scheme, with stable ids as the identity and hashes as keys only: "The program as a graph"
    below (2026-12-14).

### 4.7 Order and records

- **CRS22 The semantic inventory, now.** (a) **Now, as data**: each crop's form heads, and its lowered representation's ops,
  classified by §2's axes and mapped to candidate core ops, one file per crop (`test/core/inventory/CROP.edn`, read by the Clojure
  reader), checked complete against the SPEC's tables, with a negative control (a head left out fails); (b) later, with the core.
  *Recommended: (a).* It needs no build, it can be done by crop owners in parallel with the remaining crop work, and it is where
  the "deep understanding of programming paradigms" (§0, 3) becomes a reviewable artifact. It also turns this survey's head
  counts (estimates) into measured ones.
- **CRS23 The order in which crops join the core.**
  - (a) **The flat hub first** (C, then LLVM IR, C++ and Rust, which share its node program), **then Scheme** (the smallest
    managed crop: 10 core heads; multi-shot continuations test CRS7), **then Clojure and Java** (the largest; the runtime
    itself), then OCaml, Python, Go, Wasm, Haskell, the assembly crops last (they are machine code already).
  - (b) Clojure and Java first (the core's own language).
  - (c) The smallest first (Scheme, Wasm).
  - *Recommended: (a).* Four crops move with one hub, the kernel-demo pulls the same way (CRS15), and Clojure's runtime is the
    riskiest to move (every executable depends on it).
- **CRS24 The two new crops.** (a) Built as today's (own forms, own evaluator); (b) **built for the core**: read and print
  only, eval and AOT through the core's dialects as they exist. *Recommended: (b) for MLIR*: its forms are the kernel's (CRS2),
  and its evaluator (mliri, MLS11) would be the core's evaluator of the standard dialects, so building it apart would build the
  same thing twice. *For JavaScript, (b) if the managed dialect exists when it starts, else (a) with an inventory from its first
  day.* (The candidates named in the repo are MLIR, JavaScript and the JVM's class files; which two join is the user's choice.)

## 5. A staged roadmap (CR0-CR12)

After the "great milestone" the user named; each stage small, each with its proof in the project's style. Sizes are
**estimates** (S: days, M: one to two weeks, L: more), for orientation only.

| stage | what | proof | size |
|---|---|---|---|
| **CR0** | The semantic inventory (CRS22): every crop's heads and lowered ops classified by axis, mapped to candidate core ops | every head of each SPEC's tables classified; a negative control fails; no build | S per crop |
| **CR1** | The kernel: `doc/core/SPEC.md` (op, region, block, attributes, types, locations as Clojure data, in step with the MLIR crop's ML1), its reader and printer | core forms printed back byte for byte; MLIR's generic-form corpus read and printed byte for byte as core forms | M |
| **CR2** | The flat dialect, by raising: C's node program as core forms, one op per command | the node program printed back from core forms byte for byte over C's corpora and musl; ci runs the printed programs, per-test verdicts equal to `test/c/check*.edn` | M |
| **CR3** | The core's evaluator and compiler for the flat dialect, from staged definitions (`defnode` extended to a table of core ops) | per test equal to ci (C's records); the compiler's Go forms equal to cf2g's byte for byte, then free to differ once the records hold | M-L |
| **CR4** | Structured flat dialect (loops, branches, scopes kept from C forms); C → Go printed idiomatically through repr/go; c2r's passes written as core passes (KERNEL-DEMO K2+) | goi's checker accepts the Go, gc builds it, C's records hold per test; the kernel's boot transcript for c2r | L |
| **CR5** | LLVM IR, C++ and Rust onto the core: `arbace.cpp.lower` emits the flat dialect instead of C forms | llvmi's, cppi's and rsi's records per test unchanged | M |
| **CR6** | The binary encoding (CRS20) and per-unit keys (CRS21) on the flat path | text ↔ binary byte for byte over every committed forms tree (`jdk/`, `tamago/`, musl's forms); a unit's change rebuilds that unit alone (measured) | M |
| **CR7** | The managed and control dialects with Scheme: core forms (10 heads) lowered into them; delimited control (CRS7) | si's records per test (check, R7RS, SRFI, ecraven); AOT against `arbace.scheme.aot`'s records | L |
| **CR8** | The boundary: interface types and handles (CRS4-CRS6); one library's bridge (pyi's bzip2 through `clib`, or hsi's `cprog`) rewritten as a core boundary | the library's tests byte for byte; one mixed C + Scheme (or C + Clojure) program as one core program | M |
| **CR9** | Clojure and Java forms on the core: `Compiler`'s `Expr` trees lowered to core forms (c2j's successor) | diffcheck (F2) per form; Clojure's suite per test; Java's essential records | L |
| **CR10** | Attachment (CRS19 (c)): a reader as a compiled crop program speaking encoded forms over a pipe, `(attach :CROP)` at the REPL (RF14a's descendant) | the attached reader's forms byte for byte the evaluated reader's over the crop's read corpora; its speed measured | M |
| **CR11** | OCaml (Lambda), Python (IR), Go, Wasm, Haskell (STG, laziness) onto the core, one at a time; each machine kept as its oracle | each crop's records per test | L each |
| **CR12** | The own back end for the flat dialect: machine code by the assembly crops' encoders and linker, loaded in process (wazero's method) | the flat dialect's records per test; research, no date | L |

The stages keep two invariants: **no crop's record changes** while it moves (a move is a refactoring judged by the records it
already has), and **every intermediate form prints back** (the core's text, the crop's forms) so a reviewer can read any stage's
output.

## 6. What to decide first

1. **CRS1 and CRS2** (the level and the shape). They are cheap to decide now and expensive later, because two pieces of work in
   progress would become the core's first parts or two more one-off representations: the MLIR crop's forms (ML1's SPEC, on
   `mac/mlir-1208`) and c2r (the kernel-demo's K1-K2).
2. **CRS22** (the inventory now): no build, parallel to the crops' remaining work, and the input of every other question.
3. **CRS15 with CRS14** (the first pair and how it is built): whether c2r is written as core passes from its first line.
4. **CRS19** (attachment): RF14a has built the compiled half; whether the next half is a forms protocol over a pipe decides
   what the Rust front's next step is.
5. **CRS23 and CRS24** (the order, the two new crops): they decide whether the flat hub is the first stage.

The rest can wait until CR1-CR3 have been tried.

## 7. Risks

- **A second system.** A core designed for fourteen crops at once may never run one. The stages answer this by moving one hub
  first and proving each move on records that exist.
- **Speed.** A general evaluator is slower than a tuned machine (pyi's frame machine, hsi's eval/apply loop). Staged
  definitions and inline caches recover some of it; the machines stay as references, and a crop whose speed class grows is
  visible in its records' time classes.
- **The libraries do not shrink.** The core changes how programs run, not what they run against: musl's forms, CPython's `Lib/`
  and its Go re-implementations, jrt and the JDK's forms, std's IR, the boot libraries' STG all stay. The 243,000 lines of machines
  are partly runtime libraries (most of pyi's 141,741).
- **Two evaluators per crop during the move** doubles that crop's gate cost until its machine leaves the hot path; the gate's
  budget (GDS2) must hold it, by moving the differential runs to the night's tier.
- **Coupling to MLIR.** If the kernel is MLIR-shaped and MLIR's forms change for MLIR's sake (a new syntax, a property encoding),
  the core changes with them. The kernel's SPEC must be Arbace's, with MLIR's forms an instance of it, not the reverse.
- **Undefined behaviour as policy** (CRS9 (b)) rules out a UB-exploiting optimiser in the core. That is a choice in favour of
  the judges, and it should be stated as one.

## 8. Not measured

- Exact head counts: the table's counts are from SPEC tables and greps (±15%); CR0 replaces them.
- Whether goi can run cf2g's, Scheme's or Python's emitted Go forms, and at what speed (CRS17 (b)'s one-day experiment).
- The sizes of the lowered representations per test (node programs, Lambda, STG, pyi's IR), which CRS20's encoding would act on.
- The speed of each machine against its reference toolchain on one benchmark set (the records hold time classes, not ratios).
- What share of j2g's whole-program analysis could be per-unit summaries (CRS21).
- Whether TamaGo allows an executable mapping in the box (CRS19 (d)): **to verify** before the box is unparked.

## 9. Sources

In the repository (main `24aeb29ac` unless named): CLAUDE.md; doc/{go,c,cpp,llvm,rust,scheme,ocaml,python,haskell,wasm,asm,
classes,jvm}/SPEC.md; doc/haskell/STG-SPEC.md; doc/C23-SURVEY.md (§6.4, CS10); doc/FUTAMURA-SURVEY.md (§3, F1-F11);
doc/STANDALONE-SURVEY.md; doc/go/{GOI-SPEC,SPEED-NOTES,EVAL-SPEED,BUILD,J2G-SPEC}.md; doc/ocaml/{OCAML-SURVEY,TYPER}.md;
doc/python/PYI-SPEC.md; doc/haskell/HASKELL-EVAL-SURVEY.md; doc/wasm/WAI.md; doc/llvm/LOWER.md; doc/rust/{EVAL,MIR,FRONTEND-SURVEY}.md;
doc/mlir/MLIR-SURVEY.md; doc/js/JS-SURVEY.md; doc/classes/CLASSFILE-CROP-SURVEY.md; doc/asm/RISCV64-SURVEY.md; `arbace/go.ae`,
`arbace/c.ae`, `arbace/c/repl.ae`, `test/c/repl/letters.ae`, `test/programs/mixed`, `arbace/o2j.ae`, `go/arbace/hs/cprog.ae`,
`go/arbace/clib/clib.ae`, `go/arbace/scm/eval.ae`, `overlay/go/runtime/`; `mac/kernel-demo-survey-1207:doc/KERNEL-DEMO-SURVEY.md`;
`mac/rf14a-compiled-front:RF14A-NOTES.md`; `mac/asm-rv-1207`; `mac/mlir-1208`'s log; `jb5-host-1208`'s `.tmp/gate-build.log`
and `.tmp/gate-exe/321c57ec093123cef791/amd64/` (2026-12-08).

Added 2026-12-14: github.com/arbace/go-whim at `80c49bf53cd6340487ac623f3d6d135b77ac1db6`, `doc/GRAPH.md`, `doc/GRAPH-MIGRATION.md`
and `doc/LISP-SANDBOX.md` (the tree `bin/go-whim fetch` fetches by its pin, `bin/lib/crops/gowhim.bash`).

On the web: the URLs in §3, read on 2026-12-08. Pages that did not load (each claim from them marked **to verify**): Sulong's
MANAGED.md (404), the Canonical ABI page (no text), webassembly.org's feature table, openjdk.org's JEP 444, JEP 401, Valhalla and
Loom pages (403), the PLDI 2011 paper's body, the Nanopass ICFP 2013 paper, Racket CS's pages (403), GHC's wiki (bot
protection), the STG paper and Leroy's memory-model paper (unreadable PDFs), the MPS help page (404).

## Decided (the user, 2026-12-08)

- **CRS1 (c) and CRS2 (b):** the core is multi-level, and its kernel takes MLIR's generic shape (operations with regions) written as
  Clojure data. The kernel borrows that shape; it is probably not identical to MLIR (the user: "i'd count mlir as crop as we do not
  know now if the core will be identical to it, probably not"). So MLIR's forms stay faithful to MLIR as `doc/mlir/SPEC.md` defines
  them, and the core's design (and the kernel-demo's c2r) borrows the shape without bending MLIR's forms toward the core.
- **The crops:** MLIR, JavaScript and JVM class files all count as crops, even though MLIR's concepts serve the core as a first
  approximation. MLIR keeps its REAP row and its crops-score entry.
- CRS3-CRS24 stay open, recommendations only (but CRS22, below). The refocus on the core comes after the crops and the kernel-demo, at the "great
  milestone" (the user's sequence, §1).

## Decided (the user, 2026-12-15)

- **CRS22 (a):** the semantic inventory now, as data, beside GG5's clean run ("its first step is light, we could start it beside the
  clean run"). It is CR0 of doc/core/PLAN.md, the plan made from this survey the same day. The other questions stay open; the plan
  brings them to the user in four batches, each before the stage that needs it.
- **D1, after CR0's report (doc/core/INVENTORY.md; the user: "The inventory is absolutely marvellous. Ask the decidables,
  please"), every recommendation taken:**
  - **CRS3 (b):** two memory worlds with explicit boundary operations, managed objects on Go's heap and flat memory as address
    spaces with layout; lifetime an attribute of allocation.
  - **CRS8 (b):** representation types checked by the core; source types carried as attributes, for printers and transpilation;
    each crop's own checker stays the judge of its type system.
  - **CRS9 (b):** every core operation has one defined result or traps; overflow behaviour part of the operation; the UB-licensing
    flags checked by the evaluator's checked mode and ignored by the compiler.
  - **CRS13 (b):** core operations carry locations and go-whim's stable ids, a pass recording the ids it supersedes back to the
    crop's form; the crop forms stay the source of truth, and only transpiled or rewritten code prints from the core.
  - **The kernel's two families** ("Values immutable, places explicit", 2026-12-13): value operations pure, place operations
    effects with a declared ordering under the crop's memory model; places erased by optimisations where proved safe.
  - **The vocabulary** (INVENTORY.md §3-§5): the 32 proposals adopted, `mach/intrinsic` and `mach/target-op` merged, `place/ref`
    widened to the flat world; the axes' missing values added; the transcendentals a candidate of their own,
    `num/transcendental`, their result defined by a named libm.
- **D2, before CR2 (the user, 2026-12-15, in two dialogs), every recommendation taken:**
  - **CRS23 (a):** the flat hub first (C, then LLVM IR, C++ and Rust on its node program), then Scheme, then Clojure and Java, then
    OCaml, Python, Go, Wasm and Haskell, the assembly crops last.
  - **CRS17 (c):** one evaluator built from staged definitions, each core operation defined once and generating the evaluator's
    node and the compiler's template; checked per test against each crop's machine, which stays its crop's oracle and, once the
    core passes its records, leaves the hot path as the reference.
  - **CRS18 (a) now, (c) as the horizon:** one emitter, core → Go forms, gc below it, replacing the crops' emitters progressively;
    the own native back end one more template set over the same operations.
  - **CRS14 (c) now, (b) as the aim, with CRS15:** pairwise translators written as core passes, sharing the core's goto
    structuring, integer semantics, layout and naming; the first pairs C → Rust (c2r, the kernel-demo's K2), then C → Go as the
    core's own test, then Java → Go made idiomatic; idiom measured per corpus (Rust's share of `unsafe` and raw pointers, Go's
    `gofmt` and `vet`).
  - **K2's timing** (doc/core/PLAN.md §5): the structured flat dialect is raised right after CR2 (CR4a), and c2r is written over
    it as core passes from its first line, beside CR3; nothing of c2r is written over C forms to be ported later.

## Decided (the user, 2026-12-17)

- **D3, before CR6 and CR10, every recommendation taken:**
  - **CRS20 (b):** an own binary encoding after MLIR's bytecode (a string and symbol table, varints, back-references for shared
    subtrees, per-unit sections decoded lazily, a version per dialect); the text stays canonical, text ↔ binary byte for byte.
  - **CRS21 (b) now, then (c):** a content key per unit at every stage, whole-program analyses replaced by per-unit summaries;
    structural sharing in memory (interned, hash-consed) after. Stable ids the identity, hashes the keys only (go-whim).
  - **CRS19 (c):** readers and printers as separately compiled crop programs speaking encoded forms over a pipe; (a) kept for
    development, (b) for the core and its evaluator, (d) research after the own back end. It is CR10.
- **D4, before CR7-CR9, every recommendation of its decision brief taken** (written from this survey, doc/core/INVENTORY.md and
  what CR1-CR6 built; kept in the queue as reports/d4/d4-brief-1217.md). Where the brief corrected this survey, a dated note under
  the question says so:
  - **CRS7 (b):** delimited control the core's one control primitive, plus a `:control` mark on the operations' definitions
    (terminator, may unwind, may suspend, may capture) and one-shot or multi-shot an attribute of `dc/capture`; one-shot compiled
    on Go's public `iter.Pull` (as go/arbace/js/rt/coro.ae), no runtime patch.
  - **CRS12 (a), split:** `lazy/thunk` and `lazy/force` defined now (a thunk a write-once place) for CR7 and CR9; blackholing and
    STG's update frames at CR11.
  - **CRS11 (a):** Go's memory model, plus boundary operations declaring the locks they hold and release (oicapi's rule made
    general), and a place shared by two crops under Go's model, any difference a recorded class.
  - **CRS4 (b):** interface types at boundaries, values CR6's encoding carries, so CR8's boundary and CR10's pipe share one
    vocabulary.
  - **CRS5 (b):** adapters generated per signature, keyed by the declaration's unit.
  - **CRS10 (b):** each side's encoding explicit; the boundary's string type WTF-8 with a separate bytes type; a defined trap when
    a crop that requires scalar values receives a lone surrogate.
  - **CRS6 (a):** handles in a boundary table, of two kinds, `own` (freed explicitly) and `borrow` (released when the call
    returns); pinned byte arrays the zero-copy case.

## Futamura's lessons for the core (the user's request, 2026-12-12)

The user asked whether the take-aways of Futamura's projections help the core's design, then asked for the answer to be
recorded here. It is input to CRS17 and CRS18, not a decision: CRS3-CRS24 stay open, and the core's work comes after the great
milestone (the user's sequence, §1). The evidence is doc/FUTAMURA-SURVEY.md's (October 2026, F1-F11 decided 2026-10-17; the
sections "F3 and F4 measured together", "F5 as built", "F6 as built", "F7 as built"). Nothing new was measured for this section;
a point that is expected rather than measured says so.

### What Arbace already measured

- **Most of the speed needed no partial evaluator.** It came from template-level changes to c2j's output and from
  speculation, each checked by `bin/diffcheck` (F2):
  - F3 and F4 together (arithmetic fast paths with Clojure's exact semantics, no initialization guards for the classes
    initialized at start): `fib` 6.95 → 1.63 ms (4.26x), `loop-long` 13.31 → 3.90 ms (3.41x), the benchmarks' geometric
    mean 1.68x;
  - F5 (guarded direct linking of vars, a redefinition still seen by every caller): `fib` 1.48x;
  - F6 (primitive fns' unboxed entries, speculative workers): `fib-prim` 1.51 → 0.36 ms (4.19x), `fib` 1.85x.
- **Staged definitions worked where both halves compute the same thing in the same shape (F7, `defnode`).** Five node kinds,
  each written once, generated both the evaluator's node and c2j's template:
  - the emitted code stayed byte for byte the hand-written pair's;
  - the evaluator inherited the compiler's fast paths (evaluated `fib` 1.81x, the evaluated geometric mean 14%, nothing slower);
  - the shared text exposed a divergence between the halves no check had caught (the constants' identity, F7.4).
- **Its limits were clear.** The machinery cost about 610 lines up front, against 8-16 lines a kind instead of the pair's
  30-110 (it pays back after some 10 more kinds). Locals, the binding-time boundary itself, did not stage; storage and control
  (`let`, `loop`, `fn`, `try`, frames) and speculation stayed per-half behind escapes, checked by F2 alone. Staging the Java
  forms' pair (F8) has the second projection's shape (j2g would translate the interpreter's template) and stays a design study.
  A self-applicable specializer (F1 (b)) is research with no production precedent for such a language.

### Why the core gains more

1. **The fixed cost is spread over every crop.** Today each crop keeps a hand-written pair of machines, an evaluator and an
   emitter (goi and j2g, ci and cf2g, si, oi, pyi, hsi and the others: CRS17's 243,000 lines). In the core each operation is
   defined once and generates the evaluator's node and the Go-forms template (CRS18 (a)) together, so the two cannot drift, and
   F7's machinery is paid once for every crop instead of once for Clojure's compiler.
2. **The own native back end becomes one more template set** (CRS18 (c); the user's long-term goal after the milestone, 12-11):
   a third half generated from the same definitions, not a third implementation of every operation.
3. **The core's chosen shape removes F7's worst obstacle** (expected, not measured). F7's locals did not stage because where a
   local lives (frame slots, closed-over arrays, Java locals and fields) was each half's own decision. In the MLIR-shaped kernel
   (CRS1 (c), CRS2 (b)) a value is an operation's SSA result, control lives in regions, and memory is explicit operations
   (allocation, load, store), so a place is an ordinary operation with one definition. Frames and calling conventions remain a
   back end's own, as they are in MLIR's lowerings.
4. **Binding times become a rule of each operation, not an afterthought.** What is known when a node is made (types, a var's
   linkage, a constant) and what only at run time should be explicit in each kernel operation's definition: F5 and F6 show that is
   where the speed lies, and guards as explicit operations keep the REPL's redefinition semantics the same in both halves (F5's
   rule, which Clojure's unguarded direct linking gives up).
5. **One definition also finds bugs.** F7.4's divergence came to light only because the two halves became one text; with every
   crop's semantics on one definition, a divergence between eval and AOT is found when the definition is written, not by a test
   that happens to reach it.

### What carries over unchanged

- **Each crop's machine stays its oracle** (CRS17 (c)), judged case by case as `bin/diffcheck` judges the evaluator against c2j
  today, until the core passes the crop's records; the per-half escapes (speculation, frames) are checked that way and no other.
- **Generated halves are checked current**, as `bin/generated-check` (F7.3) checks `CompilerNodes.ae` in the essential gate.
- **A new design needs no byte-identical constraint.** F7's awkwardest part, reproducing the hand-written order of constants and
  temporaries, came from retrofitting existing code; a core defined fresh is judged by its records and the crops' oracles instead.
- **The specializer stays research**, and the Java forms' pair (j2g and the interpreter) stays two implementations with F2's check
  until the managed dialect absorbs Java (CR9).

## The memory worlds: managed, flat and a third (input to CRS3, the user's request, 2026-12-12)

The user asked what separates a managed crop from a flat one and whether there is a third option, then asked for the answer to be
recorded here as input to CRS3. Nothing is decided: CRS3 stays open with (b) recommended. Nothing new was measured; the crops'
facts are §2.3's and the records named below, and a point that is expected rather than measured says so.

### The dividing question

One question separates the worlds: **can a program see an address, and make a pointer out of an integer?**

- **The managed world: no.** A value is an object a garbage collector owns. A reference is opaque: it can be compared and
  followed, never computed or forged. Memory is reclaimed when nothing reaches the object, and the runtime chooses the layout.
  In Arbace these objects are Go values on Go's heap, collected by Go's collector. Crops: Clojure, Java, Go, Python, Scheme,
  OCaml, Haskell, and WebAssembly's GC types.
- **The flat world: yes.** Memory is an array of bytes, a pointer is an integer, and an object is the bytes at an address with a
  layout the program controls (struct layout, alignment, the ABI). Programs cast integers to pointers, do arithmetic on them and
  free memory by hand. In Arbace: `crt`'s `Mem` (slabs, an 8 MiB stack, musl's `malloc`), emu's pages with their permissions for
  the assembly crops, wai's linear memory. Crops: C, C++, LLVM IR, Rust, WebAssembly's linear memory, the assembly crops. Their
  records depend on addresses and layouts being gcc's and clang's (CS9, CS120), which is why the flat world cannot simply live on
  Go's heap.

The split is per value, not strictly per crop: WebAssembly has both kinds of memory, Go reaches flat memory through `unsafe`, and
Rust is flat memory with ownership checked by its front and erased before IR (§2.3).

### The third options

**One world instead of two.** These are CRS3's (a) and (c):

- **Managed only** (CRS3 (a)): flat memory as managed byte arrays, a pointer a (block, offset) pair, as in GraalVM Sulong's
  managed mode and CompCert's memory model. It fails on integer-to-pointer casts and on assembly.
- **Flat only** (CRS3 (c)): managed objects allocated in flat memory under Arbace's own collector. This is how every native
  runtime works, Go's own included; it belongs to the own back end's horizon (CRS18 (c)).

**Lifetime as a second axis.** Who decides when memory dies is independent of whether addresses are visible:

| lifetime decided by | addresses hidden | addresses visible |
|---|---|---|
| a tracing collector | Java, Clojure, Go's values, OCaml, Haskell | C with the Boehm-Demers-Weiser collector; Go's own runtime over its heap |
| reference counts | CPython, Swift, Lean 4, Koka | C++'s `shared_ptr`, Objective-C's ARC |
| scopes or regions | MLKit (region inference for Standard ML) | arenas; Cyclone's regions |
| the type system | none found: uniqueness and linear types (Clean, Linear Haskell) restrict use, memory stays collected | Rust's ownership |
| the program | none | C, C++'s `new` and `delete`, LLVM IR, assembly |

**Capabilities, the one middle point on the address axis.** Addresses are visible and arithmetic is allowed, but a pointer
cannot be forged from an integer: CHERI's hardware capabilities, and in software C's provenance model (ISO/IEC TS 6010), where a
pointer is an address with the provenance of the allocation it came from.

### Where MLIR stands

MLIR has no memory model of its own: each dialect brings its own, and the standard dialects cover the flat world and not the
managed one (§3.1). Checked at the pinned llvm-project 23.1.5 (the MLIR crop's tree, `mlir/include/mlir/Dialect/...`):

| dialect | the address | lifetime decided by | on the axes |
|---|---|---|---|
| `tensor` | none: a tensor is a value without identity | the compiler: bufferization gives it memory later and bufferizes an operand in place when its analysis finds no conflict (`Bufferization/Transforms/Passes.td`) | a fourth kind, more hidden than a managed object: no identity at all |
| `memref` | behind a descriptor (allocated and aligned pointers, offset, sizes, strides), exposed on request (`memref.extract_aligned_pointer_as_index`, `MemRefOps.td`) | the program (`alloc`, `dealloc`), a scope (`alloca`, `memref.alloca_scope`), or a pass (`ownership-based-buffer-deallocation`, the `dealloc`s inserted by an ownership analysis) | the capability point in shape, a pointer that carries its bounds, but unenforced: an out-of-bounds subview at run time is undefined (`MemRefOps.td`), unless the opt-in `generate-runtime-verification` pass inserts the checks (`Transforms/Passes.td`, `MemRef/Transforms/RuntimeOpVerification.cpp`) |
| `llvm` | visible: `ptrtoint`, `inttoptr`, `getelementptr` | the program | flat, as LLVM IR is |
| managed objects | none upstream | none | no dialect for objects, collection, closures or dynamic types; the `llvm` dialect's function carries only LLVM IR's collector name (`llvm.func`'s `garbageCollector`, `LLVMOps.td`), the hook for LLVM's own GC support below it. Mojo, built on MLIR, chose ownership over a collector (**to verify**) |

So MLIR spells lifetime as operations and passes (manual, scoped, inferred by an ownership analysis, decided by the compiler for
tensors), not as a world: the shape of this section's suggestion below.

**Arbace's MLIR crop** (doc/mlir/MLIRI.md §2): mliri keeps every memref and every tensor as a strided view over a `*Buffer` on
Go's heap, so the crop lives in the managed world. `!llvm.ptr` and `llvm.getelementptr` move within a buffer by its elements; a
pointer made from an integer finds its buffer because the buffers are registered by address, the addresses mliri's own
deterministic ones (`base@`, 64-byte steps), not the host's. That is CRS3 (a), one managed world with pointers as (buffer, offset)
pairs, in miniature, and its bounds are enforced: a load or store out of its memref stops the run with status 1 where MLIR leaves
it undefined. It serves MLIR because MLIR's tests never depend on gcc's or clang's addresses; C's records do, which is why the same
route cannot serve the C, C++, Rust and LLVM crops.

### Ownership is not garbage collection at compile time (the user's question, 2026-12-12)

Whether ownership can stand in for a collector, decided at compile time: not in general. Whether an object will be used again is
undecidable (Rice's theorem), so any static scheme is conservative in one of three ways:

- **It rejects programs.** Rust's ownership refuses shared mutable graphs, cycles and many back-pointers; such programs move to
  `Rc`, `Arc` or arenas, that is, back to run time.
- **It keeps memory too long.** Tofte and Talpin's region inference (MLKit) accepts every Standard ML program but can hold an
  object until its region dies; MLKit later combined regions with a garbage collector for that reason (Hallenberg, Elsman and
  Tofte, PLDI 2002).
- **It counts at run time.** Swift's ARC, Rust's `Rc` and `Arc`, and the compiler-inserted counting of Koka and Lean 4 (Perceus):
  the counting operations are placed and optimised at compile time, the counts are run-time facts, and cycles are not reclaimed.

Shared ownership (caches, observers, graphs, closures captured in many places) has no single static owner. And the two are not
semantically equal, because the moment of freeing is observable: ownership frees at a fixed point (a scope's end, or, in Mojo's
"as soon as possible" style, the last use; to verify against Mojo's documentation) and its destructors run deterministically, which
RAII relies on, while a tracing collector frees at a later moment or never and its finalizers have no fixed time. pyi's
`:finalization` class is that difference measured.

Where they meet is the compilers that prove what they can and collect the rest: Go's escape analysis (a value that provably does
not escape lives on the stack, freed at a point known at compile time; the rest goes to the collector), Perceus' in-place reuse
of a value proven unshared, and Proust's "As Static As Possible" memory management (University of Cambridge, 2017), static
analysis with limited run-time work for the rest. For the core this reads as: **ownership is a fact a front end proves, not a
replacement for the collector.** In the flat world (Rust) it stays the front end's check, erased before the IR, since nothing
there is collected. In the managed world, facts like "does not escape" and "uniquely owned" may let the core skip the
collector's work where they are proven (a stack-allocated value, a persistent collection updated in place when nothing else holds
it; expected, not measured), with Go's collector the default for everything not proven. It supports the next section's second
point.

### What it suggests for CRS3

- **Two worlds stay right** (CRS3 (b)). The crops' records answer the address question yes or no, and capabilities do not change
  that: a third world would serve no crop's records.
- **Lifetime as an attribute of the managed world's allocation operations, not a world.** The concrete case: CPython frees an
  object by reference count at a precise moment, and pyi, whose objects Go's collector owns, cannot match it.
  `test/python/divergences.edn` records it: `:finalization` (`__del__`, weak references and ResourceWarning at reference
  counting's moment, n/a by the user's ruling of 2026-11-23) and `:coroutines` (n/a, 2026-11-26). Reference counting with
  uniqueness (Koka's Perceus, Lean 4's counting with in-place reuse) as a per-allocation discipline inside the managed world would
  serve those (expected, not measured), and would let a persistent collection be updated in place when nothing else shares it, a
  gain for Clojure's data too (expected, not measured). The collector stays the default; counting would be opt-in per crop.
- **Capabilities as a checking mode of the flat world, not a world.** Provenance carried beside each pointer would let the flat
  machines report a use outside its allocation as undefined behaviour instead of reading the neighbour's bytes; the addresses
  the records hold stay gcc's and clang's.
- **Ownership stays a front's check and a printer's attribute** (CRS3's own words), as it is today for Rust.
- **The managed world's dialect is Arbace's own to define.** The kernel borrows MLIR's shape (CRS1 (c), CRS2 (b)), and with it
  can take the flat world's dialects, tensors as values without identity, and memref's descriptor as the model of CRS3 (b)'s
  managed view of a flat region; objects, collection, closures and dynamic types have no MLIR counterpart.
- **The boundary keeps CRS6's rule.** Handles across the worlds (CRS6 (a)) already have pyi's precedent: the C API's reference
  counts are C's alone, with a proxy per live object (`test/python/divergences.edn`, 244-3 (a), the user 2026-11-09).

## Values immutable, places explicit (input to CRS2, CRS3 and CRS6, the user's question, 2026-12-13)

The user, reading CRS6: Clojure's immutable values with atoms as the only mutable places, and SSA, where every variable is
assigned once, suggest immutable data as the core's baseline, with mutability a controlled exception and an optimisation. This
section records the answer as input. Nothing is decided and nothing was measured for it; what is expected rather than measured
says so.

### The principle

Not "everything immutable", which the crops' semantics would contradict (C, Java, Python and Go mutate), but **values immutable,
places explicit**:

1. **Values.** SSA values and persistent aggregates (records, vectors, maps, tensors as values): never mutated. A pass reasons
   about them without alias analysis, and they hash, print and compare as data.
2. **Places.** Mutable state is a distinct kind of thing in the core: a cell (Clojure's atom, ref, volatile; a Java field slot; an
   array; a flat memory region), read and written only by effect operations (load, store, swap, compare-and-set), each declaring
   its effect and its ordering under the crop's memory model (the JMM, Go's, C11's). A crop's mutable variable, field or attribute
   lowers to a cell; mutation never hides in what a name means.
3. **Optimisations erase places where it is proved safe**, the "controlled exception" made cheap:
   - scalar replacement: a cell that no one else can see becomes SSA values (LLVM's `mem2reg` and SROA turn a C local into SSA);
   - escape analysis: a cell that does not escape lives on the stack (Go's compiler does this for its values);
   - uniqueness with in-place reuse: an "update" of a persistent value that nothing else holds is done in place (Koka's Perceus,
     Reinking, Xie, de Moura and Leijen, PLDI 2021, "functional but in-place"; Lean 4's counting with reuse, Ullrich and de Moura,
     "Counting Immutable Beans", IFL 2019; Clojure's transients as the programmer's version of the same contract).

### Precedents

- **SSA** already makes every variable immutable; the principle extends the same discipline to memory.
- **Clojure** is the model at the language level: values by default, every mutable place a reference type with its own semantics
  (atom: compare-and-set; ref: transactions; agent: asynchronous; volatile: unsynchronised), never an implicit assignment.
- **MLIR** built the split as dialects: `tensor` has value semantics (an insert yields a new tensor), `memref` is a place (a
  buffer with loads and stores), and **bufferization** (One-Shot Bufferize) turns tensor programs into in-place buffer updates
  where its analysis proves the old value unobserved. That is "immutability as the baseline, mutation as an optimisation",
  engineered in the IR this core borrows its shape from (CRS1 (c), CRS2 (b)).
- **Threaded state as a value**: Haskell's `State# RealWorld` token and the ST monad (Launchbury and Peyton Jones, "Lazy
  functional state threads", PLDI 1994), and the memory edges of the sea of nodes (Click, 1995): state is a value used exactly
  once, so it is updated in place physically while every operation stays a function of its inputs.

### The flat world fits, formally

CRS3 (b)'s flat world keeps its addresses and layouts (the records need gcc's and clang's), but its memory can be one more value:
a memory state threaded through the program, each store yielding a new version, used linearly, so updated in place. C's semantics
stay exact; the core's reasoning about them stays value-based, and the passes that reorder or remove memory operations read their
legality off the threading instead of a separate alias analysis (expected, not measured).

### What stays explicit

- **Identity and sharing**: Java's `==` on objects, a structure shared by two threads, Go's channels. These are cells with a
  memory model; the core does not pretend them away.
- **Where the proof fails, the place stays.** Precise aliasing is the hard part of proving uniqueness; a cell the analysis cannot
  clear is kept, and the program is still correct, only slower.

### The cost, against the post-milestone challenge

The user's challenge (2026-12-13) is expressivity for every crop within bounded time and space. Under this principle the
mutation-heavy crops (C's loops, Java's fields, Python's attributes) recover their speed only through the optimisations above, so
the measure is per crop: a crop lowered through a value-baseline core and then bufferized, scalar-replaced and reused in place
must reach its present evaluator's speed (for C, ci's node program; for Python, pyi). Until measured, this is the principle's open
risk.

### What it suggests

- **CRS2 (the kernel's shape):** every kernel op declares its effects (MLIR's memory-effect interfaces), and the kernel has two
  families: value ops (pure) and place ops (effects with an ordering). The printers keep what the crop wrote: a lowering records
  which cells came from the source's variables, so a value-baseline core still prints back a C loop as a loop over `i`.
- **CRS3 (the memory worlds):** places are what the two worlds contain: managed cells on Go's heap, flat regions as threaded
  memory state. The worlds' split is about addresses; this one is about values and places, and the two are orthogonal.
- **CRS6 (the boundary):** a handle is a cell in the boundary's table; crossing the boundary with a value copies nothing it need
  not, since an immutable value can be shared by both sides.
- **CRS21 and the definition-hash survey:** immutable units hash cleanly and cache by content; a place's identity, not its
  contents, is what a unit refers to.
- **The purpose (the user, 2026-12-13; the fresh repository's README, drafted for GG4):** values that hash, print and compare are
  what make the representation precise and reproducible; explicit places make every mutation visible to a tool, human or agent.

## The program as a graph: what go-whim measured (input to CRS2, CRS13, CRS16, CRS20 and CRS21, the user's request, 2026-12-14)

The user, 2026-12-13: go-whim's live, editable representation of a program was built so that its editor and its build could work on
the program itself instead of passing text through pipelines of line edits; does it hold anything for Arbace, even as an idea? It
does: it is a small core, built and measured. This section records it as input. Nothing is decided. The figures are go-whim's own
(github.com/arbace/go-whim at `80c49bf53cd6`, `doc/GRAPH.md`, `doc/GRAPH-MIGRATION.md` and `doc/LISP-SANDBOX.md`, read in the
copy `bin/go-whim fetch` pins); nothing was rerun here. "Expected" marks what is ours and not measured.

### What it is

go-whim turns vim's C, as one file, into whim, a smaller editor, in 104 phases. Each phase used to edit the text, and the text was parsed
again after it. Now the program is imported once, every phase edits one graph, and C is printed at the end.

- **Nodes have stable ids.** Every declaration, statement, expression, type and member is a node. Its id survives every edit around
  it and is never given twice; a node that replaces others says which ids it supersedes.
- **Edges have kinds.** *Contains* is the syntax, in order, and the one spanning tree a printer walks. *Refers* goes from each use
  to its definition, members resolved by their type. *Typed* goes from an expression to its type, which is a node too. *Derived*
  edges are what analyses find (calls, reads, writes), each kind named for the analysis that keeps it.
- **Edits are checked where they are made.** An edit that breaks an invariant is refused and the broken edge is named. Deleting a
  definition leaves dangling references, and rules close over them: a use of a deleted constant becomes its value, a call of a
  deleted function goes, an emptied statement goes.
- **Dead code is garbage collection** over the refers edges, from the program's roots.
- **Text is a view.** A view is a root, the edge kinds that count as children, and where to stop: a whole file in C, every use of
  one option, a function with its callers. It prints as Lisp with the ids, so an edit made in a view is an edit of the graph.

### What was measured

On a program of 2.1 to 4.8 MB of C (239,000 to 545,000 nodes):

| | on text | on the graph |
| --- | ---: | ---: |
| the whole build, 104 phases in order | 451 s | 128 s (34 s in parallel) |
| reading the program, median | 779 ms (parse and type check) | 40 ms (the stored Lisp, about 19 times faster) |
| removing dead code, all phases (the import apart) | 134 s | 15 s |
| the import, once | | 2.2 times the parse and check |
| every use resolved to its definition (one version) | by name, 3,876 member uses ambiguous | all of them, by type |
| the caller and use index after one edit | | 4.5 ms, against 25 to 43 ms made afresh |

Identity and storage, over the 103 stored versions of the program (701 MB of Lisp):

| | |
| --- | ---: |
| distinct nodes by content hash, of 26.1 million | 3.5% |
| a store of nodes by content hash | 21.9% of the bytes |
| a store of top-level units by their own bytes, with stable ids (what was built) | **10.3%** |
| one struct member deleted: forms changed by content hash | 1,149 |
| the same, with a type hashed by its name | 72 |
| hashing a version | 85 to 210 ms |

### What it settles, and what it leaves open

1. **Names for identity, hashes for keys.** The content hash is Unison's: cycles hashed as one unit, equal nodes one hash. It was
   built and tested, and then *not* made the identity. Through the types, one struct member re-identifies a fifth of the program,
   while an id stays. The hash is computed at the end of a step, as the key of a cache. The smallest store came from the ids too: a
   form that names a struct by its id does not change its bytes when the struct changes.
2. **Two keys, for two questions.** A fact that depends on a type's layout must be keyed by the content hash. A fact that does not
   may be keyed with types by name, and survives most edits. Choosing wrongly is either slow or unsound, so each analysis has to
   say which it is.
3. **The gain needs the whole chain.** go-whim's pilot put a tree beside the text and lost: a phase took 3.9 s against 2.4 to
   3.2 s, because converting cost more than editing saved. The gain came only when every phase stood on the graph.
4. **It is one program in one language.** A closed world, one file, C's nominal types, no macros that run, nothing redefined while it
   runs. How a graph behaves over jdk26u's modules, over eighteen crops, or under a REPL that redefines, it does not say. Nor is its
   3.5 times a forecast for Arbace: go-whim saved parsing, and j2g's hours go to whole-program analysis (§1.6).

### How it meets the core

The kernel chosen in CRS1 (c) and CRS2 (b), operations with regions, already is such a graph's spanning tree. SSA values are its
refers edges inside a function. What go-whim adds is the rest: the same discipline for names, types and derived facts across the whole
program, stable ids, edits that cannot leave the graph inconsistent, and text demoted to a view.

- **CRS2 (the kernel's shape).** Regions give *contains* and SSA gives *refers* within a function. Between functions MLIR refers to
  symbols by name; in memory those should be resolved edges, with the name left to the text.
- **CRS13 (provenance).** The id rule with its record of superseded ids is provenance that passes keep by construction: an operation
  a pass makes names those it replaces, back to the crop's form.
- **CRS16 (printing).** A crop's printed text is one view among many. An editor, a reviewer or an agent can ask for another: the
  callers of a function, every use of a field, what a change touched.
- **CRS20 (the encoding).** One point for its sizes: go-whim's Lisp with ids is three times the C's bytes, and the same as EDN with
  tagged ids half as long again and 1.8 times slower to read. The ids belong in the encoding, because they are what makes unchanged
  units identical.
- **CRS21 (caching per unit).** This is its design, measured: the unit is a top-level form; a content key and a by-name key; derived
  facts kept up to date under edits within a process, and cached by digest between processes. j2g's reached methods and its edge's
  answers would be derived facts of this kind (expected).
- **The REPL in the sandbox.** `LISP-SANDBOX.md` sketches the far end: the graph in a content-addressed store instead of a file
  system, and the editor written in the language it edits.

### What Arbace has to add

- **Late binding.** A Clojure var is a place ("Values immutable, places explicit", above): a use refers to the var, not to its
  current value, and compiled code that assumes the value needs a derived edge saying so.
- **Macros.** An expansion depends on the macro's definition and on what it read while it ran. Without that edge, a key by content is
  wrong.
- **Several crops in one graph.** A call from Python into C crosses a boundary (CRS4 to CRS6), and its edge should say which.
- **Scale.** j2g translates 47,665 classes. Memory per node and the import's cost have to be measured at that size first.

### What it suggests, for after the milestone

A first measurement before any design, on material that exists: Arbace's own namespaces, or one jdk26u module's Java forms, imported
as a graph. It would give the import's time, the memory per node, the read's time, and how many units one typical commit changes under
each of the two keys. `bin/gate-unit-keys` already measures the last at the level of a namespace. The survey on definition hashes as
build keys, which the user set for after the milestone (2026-12-13), starts from this section, and the two bounds of the user's
challenge (every crop expressible, time and space bounded) are what it should be judged by.
