# ML9: the llvm dialect translated to LLVM IR (as built, first part)

Queue 633, track Q (MLIR burst 2), 2026-12-08, branch `mlir2-Q-translate`. Plan: doc/mlir/MLIR-SURVEY.md §9, §14 ML9,
MLS12 (a). This note covers what is built. The survey is the plan and is not edited here.

## What it is

`mlir-translate -mlir-to-llvmir` for the llvm dialect. Every port is from llvm-project at llvmorg-23.1.5, the pin
(`.tmp/mlir/src/llvm-project-23.1.5.src/`). The translation works in three steps:

1. A section's forms, as arbace.repr.mlir reads them, become an LLVM module as data (`arbace.mlir.llvm`, `arbace.mlir.llvm.ir`).
2. The module becomes repr/llvm's forms plus a `:full` layer whose gaps are AsmWriter's (`arbace.mlir.llvm.writer`).
3. repr/llvm's `print-full` prints the text.

repr/llvm (`arbace.repr.llvm`, another crop's code) is used and not changed. Nothing of it needed a change.

| Namespace | File | What it ports |
|---|---|---|
| `arbace.mlir.llvm` | `arbace/mlir/llvm.ae` | See "arbace.mlir.llvm" below. |
| `arbace.mlir.llvm.ir` | `arbace/mlir/llvm/ir.ae` | The types and constants. See "arbace.mlir.llvm.ir" below. |
| `arbace.mlir.llvm.writer` | `arbace/mlir/llvm/writer.ae` | `llvm/lib/IR/AsmWriter.cpp`. See "arbace.mlir.llvm.writer" below. |
| `arbace.mlir.llvm.tool` | `arbace/mlir/llvm/tool.ae` | The mlir-translate driver of `arbace.mlir.lit`'s tool table. See "arbace.mlir.llvm.tool" below. |

### arbace.mlir.llvm

From `mlir/lib/Target/LLVMIR/ModuleTranslation.cpp`:
- `translateModuleToLLVMIR`, `prepareLLVMModule` (the module's dialect attributes, `llvm.ident`, `llvm.commandline`,
  `llvm.dependent-libraries`);
- the globals, aliases, ifuncs and comdats (`convertComdats`);
- `global_ctors` and `global_dtors` (`appendToGlobalArray`, from `llvm/lib/Transforms/Utils/ModuleUtils.cpp`);
- the function signatures with their attributes: passthrough, the int kinds, allocsize, vscale_range, memory effects,
  `denormal_fpenv` (`DenormalFPEnv::print`), frame pointer, target cpu and features, uwtable, the kernel attributes'
  metadata, `function_entry_count`, CodeView;
- the bodies: blocks in dominance order and the phi nodes connected after;
- `getLLVMConstant`, with dense and complex constants and the float types through `arbace.repr.mlir.apfloat`;
- the module flags, `llvm.linker_options` and `named_metadata`;
- the access groups, alias scopes (`getOrCreateAliasScope`), TBAA (`createTBAAMetadata`) and dereferenceable metadata;
- `convertUnresolvedBlockAddress`.

From `mlir/lib/Target/LLVMIR/LoopAnnotationTranslation.cpp`: the loop annotations, without their locations.

From `mlir/lib/Target/LLVMIR/TypeToLLVM.cpp`: the types.

From `mlir/lib/Target/LLVMIR/Dialect/LLVMIR/LLVMToLLVMIRTranslation.cpp` and the builders in
`mlir/include/mlir/Dialect/LLVMIR/LLVMOps.td`, the llvm dialect's operations:
- arithmetic, casts and compares with their flags;
- load and store with their attachments;
- getelementptr;
- call and invoke with argument and result attributes;
- branches, switch and indirectbr;
- atomicrmw, cmpxchg and fence with sync scopes;
- `inline_asm`;
- `blockaddress` and `blocktag`;
- `llvm.mmra`;
- branch weights.

### arbace.mlir.llvm.ir

- Types and the default DataLayout's sizes and alignments, from `llvm/lib/IR/DataLayout.cpp`.
- Constants uniqued as in `llvm/lib/IR/Constants.cpp`.
- IRBuilder<TargetFolder>'s folds, from `llvm/include/llvm/Analysis/TargetFolder.h` and `llvm/lib/IR/ConstantFold.cpp`:
  - the binary operators, casts, compares and select of simple constants;
  - insertvalue and extractvalue;
  - freeze is never folded.
- The attribute order: `llvm/lib/IR/Attributes.cpp`'s `AttributeImpl::cmp`.
- Constant spelling: `AsmWriter.cpp`'s `writeConstantInternal`.

### arbace.mlir.llvm.writer

From `llvm/lib/IR/AsmWriter.cpp`:
- SlotTracker: the local slots, numbered before the print so that a blockaddress can name a block of another function, then
  attribute groups (globals' then functions') and metadata slots.
- AssemblyWriter's layout:
  - comdats as the global objects' SetVector, the functions' first;
  - `; preds =` at column 50;
  - `; Function Attrs:`;
  - named metadata, the module flags at their creation point.

### arbace.mlir.llvm.tool

`MlirTranslateMain.cpp`'s driver as a tool of `arbace.mlir.lit`'s table. It covers `-split-input-file` as
`splitAndProcessBuffer` does (`mlir/lib/Support/ToolUtilities.cpp`) and a chunk's error on stderr with status 1.

## The verb and the record

- `bin/repr-mlir translate FILE [--split-input-file]`: the LLVM IR on stdout. A construct the port does not take yet is refused,
  with status 3.
- `bin/repr-mlir translate check [--record] [--only F,...] [--no-files] [--no-controls] [--outputs DIR] [--part K/N --save OUT]
  [--judge OUT...]`: the check, `test/mlir/translate_check.ae`. Make target: `make mlir-translate-check` (with `RECORD=1`).

The check's level is the files of `test/Target/LLVMIR` whose RUN lines pipe `mlir-translate -mlir-to-llvmir %s` (with or without
`-split-input-file`) into FileCheck: 285 files. Two verdicts go to `test/mlir/translate-results.edn`:
- each section's: its output judged by `arbace.filecheck` against the section's own CHECK lines;
- each file's: lit's run (`arbace.mlir.lit`, with `arbace.mlir.llvm.tool` as mlir-translate).

Every non-pass is in a class of `test/mlir/divergences-translate.edn` (goi's format).

### DECISION 633-Q1: refuse, never print a partial module

When a construct is not ported, the translation refuses with no verdict. Each refusal is classed by what blocks it:

| Class | Kind |
|---|---|
| `:reader` | deferred |
| `:other-dialects` | deferred |
| `:data-layout` | deferred |
| `:debug-info` | deferred |
| `:folding` | deferred |
| `:intrinsics` | deferred |
| `:llvm-constructs` | deferred |
| `:cross-section-checks` | design |
| `:no-check-lines` | na |

The alternative was to print what is translated and let FileCheck fail. That would mix "wrong" with "not done" and hide real
failures.

### DECISION 633-Q2: sections by their own CHECK lines, files by lit

A section's verdict is judged against its own lines. The file's verdict is lit's. openmp-llvm.mlir#81-84 split one test's
CHECK lines across five chunks, with `// -----` inside comments, so their section verdicts are the `:design` class
`:cross-section-checks`.

### The negative controls

The controls are data, in `test/mlir/controls-translate.edn`. There are ten, and all ten hold.

Five positive controls must pass: nsw_nuw#0, comdat#0, llvmir#1, ifunc#0, loop-metadata#0.

Five negative controls must fail:

| Control | Kind | What it does |
|---|---|---|
| `:wrong-instruction` | broken rule | `arbace.mlir.llvm/*broken*` `:instruction-mapping`: add↔sub, and→or |
| `:wrong-linkage` | broken rule | `:linkage`: internal↔private, external→weak |
| foreign checks | a section's output against another's CHECK lines | llvmir#1 against #2 |
| foreign checks | same | ifunc#0 against alias#0 |
| foreign checks | same | loop-metadata#0 against #1 |

## Measured (2026-12-08, mlir2-Q-translate after merging mlir2-1208 c561349be)

**Sections: 707.**

| Result | Count |
|---|---|
| pass | 185 |
| fail | 4 (openmp-llvm#81-84, `:cross-section-checks`) |
| unchecked | 5 |
| refused | 513 |

Of the 707, 235 are not blocked by another dialect, the reader or DLTI. Of those 235, 185 pass.

**Files: 285.**

| Result | Count |
|---|---|
| pass | 31 |
| refused | 254 |

**Non-passes by class**, rows of sections and files together:

| Class | Rows |
|---|---|
| other-dialects | 626 |
| data-layout | 66 |
| debug-info | 27 |
| reader | 25 |
| intrinsics | 12 |
| folding | 6 |
| llvm-constructs | 5 |
| no-check-lines | 5 |
| cross-section-checks | 4 |

**Time and memory.** A plain run (files and controls) takes 21-22 s inside the check and 28 s wall, plus the guard's wait for
a slot. `--record` takes 25.9 s. Peak RSS is 1.37 GB (1,371,000 KB), under GOMEMLIMIT=2500MiB on stage 0.

**The oracle, by hand.** Host LLVM 23.1.7, /usr/lib/llvm23/bin. Pinned sources win.
- `llvm-as` accepted all 194 outputs of the run (the pass, fail and unchecked sections).
- `llvm-dis` printed all 194 back identical, apart from the ModuleID and source_filename lines.
- An earlier run found one difference, the comdats' order (StringMap order assumed), now fixed to AsmWriter's SetVector.
- `llvm-as` adds a triple's default datalayout (amdgcn) to an output that has none. That is llvm-as, not a divergence.
- No 23.1.7-vs-pin difference was met.

## Limits known

- Metadata attachments print in the order of the fixed kind table, `md-kind-order`, which is LLVM's fixed kinds. A custom kind
  registered at first use in LLVM sorts after them here, in the table's place. No test met a difference.
- The data layout is LLVM's default unless the module's `llvm.data_layout` string names one. `dlti.dl_spec` is refused
  (`translateDataLayout` is not ported).
- No verifier runs on the produced module. MLIR's own verifier errors come from `arbace.mlir.verify` (track M), not here.

## What is left (where the next part starts)

1. Debug info, `DebugTranslation.cpp`: 27 rows.
   - DISubprogram and DILocation on functions and instructions;
   - DIGlobalVariableExpression on globals;
   - the `#dbg` records of `llvm.intr.dbg.*`;
   - loop annotation locations.
2. Intrinsics: 12 rows.
   - The covered ones include noalias.scope.decl, memcpy, copysign, vastart and matrix.column.major.load.
   - What is needed: the intrinsic declarations with Intrinsics.td's attributes and overload mangling, generated from
     mlir/ods.edn (track H) when it carries the intrinsic names and overload positions.
3. Folding: 6 rows.
   - GEP over constants (ConstantFolding.cpp's canonicalisation to i8);
   - binary operators over constant expressions.
4. llvm-constructs: 5 rows.
   - operand bundles;
   - dense_resource;
   - the byte type;
   - `ensureDistinctSuccessors`.
5. `translateDataLayout`: 66 rows. Every one is also blocked by omp.
6. The other dialects' `LLVMTranslationDialectInterface`s: OpenMP with OpenMPIRBuilder, NVVM, ROCDL, Arm*, AMX, X86, VCIX,
   XeVM, GPU, Ptr. The bulk of the rows.
7. The import direction (`--import-llvm`) is later work.
