# ML9's import: LLVM IR to the llvm dialect (as built, first and second parts)

Queue 633, track R. `mlir-translate -import-llvm` as a hand port of MLIR's importer at the pin llvmorg-23.1.5
(`llvm-project-23.1.5.src.tar.xz`, `test/mlir/corpora.edn`), judged by `mlir/test/Target/LLVMIR/Import`'s own CHECK lines.
ML9's other half, the llvm dialect to LLVM IR, is track Q's (doc/mlir/TRANSLATE.md); this one copies its patterns (the
refusal, the record, the controls) and edits none of its files.

## What it is

An `.ll` text is read by repr/llvm (`arbace.repr.llvm.read`, used and not changed), its forms made the module LLParser would
build, that module walked as `ModuleImport` walks it into ops of the llvm dialect (mutable op atoms), and the module printed by
repr/mlir's printer (`arbace.repr.mlir.asmprinter`). No MLIR or LLVM tool runs: the judges are the test's own CHECK lines
(`arbace.filecheck`), its `-verify-diagnostics` expectations, and lit (`arbace.mlir.lit`).

One namespace a concern, each citing its sources (`;; FILE: Class::method`) at llvmorg-23.1.5:

| Namespace | File | Ports |
|---|---|---|
| `arbace.mlir.llvm-import` | `arbace/mlir/llvm_import.ae` | `translateLLVMIRToModule`, the driver (`mlir/lib/Tools/mlir-translate/`, `ToolUtilities.cpp`'s split), the diagnostics' text and `-verify-diagnostics` (`mlir/lib/IR/Diagnostics.cpp`) |
| `.ir` | `llvm_import/ir.ae` | the module as LLParser builds it: types, constants uniqued as `Constants.cpp` does with `ConstantFold.cpp`'s folds, the slots, the data layout's sizes and alignments |
| `.types` | `llvm_import/types.ae` | `TypeFromLLVM.cpp` |
| `.build` | `llvm_import/build.ae` | `ModuleImport`'s mappings and an `OpBuilder` over op atoms; the diagnostics |
| `.datalayout` | `llvm_import/datalayout.ae` | `DataLayoutImporter.cpp` |
| `.constants` | `llvm_import/constants.ae` | constants, constant expressions, comdats, globals, aliases, ifuncs, ctors and dtors |
| `.attrs` | `llvm_import/attrs.ae` | function, argument and result attributes (`processFunctionAttributes`, `convertArgOrResultAttrSet`, LLParser's `parseMemoryAttr` and `upgradeMemoryAttr`) |
| `.insts` | `llvm_import/insts.ae` | `convertInstruction`, the table of `LLVMOps.td`'s mlirBuilders, `processFunction`, `-test-import-llvmir` (`TestFromLLVMIRTranslation.cpp`) |
| `.mdnode` | `llvm_import/mdnode.ae` | metadata as nodes; `diagMD`'s text (`AsmWriter.cpp`'s `SlotTracker` numbering) |
| `.metadata` | `llvm_import/metadata.ae` | TBAA, alias scopes, access groups, the module flags, linker options, dependent libraries, ident, command line; `LLVMIRToLLVMTranslation.cpp`'s metadata kinds |
| `.loops` | `llvm_import/loops.ae` | `LoopAnnotationImporter.cpp` |
| `.intrinsics` | `llvm_import/intrinsics.ae` | `LLVMImportInterface::convertIntrinsic`, `convertUnregisteredIntrinsic`, `convertIntrinsicArguments`, `convertValue`'s `MetadataAsValue` and `convertMetadataToAttr`, the default mlirBuilder of `LLVM_IntrOpBase`, `LLVM_ConstrainedIntr`'s, the matrix, masked and `noalias.scope.decl` builders, LLParser's declarations of intrinsics called undeclared, AutoUpgrade's attributes, remangling and masked upgrade |
| `.intrinsics-gen` | `llvm_import/intrinsics_gen.ae` | `LLVMIRConversionGen.cpp`'s `emitConvertibleIntrinsics`, `CodeGenIntrinsics.cpp` and `IntrinsicEmitter.cpp` (an intrinsic's properties and `Intrinsic::getAttributes`), run by Arbace's TableGen |

The intrinsic table `mlir/llvm-import-intrinsics.edn` is generated from the pinned `.td` files (`Intrinsics.td` with the
targets', `LLVMIntrinsicOps.td`, `NVVMOps.td`): 16,423 intrinsics in `arbace.repr.llvm.intr-table`'s order (its names'
SHA-256 checked at load, the import refusing a table of other names), each one's attributes as one line of indices into 115
function sets and 43 argument sets; 292 registered conversions (213 of the LLVM dialect, 79 of NVVM; 236 by the default
mlirBuilder, 11 `LLVM_ConstrainedIntr`, 45 custom); the four `nvvm.barrier` intrinsics.

## The verb and the records

    bin/repr-mlir import FILE [OPTION...]          mlir-translate -import-llvm on FILE (status 3 and nothing printed on a refusal)
    bin/repr-mlir import check [--record] [--only FILE,...] [--no-files] [--no-controls] [--outputs DIR] [--refusals]
    bin/repr-mlir import intrinsics gen|check     the intrinsic table made afresh from the pinned .td files
    make mlir-import-check [RECORD=1]

`check` imports each section (`; // -----` chunks, as `-split-input-file` cuts them) and judges it by its own CHECK lines;
each file by lit with `arbace.mlir.llvm-import` as `mlir-translate`. The results are `test/mlir/import-results.edn`; every
non-pass falls in a class of `test/mlir/divergences-import.edn` (goi's format: `:id`, `:kind`, `:why`, `:decided`,
`:match`); the controls are `test/mlir/controls-import.edn`. A run fails on a row that differs from the record, an unclassed
non-pass, or a control that does not behave.

## Decisions

### DECISION 633-R1: refuse, never print a partial module

(a) Refuse what the port does not take, with the reason, and class the refusal (recommended, as built). (b) Print what is
imported and let FileCheck fail. (b) mixes "wrong" with "not done" and hides real failures. This is 633-Q1 (TRANSLATE.md) for
the import: a refusal throws, nothing is printed, the verb exits 3.

### DECISION 633-R2: debug info deferred

(a) Defer `DebugImporter.cpp` (the DI nodes as `#llvm.di_*` attributes, DILocations as fused locations, the debug records and
intrinsics, a global's `dbg_exprs`, a loop's start and end locations) to a part of its own, and refuse every construct that
needs it: `-mlir-print-debuginfo`, a debug record, a global's `!dbg`, a loop's DILocations (recommended, as built). (b) Drop
debug info and import the rest. (b) would pass sections whose output differs from upstream's in what their CHECK lines do not
look at. Class `:debug-info`, deferred.

### DECISION 633-R3: the intrinsic conversions generated, the custom builders by hand

(a) Generate the conversions from the pinned `.td` files by Arbace's TableGen into a committed table, checked afresh by
`import intrinsics check`; port the custom mlirBuilders by hand, those the corpus needs first, and refuse the rest
(recommended, as built). (b) Write the table by hand: 292 entries and 16,423 intrinsics' attributes, no check against the
sources. (c) Read the `.td` files at every run: 18 s and 1.7 GB a run. Ported by hand: `LLVM_NoAliasScopeDeclOp`, the four
matrix ops, the four masked memory ops; `LLVM_ConstrainedIntr`'s builder is recognised by the generator (its `numArgs` and
`hasRoundingMode` read back from the builder's text, which it requires to keep its shape). Refused: the NVVM special
registers' builder (28 ops, one shape: the default arguments plus the call's `range` return attribute), `nvvm.barrier`'s
(`LLVMIRToNVVMTranslation.cpp`), the debug intrinsics (633-R2). Class `:intrinsics`, deferred.

### DECISION 633-R4: DataLayout::parse's errors

(a) Refuse a layout string `DataLayoutImporter` cannot translate, as LLParser would report `DataLayout::parse`'s error first
(recommended, as built). (b) Port `llvm/lib/IR/DataLayout.cpp`'s validation and its messages. One section needs (b)
(`import-failure.ll#19`). Class `:datalayout-parse`, deferred.

### DECISION 633-R5: AutoUpgrade, the part the corpus needs

LLParser's `validateEndOfModule` runs `UpgradeCallsToIntrinsic` over every function. (a) Port its attributes
(`Intrinsic::getAttributes` replacing a declaration's), `remangleIntrinsicFunction` and `upgradeIntrinsicFunction1`'s masked
memory intrinsics of four arguments with `UpgradeIntrinsicCall`'s rewrite of their calls; leave the other upgrades by name
(recommended, as built: an older intrinsic name is imported under its own name). (b) Port `AutoUpgrade.cpp` whole (6,000
lines, most of them targets' upgrades no test here uses). The NVVM upgrades by name (`barrier0`, the older `mma` names) are
`nvvmir.ll`'s and wait with its builders.

## Classes

At the record (14:29:15Z): 60 non-passes, 0 unclassed.

| Class | Kind | Rows | Where |
|---|---|---|---|
| `:debug-info` | deferred (633-R2) | 55 | 46 sections, 9 files: `-mlir-print-debuginfo` 41 sections (debug-info.ll's 36, ignore-composite-type-elements.ll's 2, basic.ll, composite-type-fortran.ll, debug-info-records.ll), a debug record 2 (exception.ll#1, import-failure.ll#0), a global's `!dbg` 2 (global-variables.ll#15, #16), a loop's DILocations 1 (metadata-loop.ll#16) |
| `:intrinsics` | deferred (633-R3) | 2 | nvvmir.ll#0 and its file |
| `:datalayout-parse` | deferred (633-R4) | 1 | import-failure.ll#19 (its file is refused by its debug record first) |
| `:asserts` | n/a | 1 | incorrect-constexpr-inst-caching.ll: lit's feature `asserts` |
| `:no-checks` | n/a | 1 | global-variables.ll#13: no CHECK line |

basic.ll#0 has no debug metadata: it is refused only because its second RUN line prints the (all unknown) locations.

## Controls

16, all behaving at every run since 14:29:15Z.

- Positive (the section as it is must pass): instructions.ll#0, global-variables.ll#0, constant.ll#0, metadata-loop.ll#2,
  module-flags.ll#0, intrinsic.ll#0, intrinsic-unregistered.ll#0.
- Broken (imported with `arbace.mlir.llvm-import.build/*broken*` holding a rule, must fail): `:instruction-mapping` (add as
  sub) on instructions.ll#0, `:linkage` (internal as private) on global-variables.ll#0, `:type-width` (an integer one bit
  wider) on constant.ll#0, `:intrin-name` (an unregistered intrinsic by its base name) on intrinsic-unregistered.ll#0,
  `:intrinsic-fastmath` (a default mlirBuilder without its fast-math flags) on fastmath.ll#4.
- Foreign checks (a section's output against another's CHECK lines, must fail): instructions.ll#1 against #0,
  global-variables.ll#1 against #0, intrinsic-unregistered.ll#1 against #2, metadata-tbaa.ll#0 against metadata-loop.ll#0.

## Measured (2026-12-08, mlir2-R-import on mlir2-1208 c188b9418)

On the arm64 VM, stage 0 `ARBACE_HOST_EXE=.../q620/target/seed/arm64/arbace`, each run through `.tmp/mlir2/run.sh`:

| Command | At (date -u) | Wall | Peak RSS |
|---|---|---|---|
| `bin/repr-mlir import check --record` | 14:28:56Z | 18.80 s | 1,527,616 KB |
| `bin/repr-mlir import check` | 14:31:03Z | 19.73 s | 1,514,976 KB |
| `bin/repr-mlir import intrinsics check` | 14:28:34Z | 18.26 s | 1,734,428 KB |

The record: sections 375: 326 pass, 48 refused, 1 unchecked; files 67: 56 pass, 10 refused, 1 unsupported.

The progress curve (sections passing, from `date -u` at each run):

| At | Pass | What came in |
|---|---|---|
| 13:37:18Z | 221 | |
| 13:39:55Z | 225 | |
| 13:55:12Z | 308 | 63 refused, 3 failing |
| 13:56:39Z | 309 | |
| 13:59:19Z | 310 | recorded, first part (commit add18bb8b, 14:00:34Z): 64 refused, files 50 pass, controls 11 of 11 |
| 14:16:48Z | 325 | the intrinsic table, the default mlirBuilder, `llvm.call_intrinsic`, `llvm.mlir.metadata_as_value`, the intrinsics called undeclared |
| 14:26:09Z | 326 | intrinsic.ll: the masked upgrade, remangling, the constrained, matrix and masked builders, `token` as the builtin type |
| 14:29:15Z | 326 | recorded, second part: files 56 pass, controls 16 of 16 |

## LLVM 23.1.7 against the pin

The host's LLVM 23.1.7 (`/usr/lib/llvm23/bin`, by hand, never a judge) has no `mlir-translate`; only the LLVM side was compared.
Every intrinsic declaration's attributes after the import's `upgrade-module` (function, return and parameter sets, `memory`
compared as effects) against `llvm-as | llvm-dis`'s, over the unsplit corpus files: basic.ll 3 of 3, intrinsic.ll 300 of 300,
intrinsic-prefer-unregistered.ll 2 of 2 equal; nvvmir.ll 79 of 80, the difference `llvm.nvvm.barrier0`, which 23.1.7's
AutoUpgrade replaces (633-R5: not ported). The comparison found a bug of the first part, fixed: `parseMemoryAttr` starts from
`MemoryEffects::none()`, not unknown (the corpus's `memory(...)` all name a default first, so no row changed). No difference
between 23.1.7 and the pin was seen.

## Limits known

- LLVM's verifier is not run: an input it would reject is imported (or refused for another reason).
- `-verify-diagnostics`: only `expected-* @unknown` directives (the import's diagnostics are at unknown or module locations);
  another location is refused.
- `ppc_fp128` constants and literals are refused (getFloatType's f128 for its 128 bits is not modelled).
- AutoUpgrade's upgrades by name (633-R5) and a masked intrinsic's zero alignment (the data layout's ABI alignment) are not
  ported.

## What is left (where the next part starts)

1. DebugImporter (633-R2): 55 rows, 46 sections. Start with the locations: every op's `Location` (module-level ops the module's
   `FileLineColLoc`, the rest `translateLoc`), printed with `-mlir-print-debuginfo` by repr/mlir's printer, which takes `:loc`
   on ops and block arguments already; basic.ll#0 needs only that. Then `DebugImporter.cpp`'s DI nodes as `#llvm.di_*`
   attributes (debug-info.ll's 36 sections), the debug records and intrinsics (`llvm.intr.dbg.*`, `LLVM_DbgDeclareOp` and
   siblings), a global's `dbg_exprs`, a loop's locations.
2. NVVM (633-R3, 633-R5): 2 rows. The special registers' builder (one shape for 28 ops), `nvvm.barrier`'s, AutoUpgrade's
   NVVM upgrades by name.
3. `DataLayout::parse`'s validation (633-R4): 1 row.
