# ML9's import: LLVM IR to the llvm dialect (as built, first to fourth parts, and R2's 633-R4)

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
| `.debug` | `llvm_import/debug.ae` | `DebugImporter.cpp` (the DI nodes, the locations, the expressions), `CyclicReplacerCache.h`, `ModuleImport.cpp`'s debug records, `Diagnostics.cpp`'s `findLocToShow` and call stack notes |
| `.intrinsics` | `llvm_import/intrinsics.ae` | `LLVMImportInterface::convertIntrinsic`, `convertUnregisteredIntrinsic`, `convertIntrinsicArguments`, `convertValue`'s `MetadataAsValue` and `convertMetadataToAttr`, the default mlirBuilder of `LLVM_IntrOpBase`, `LLVM_ConstrainedIntr`'s, the matrix, masked and `noalias.scope.decl` builders, `NVVM_SpecialRangeableRegisterOp`'s, `LLVMIRToNVVMTranslation.cpp`'s `convertBarrierSyncIntrinsic`, LLParser's declarations of intrinsics called undeclared, AutoUpgrade's attributes, remangling, masked upgrade, NVVM barriers and debug intrinsics |
| `.intrinsics-gen` | `llvm_import/intrinsics_gen.ae` | `LLVMIRConversionGen.cpp`'s `emitConvertibleIntrinsics`, `CodeGenIntrinsics.cpp` and `IntrinsicEmitter.cpp` (an intrinsic's properties and `Intrinsic::getAttributes`), run by Arbace's TableGen |

The intrinsic table `mlir/llvm-import-intrinsics.edn` is generated from the pinned `.td` files (`Intrinsics.td` with the
targets', `LLVMIntrinsicOps.td`, `NVVMOps.td`): 16,423 intrinsics in `arbace.repr.llvm.intr-table`'s order (its names'
SHA-256 checked at load, the import refusing a table of other names), each one's attributes as one line of indices into 115
function sets and 43 argument sets; 292 registered conversions (213 of the LLVM dialect, 79 of NVVM; 236 by the default
mlirBuilder, 11 `LLVM_ConstrainedIntr`, 45 custom; the NVVM special registers' builder recognised as `:range-ret`, the default
arguments plus the call's `range` return attribute); the four `nvvm.barrier` intrinsics.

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

### DECISION 633-R2: debug info deferred (superseded by 633-R6 in the fourth part)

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
(`LLVMIRToNVVMTranslation.cpp`), the debug intrinsics (633-R2). Class `:intrinsics`, deferred. In the third part the NVVM
special registers' builder (`:range-ret`, recognised by the generator from the builder's `getRetAttr(Range)` and
`setRangeAttr`) and `nvvm.barrier`'s (`convertBarrierSyncIntrinsic`, by hand) were ported; the debug intrinsics are records
since the fourth part (633-R6).

### DECISION 633-R4: DataLayout::parse's errors

(a) Refuse a layout string `DataLayoutImporter` cannot translate, as LLParser would report `DataLayout::parse`'s error first
(recommended, as built). (b) Port `llvm/lib/IR/DataLayout.cpp`'s validation and its messages. One section needs (b)
(`import-failure.ll#19`). Class `:datalayout-parse`, deferred.

As built in R2 (queue 633, R2): (b). `arbace.mlir.llvm-import.datalayout/parse-error` ports `DataLayout::parse`
(`parseLayoutString`, `parseSpecification`, `parsePrimitiveSpec`, `parseAggregateSpec`, `parsePointerSpec`, `parseAddrSpace`,
`parseAddrSpaceAndName`, `parseSize`, `parseAlignment`: every check and message, `to_integer`'s 32-bit bound before the 24- and
16-bit ones). LLParser's `parseTargetDefinitions` runs it first, on the last `target datalayout` string (LLLexer's string
constant, `UnEscapeLexed`'s escapes), before any other entity is read; its error is the parser's at the string's first
character (`DLStrLoc`), and `mlir-translate -import-llvm` prints `parseIR`'s error as `emitError(UnknownLoc) << errStr`:
`<unknown>:0: error: BUFFER:LINE:COL: error: MSG`, the source line and its caret (`SMDiagnostic::print`, tabs expanded, a
line with a byte above 127 without its caret), status 1 (`translate-chunk`'s `datalayout-error`). A string
`DataLayout::parse` accepts that `DataLayoutImporter` cannot translate is no longer refused: `convertDataLayout`'s own error,
`cannot translate data layout: TOKEN` at the module's location, fails the translation. Class `:datalayout-parse` removed (no
row). By hand, against the host's `llvm-as` 23.1.7 (never a judge): 37 layout strings (`.tmp/r2/dlcases.txt`: each error of
the port and seven valid strings, x86-64's and AArch64's among them), the same message or none for each; and the file's
line, column, caret and tab expansion for four of them.

### DECISION 633-R5: AutoUpgrade, the part the corpus needs

LLParser's `validateEndOfModule` runs `UpgradeCallsToIntrinsic` over every function. (a) Port its attributes
(`Intrinsic::getAttributes` replacing a declaration's), `remangleIntrinsicFunction` and `upgradeIntrinsicFunction1`'s masked
memory intrinsics of four arguments with `UpgradeIntrinsicCall`'s rewrite of their calls; leave the other upgrades by name
(recommended, as built: an older intrinsic name is imported under its own name). (b) Port `AutoUpgrade.cpp` whole (6,000
lines, most of them targets' upgrades no test here uses). In the third part the NVVM barriers (`barrier0`, `barrier.n`,
`bar.sync`, `barrier`: `upgradeNVVMIntrinsicCall`'s calls of the `barrier.cta.sync` intrinsics) were ported; the NVVM
intrinsics AutoUpgrade expands into other code are refused (`:intrinsics`). In the fourth part the debug intrinsics
(`llvm.dbg.value`, `declare`, `label`, `assign`: `upgradeDbgIntrinsicToDbgRecord`, each call a record before the next
instruction, the declaration erased); `llvm.dbg.addr` (a `DW_OP_deref` appended) and `llvm.dbg.value`'s older signature of
four arguments are refused (`:debug-info`).

### DECISION 633-R6: DebugImporter ported whole

(a) Port `DebugImporter.cpp` with `CyclicReplacerCache.h` as written (each kind's `translateImpl` in its order of
translation, which decides where a cycle is broken: `recId` and `isRecSelf`), `ModuleImport.cpp`'s debug records and the
locations of every op (recommended, as built). (b) Translate the nodes by a simpler memoised walk and break cycles where it
meets them first. (b) gives other `recId`s and other self references than upstream for the recursive types' sections. The
attribute forms leave out a parameter that holds ODS's default (`OptionalParameter`'s `T()`, an enum's zero case, an
empty list), as MLIR's parser reads the printed text back, and keep the non-optional ones and `std::optional`'s 0
(`dwarfAddressSpace = 0`). A terminator's value (an `llvm.invoke`'s result) takes its record before the terminator of the
first block the invoke's block dominates, the dominator tree's children in SemiNCA's preorder (successors in order) and
the immediate dominators by Cooper, Harvey and Kennedy's iteration (the same tree). The diagnostics print the location
`findLocToShow` finds and a "called from" note per caller of a call site. Refused (`:debug-info`, no row at the record):
a DICompileUnit's `sourceLanguageName`, a DWARF name or flag the tables lack, the assertions of `DebugImporter` and
`CyclicReplacerCache`, a debug record after a block's terminator.

## Classes

At the record (16:12:48Z, R2): 3 non-passes, 0 unclassed (15:13:06Z: 5, `:datalayout-parse`'s two passing since 633-R4's port).

| Class | Kind | Rows | Where |
|---|---|---|---|
| `:cross-section-checks` | design (as 633-Q2) | 1 | debug-info.ll#5: its CHECK-DAG for `#di_file`, then a CHECK for `#di_basic_type`; AsmPrinter orders aliases of one depth by name, so the section prints `#di_basic_type` first, and upstream's FileCheck, over the whole file's output, meets the CHECK-DAG in the previous section's `#di_file` (same name); the file passes |
| `:asserts` | n/a | 1 | incorrect-constexpr-inst-caching.ll: lit's feature `asserts` |
| `:no-checks` | n/a | 1 | global-variables.ll#13: no CHECK line |
| `:debug-info` | deferred (633-R6) | 0 | what the port of DebugImporter refuses (633-R6) |
| `:intrinsics` | deferred (633-R3, 633-R5) | 0 | a custom mlirBuilder not ported, an NVVM intrinsic AutoUpgrade expands |

## Controls

21, all behaving at every run since 15:13:06Z (16 since 14:29:15Z).

- Positive (the section as it is must pass): instructions.ll#0, global-variables.ll#0, constant.ll#0, metadata-loop.ll#2,
  module-flags.ll#0, intrinsic.ll#0, intrinsic-unregistered.ll#0, debug-info.ll#1 (the locations: fused with the
  subprogram, a call site for `inlinedAt`), debug-info-records.ll#0 (the records, both RUN lines).
- Broken (imported with `arbace.mlir.llvm-import.build/*broken*` holding a rule, must fail): `:instruction-mapping` (add as
  sub) on instructions.ll#0, `:linkage` (internal as private) on global-variables.ll#0, `:type-width` (an integer one bit
  wider) on constant.ll#0, `:intrin-name` (an unregistered intrinsic by its base name) on intrinsic-unregistered.ll#0,
  `:intrinsic-fastmath` (a default mlirBuilder without its fast-math flags) on fastmath.ll#4, `:di-column` (a DILocation's
  column one more) on debug-info.ll#1, `:dbg-record-order` (the records of one value in their own order, not
  `processDebugRecords`' reversed one) on debug-info-records.ll#0.
- Foreign checks (a section's output against another's CHECK lines, must fail): instructions.ll#1 against #0,
  global-variables.ll#1 against #0, intrinsic-unregistered.ll#1 against #2, metadata-tbaa.ll#0 against metadata-loop.ll#0,
  debug-info.ll#2 against #1.

## Measured (2026-12-08, mlir2-R-import, mlir2-1208 546ba85e5 merged)

On the arm64 VM, stage 0 `ARBACE_HOST_EXE=.../q620/target/seed/arm64/arbace`, each run through `.tmp/mlir2/run.sh` under
`busybox time -v`; the record before the last merge, the proofs after it (merge 190929462):

| Command | At (date -u) | Exit | Wall | Peak RSS |
|---|---|---|---|---|
| `bin/repr-mlir import check --record` | 15:13:06Z | 0 | 26.55 s | 1,753,260 KB |
| `make check-makefile` | 15:29:54Z | 0 | 0.02 s | 4,340 KB |
| `bin/markers-check` | 15:29:55Z | 0 | 0.93 s | 78,356 KB |
| `bash test/gate/gate-key-crops-test.bash` | 15:29:56Z | 0 (PASS) | 43.34 s | 6,412 KB |
| `bin/repr-mlir import check` | 15:30:39Z | 0 | 51.63 s | 1,652,260 KB |
| `bin/repr-mlir import intrinsics check` | 15:31:36Z | 0 | 23.85 s | 1,788,284 KB |
| `bin/repr-mlir translate check` (track Q's, unchanged: 247 of 707 sections, 45 of 285 files) | 15:32:00Z | 0 | 45.50 s | 1,640,724 KB |
| `bin/repr-mlir roundtrip` (core-conversion 782 of 785, core-tier 8,886 of 9,343, samples 10 of 10) | 15:32:48Z | 0 | 5 m 12.77 s | 2,587,352 KB |

At the merge of e3bde2a86 (15:14:48Z) the round trip exited 1 (15:19:41Z): `IR/invalid-custom-print-parse.mlir#5` was
`:pass` and failed ("read error ... expected attribute of type 'builtin.float'", the section expects errors), mlir2-1208's
own at e3bde2a86 (none of this track's files is read by the round trip); track D5's record (e55287036, merged into
mlir2-1208 at 546ba85e5, 15:23:32Z) holds it as `:fail`. mlir2-1208's own tree at 546ba85e5 (`git archive` into `.tmp/`)
exited 0 (15:23:57Z, 5 m 6.03 s, 2,547,144 KB), and so did this branch after merging it.

The record: sections 375: 372 pass, 1 fail, 1 refused, 1 unchecked; files 67: 65 pass, 1 refused, 1 unsupported; 0
unclassed; controls 21 of 21.

The progress curve (sections passing, from `date -u` at each run or the commit's time):

| At | Pass | Files | What came in |
|---|---|---|---|
| 13:37:18Z | 221 | | |
| 13:39:55Z | 225 | | |
| 13:55:12Z | 308 | | 63 refused, 3 failing |
| 13:56:39Z | 309 | | |
| 13:59:19Z | 310 | 50 | recorded, first part (commit add18bb8b, 14:00:34Z): 64 refused, controls 11 of 11 |
| 14:16:48Z | 325 | | the intrinsic table, the default mlirBuilder, `llvm.call_intrinsic`, `llvm.mlir.metadata_as_value`, the intrinsics called undeclared |
| 14:26:09Z | 326 | | intrinsic.ll: the masked upgrade, remangling, the constrained, matrix and masked builders, `token` as the builtin type |
| 14:29:15Z | 326 | 56 | recorded, second part (commit dd82de80c, 14:38:27Z): controls 16 of 16 |
| 14:41:54Z | 327 | 57 | recorded, third part (commit 0761a8585, 14:44:44Z): NVVM's special registers and `nvvm.barrier`, AutoUpgrade's NVVM barriers |
| 14:46:39Z | 330 | 58 | recorded (commit 700ccc3ef): `-mlir-print-debuginfo` for a module without debug info (the ops' and block arguments' unknown and module locations) |
| 15:06:58Z | 371 | 64 | DebugImporter, first run of the whole corpus |
| 15:13:06Z | 372 | 65 | recorded, fourth part (commit 475c21055, 15:14:36Z): a loop's start and end locations; controls 21 of 21 |

## Measured (R2: 633-R4; mlir2-1208 89a108b3f merged)

The same host and guard; the record on 633-R4's commit (61dff2f52), the proofs after merging mlir2-1208 89a108b3f (D5, P3,
Q3, S, this track's R and L6; no conflict, merge bcaa88aaa):

| Command | At (date -u) | Exit | Wall | Peak RSS |
|---|---|---|---|---|
| `bin/repr-mlir import check` (before the record: the two rows of import-failure.ll differ, now passing) | 16:11:59Z | 1 | 41.83 s | 1,670,816 KB |
| `bin/repr-mlir import check --record` | 16:12:48Z | 0 | 33.08 s | 1,686,820 KB |
| `bin/repr-mlir import check` (merged) | 16:52:54Z | 0 | 37.49 s | 1,796,900 KB |
| `bin/repr-mlir translate check` (merged; track Q's, as its record: 359 of 707 sections, 119 of 285 files, 35 controls) | 16:53:32Z | 0 | 1 m 3.17 s | 1,665,776 KB |
| `make check-makefile` (merged) | 16:54:38Z | 0 | 0.05 s | 4,352 KB |
| `bin/markers-check` (merged) | 16:54:38Z | 0 | 1.15 s | 78,816 KB |
| `bash test/gate/gate-key-crops-test.bash` (merged) | 16:54:40Z | 0 (PASS) | 22.67 s | 6,416 KB |

The record: sections 375: 373 pass, 1 fail (`:cross-section-checks`), 1 unchecked (`:no-checks`); files 67: 66 pass, 1
unsupported (`:asserts`); 0 unclassed; controls 21 of 21. The curve's next point: 16:12:48Z, 373 sections, 66 files (633-R4).

## LLVM 23.1.7 against the pin

The host's LLVM 23.1.7 (`/usr/lib/llvm23/bin`, by hand, never a judge) has no `mlir-translate`; only the LLVM side was compared.

- Every intrinsic declaration's attributes after the import's `upgrade-module` (function, return and parameter sets, `memory`
  compared as effects) against `llvm-as | llvm-dis`'s, over the unsplit corpus files (`.tmp/r/attrcmp.ae`): basic.ll 3 of 3,
  intrinsic.ll 300 of 300, nvvmir.ll 79 of 79 equal (the second part's one difference, `llvm.nvvm.barrier0`, which
  AutoUpgrade replaces, is gone with 633-R5's NVVM barriers). The comparison found a bug of the first part, fixed:
  `parseMemoryAttr` starts from `MemoryEffects::none()`, not unknown.
- The debug records after the import's AutoUpgrade (`upgradeDbgIntrinsicToDbgRecord`) against `llvm-as | llvm-dis`'s, over the
  33 sections of debug-info.ll that hold debug info (`.tmp/r/dbgcmp.ae`: each function's sequence of instructions and records):
  31 functions, 0 differ; the 8 sections that call `llvm.dbg.*` give 11 records, each before the same instruction.

No difference between 23.1.7 and the pin was seen.

## Limits known

- LLVM's verifier is not run: an input it would reject is imported (or refused for another reason).
- `-verify-diagnostics`: only `expected-* @unknown` directives (the import's diagnostics are at unknown or module locations);
  another location is refused.
- `ppc_fp128` constants and literals are refused (getFloatType's f128 for its 128 bits is not modelled).
- AutoUpgrade's other upgrades by name (633-R5), the NVVM intrinsics it expands, `llvm.dbg.addr` and `llvm.dbg.value`'s older
  signature, and a masked intrinsic's zero alignment (the data layout's ABI alignment) are not ported.
- An integer DWARF field (a tag, a language, an encoding written as a number) is named by the first of the DWARF table's names
  of that value in name order, not by `llvm::dwarf`'s canonical string; the corpus writes names.

## What is left (where the next part starts)

1. The rest of AutoUpgrade by name (633-R5) and the NVVM intrinsics it expands: no row of the corpus; outside the corpus.
2. debug-info.ll#5 (`:cross-section-checks`) is the harness's: a section's row could be judged as lit judges the file, its
   CHECK lines over the outputs of the sections before it, if a later part wants the row (its file passes). Left in R2 (the
   coordinator's optional item): the file's row already judges it as lit does and passes, and a section rule that takes the
   file's verdict would also pass a section whose own output is wrong whenever another section's output meets its lines; a
   faithful per-section rule needs FileCheck's match positions over the joined output (which CHECK line matched where, as
   `arbace.filecheck`'s `-vv` trace prints them) read back section by section: not small.
