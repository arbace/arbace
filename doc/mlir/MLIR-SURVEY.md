# MLIR as a crop: survey and plan

Status: survey and plan, 2026-12-01, at the user's request: MLIR (LLVM's Multi-Level Intermediate Representation) a crop of
its own, read, eval, AOT and print, independent from day one. This is a design document only. No code under `arbace/`, `go/`,
`bin/`, `tools/` or `test/` changed. The only files written are this one, a journal entry and one AGENDA line. Nothing here is
adopted: the decisions are the user's, as proposals MLS1-MLS22 (§15). The milestones are ML1-ML11 (§14), with three optional
ones.

**The user's decisions (2026-12-01): MLIR is parked**, with no start date. MLS1 (a): its own crop `:mlir`. MLS2 (a): it enters
`cells.edn` and `crops.edn` only at ML11, built and scored apart before then. MLS18 (b): no oracle build now; the host's
FileCheck and llvm-tblgen serve as oracles by hand. MLS3-MLS17 and MLS19-MLS22 stay open (the recommendations below) until
MLIR is unparked; the survey may need refreshing by then (the pinned tarball, the corpus's numbers).

Base: branch `mlir-survey-1201` from `mac/next` `7ee3e80f4`. The work was reading and light counting:

- this repo's doc/CROPS-SCORE.md, `test/crops/{crops,independence,scores}.edn`, doc/llvm/LLVM-CROP-SURVEY.md and SPEC.md,
  doc/wasm/WASM-SURVEY.md, doc/asm/AMD64-SURVEY.md's TableGen sections, `arbace/tablegen.ae` (`arbace/asm/tablegen.ae` until
  MLS6 (a)), `arbace/llvm/check.ae`,
  `arbace/asm/amd64/check.ae`, `test/gate/crops/wasm.edn` and CLAUDE.md's crop sections;
- `mlir/` of the pinned `llvm-project-23.1.5.src.tar.xz` (`test/cpp/corpora.edn`'s `:llvmorg-23.1.5`, SHA-256 `fb50b1ea...`),
  extracted into the worktree's `.tmp/mlir/` (77 MB), with `llvm/lib/FileCheck`, `llvm/test/FileCheck` and two docs;
- the host's `llvm-tblgen` 23.1.6 (`--dump-json`) over MLIR's `.td` files, seconds each, under 60 MB;
- two anonymous read-only Sourcegraph searches (memory: sourcegraph-public-search): the file lists of XLA's
  `mlir_interpreter` and xDSL's `interpreters/`.

No Arbace executable was built or run. No lock was taken, nothing was installed, nothing was cloned or downloaded. Counts are
by `grep` and a small Python classifier (Appendix A). A count from a heuristic is marked **approximate**. A fact read from
memory and not from the tarball is marked **to verify**.

Words used throughout:

- **MLIR forms**: an MLIR module as Arbace forms (§4.2): the generic IR (operations, regions, blocks, values, types,
  attributes, locations, properties), whichever syntax or format it was read from.
- **repr/mlir**: the bridge between MLIR's text and bytecode and the forms (`bin/repr-mlir read|print|roundtrip|check`), as
  repr/llvm and repr/wasm are.
- **ODS**: Operation Definition Specification, MLIR's TableGen classes (`mlir/include/mlir/IR/OpBase.td` and the rest) and
  each dialect's `.td` files. **The records**: what TableGen makes of them.
- **The format engine**: Arbace's interpreter of ODS's declarative `assemblyFormat` (both directions). mlir-tblgen instead
  generates C++ parsers and printers from it (`mlir/tools/mlir-tblgen/OpFormatGen.cpp`).
- **mliri**: the evaluator of MLIR modules (the name is MLS19's). Others in this family are goi, ci, llvmi and wai.
- **m2g**: AOT, MLIR to Go forms (MLS13).
- **arbace.filecheck**: Arbace's port of LLVM's FileCheck (MLS8).
- **Own verdict**: a test's verdict that no toolchain made (the user's ruling of 2026-11-07). Here that means a test's
  `CHECK` lines, its `expected-error` directives, a `.mlirbc` file's own bytes, or a program's printed output against its
  `CHECK` lines.
- **Core tier**: the dialects MLS3 puts first: builtin, func, arith, math, cf, scf, memref, tensor, vector, affine, linalg,
  index, complex, ub, bufferization and llvm.

Contents: Summary · 1 What parity means · 2 MLIR, precisely · 3 The host, the sources and prior art · 4 Read · 5 Print ·
6 The judges: FileCheck, lit and the diagnostics · 7 eval: mliri · 8 AOT: m2g · 9 The llvm dialect and translation · 10 The
corpora · 11 Independence and the oracle tier · 12 Layout, keys, row, gate and budget · 13 The standing goal and when MLIR
enters the scores · 14 Plan (ML1-ML11) · 15 Proposals (MLS1-MLS22) · 16 What to decide first · 17 Risks · 18 Sources ·
Appendix A.

## Summary

- **MLIR is an intermediate crop with a large, self-judging test suite.** `mlir/test` holds **2,937 `.mlir` files**, **6,430
  RUN lines** and **167,633 `CHECK` lines**. With `-split-input-file` the files hold about **21,100 sections**: 19,546 in the
  split files plus 1,573 unsplit files. Most tests are judged by FileCheck against a tool's output, and the
  `-verify-diagnostics` tests by `expected-error` lines written in the test (8,798 such lines). So **every cell can be judged
  by own verdicts with no mlir-opt at check time**, provided Arbace has its own FileCheck (§6).
- **Most of the suite tests MLIR's passes, not its IR.** By the classifier (approximate): 1,261 files are pass tests, 367 are
  pass tests with diagnostics, 509 translation tests, 243 execution tests, 188 pure parse-and-print tests, 176
  verifier-diagnostic tests and 193 others. In the REAP sense the pass tests are compiler tests. Their inputs feed read and
  print, but their `CHECK` lines judge MLIR's transformations, which a REAP row does not owe (MLS10). Porting the passes is an
  optional lowering level (ML13).
- **Read and print scale through ODS.** The 336 `.td` files of `mlir/include` (154,012 lines) define, by llvm-tblgen's
  records over the 308 that read alone, **2,607 operations**. Of these, 2,354 (90%) have a declarative `assemblyFormat`, 131
  a hand-written C++ parser and printer, and 122 the generic form only. In the core tier the figures are 599 ops: 461
  declarative, 46 custom and 92 generic (the llvm dialect's intrinsics). Arbace's own TableGen (`arbace.tablegen`, `arbace.asm.tablegen`
  until MLS6 (a), built for repr/asm from LLVM's X86 and AArch64 `.td`) can read ODS, and a format engine can interpret the declarative formats.
  That gives most custom syntax of every dialect. The long tail is ported by hand: 131 custom parsers, 100 `custom<...>`
  directives (22 in the core), the builtin and dialect attribute and type syntaxes, and the result-name hints of
  `getAsmResultNames` (72 implementations).
- **The verifier is where C++ leaks in.** ODS constraints are C++ predicate strings: 2,042 distinct `CPred` expressions over
  all records. Op verifiers are C++ functions (148 in the core, 679 in all), and so are folders (229 in the core). The read
  cell needs a reviewed table of predicates (MLS7) and hand ports of the core's verifiers, each citing its source.
- **eval is a program interpreter, not a pass pipeline.** The execution tests (`test/Integration`, `test/mlir-runner`) lower
  their input through a pass pipeline to the llvm dialect and run it under `mlir-runner`, the output judged by `CHECK` lines.
  The pipelines preserve meaning. mliri therefore interprets the program at its own level, before the pipeline, as XLA's
  `mlir_interpreter` and xDSL's interpreters do (MLS11). It is judged by the same `CHECK` lines against its output, printed
  as MLIR's runner utilities print (`mlir/lib/ExecutionEngine/CRunnerUtils.cpp`, `RunnerUtils.cpp`). There are 117 portable
  core-tier CPU programs, about 100 sparse-tensor CPU programs, and 23 in `test/mlir-runner`.
- **The llvm dialect is LLVM IR, so it goes through the LLVM crop.** Translating the llvm dialect to LLVM forms (§9) reuses
  repr/llvm and llvmi for eval and llvmi's AOT. It also gives the 332 `--mlir-to-llvmir` tests of `test/Target/LLVMIR` a
  judge: their `CHECK` lines matched against repr/llvm's canonical print, whose text equals LLParser's on the LLVM crop's
  probes.
- **AOT: m2g** (MLS13 (a)). mliri's operation semantics are compiled to Go forms per program, generated from the
  interpreter's own cases, as wai's w2g was. llvm-only modules take llvmi's `--aot`. MLIR's own AOT path is a port of its
  lowering passes to the llvm dialect, which then reach llvmi. It is optional (ML13), because it is a compiler port of 20-40
  working days.
- **FileCheck in Arbace is the keystone and pays back elsewhere.** It is a port of `llvm/lib/FileCheck` (3,689 lines) as a
  shared `arbace.filecheck`, judged by FileCheck's own 90 test files (1,410 RUN lines). MLIR's tests use every directive:
  18,690 `CHECK-LABEL`, 21,240 `-NEXT`, 18,043 `-SAME`, 12,857 `-DAG`, 3,126 `-NOT`, 539 `-COUNT`, about 98,600 lines with
  `[[...]]` variables and 35,000 with `{{...}}` regexes. The LLVM and asm crops use subsets today. llvmi's own verdict, for
  instance, gives none when a test uses `CHECK-NEXT` or a regex (doc/llvm/LLVM-CROP-SURVEY.md, "As built: LL9a"). A full
  port moves those cases to own verdicts.
- **Independence 1 on every stage from the first record** (§11). No mlir-opt exists on the host: Alpine edge has `llvm23`
  and `clang23`, no MLIR package. An oracle mlir-opt would be built from the pinned tarball, the LLVM it needs included,
  because the host has no `llvm23-dev` and its llvm23 is 23.1.6, not the pin. The estimate is 4-6 CPU-hours, 15-40 minutes
  of wall time at 12-16 jobs, a peak of about 24-30 GiB at that parallelism, a 10-15 GB build tree, and cmake and samurai
  added (§3.3; MLS18 (b): not now). The present `FileCheck` and `llvm-tblgen` (23.1.6) serve as oracles by hand for
  arbace.filecheck and Arbace's TableGen.
- **Plan: ML1-ML11, about 70 to 115 working days** to a full row of the core tier. Read and print come first (ML1-ML7, about
  40-65 days), then mliri, translation, m2g and the row. The optional milestones are sparse tensors (ML12), the lowering
  pipeline (ML13) and the oracle build (ML14).
- **The standing goal** (100 completeness and independence on every crop of `test/crops/crops.edn`): an MLIR row added
  early would score 0 and break it. The recommendation is to build on a branch line scored apart, and to enter
  `test/reap/cells.edn` and `test/crops/crops.edn` only at ML11, when the four cells are checked and the row is complete on
  its recorded corpora (MLS2 (a); §13).

## 1. What parity means

The crops' rule for an intermediate language (doc/llvm/LLVM-CROP-SURVEY.md §1): the subject is the IR text itself, from any
producer. The reference is MLIR's own reading, verification and execution of it at the pin. At check time it is replaced by
the tests' own verdicts.

| cell | in Arbace (proposed) | corpus | judge (own verdicts) |
|---|---|---|---|
| **MLIR read** | repr/mlir `read`: text (generic and custom) and bytecode into forms, and the verifier (`arbace.mlir.verify`) | every section of the tier's test files (§10), `.mlirbc` files, synthetic modules | a section with no read-level diagnostics must read and verify. One whose RUN lines verify diagnostics with no pass must be rejected with each `expected-*` at its line and with its text (MLIR's `-verify-diagnostics` rule) |
| **MLIR eval** | mliri; llvm-only modules through translation and llvmi | the execution tests of the tier (`test/Integration`'s CPU programs, `test/mlir-runner`), synthetic programs with stated outputs | the program's output against its `CHECK` lines (arbace.filecheck), and its exit status |
| **MLIR AOT** | m2g and TamaGo's go; llvm-only modules through llvmi `--aot` | as eval | as eval |
| **MLIR print** | repr/mlir `print`: canonical (custom where registered, mlir-opt's default), generic (`-mlir-print-op-generic`), `:full`, and the bytecode writer | every read corpus | `:full` byte for byte. The canonical print matched by the `CHECK` lines of the parse-and-print tests (`mlir-opt %s \| FileCheck %s`, `mlir-opt %s \| mlir-opt \| FileCheck %s`). Generic and custom re-read to equal forms. `.mlirbc` written back byte for byte |

What differs from the LLVM crop: MLIR has no fixed instruction set. Every dialect brings ops, types, attributes and syntax.
The row's breadth is therefore a choice of dialects (MLS3). The tier is chosen as recorded corpora, never as n/a cases
counted out (§13). What differs from a language crop: as for LLVM IR, there is no front end to stand in for. The meaning of
the core dialects is Arbace's own (mliri), checked against MLIR's own tests.

## 2. MLIR, precisely

Paths are relative to `llvm-project-23.1.5.src/mlir/` in the pinned tarball.

### 2.1 The IR's structure (`docs/LangRef.md`, 918 lines)

- **Operations** are the only unit. An operation has a name (`dialect.op`), zero or more operands (SSA values) and results,
  a properties dictionary (`<{...}>`, inherent attributes stored apart since MLIR 18, to verify), a discardable attribute
  dictionary (`{...}`), zero or more successors (`[^bb1(%x : i32)]`), zero or more regions, and a location. There is no
  fixed list of ops. An op of an unregistered dialect is legal under `-allow-unregistered-dialect` and has the generic form
  only. That option appears on 339 RUN lines.
- **Regions** hold a list of **blocks**. A block has typed **block arguments** (in place of phi nodes) and a list of ops. In
  an SSACFG region the last op is a terminator. A region is SSACFG (control flow, dominance) or a **graph region**
  (`RegionKindInterface`: no dominance requirement, uses before definitions, as in `builtin.module`, which is
  `GraphRegionNoTerminator` in `include/mlir/IR/BuiltinOps.td`). Values are scoped by regions. An op is
  `IsolatedFromAbove` when it may not capture outer values (`func.func`).
- **Types** are builtin (`i32`, `si8`, `ui16`, `index`, `f16`, `bf16`, `f32`, the `f8E*` family, `complex<f32>`,
  `tuple<...>`, `vector<4x[8]xf32>` with scalable dimensions, `tensor<?x4xf32, #enc>`, `memref<4x?xf32, strided<[?, 1],
  offset: ?>, 1>`, `none`, function types) or dialect types (`!llvm.ptr`, `!transform.any_op`). They have aliases
  (`!alias = type`).
- **Attributes** are builtin (integers, floats, strings, arrays, dictionaries, `dense<...>` and `dense_resource<...>`
  elements, `affine_map<(d0, d1)[s0] -> (d0 + s0, d1)>`, `affine_set<...>`, symbol references `@a::@b`, type attributes,
  `unit`, `strided<...>`, locations) or dialect attributes (`#llvm.linkage<internal>`, `#arith.fastmath<fast>`). They have
  aliases (`#map = affine_map<...>`) and file-level resources (`{-# dialect_resources: {...} #-}`, parsed in
  `lib/AsmParser/Parser.cpp`).
- **Locations**: `loc(unknown)`, `loc("file":L:C)` with ranges, `loc(callsite(... at ...))`, `loc(fused[...])`, name
  locations `loc("n"(...))`, and aliases `#loc1 = loc(...)`. They are printed with `-mlir-print-debuginfo` (27 RUN lines).
- **Symbols** and symbol tables (`docs/SymbolsAndSymbolTables.md`): `sym_name`, visibility, nested references.

### 2.2 The textual forms

- **The generic form** (LangRef's grammar, `docs/LangRef.md` lines 286-345):
  `%r:2 = "dialect.op"(%a, %b#1) [^bb1] <{props}> ({regions}) {attrs} : (i32, f32) -> (f32, i32) loc(...)`.
  It is uniform, and every op has it.
- **The custom form**: `%0 = arith.addi %a, %b overflow<nsw> : i32`. Each registered op has its own syntax. 90% of ops
  declare it in ODS (`assemblyFormat`, `docs/DefiningDialects/Operations.md` "Declarative Assembly Format"). The rest write
  C++ `parse`/`print` methods (`hasCustomAssemblyFormat = 1`). The format language has literals, variables (`$lhs`),
  directives (`attr-dict`, `attr-dict-with-keyword`, `prop-dict`, `type(...)`, `functional-type(...)`, `operands`,
  `results`, `regions`, `successors`, `qualified(...)`, `ref(...)`, `oilist(...)`, `custom<Name>(...)`), and optional groups
  `(...)?` with an anchor `^` (`tools/mlir-tblgen/OpFormatGen.cpp`, 3,885 lines; `FormatGen.cpp`, 546). Attribute and type
  definitions have their own declarative format (`AttrOrTypeFormatGen.cpp`, 1,353 lines;
  `docs/DefiningDialects/AttributesAndTypes.md`).
- **The canonical print** is mlir-opt's default output. Ops are printed in custom form where registered, the top level
  wrapped in `module { ... }` when the file had no module, aliases hoisted to the top, SSA values renumbered (`%0`, `%arg0`,
  `^bb1`) with the ops' name hints (`%c0`, `%cst`, `%true`, `%alloc`; `OpAsmOpInterface::getAsmResultNames`, 72
  implementations in `lib/`), and elided defaults (`lib/IR/AsmPrinter.cpp`, 4,312 lines). The parser is
  `lib/AsmParser/` (8,863 lines: `Lexer.cpp`, `Parser.cpp`, `TypeParser.cpp`, `AttributeParser.cpp`, `AffineParser.cpp`,
  `LocationParser.cpp`, `DialectSymbolParser.cpp`).
- Many `CHECK` lines were generated from mlir-opt's output (`utils/generate-test-checks.py`). They pin the canonical print
  closely, including names, spacing and attribute order.

### 2.3 The bytecode (`docs/BytecodeFormat.md`, 485 lines)

A sectioned binary format: string, dialect, attribute and type, IR, resource and properties sections. It uses varints and
lazy loading. Dialects encode their own attributes and types through `BytecodeDialectInterface`, declared in ODS for the
builtin dialect (`include/mlir/IR/BuiltinDialectBytecode.td`) and for llvm, quant and tosa. The current version is
`kVersion = 6`, and the reader takes 0 and later (`include/mlir/Bytecode/Encoding.h`). The reader is
`lib/Bytecode/Reader/BytecodeReader.cpp` (2,940 lines) and the writer `lib/Bytecode/Writer/BytecodeWriter.cpp` with
`IRNumbering.cpp` (about 2,000 lines). The test suite has 34 `.mlirbc` files, 21 `-emit-bytecode` RUN lines, and 30 files
in `test/Bytecode`.

### 2.4 The dialects

49 dialect directories in `include/mlir/Dialect`, and 48 `Dialect` definitions in the records. By ops in the records:
SPIR-V 413, ROCDL 373, LLVM 296 (with its intrinsics), Transform 233, NVVM 208, TOSA 102, WasmSSA 76, GPU 68, Arith 53,
SMT 52, EmitC 49, AMDGPU 47, Math 46, Shape 40, PDLInterp 39, Vector 39 (to verify against the 73 that grep finds in
`VectorOps.td`; part of its files did not read alone), SparseTensor 37, MemRef 32, Complex 29, Async 29, Index 26,
Tensor 21, Affine 16, SCF 10, Linalg 8 plus 81 named structured ops from YAML (§2.5), Bufferization 7, Func 4, cf 4,
UB 2 and builtin 2. OpenMP's and OpenACC's records need generated or LLVM-side includes (`OmpCommon.td`, `AccCommon.td`
from `llvm/include/llvm/Frontend/`) and are not counted.

The core tier's semantics are in `lib/Dialect/*/IR/*.cpp`, 125,838 lines over every dialect's IR directory. The largest
core files are `VectorOps.cpp` at 8,471 lines, `LinalgOps.cpp` 6,858, `AffineOps.cpp` 5,759, `LLVMDialect.cpp` 4,786,
`TensorOps.cpp` 4,194, `MemRefOps.cpp` 4,106, `SCF.cpp` 3,898 and `ArithOps.cpp` 3,099. These hold verifiers, folders,
canonicalizations and custom parsers.

### 2.5 ODS and what mlir-tblgen generates

- ODS is TableGen. The base is `include/mlir/IR/OpBase.td` (769 lines), with `Constraints.td`, `CommonTypeConstraints.td`,
  `CommonAttrConstraints.td`, `Properties.td`, `Traits.td`, `Interfaces.td`, `BuiltinTypes.td` (1,579) and
  `BuiltinAttributes.td` (1,302). An op record carries its arguments (`ins`: operands, attributes, properties), results,
  regions, successors, traits, `assemblyFormat` or `hasCustomAssemblyFormat`, `hasVerifier`, `hasFolder`,
  `hasCanonicalizer`, `builders` and C++ code blocks (`extraClassDeclaration`; 6,594 `[{ ... }]` code blocks in
  `include/`).
- Type and attribute constraints are `CPred`s: C++ boolean expressions over `$_self`, such as
  `::llvm::isa<::mlir::IntegerType>($_self)`. They are composed by `And`, `Or`, `Neg` and `Concat`, and each has a
  `summary` from which the verifier's messages are made ("operand #0 must be signless-integer-like, but got 'f32'"). There
  are 2,042 distinct `CPred` expressions over all records.
- mlir-tblgen (`tools/mlir-tblgen/`, 23,211 lines; the record helpers in `lib/TableGen/`, 5,217) generates op classes
  (`OpDefinitionsGen.cpp`, 4,924 lines: accessors, builders, the ODS verifier `verifyInvariantsImpl`, which checks the
  constraints in order), parsers and printers from the formats, dialect, type and attribute classes, interfaces,
  bytecode, passes, rewrite patterns (DRR), and documentation.
- Linalg's named structured ops (`matmul`, `conv_2d_nhwc_hwcf`, ... 81 ops) are written in `LinalgNamedStructuredOps.yaml`
  (6,161 lines, made by the Python OpDSL) and turned into a `.td` include by `tools/mlir-linalg-ods-gen/
  mlir-linalg-ods-yaml-gen.cpp` (1,280 lines). The tarball has no generated copy (`LinalgNamedStructuredOps.yamlgen.td`).
  llvm-tblgen therefore cannot read `LinalgStructuredOps.td` alone, and neither could Arbace without a port (MLS17).

### 2.6 The tools

- **mlir-opt** (`tools/mlir-opt`, `lib/Tools/mlir-opt/MlirOptMain.cpp`, 852 lines) reads, verifies, runs a pass pipeline and
  prints. Its options include `-split-input-file` (`lib/Support/ToolUtilities.cpp`: sections at `// -----`),
  `-verify-diagnostics` (`lib/IR/Diagnostics.cpp`, 1,081 lines: `expected-error|warning|remark|note` with `@above`,
  `@below`, `@+N`, `@-N` and `{{text}}`, regexes inside `{{ }}`), `-mlir-print-op-generic`, `-emit-bytecode`,
  `-verify-roundtrip` and `-allow-unregistered-dialect`. The verifier is `lib/IR/Verifier.cpp` (569) with
  `Dominance.cpp` (369).
- **mlir-translate**: `--mlir-to-llvmir`, `--import-llvm`, `--mlir-to-cpp`, SPIR-V, Wasm, SMT-LIB
  (`lib/Target/`; the LLVM IR part alone is 24,133 lines).
- **mlir-runner** (`tools/mlir-runner`, `lib/ExecutionEngine/JitRunner.cpp`): JIT-runs an llvm-dialect module (`-e main
  -entry-point-result=void`, `-shared-libs=%mlir_runner_utils,%mlir_c_runner_utils`). The runtime libraries are
  `CRunnerUtils.cpp`, `RunnerUtils.cpp` (546 lines with the headers' 982) and `SparseTensorRuntime.cpp` (514).
- Others: mlir-reduce, mlir-query, mlir-rewrite, mlir-pdll, mlir-lsp-server, tblgen-lsp-server.
- **The test suite** runs on lit (`test/lit.cfg.py`, 397 lines of substitutions and features: `%mlir_runner_utils`,
  `%{compile}` defined per file by `DEFINE:`/`REDEFINE:`, `%if mlir_arm_sve_tests %{ ... %}`) and FileCheck
  (`llvm/lib/FileCheck`). The integration tests run only when the build enables them
  (`test/Integration/lit.local.cfg`: `config.mlir_include_integration_tests`).

## 3. The host, the sources and prior art

### 3.1 The host

- **No MLIR**: no `mlir-opt`, `mlir-translate`, `mlir-runner` or `mlir-tblgen`, and no `libMLIR*` in `/usr/lib/llvm23/lib`.
  Alpine edge packages none.
- `/usr/lib/llvm23/bin` holds **`llvm-tblgen`, `FileCheck`, `lit`, `not`, `split-file`, `count`**, `opt`, `lli`, `llc`,
  `llvm-as`, `llvm-dis`, `llubi` and the rest of LLVM's tools (Alpine `llvm23-23.1.6-r0` and `llvm23-test-utils`). Their
  version is **23.1.6**, a patch release past the tarball's 23.1.5. **No `llvm23-dev`**: no LLVM headers or CMake package.
  No cmake, ninja or samurai.
- 64 cores and 62 GB of memory, fully booked by other work while this was written.

### 3.2 Sources (the pin, offline)

The pinned `llvm-project-23.1.5.src.tar.xz` (179,220,264 bytes, `test/cpp/corpora.edn`'s `:llvmorg-23.1.5`, the C++, LLVM IR
and asm crops' pin) holds `mlir/` whole: 77 MB, `include/` with the ODS `.td`, `lib/` (1,180 `.cpp`, 576,491 lines), `test/`,
`docs/`, `tools/` and `utils/`. Extracting `mlir/` alone takes about 5 s. **No fetch is needed for ML1-ML11.** The licence is
Apache-2.0 WITH LLVM-exception, already in LICENSE.md for the llvm-project ports. A port's section names the MLIR files it
follows.

### 3.3 An oracle mlir-opt: what it would cost (estimate, not built)

MLIR cannot be built against the host's LLVM, because there is no `llvm23-dev` and the version differs. It would be
llvm-project's own build from the pinned tarball:

```
cmake -G Ninja ../llvm -DLLVM_ENABLE_PROJECTS=mlir -DLLVM_TARGETS_TO_BUILD=X86 -DCMAKE_BUILD_TYPE=Release \
      -DLLVM_ENABLE_ASSERTIONS=ON -DMLIR_INCLUDE_INTEGRATION_TESTS=ON -DLLVM_USE_LINKER=lld
ninja mlir-opt mlir-translate mlir-runner mlir-tblgen mlir_runner_utils mlir_c_runner_utils
```

- **Packages**: `cmake`, `samurai` (Alpine's ninja), `python3` (present) and lld (`llvm23-linker-tools`, present). They are
  build tools, not toolchains, but still an install for the user to approve.
- **Work (estimate)**: LLVM's libraries that MLIR links (Support, Core, IR passes, X86 codegen, ORC JIT: about 2,000
  translation units) and MLIR's (1,180 sources plus the generated `.inc` files, and `MLIRTestLib`, needed because 596 RUN
  lines call `-test-*` passes). That is about **4-6 CPU-hours**: **15-40 minutes of wall time** at 12-16 jobs. Heavy MLIR
  units (the generated op files of LLVMIR, SPIR-V, Linalg and OpenMP) take **1.5-2.5 GB each**, so **24-30 GiB** at -j12.
  The mlir-opt link takes 4-6 GB with lld. The build tree is **10-15 GB** without debug information, and the tools come to
  1-2 GB (mlir-opt alone about 150-250 MB).
- **What it would give**: the canonical and generic prints of every section, verification verdicts, mlir-runner outputs
  and mlir-translate's LLVM IR, recorded as packs (doc/ORACLE-RECORDS-SURVEY.md) for the oracle tier's crossed checks. **No
  check-time step would use it.** MLS18 recommends not building it until the user wants the tier.

### 3.4 Prior art

| project | what | relevance | licence |
|---|---|---|---|
| **MLIR itself** (`mlir/lib/AsmParser`, `lib/IR/AsmPrinter.cpp`, `lib/Bytecode`, `tools/mlir-tblgen/OpFormatGen.cpp`, `lib/IR/Diagnostics.cpp`, `lib/ExecutionEngine/*RunnerUtils.cpp`) | the reference | ported rule for rule, as repr/asm ported LLVM's TableGen and MC | Apache-2.0 WITH LLVM-exception |
| **XLA's `mlir_interpreter`** (`openxla/xla`, `xla/mlir/tools/mlir_interpreter/`; Sourcegraph listed `dialects/{arith,math,scf,func,affine,memref,tensor,linalg,vector,complex,bufferization,builtin,mhlo}.cc` and `dialects/tests/*/*.mlir`) | an interpreter of MLIR's core dialects at their own level: tensors and memrefs as shaped buffers | mliri's design reference (§7) and a second statement of the ops' semantics | Apache-2.0 (to verify) |
| **xDSL** (`xdslproject/xdsl`, Python; `xdsl/interpreters/{arith,cf,scf,func,math,memref,tensor,linalg,affine,builtin,ml_program,pdl,...}.py`, its parser and printer) | MLIR's IR, generic and custom syntax, and an interpreter, outside C++ | the closest precedent for an MLIR outside MLIR's code base: what its parser takes, how its interpreter models memrefs | Apache-2.0 (to verify) |
| **filecheck.py** (Python FileCheck, used by xDSL, to verify) | a FileCheck port outside LLVM | a second reading of FileCheck's rules | to verify |
| `utils/tree-sitter-mlir` (in the tarball) | a grammar of the generic and some custom syntax | a cross-reading of the lexer | Apache-2.0 WITH LLVM-exception |
| **marmot** (`github.com/Gaurav-Gosain/marmot`, read only at commit `2b5f838622d096c6d9c99053614e4d75cfcb6cb8`, a shallow clone the main session made in `.tmp/prior-art/marmot`; this repo's doc/go/MARMOT-SURVEY.md on `mac/marmot-survey-1201`) | a Go compiler that lowers go/types and x/tools SSA to MLIR text, the llvm dialect beside its own small out-of-tree `go` dialect (`backend/include/marmot/Dialect/Go/{GoDialect,GoOps,Passes}.td`, 385 lines of ODS), then through MLIR and LLVM 22's passes to native code; its emitter (`internal/mlir/mlir.go`) writes the llvm dialect's custom syntax with no parsing or validation | an example of a front end whose IR is MLIR: an out-of-tree dialect that an ODS-driven reader would take from its `.td` with no new code, and an AOT path that lowers through MLIR to LLVM (§8.1 (2)). **No LICENSE**: prior art to cite only, never a corpus or code to take | none (all rights reserved) |
| Pliron, Melior (Rust; to verify) | an MLIR-like IR in Rust; bindings | not used | |

### 3.5 What Arbace already has

- **Arbace's TableGen** (`arbace/tablegen.ae`, `arbace/asm/tablegen.ae` until MLS6 (a); 930 lines at the survey):
  TableGen's language read and evaluated lazily (records,
  classes, multiclasses, `defm`, `foreach`, `defvar`, `let` stacks, bang operators, dags), checked against llvm-tblgen by
  hand (`bin/repr-asm table oracle`). It makes `asm/amd64/table.edn` from 144,000 lines of X86 `.td` in about 2.5 minutes
  and 1.2 GiB. MLIR's `.td` use the same language with more code strings, `dag` arguments (`ins`, `outs`) and constraint
  records. A first use will find missing bang operators. llvm-tblgen 23.1.6's `--dump-json` reads 308 of MLIR's 336 files
  alone, in 0.03-0.11 s and under 60 MB each. That is the oracle by hand.
- **repr/llvm and llvmi** (doc/llvm/SPEC.md, LOWER.md): LLVM forms, the canonical printer, the verifier, and llvmi (the
  lowering to C forms, run on ci; AOT through cf2g). The llvm dialect maps onto them (§9).
- **FileCheck subsets**: `arbace/llvm/check.ae` (plain `CHECK:` lines in order, blanks collapsed),
  `arbace/asm/amd64/check.ae` and `arbace/repr/asm.ae` (`{{regex}}`, `-NEXT`, `-SAME`, `-EMPTY`, `[[#@LINE+N]]`). Each crop
  has its own subset. None has `-DAG`, variables or `-LABEL` partitioning.
- **RUN-line readers**: `arbace/llvm/check.ae`'s and `bin/repr-llvm`'s `own_verdicts` (lit's RUN lines, `not`,
  redirections, split-file).
- **wai's w2g**: an AOT generated from the interpreter's own cases (doc/wasm/WAI.md §9). m2g follows it.
- **C++'s crop** (repr/cpp, cppi): in principle it could compile MLIR's C++. In practice ci runs at about 60 times gcc
  `-O0`'s time and cppi's eval cell holds 81 programs. MLIR's 576k lines plus LLVM's support libraries are far beyond it.
  It is not a route now (MLS7 (b), rejected), but it is a long-term way to get a second judge with no host toolchain.

## 4. Read

### 4.1 The pieces

1. **The lexer and the generic syntax**, a port of `lib/AsmParser/Lexer.cpp`, `Parser.cpp`'s operation, region and block
   grammar, `TypeParser.cpp`, `AttributeParser.cpp`, `AffineParser.cpp` and `LocationParser.cpp`: the builtin types,
   attributes, affine expressions, maps and sets, locations, aliases and resources. Dialect attributes and types are kept
   as opaque text where no definition is known, as MLIR's `OpaqueAttr` and `OpaqueType` do.
2. **The ODS records**, read by Arbace's TableGen from `mlir/include` (and `test/lib/Dialect/Test` for the test dialect:
   6,690 lines of `.td`, used by 455 test files) into a committed table, `mlir/ods.edn`. It lists each op's arguments,
   results, regions, successors, traits, format, constraint references and flags, and each attribute and type definition
   with its format and parameters. It is checked by regeneration, byte for byte, as `asm/amd64/table.edn` is (MLS5).
3. **The format engine**: OpFormatGen's semantics interpreted from the table in both directions. These are the
   formats' elements, the optional groups and anchors, inference of types from traits (`SameOperandsAndResultType`,
   `AllTypesMatch`, `TypesMatchWith`) and of operand segment sizes (`AttrSizedOperandSegments`), and the
   `attr-dict`/`prop-dict` elision rules. AttrOrTypeFormatGen's is likewise. Hand ports per op cover the custom parsers and
   printers, the `custom<...>` directives and the dialect attribute and type parsers that are C++. Each cites its source
   file and function.
4. **The verifier** (`arbace.mlir.verify`): the structural checks of `lib/IR/Verifier.cpp` and `Dominance.cpp` (terminators,
   region kinds, dominance in SSACFG regions, `IsolatedFromAbove`, symbol tables), the ODS invariants from the table (each
   constraint's predicate from MLS7's table, its message from the record's summary, as `OpDefinitionsGen.cpp`'s
   `verifyInvariantsImpl` orders them), the traits' verifiers, and the core dialects' hand verifiers (148 C++ `verify`
   methods), ported with their messages.
5. **The bytecode reader** (`BytecodeReader.cpp`), versions 0-6, with the builtin dialect's encoding from
   `BuiltinDialectBytecode.td` read by the same TableGen.

### 4.2 The forms (to settle in `doc/mlir/SPEC.md`, ML1)

One vocabulary for the generic text, the custom text and the bytecode (MLS4 (a)). They follow the LLVM forms' principles
(doc/llvm/SPEC.md §1): plain Clojure syntax and no data readers. MLIR's sigils that the reader cannot take are spelled
otherwise. A sketch:

```clojure
(mlir/module
  (func.func [] {:sym_name "add" :function_type (fn [i32 i32] [i32])}
    (region
      (block bb0 [[%a i32] [%b i32]]
        (op [%0] arith.addi [%a %b] :props {:overflowFlags (arith/overflow none)} :types [i32])
        (op [] func.return [%0] :types [])))))
```

- `%x` is a symbol, as in the LLVM forms. `^bb1` becomes `bb1` in successor and block positions (`^` is a reader
  dispatch). `@sym` becomes `(sym "sym")` or a nested `(sym "a" "b")` (the LLVM forms' `g/` does not fit nested
  references). `#alias` becomes `(alias "map")`. `!llvm.ptr` stays a symbol where it is readable, else `(type "!...")`.
- A registered op's properties and attributes are values (types, integers with their type, affine maps as forms, dense
  elements as vectors or hex blobs).
- **`:full`** keeps what the forms do not: for each op, whether it was written custom or generic; the SSA and block names as
  written; alias definitions and uses; comments, blank lines and spacing; the spelling of integers and floats; the `//
  -----` separators. With these, `print --full` gives the original text byte for byte, as repr/llvm's and repr/wasm's
  `:full` do.

### 4.3 The read judge (own verdicts)

The test file is split at `// -----` when its RUN line uses `-split-input-file`. Each section is a case:

- **valid**: no `expected-*` directive in the section that its RUN lines verify before a pass, and no `not` on a
  read-only RUN line. It must read and verify.
- **invalid at read**: the section's RUN line is `mlir-opt %s -split-input-file -verify-diagnostics` with no pass (or a
  `not mlir-opt` with none). Every `expected-error` must be produced at its line (`@above`, `@below`, `@+N`) with its text
  (a substring, `{{regex}}` inside), and no unexpected error may appear. This is MLIR's own rule
  (`SourceMgrDiagnosticVerifierHandler`). About 176 files are of this kind, plus the read-level sections of the 367
  pass+diagnostic files (to count at ML6: there the expected diagnostics come from passes, so read judges only that the
  section reads).
- **out of read's verdict**: diagnostics raised by passes (eval does not owe them; MLS10); `-verify-diagnostics` on
  `mlir-translate` (counted at the translation level, §9).
- The messages count (MLS14 (a)): the test states them. ODS's messages are made from the records' summaries. The hand
  verifiers' messages are ported with the verifiers.

## 5. Print

- **Canonical**: custom where registered, the canonical names and aliases, `module { }` wrapping. Ports of
  `AsmPrinter.cpp`'s alias, name and elision rules with the ops' `getAsmResultNames` and `getAsmBlockArgumentNames` hooks.
- **Generic**: `-mlir-print-op-generic`'s (35 RUN lines), with properties as `<{...}>`.
- **`:full`**: the original text byte for byte (§4.2).
- **Bytecode**: the writer at version 6. A `.mlirbc` file read and written back must give its own bytes, with
  `IRNumbering.cpp`'s order. Text written to bytecode and read back must give equal forms.
- **Judges**: (1) `:full` bytes for every read case; (2) generic and custom re-read to equal forms for every section; (3)
  **the canonical print's `CHECK` lines**: the 188 parse-and-print files (`mlir-opt %s | FileCheck %s`, `mlir-opt %s |
  mlir-opt | FileCheck %s`, and the `-mlir-print-op-generic` and `-verify-roundtrip` variants) whose RUN lines name no
  pass, and the sections of `test/IR` alike, matched by arbace.filecheck against repr/mlir's canonical print. That is an own
  verdict for the printer, written by MLIR's maintainers. (4) The bytecode as above. mlir-opt's canonical text of the other
  sections would be an oracle-tier pack only (MLS15).

## 6. The judges: FileCheck, lit and the diagnostics

### 6.1 arbace.filecheck (MLS8)

A port of `llvm/lib/FileCheck/FileCheck.cpp` (2,793 lines) and `FileCheckImpl.h` (896). It covers every directive (`CHECK`,
`-NEXT`, `-SAME`, `-NOT`, `-DAG`, `-LABEL`, `-COUNT-n`, `-EMPTY`), string variables `[[X:re]]` and `[[X]]`, numeric
variables and expressions `[[#...]]`, `@LINE`, `{{regex}}` (as LLVM's regex dialect reads it: POSIX ERE with
FileCheck's escapes), `--check-prefix(es)` (643 uses in MLIR's tests), `--implicit-check-not`, `--match-full-lines` (27),
`--strict-whitespace`, `--input-file`, `-D` and `--dump-input` (ignored). It reports FileCheck's verdict (and a diagnostic
for the log, not judged).

- **Its own check**: `llvm/test/FileCheck`'s 90 files (1,410 RUN lines). They are lit tests of FileCheck by FileCheck (`not
  FileCheck ... 2>&1 | FileCheck --check-prefix=ERR`), so the verdicts are own once lit's RUN lines are interpreted (§6.2).
  The error texts of the `ERR` prefixes make the messages a level of their own, as the asm crops' are.
- **Oracle by hand**: the host's FileCheck 23.1.6 over (input, check file, prefixes) triples drawn from the MLIR checks'
  own runs. The verdict must equal Arbace's. This is a crossed pair, with a control that flips one input byte.
- **Shared**: `arbace.filecheck` in a place both crops' namespaces can require (MLS8 (a); the LLVM crop's `ee.*` judge and
  the asm crops' subsets move onto it when their owners next touch them).

### 6.2 lit's RUN lines (MLS9)

An interpreter of the subset MLIR's tests use, `arbace.mlir.lit`. It handles substitutions (`%s`, `%t`, `%S`, `%p`,
`%{name}` with `DEFINE:` and `REDEFINE:`), `%if FEATURE %{ ... %}` (the features of an amd64 host without GPUs:
`mlir_arm_sve_tests` false and so on), pipes, `not` and `not --crash`, `&&`, redirections, `split-file`, `rm` and `mkdir`, and
the tools mapped to Arbace's verbs. `mlir-opt` with the options of §2.6 maps to repr/mlir, `mlir-translate --mlir-to-llvmir`
to §9, `mlir-runner` to mliri or llvmi, and `FileCheck` to arbace.filecheck. A RUN line with an option outside the map
(a pass, `-test-*`) gives no own verdict at that level. The case is then counted where MLS10 puts it (read and print only,
or the optional lowering level).

### 6.3 Diagnostics

`expected-*` matching as `lib/IR/Diagnostics.cpp` does it, including `expected-note` attached to an error, `@unknown` and
`-verify-diagnostics=only-expected` (to verify on the pin).

## 7. eval: mliri

### 7.1 The route (MLS11)

1. **Interpret at the program's own level** (recommended). mliri runs the module as written: `func.func @main` (or the
   test's `-e` entry) with mliri's runtime utilities. A test's pipeline (`%{compile}`: `-one-shot-bufferize`,
   `-convert-linalg-to-loops`, `-convert-vector-to-scf`, `-lower-affine`, `-convert-scf-to-cf`, the `*-to-llvm`
   conversions, `-transform-interpreter` with `-test-transform-dialect-erase-schedule`) changes the representation, not
   the meaning. So the program's output under mliri must match the test's `CHECK` lines. Tensors are values and memrefs are
   strided views over buffers, as in XLA's interpreter. Transform-dialect schedules that the pipeline erases are skipped.
   A schedule that the program's meaning depends on (none known; to verify at ML8) is a class.
2. Run the test's own pipeline, then interpret the llvm dialect. This needs MLIR's passes first (ML13), and eval would wait
   on a compiler port.
3. Translate to LLVM IR and run llvmi. This also needs the pipeline for anything above the llvm dialect.

### 7.2 Shape (MLS11)

A light driver in Go forms, `go/arbace/mliri`, built by TamaGo's go as wai and x86i are, for speed: linalg loops over
tensors are inner loops. repr/mlir hands it the module as its **generic print** (a small, uniform grammar mliri parses in
Go). The reader stays Arbace's alone, and mliri's parser is held to it (a `:beside` source, as wai's validator is to
`arbace.wasm.valid`).

### 7.3 Breadth, in order

builtin, func, arith (with `arith.constant`'s dense values and the wide-integer and float-semantics rules), math (libm
semantics through `go/arbace/libm`, the port pyi uses), cf, scf (for, while, if, forall, parallel, reduce), index, complex,
ub, memref (alloc, alloca, views, subview, reinterpret_cast, copy, global; the runtime-verification messages of
`-generate-runtime-verification` tests as a class until ported), tensor (empty, extract, insert, slices, pad, reshape),
bufferization (`to_tensor` and `to_buffer` as identity views), vector (transfer reads and writes with masks, contract,
reduction, broadcast, shuffle, `vector.print` with its format), affine (for, if, apply, load, store over maps), linalg
(generic over indexing maps and iterator types, then the named ops through their OpDSL definitions, §2.5), and the
llvm dialect (§9). Then sparse_tensor (ML12: about 100 CPU programs; storage formats and the runtime of
`SparseTensorRuntime.cpp`), async (4 programs) and the rest.

### 7.4 The runtime utilities

`printMemrefF32`, `printMemrefI32` and their siblings (the `Unranked Memref base@ = ... rank = 2 offset = 0 sizes = [...]
strides = [...] data =` layout), `printF32`, `printI64`, `printNewline`, `printComma`, `printOpen`, `printClose`,
`printString`, `rtclock`, `verifyMemRef*`. They are a port of `CRunnerUtils.cpp`, `RunnerUtils.cpp` and their headers.
Floats print as C++'s stream prints them (to settle with the tests' `CHECK` lines; `{{.*}}` usually masks the address).

### 7.5 The cases

- `test/Integration`'s core-tier CPU programs with no target-specific requirement: **117** (Vector/CPU 50, Linalg/CPU 23,
  Arith/CPU 18, MemRef 11, Tensor 4, Math/CPU 3, LLVMIR/CPU 3, Standard/CPU 2, Tosa, ControlFlow and Complex 1 each). Excluded
  by their RUN lines (`-march`, `-mattr`, `%if mlir_arm_*`, AVX, AMX, GPU runtimes) are 231 of the 396 integration files: GPU
  64, XeVM 16, XeGPU 13, and the ArmSVE, ArmSME and X86 subdirectories.
- `test/Integration/Dialect/SparseTensor/CPU`: 104 files, most with an optional SVE RUN line that is off on amd64 (ML12).
- `test/mlir-runner`: 23 llvm-dialect programs (§9).
- A **synthetic corpus**: a committed generator per op family, with edge values printed through the runner utilities.
  Each generated program's expected output is computed from the op's definition (as C's and wasm's synthetic programs
  are), not from a run.

## 8. AOT: m2g

### 8.1 The route (MLS13)

1. **m2g** (recommended for the row): each program compiled to a Go package over mliri's runtime (values, buffers,
   utilities). The bodies are generated from mliri's own op cases (the w2g pattern: no second semantics to keep in step)
   and built by TamaGo's go. llvm-only modules take the LLVM crop's route instead (translation, then llvmi `--aot`: C forms
   and cf2g).
2. **MLIR's own AOT path**: Arbace's port of the lowering passes the integration tests name. In frequency order over the CPU
   programs: `-convert-scf-to-cf`, `-convert-func-to-llvm`, `-reconcile-unrealized-casts`, `-convert-arith-to-llvm`,
   `-convert-cf-to-llvm`, `-convert-vector-to-llvm`, `-lower-affine`, `-finalize-memref-to-llvm`,
   `-convert-linalg-to-loops`, `-one-shot-bufferize`, `-expand-strided-metadata`, `-convert-vector-to-scf`,
   `-buffer-deallocation-pipeline`, `-convert-to-llvm` and the `-test-lower-to-llvm` pipeline. With them come the dialect
   conversion framework and the greedy pattern driver. The output reaches llvmi through §9. This checks the passes by the
   same `CHECK` lines and gives MLIR front ends a lowering. But it is a compiler port: `lib/Conversion` is 72,314 lines, of
   which the needed part is perhaps 15,000-25,000 with bufferization (estimate). ML13, optional. marmot (§3.4) shows this
   path from a language front end: Go's SSA as the llvm dialect plus a small dialect of its own, lowered by MLIR's and its
   own passes to LLVM. Arbace's equivalent would end in llvmi `--aot` rather than LLVM's code generator.
3. MLIR to C forms (EmitC's way) through ci and cf2g: a third semantics, not recommended.

### 8.2 The unit and the cost

One Go program per test (the integration programs are small), cached by the program's and mliri's key. Building takes
about 10 s cold per program on TamaGo's go (wai's measure), so it is rotated nightly as wai's AOT is.

## 9. The llvm dialect and translation

- **Forms to forms**: the llvm dialect's ops (`llvm.func`, `llvm.add`, `llvm.load`, `llvm.getelementptr`, `llvm.call`,
  `llvm.mlir.global`, `llvm.mlir.constant`, `llvm.intr.*`, the debug-info and TBAA attributes) are nearly one to one with
  LLVM IR. `arbace.mlir.llvm` translates the llvm-dialect forms to LLVM forms and back, a port of
  `lib/Target/LLVMIR/ModuleTranslation.cpp` and `ModuleImport.cpp` for the core.
- **Judges** (own verdicts): `test/Target/LLVMIR`'s 332 `--mlir-to-llvmir` RUN lines over 335 files and 1,128 sections. They
  are judged by their `CHECK` lines against repr/llvm's canonical print of the translation; its text equals LLParser's on
  449 of 449 probes (doc/llvm/LLVM-CROP-SURVEY.md §3). The 67 `.ll` files of `test/Target/LLVMIR/Import` (70 `--import-llvm`
  RUN lines) are judged by their `CHECK` lines against repr/mlir's canonical print. This is a translation level counted in
  read and print, or a level beside (MLS12).
- **eval and AOT**: an llvm-only module (the 23 `test/mlir-runner` programs, Integration's LLVMIR programs, the output of
  ML13) is translated and run by llvmi, and compiled by llvmi `--aot`. A module that mixes the llvm dialect with
  higher dialects is interpreted by mliri, which implements the llvm dialect's core ops natively over a byte memory
  beside its memref buffers (MLS12 (a), when the corpus needs it).

## 10. The corpora

| corpus | where | size | levels | own verdict |
|---|---|---:|---|---|
| **mlir/test, core tier** (`Dialect/{Builtin,Func,Arith,Math,SCF,ControlFlow,MemRef,Tensor,Vector,Affine,Linalg,LLVMIR,LLVM,Index,Complex,UB,Bufferization}`, `IR`, `Bytecode`, `Target/LLVMIR`) | the pinned tarball, offline | **1,136 files, 9,337 sections** | read, print | expected diagnostics; parse-and-print `CHECK` lines; `:full` bytes |
| mlir/test, the core conversions' inputs (`Conversion/{ArithToLLVM,FuncToLLVM,SCFToControlFlow,ControlFlowToLLVM,MemRefToLLVM,VectorToLLVM,...}`) | same | part of `Conversion`'s 395 files (to count at ML1) | read, print (lowering beside, ML13) | as above |
| mlir/test, all of it | same | **2,937 files, about 21,100 sections**, 48 dialects | read, print (tier 2, after the row) | as above |
| `.mlirbc` files | same | 34 | read, print | their bytes |
| **execution programs** | `test/Integration` (core tier, portable), `test/mlir-runner` | **117 + 23**; sparse 104 later | eval, AOT | `CHECK` lines on the output, exit status |
| translation | `test/Target/LLVMIR` | 332 export RUN lines, 67 import `.ll` | read, print (or beside) | `CHECK` lines |
| synthetic programs | a committed generator | a few hundred | eval, AOT | values computed from the op's definition |
| ODS | `mlir/include/**/*.td`, `test/lib/Dialect/Test/*.td`, `LinalgNamedStructuredOps.yaml` | 336 + 75 files, 154,012 + 6,690 lines; 81 YAML ops | the table (a build input, not a cell) | regeneration byte for byte; llvm-tblgen `--dump-json` by hand |
| FileCheck's own tests | `llvm/test/FileCheck` | 90 files, 1,410 RUN lines | the judge's check (not a cell) | lit's verdicts |

The tests' kinds over all 2,937 files (the classifier, approximate): pass 1,261; pass with diagnostics 367; translation 509;
execution 243; parse and print 188; diagnostics 176; other 180 (mostly the continuation lines of integration RUN lines); no
RUN line 13. Directive counts are in the Summary.

## 11. Independence and the oracle tier

| stage | pipeline (check time) | judge (check time) | score (proposed) |
|---|---|---|---|
| read | repr/mlir and the ODS table, Arbace's alone. Inputs: MLIR's hand-written tests from the pin, a pinned corpus in the crop's own language (LLS27 (a): 1) | expected diagnostics, own | 1 |
| eval | mliri (Go forms on TamaGo's go); llvmi for llvm-only modules | `CHECK` lines by arbace.filecheck | 1 |
| AOT | m2g, repr/go's print, TamaGo's go; llvmi `--aot` | the same | 1 |
| print | repr/mlir | `:full` bytes, the parse-and-print `CHECK` lines, the forms | 1 |
| judge | arbace.filecheck, arbace.mlir.lit, `arbace.mlir.check`, reap's reader | | 1 |

- No step at check time runs mlir-opt (absent anyway), FileCheck, llvm-tblgen, clang or lit. The ODS table is generated by
  Arbace's TableGen, never by llvm-tblgen, so its records are not a host toolchain's output.
- **The oracle tier** (`:phase :oracle`, `bin/gate --oracle`): `mlir-tblgen-oracle` compares Arbace's records with
  llvm-tblgen `--dump-json` (host `:llvm-mc`, which already carries `llvm-tblgen`). `mlir-filecheck-oracle` is
  arbace.filecheck against the host's FileCheck (host `:llvm`). Once the user approves the build (MLS18 (a)), a new host
  `:mlir` would serve `mlir-records-verify` and `mlir-oracle-live`, the packs `mlir-opt-canonical`, `mlir-opt-generic`,
  `mlir-runner-runs` and `mlir-translate-llvmir`, and ORS7 (a)'s crossed pair. crops-score's `:toolchain-hosts` would gain
  `:mlir`.

## 12. Layout, keys, row, gate and budget

### 12.1 Layout (MLS19)

| piece | proposed |
|---|---|
| reader, printer | `arbace.repr.mlir` (`arbace/repr/mlir{.ae,/}`): `lex`, `generic`, `builtin` (types, attributes, affine, locations), `format` (the engine), `custom` (hand ports by dialect), `bytecode`, `full`, `print` |
| ODS, verifier, translation, lit, check | `arbace.mlir.ods` (the table's generator over `arbace.tablegen`, MLS6), `arbace.mlir.linalg-yaml` (MLS17), `arbace.mlir.verify`, `arbace.mlir.preds` (MLS7's table), `arbace.mlir.llvm` (§9), `arbace.mlir.lit`, `arbace.mlir.check`, `arbace.mlir.m2g` (`arbace/mlir/`) |
| FileCheck | `arbace.filecheck` (`arbace/filecheck.ae`), shared |
| engine | `go/arbace/mliri` (Go forms, hand-written, a light driver): `generic` (its parser), `values`, `ops/*` by dialect, `runner` (the utilities) |
| table | `mlir/ods.edn` (generated, committed, checked by regeneration) |
| records | `test/mlir/` (`corpora.edn` naming the shared tarball pin, `essential-*.txt`, `{read,eval,aot,print}-results.edn`, `divergences{,-read,-aot,-print}.edn`, `controls*.edn`, `records/` for the oracle packs) |
| commands | `bin/repr-mlir read\|print\|roundtrip\|check\|ods gen\|ods check\|ods oracle`, `bin/mliri run\|check\|check --aot\|divergences`, `bin/filecheck` (the shared judge's command and its self-check); Makefile `mlir-*` |
| spec | `doc/mlir/SPEC.md` (the forms), `doc/mlir/MLIRI.md` (the engine) |

### 12.2 Keys (MLS21)

All the paths in `arbace_crop_paths` (`bin/lib/version.bash`): `arbace/repr/mlir*`, `arbace/mlir/`, `go/arbace/mliri*`,
`bin/lib/{repr-mlir,mliri}`, with `mlir/` and `test/mlir/` outside every key. No key moves, and
`test/gate/gate-key-crops-test.bash` proves it. `arbace/filecheck.ae` and a moved `arbace/tablegen.ae` are not crop-only
once the LLVM and asm crops require them. Their keys are those crops' (both in `arbace_crop_paths` already), so still no
executable key moves.

### 12.3 The row (at ML11; §13)

`test/reap/cells.edn` gains `:mlir` ("MLIR"), an intermediate row after WebAssembly's, with the four cells of §1 and readers
of the `[ID RESULT REASON]` kind. `test/crops/crops.edn` gains its crop (`:steps #"^(mlir|mliri)-"`, `:branches
#"^mac/mlir-"`, controls by family) and `test/crops/independence.edn` its five stages.

### 12.4 Gate steps (a GT9 fragment, `test/gate/crops/mlir.edn`)

On `[:stage0 :go]`, `:never-loads [arbace.j2g]`, the pin `test/mlir/corpora.edn`, every check with its negative control
(GTS81 (a)).

| step | phase | command (sketch) | memory, time (estimates) |
|---|---|---|---|
| `mlir-essential` | essential (`:essential-when-changed :mlir`), one chain | `bin/repr-mlir ods check --dialects core && bin/filecheck self-check --essential && bin/repr-mlir check --only test/mlir/essential-read.txt && bin/repr-mlir roundtrip --only test/mlir/essential-print.txt && bin/mliri check --only test/mlir/essential-eval.txt && bin/mliri check --aot --only test/mlir/essential-aot.txt` (about 40 read sections, 20 print files, 10 programs, 3 AOT programs cached by key) | 2-2.5 GiB (under GT9's 3), 2-3 minutes warm |
| `mlir-ods` | full | `bin/repr-mlir ods check` (the whole table regenerated, byte for byte) | 1.5 GiB, 3-5 min |
| `mlir-filecheck` | full | `bin/filecheck self-check` (llvm/test/FileCheck) | 0.5 GiB, 1 min |
| `mlir-read` | full | `bin/repr-mlir check`, `:parts` by test directory | 2 GiB, 10-20 min |
| `mlir-roundtrip` | full | `:full`, generic and canonical round trips and the parse-and-print `CHECK` lines, `:parts` | 2 GiB, 10-20 min |
| `mlir-bytecode` | full | the `.mlirbc` files and text→bytecode→text | 1 GiB, 1-2 min |
| `mlir-translate` | full | `test/Target/LLVMIR` both ways | 1.5 GiB, 3-6 min |
| `mliri-check` | full | the execution programs and the synthetic ones | 1.5 GiB, 3-8 min |
| `mliri-aot` | full | m2g, `:rotate` a seventh nightly | 2.5 GiB, 15-30 min whole |
| `mlir-tblgen-oracle`, `mlir-filecheck-oracle` (`mlir-oracle-live` with MLS18 (a)) | oracle | §11 | by hand |

Negative controls, one per family, as data in `test/mlir/controls*.edn`:

- **read**: a valid section judged against another section's `expected-*` list, and an invalid section with its expected
  line shifted by one. Both must fail.
- **print**: section A's `:full` print compared with section B's bytes, and A's canonical print matched against B's
  `CHECK` lines. Both must fail.
- **bytecode**: a `.mlirbc` with one byte flipped must not equal its print.
- **FileCheck**: llvm/test/FileCheck's own negative tests, and an MLIR input with one line deleted.
- **eval and AOT**: program A's output against B's `CHECK` lines, and a planted fault in mliri's `arith.addi` (an
  "inject" control, as a64i's) that the essential programs must catch.
- **translate**: section A's LLVM IR against B's `CHECK` lines.
- **ODS**: a table regenerated with one record's format edited must differ.

### 12.5 The budget (MLS20)

Half a crop's share, as LLVM IR's, the asm crops' and WebAssembly's: essential about 3 minutes, nightly about 30-40 minutes
with the AOT rotation, the clean run the whole (about 1.5 hours, estimate).

### 12.6 Licences

LICENSE.md's llvm-project section gains the MLIR files ported (paths named there, as the asm and C++ ports are named). XLA's
interpreter and xDSL are only read; a section is added only if code is converted.

## 13. The standing goal and when MLIR enters the scores

The user's goal since 2026-11-21 is 100 on every crop's completeness and independence (memory: goal-comain). Today
`test/crops/scores.edn` records 100 on all three for every crop but Rust's independence (0.8). crops-score scores every crop
listed in `test/crops/crops.edn`, and `bin/reap` judges every row of `test/reap/cells.edn`. A crop with no REAP row, or a
cell with no check yet, counts 0 and is flagged (doc/CROPS-SCORE.md, "Completeness"). Adding MLIR at ML1 would therefore
show a crop at 0, and the goal would be unmet until about ML11. Completeness is measured on the recorded corpora, so 100 for
MLIR means every recorded case of the tier passes or is n/a by a decision. The tier's choice (MLS3) is the honest lever.
Out-of-scope dialects are not recorded, rather than counted out.

**Recommended (MLS2 (a))**: build ML1-ML10 on a branch line (`mac/mlir-*`), its scores printed apart from the branch
(`bin/crops-score --ref mac/mlir-...`, or `--input` with the row's cell records, as Python's were). Add `:mlir` to
`cells.edn` and `crops.edn` at ML11, in one commit, once its four cells are checked with none failing and each non-pass in
a class, so that it enters at or near 100. The alternatives are to enter at ML1 and accept a visible 0 that tracks the work,
or to add a `:status :building` to `crops.edn` that keeps a crop out of the goal's mean (a crops-score change). The choice is
the user's.

## 14. Plan (ML1-ML11)

Working days, as the other surveys give them. Each milestone ends with its check green and its records written. Memory: every
step stays light, under 3 GiB, on stage 0 and TamaGo's go. No heavy lock is needed, and nothing re-seeds.

| milestone | content | exit criteria (measurable) | days |
|---|---|---|---:|
| **ML1** the spec and the corpus | `doc/mlir/SPEC.md` (the forms); `test/mlir/corpora.edn` on the shared tarball pin; the section splitter; the RUN-line classifier (§10's kinds, per section); `bin/repr-mlir corpus` | the tier's 1,136 files and 9,337 sections listed with their kind; the classifier's counts recorded | 2-3 |
| **ML2** ODS | `arbace.asm.tablegen` moved to `arbace.tablegen` (MLS6, asm's table regenerated byte for byte as the proof; deferred at ML2, made at queue 633: "As built: MLS6 (a)" in doc/mlir/ODS.md); what MLIR's `.td` need; `arbace.mlir.ods` and `mlir/ods.edn`; the Linalg YAML port (MLS17); `ods oracle` against llvm-tblgen `--dump-json` | **the records of the 308 files that read alone equal to llvm-tblgen's, field for field**; the 81 named ops' records made from the YAML; `ods check` byte for byte | 4-7 |
| **ML3** the generic syntax | the lexer, the generic grammar, builtin types, attributes, affine, locations, aliases, resources, opaque dialect attributes and types; `:full`; generic print | **every section of the tier read in generic or opaque form and printed `:full` byte for byte**; generic re-read equal | 5-8 |
| **ML4** custom syntax | the format engine (op, attribute and type formats), type inference from traits, segment sizes, `prop-dict`; hand ports of the core's 46 custom parsers, 22 custom directives, builtin and core dialect attribute and type syntaxes | **every core section read with its custom ops structured** (no opaque op of a registered core dialect); canonical print re-read equal | 8-14 |
| **ML5** FileCheck and lit | `arbace.filecheck` (whole), `arbace.mlir.lit` (§6.2), `bin/filecheck self-check` | **llvm/test/FileCheck's 90 files by their lit verdicts**; the oracle pairs by hand equal to the host's FileCheck | 4-6 |
| **ML6** the verifier | structure, dominance, symbols; the ODS invariants with MLS7's predicate table (the core's predicates); traits; the core's 148 hand verifiers; `-verify-diagnostics` matching | **the tier's valid sections verify; its read-level `expected-*` sections give every diagnostic at its line with its text**; the rest classed | 8-14 |
| **ML7** the print cell | canonical names and aliases (`getAsmResultNames` ports), elision; the bytecode reader and writer (v6) | **the parse-and-print files' `CHECK` lines pass on the canonical print**; the 34 `.mlirbc` byte for byte | 6-10 |
| **ML8** mliri | the engine (§7) for the core tier, the runner utilities, the synthetic generator | **the 117 core programs by their `CHECK` lines, none failing, each non-pass classed**; the synthetic programs | 10-18 |
| **ML9** translation | `arbace.mlir.llvm` both ways for the core; llvm-only modules on llvmi | **`test/Target/LLVMIR`'s export sections by their `CHECK` lines on repr/llvm's print**, the import files likewise; the 23 `test/mlir-runner` programs on llvmi | 6-10 |
| **ML10** m2g | the AOT generator from mliri's cases; llvmi `--aot` for llvm-only modules | **the eval programs at AOT equal to eval** | 7-12 |
| **ML11** the row | `cells.edn`, classes, controls, the fragment, `crops.edn`, `independence.edn`, Makefile, the budget measured (`bin/gate --costs`), AGENDA | `bin/reap`: four cells checked, none failing; `bin/crops-score --crop mlir` at its target | 2-3 |
| *ML12* (optional) sparse tensors, async, transform | sparse_tensor's formats and runtime in mliri; async; the rest of the integration corpus | the about 100 sparse CPU programs | 8-14 |
| *ML13* (optional) the lowering | Arbace's port of the passes of §8.1 (2), with the dialect conversion framework, the greedy driver and one-shot bufferization; `test/Conversion`'s core files at a lowering level beside the row | the integration programs through the lowering and llvmi equal to mliri; the core conversions' `CHECK` lines | 20-40 |
| *ML14* (optional) the oracle build | §3.3, with the user's approval (packages, disk, a night slot); the packs; host `:mlir` | the packs recorded and verified | 2-3 |

**Total ML1-ML11: about 62 to 105 working days**, or about 70 to 115 with re-estimates and the classing tail. Read and print
(ML1-ML7) take about 37-62 of them. With ML12 and ML13 the total is about 90 to 160. The least known are ML4's tail (how many
dialect attribute and type syntaxes the core's tests touch through other dialects: transform's types appear in Linalg's and
Vector's tests), ML6's predicate table, and ML8's float printing. Re-estimate at ML4's end.

Tier 2 (read and print for every dialect) after the row is mostly ODS-driven: a dialect with declarative formats costs
little beyond its attributes, types and verifiers. Estimate 1-3 days per mid-size dialect and more for SPIR-V, LLVM's
intrinsics, OpenMP and the GPU dialects.

**Sonnet and Opus** (the user's split): Sonnet for ML1, ML3's builtin grammar, ML5's lit, ML7's bytecode tables, ML11, the
hand ports of declarative-adjacent custom directives, and the synthetic generator. Opus for ML2's TableGen extensions, ML4's
format engine and type inference, ML5's FileCheck matching core (`-DAG`, variables, `-LABEL` partitions), ML6's predicate
table and dominance, ML8's engine (vector and linalg semantics, floats), ML9 and ML10.

**Re-seed needs**: none. Every path is crop-only (§12.2).

## 15. Proposals (MLS1-MLS22)

Each with options, the recommended one named.

- **MLS1 The row.** (a) one intermediate crop `:mlir`, its own REAP row after WebAssembly's; (b) a part of LLVM IR's row (the
  llvm dialect); (c) no row, a tool beside the LLVM crop. *Recommended: (a)*: the subject is a multi-dialect IR with its own
  suite, of which LLVM IR is one dialect.
- **MLS2 When MLIR enters `cells.edn` and `crops.edn`.** (a) at ML11, in one commit, once the four cells are checked with
  none failing; scored apart before that (`--ref` on its branch, `--input`); (b) at ML1, a visible 0 that tracks the work;
  (c) a `:status :building` in `crops.edn` outside the goal's mean (a crops-score change). *Recommended: (a)*: the standing
  goal stays met, and the row enters near 100 (§13).
- **MLS3 The corpus's scope.** (a) tiers: the core tier for all four cells (§10), then tier 2, read and print for every
  dialect, after the row; target hardware runs (GPU runtimes, SVE, SME, AMX) never recorded on amd64; out-of-scope dialects
  not recorded rather than counted n/a; (b) every file at once. *Recommended: (a)*.
- **MLS4 The forms.** (a) the generic IR as forms, one vocabulary for the generic text, the custom text and the bytecode,
  with the custom-or-generic choice and spellings in `:full` (§4.2); (b) each dialect's custom syntax as forms. *Recommended:
  (a)*: (b) is one grammar per op, and the generic structure is what every MLIR tool shares.
- **MLS5 Where the custom syntax comes from.** (a) ODS read by Arbace's TableGen into a committed table, checked by
  regeneration, the declarative formats interpreted by a format engine (no code generation), llvm-tblgen `--dump-json` the
  oracle by hand; (b) a hand-written grammar per op; (c) llvm-tblgen's JSON committed (a host tool's output: independence
  0.5). *Recommended: (a)*.
- **MLS6 Sharing the TableGen.** (a) `arbace.asm.tablegen` moved to `arbace.tablegen`, asm's requires updated and its table
  regenerated byte for byte as the proof; (b) MLIR requires `arbace.asm.tablegen` as it is; (c) a copy. *Recommended: (a)*,
  at ML2.
  **As built: MLS6 (a)** (deferred at ML2; made at queue 633, track M, branch `mlir2-M-tablegen` from mlir2-1208 063184d1c;
  doc/mlir/ODS.md, "As built: MLS6 (a)"). `arbace/tablegen.ae` (`arbace.tablegen`) is the one TableGen of the assembly and MLIR
  crops, and every table its nine requiring namespaces make regenerates byte for byte:
  - asm: amd64's, arm64's and riscv64's tables and `asm/amd64/backend.edn`;
  - MLIR: `mlir/ods.edn`, the directives, `mlir/llvm-intrinsics.edn`, `mlir/llvm-import-intrinsics.edn` and bytecode's four
    td tables.
  The only exceptions are two header lines that name the generator's namespace, regenerated: `asm/amd64/backend.edn:2` and
  `mlir/llvm-import-intrinsics.edn:3`. The file joins `bin/lib/version.bash`'s `arbace_crop_paths` (and its mirrors) and both
  crops' `:crop-paths`. gate_key moves (from `7ba746101d6c14baf188` to `dc7ec7c8bd0f44f34299`: `bin/lib/version.bash`,
  `arbace/j2g/embed.ae`), so it lands in a key window.
- **MLS7 ODS's C++.** (a) a reviewed table mapping each C++ predicate the tier uses (of 2,042 distinct `CPred`s) to an
  Arbace predicate, an unmapped one a classed refusal; hand ports of the core's 148 verifiers, 46 custom parsers and 22
  custom directives, each citing its source; (b) MLIR's C++ compiled by Arbace's C++ crop (cppi), out of reach now (§3.5).
  *Recommended: (a)*.
- **MLS8 FileCheck.** (a) a whole port of `llvm/lib/FileCheck` as the shared `arbace.filecheck`, checked by
  `llvm/test/FileCheck` and against the host's FileCheck by hand, the LLVM and asm crops moved onto it when next touched; (b)
  a subset for MLIR as the other crops have. *Recommended: (a)*: MLIR's tests use every directive, and the port turns the
  LLVM crop's no-verdict cases into own verdicts.
- **MLS9 lit.** (a) a RUN-line interpreter for MLIR's subset (§6.2), the tools mapped to Arbace's verbs, an unmapped option
  no own verdict at that level; (b) lit ported whole. *Recommended: (a)*.
- **MLS10 What eval owes.** (a) programs: the integration programs, `test/mlir-runner` and the synthetic corpus; the pass
  tests' inputs read and printed, their `CHECK` lines (MLIR's transformations) out of the row; (b) the pass tests too, through
  a port of MLIR's passes. *Recommended: (a)*; (b) as ML13, a level beside, if wanted.
- **MLS11 mliri's route and shape.** (a) at the program's own level, as a Go-forms light driver fed repr/mlir's generic print,
  with XLA's interpreter and xDSL's as references; (b) in Arbace namespaces on stage 0 (llvmi's way); (c) the test's pipeline
  first, then the llvm dialect. *Recommended: (a)*.
- **MLS12 The llvm dialect and translation.** (a) llvm-only modules translated to LLVM forms and run by llvmi (and llvmi
  `--aot`); mliri native on the llvm dialect only for mixed modules; `test/Target/LLVMIR` counted in read and print; (b) mliri
  native for all of it; (c) translation as a level beside the row, not counted. *Recommended: (a)*.
- **MLS13 AOT.** (a) m2g, generated from mliri's cases, built by TamaGo's go; llvm-only modules by llvmi `--aot`; (b) MLIR's
  own path, Arbace's port of the lowering passes, then translation and llvmi `--aot`; (c) to C forms. *Recommended: (a)* for
  the row, (b) as ML13.
- **MLS14 The read judge's messages.** (a) required, as `-verify-diagnostics` checks them, because the tests state them; (b) a
  level beside, acceptance alone counted. *Recommended: (a)*.
- **MLS15 The canonical print's judge.** (a) the parse-and-print tests' `CHECK` lines by arbace.filecheck, generic and custom
  re-read equal, `:full` bytes; mlir-opt's canonical text only an oracle pack; (b) mlir-opt's prints recorded as packs and
  judged at check time (independence 0.5). *Recommended: (a)*.
- **MLS16 Bytecode.** (a) in the read and print cells from ML7 (reader v0-v6, writer v6, `.mlirbc` byte for byte); (b) after
  the row. *Recommended: (a)*.
- **MLS17 Linalg's named ops.** (a) a port of `mlir-linalg-ods-yaml-gen` (1,280 lines) making their records from the YAML, as
  MLIR's build does; (b) the generated `.td` taken from an oracle build (ML14) and committed (a toolchain's output).
  *Recommended: (a)*.
- **MLS18 The oracle tier.** (a) mlir-opt, mlir-translate and mlir-runner built from the pinned tarball (§3.3: cmake and
  samurai installed, about 15 GB of disk, a night slot), host `:mlir`, the packs; (b) only the present tools now (llvm-tblgen,
  FileCheck), the build when the user wants it. *Recommended: (b)*, (a) after ML8 if the user approves.
- **MLS19 Names.** (a) `repr/mlir` (`bin/repr-mlir`, `arbace.repr.mlir`), `mliri` (`bin/mliri`, `go/arbace/mliri`), `m2g`,
  `arbace.mlir.*`, `arbace.filecheck` (`bin/filecheck`); (b) `mlri` for the engine. *Recommended: (a)*: the crops' pattern,
  language name plus `i`, as llvmi.
- **MLS20 The budget.** (a) half a crop's share, as LLVM IR's, the asm crops' and WebAssembly's; (b) a full share.
  *Recommended: (a)*.
- **MLS21 The keys.** (a) every path in `arbace_crop_paths`, no key moving (§12.2); (b) embedded in the executable later, at a
  key window, if a REPL user of MLIR wants it compiled in. *Recommended: (a)*.
- **MLS22 Sparse tensors and the rest of the integration corpus.** (a) after the row (ML12); (b) in the row from ML8.
  *Recommended: (a)*: about 100 programs and their own runtime, the largest single block of the execution corpus.

## 16. What to decide first

1. **MLS1, MLS2, MLS3**: the row, when it enters the scores, its tier.
2. **MLS4, MLS5, MLS6**: the forms and ODS (the spec and ML2 wait on them).
3. **MLS8**: the shared FileCheck (it is the judge of three cells).
4. **MLS10, MLS11, MLS13**: what eval owes, mliri's route, AOT's route.
5. **MLS18**: whether the oracle build is wanted at all.

## 17. Risks

- **The C++ in ODS.** The predicate table (MLS7) and the hand verifiers are where Arbace's MLIR can silently disagree with
  MLIR's. The read judge's messages catch much of it. The oracle build (ML14) would catch the rest by crossed checks.
- **The canonical print's details.** Name hints, alias choices and elision rules are spread over C++ hooks. Byte-exact
  `CHECK` lines (`-NEXT`, `-SAME`, `--match-full-lines`) find every slip, which is good for honesty but costly. Tests that
  check names generated by hooks of out-of-tier dialects are classed.
- **Version churn.** MLIR changes its syntax often (properties, `dense_resource`, the bytecode version, op renames). The crop
  is pinned to 23.1.5. A re-pin is a milestone of its own, with the table regenerated and the deltas classed.
- **Floats.** `vector.print` and `printMemref` print floats through C++ streams. The exact rules (precision, `nan`, `inf`,
  `-0`) must be ported, not guessed.
- **Breadth creep.** 48 dialects, 2,607 ops. The tiers (MLS3) and recording only what is in scope keep completeness
  meaningful. Tier 2 is open-ended.
- **The test dialect.** 455 test files use `test.*` ops, whose semantics are C++ in `test/lib`. At read and print only their
  ODS formats are needed. Their behaviour is not owed (the pass tests are out).
- **FileCheck's regex dialect.** LLVM's `Regex` is POSIX ERE with extensions. Arbace's regex engine (Java's, through jrt)
  differs. The port must translate the patterns as FileCheck reads them. The oracle pairs check this.

## 18. Sources

- `llvm-project-23.1.5.src.tar.xz` (llvmorg-23.1.5, commit `392dfff97d29b59d77e5cac6d4b6ef2585fe7117`, SHA-256
  `fb50b1eac93ddeb3aa8dab4cfe324dff74f4a9c2bdee6160c9e36188f8d06a6e`; `test/cpp/corpora.edn`'s `:llvmorg-23.1.5`), read in
  place from the worktree's extraction: `mlir/docs/{LangRef,BytecodeFormat}.md`,
  `mlir/docs/DefiningDialects/{Operations,AttributesAndTypes,Assembly}.md`, `mlir/include/mlir/IR/{OpBase,BuiltinOps,
  BuiltinTypes,BuiltinAttributes,BuiltinDialectBytecode}.td`, `mlir/include/mlir/Bytecode/Encoding.h`,
  `mlir/include/mlir/Dialect/**/*.td`, `mlir/include/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yaml`,
  `mlir/lib/AsmParser/*`, `mlir/lib/IR/{AsmPrinter,Diagnostics,Verifier,Dominance}.cpp`, `mlir/lib/Bytecode/{Reader,Writer}/*`,
  `mlir/lib/Support/ToolUtilities.cpp`, `mlir/lib/Tools/mlir-opt/MlirOptMain.cpp`, `mlir/lib/ExecutionEngine/*`,
  `mlir/lib/Target/LLVMIR/`, `mlir/lib/Conversion/`, `mlir/tools/mlir-tblgen/*`,
  `mlir/tools/mlir-linalg-ods-gen/mlir-linalg-ods-yaml-gen.cpp`, `mlir/test/**` (counted), `mlir/test/lit.cfg.py`,
  `mlir/test/Integration/lit.local.cfg`, `mlir/test/lib/Dialect/Test/*.td`, `llvm/lib/FileCheck/*`, `llvm/test/FileCheck/*`
  (counted), `llvm/docs/CommandGuide/FileCheck.rst`, `llvm/docs/TableGen/ProgRef.rst`.
- The host's `/usr/lib/llvm23/bin/llvm-tblgen` 23.1.6 (`llvm23-23.1.6-r0`), `--dump-json -I mlir/include` over the 336 `.td`
  files of `mlir/include` (308 read alone).
- Sourcegraph (anonymous, read-only): `repo:^github\.com/openxla/xla$ file:mlir_interpreter/dialects/ type:path` and
  `repo:^github\.com/xdslproject/xdsl$ file:^xdsl/interpreters/ type:path`, the file lists only.
- marmot (`github.com/Gaurav-Gosain/marmot`, commit `2b5f838622d096c6d9c99053614e4d75cfcb6cb8`, no LICENSE), read only
  in the main session's shallow clone `.tmp/prior-art/marmot` (never built or run): `README.md`, `internal/mlir/mlir.go`,
  `backend/include/marmot/Dialect/Go/*.td`, `backend/tier0/test/*.mlir` (looked at, not counted or taken).
- This repo at `mac/next` `7ee3e80f4`: the files named in the Status paragraph.

## Appendix A: the scratch

In the worktree's `.tmp/` (gitignored, kept until the branch is removed):

- `.tmp/mlir/llvm-project-23.1.5.src/{mlir,llvm/lib/FileCheck,llvm/test/FileCheck,llvm/docs/...}`: the extraction (`tar
  -xJf ... llvm-project-23.1.5.src/mlir`, about 5 s).
- `.tmp/scripts/classify.py` (`python3 -I classify.py MLIRDIR core`): each test file's RUN lines (continuations joined), the
  file's kind (execute, translate, pass with diagnostics, pass, diagnostics, parse and print, other) and the `CHECK` line count.
  A pass is an `mlir-opt` option outside a list of non-pass options, so the kinds are approximate.
- `.tmp/scripts/ops.py` and the inline Python over `.tmp/mlir/json/*.json` (llvm-tblgen's `--dump-json` of each `.td`): ops by
  dialect, with `assemblyFormat`, `hasCustomAssemblyFormat`, `hasVerifier`, `hasFolder` and `hasCanonicalizer`, deduplicated
  by (dialect, name), and the distinct `CPred` expressions.
- Shell counts (`grep`, `find`, `wc`) for the sections (`// -----`), directives, RUN-line options, integration programs by
  their RUN lines' requirements, and the sizes of sources.
