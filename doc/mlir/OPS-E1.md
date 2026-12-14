# Track E1: the core dialects' C++ custom syntax (queue 633, ML4)

As built on `mlir2-E1-ops` (base `mlir2-1208` at `679399aee`), against the custom-syntax API of `doc/mlir/ASM-API.md` (track D,
`arbace.repr.mlir.asm`, and its format engine `arbace.repr.mlir.format`). E1 ports by hand the C++ parsers and printers that
MLIR's operations of the core dialects keep in C++ (`hasCustomAssemblyFormat`), and the C++ functions behind the
`custom<Name>(...)` directives of their declarative formats. scf's, affine's and linalg's ops are track E2's; dialect attributes
and types (`#llvm.linkage<...>`, `!llvm.ptr`, ...) track F's. Every port cites its source as `;; FILE: Class::method`, paths
under `mlir/` at the pin, llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`), and follows
it line by line: the same decisions in the same order, the same messages at the same token.

E1b (the same queue, after D's engine and F's attributes merged) took the other dialects' C++ syntax the core tier's sections
stop at: transform's, gpu's, omp's, nvvm's, rocdl's, the test dialect's `test.region_if` and the builtin directive
`DimensionList` (section "E1b" below). scf's, affine's and linalg's stay E2's, the declarative formats and
`llvm.getelementptr`'s property D's, attributes and types F's.

## What is registered

`arbace.repr.mlir.dialects` requires the namespaces below; loading one registers its ops with `register-op!`
(`{:parse (fn [p state]) :print (fn [q op]) :verify (fn [op] -> nil or MSG) :verify-regions (fn [op] -> nil or MSG) :default-dialect
D}`; `:verify-regions` since E1d, DECISION 633-E1-13) or its directives with
`register-directive!`.

| namespace | registers | C++ ported (`mlir/` at llvmorg-23.1.5) |
|---|---|---|
| `arbace.repr.mlir.ops.function` | (shared) | `lib/Interfaces/FunctionImplementation.cpp`: `function_interface_impl::parseFunctionOp`, `printFunctionOp`, `parseFunctionSignatureWithArguments`, `parseFunctionArgumentList`, `printFunctionAttributes`; `include/mlir/Interfaces/FunctionImplementation.h`: `printFunctionSignature`; `include/mlir/Interfaces/FunctionInterfaces.h`: `function_interface_impl::verifyTrait` (with `verifyBody`); `lib/Interfaces/CallInterfaces.cpp`: `call_interface_impl::parseFunctionSignature`, `parseFunctionResultList`, `printFunctionSignature`, `printFunctionResultList`, `addArgAndResultAttrs`, `parseTypeAndAttrList` |
| `arbace.repr.mlir.ops.func` | `func.func` (default dialect `func`) | `lib/Dialect/Func/IR/FuncOps.cpp`: `FuncOp::parse`, `FuncOp::print` (FuncOp has no `verify` of its own: FunctionOpInterface's) |
| `arbace.repr.mlir.ops.builtin` | `builtin.module` (declarative, default dialect `builtin`) | `include/mlir/IR/BuiltinOps.td`: `ModuleOp` |
| `arbace.repr.mlir.ops.llvm` | `llvm.func`, `llvm.mlir.global`, `llvm.mlir.alias`, `llvm.call`, `llvm.invoke`, `llvm.call_intrinsic`, `llvm.icmp`, `llvm.fcmp`, `llvm.alloca`, `llvm.landingpad` | `lib/Dialect/LLVMIR/IR/LLVMDialect.cpp`: `LLVMFuncOp::parse`/`print`, `buildLLVMFunctionType`, `GlobalOp::parse`/`print`/`verify` (the conditions on the op alone), `AliasOp::parse`/`print`, `parseCommonGlobalAndAlias`, `printCommonGlobalAndAlias`, `CallOp::parse`/`print`, `InvokeOp::parse`/`print`, `CallIntrinsicOp::parse`/`print`, `parseCallTypeAndResolveOperands`, `parseOptionalCallFuncPtr`, `parseCmpOp`, `ICmpOp::print`, `FCmpOp::print`, `AllocaOp::parse`/`print`, `LandingpadOp::parse`/`print`, `parseOptionalLLVMKeyword`, `parseOptionalKeywordAlternative`, `processFMFAttr`; `LLVMTypes.cpp`: `isCompatibleImpl`, `isCompatiblePtrType`, `isCompatibleVectorType`, `getVectorType`; `LLVMTypeSyntax.cpp`: `dispatchParse`, `dispatchPrint` (the keywords and the parts of a type's text, DECISION 633-E1-2) |
| `arbace.repr.mlir.ops.memref` | `memref.alloca_scope`, `memref.dma_start`, `memref.generic_atomic_rmw`, `memref.prefetch`, `memref.transpose` | `lib/Dialect/MemRef/IR/MemRefOps.cpp`: `AllocaScopeOp`, `DmaStartOp` (with `verify`), `GenericAtomicRMWOp`, `PrefetchOp`, `TransposeOp` `::parse`/`::print` |
| `arbace.repr.mlir.ops.vector` | `vector.transfer_read`, `vector.transfer_write`, `vector.contract`, `vector.outerproduct`, `vector.mask` | `lib/Dialect/Vector/IR/VectorOps.cpp`: `TransferReadOp`, `TransferWriteOp`, `ContractionOp`, `OuterProductOp`, `MaskOp` `::parse`/`::print`; `TransferReadOp::verify`, `TransferWriteOp::verify` (`verifyTransferOp`, `verifyPermutationMap`), `OuterProductOp::verify` (`isSupportedCombiningKind`), `MaskOp::verify` (its structural, terminator and result checks), `MaskOp::ensureTerminator`, `printTransferAttrs`, `getEffectiveVectorRankForXferOp`, `vector::getTransferMinorIdentityMap`, `vector::inferTransferOpMaskType`, `ContractionOp::getTraitAttrNames` |
| `arbace.repr.mlir.ops.bufferization` | `bufferization.alloc_tensor` | `lib/Dialect/Bufferization/IR/BufferizationOps.cpp`: `AllocTensorOp::parse`/`print` |
| `arbace.repr.mlir.ops.arith` | `arith.select` | `lib/Dialect/Arith/IR/ArithOps.cpp`: `SelectOp::parse`/`print` |
| `arbace.repr.mlir.ops.directives` | `DynamicIndexList`, `GEPIndices`, `InsertExtractValueElementType`, `ShuffleType`, `LLVMLinkage`, `OpBundles`, `llvm.SwitchOpCases`, `cf.SwitchOpCases`, `IndirectBrOpSucessors`, `GlobalMemrefOpTypeAndInitialValue` | `lib/Interfaces/ViewLikeInterface.cpp`: `parseDynamicIndexList`, `printDynamicIndexList` (public, C++-shaped, for C++ parsers that call them: E2's `scf.forall`); `LLVMDialect.cpp`: `parseGEPIndices`/`printGEPIndices`, `getInsertExtractValueElementType`, `parse`/`printInsertExtractValueElementType`, `parse`/`printShuffleType`, `parse`/`printLLVMLinkage`, `parse`/`printOpBundles` (`parseOneOpBundle`, `printOneOpBundle`, `resolveOpBundleOperands`), `parse`/`printSwitchOpCases`, `parse`/`printIndirectBrOpSucessors`; `ControlFlowOps.cpp`: `parse`/`printSwitchOpCases`; `MemRefOps.cpp`: `parse`/`printGlobalMemrefOpTypeAndInitialValue`, `getTensorTypeFromMemRefType`; since E1b `DimensionList`: `lib/IR/AsmPrinter.cpp`'s `parseDimensionList`, `printDimensionList` (the `custom<DimensionList>` of `shard.grid` and the test dialect) |
| `arbace.repr.mlir.ops.transform` (E1b) | `transform.named_sequence`, `transform.structured.split`; directives `SequenceOpOperands`, `ForeachMatchSymbols`, `SemiFunctionType`, `PackedOrDynamicIndexList`, `MultitileSizesTypes`, `ContinuousTileSizeTypes`, `InnerTileAlignmentArray`, `TransformMatchDims` | `lib/Dialect/Transform/IR/TransformOps.cpp`: `NamedSequenceOp::parse`/`print`/`verify` (over `function_interface_impl`), `parseSequenceOpOperands`, `parseForeachMatchSymbols` and their printers; `lib/Dialect/Linalg/TransformOps/LinalgTransformOps.cpp`: `SplitOp::parse`/`print`/`verify`, `parseMultitileSizesTypes`, `parseContinuousTileSizeTypes`; `lib/Dialect/Linalg/TransformOps/Syntax.cpp`: `parseSemiFunctionType` (both overloads), `printSemiFunctionType`; `lib/Dialect/Transform/Utils/Utils.cpp`: `parsePackedOrDynamicIndexList`; `lib/Dialect/Transform/Interfaces/MatchInterfaces.cpp`: `parseTransformMatchDims`; `lib/Interfaces/TilingInterface.cpp`: `parseInnerTileAlignmentArray`; each with its printer |
| `arbace.repr.mlir.ops.gpu` (E1b) | `gpu.warp_execute_on_lane_0`, `gpu.func`, `gpu.launch`; directives `AsyncDependencies`, `LaunchDimType`, `LaunchFuncOperands`, `OffloadingHandler` | `lib/Dialect/GPU/IR/GPUDialect.cpp`: `WarpExecuteOnLane0Op::parse`/`print`/`verify`, `GPUFuncOp::parse`/`print` (`parseAttributions`, `printAttributions`), `LaunchOp::parse`/`print` (`parseSizeAssignment`, `printSizeAssignment`), `parseAsyncDependencies`, `parseLaunchDimType`, `parseLaunchFuncOperands`, `parseOffloadingHandler` and their printers; since E1d `GPUFuncOp::verifyType`, `verifyBody`, `LaunchOp::verify`, `verifyRegions` |
| `arbace.repr.mlir.ops.omp` (E1b) | `omp.loop_nest`, `omp.canonical_loop`, `omp.unroll_heuristic`, `omp.unroll_partial`; 25 directives (`omp.NAME`): `AllocateAndAllocator`, `ClauseAttr`, `LinearClause`, `AlignedClause`, `ScheduleClause`, `OrderClause`, `GrainsizeClause`, `NumTasksClause`, `HeapAllocClause`, `DynGroupprivateClause`, `Copyprivate`, `DependVarList`, `AffinityClause`, `SynchronizationHint`, `MapClause`, `MembersIndex`, `CaptureType`, `IteratorHeader`, `TargetOpRegion`, `InReductionPrivateRegion`, `InReductionPrivateReductionRegion`, `PrivateRegion`, `PrivateReductionRegion`, `TaskReductionRegion`, `UseDeviceAddrUseDevicePtrRegion` | `lib/Dialect/OpenMP/IR/OpenMPDialect.cpp`: `LoopNestOp`, `CanonicalLoopOp` (`::parse`/`print`/`verify`), `UnrollHeuristicOp`, `UnrollPartialOp` (`::parse`/`print`), the clauses' `parse*`/`print*` functions and `parseBlockArgRegion`'s family |
| `arbace.repr.mlir.ops.omp-verify` (E1d) | `:verify` and `:verify-regions` of omp's other 44 ops with verifiers, and ODS's checks of every omp op | `lib/Dialect/OpenMP/IR/OpenMPDialect.cpp`: the ops' `verify()`, `verifyRegions()`, the clauses' `verify*` checks, the interfaces' `verifyImpl`; `include/mlir/Dialect/OpenACCMPCommon/Interfaces/AtomicInterfaces.td`: the atomic interfaces' verifiers; the traits' and ODS constraints' checks omp uses (section "E1d") |
| `arbace.repr.mlir.ops.nvvm` (E1b) | `nvvm.mma.sync`, `nvvm.mma.sp.sync`, `nvvm.mma.block_scale`, `nvvm.mma.sp.block_scale` | `lib/Dialect/LLVMIR/IR/NVVMDialect.cpp`: `MmaOp::inferOperandMMAType`, `MmaOp`, `MmaSpOp`, `MmaBlockScaleOp`, `MmaSpBlockScaleOp` `::parse`/`print` with their helpers (`parseMmaOperand`, `printOperandList`, `processOperandFragments`, `parseMmaTypeSignature`, `inferAndSetMultiplicandTypes`); since E1d their `verify()` |
| `arbace.repr.mlir.ops.rocdl` (E1b) | directive `rocdl.CachePolicy` | `lib/Dialect/LLVMIR/IR/ROCDLDialect.cpp`: `parseCachePolicy`, `parseCachePolicyEnum`, `printCachePolicy`, `printCachePolicyEnum` (the enums by F's `FieldParser`) |
| `arbace.repr.mlir.ops.test` (E1b) | `test.region_if`; since E1d directives `test.CustomOptionalOperand`, `test.DummyRegionRef` | `test/lib/Dialect/Test/TestOpDefs.cpp`: `RegionIfOp::parse`/`print`; `test/lib/Dialect/Test/TestFormatUtils.cpp`: `parseCustomOptionalOperand`/`printCustomOptionalOperand`, `parseDummyRegionRef`/`printDummyRegionRef` |
| `arbace.repr.mlir.ops.common` | (shared) | `lib/IR/OpDefinition.cpp`: `impl::ensureRegionTerminator`; `tools/mlir-tblgen/OpDefinitionsGen.cpp`: `addSizeCountTrait` and the traits' `verifyTrait` messages of `lib/IR/Operation.cpp`; the forms' accessors (attributes, types, affine maps) |

## The check: `bin/repr-mlir ops-test` (`make mlir-ops-test`)

`test/mlir/ops_e1.ae` (namespace `mlir.ops-e1`), on the tools' host, about 2 s, peak 0.8 GB (with E1b's cases, 215 checks, 3.6 s,
peak 1.03 GB):
- **sections** (30; 75 with E1b's): each op's custom syntax read and judged by the read level's own judges
  (`arbace.repr.mlir/check-section`): mode `:full` printed back byte for byte, the `.ae` text read again, the generic print read
  again to the same forms, the canonical print read again to the same forms; a case may also state its expected forms (2; 5). A
  case that needs another track's port (`:engine`, D's format engine; `:llvm-attrs`, F's attributes) is listed as left when that
  port is not loaded.
- **errors** (12; 35): the parsers' diagnostics against MLIR's messages (`custom op 'NAME' MSG`), as the pinned tests expect them.
- **verify** (14; 39): each registration's `:verify` on a valid op (nil) and on an invalid one (the C++ verifier's message).
- **negative controls** (14; 61, `test/mlir/controls-ops-e1.edn`): each judges a case against another case's reference by the
  same judge and must fail (`:forms`, `:full` with another case's layer, `:error`, `:verify`, `:mute-printer`: the op's printer
  replaced by one that prints nothing after the name, so its canonical print must not read back; since E1b `:mute-directive`, a
  directive's printer replaced likewise).

## Measured (2026-12-08, the core tier's 9,343 sections, rows in the worktree's `.tmp/e1/measure/`, not committed)

The read level's roundtrip check (`bin/repr-mlir check LIST ROWS --level roundtrip --threads 4`) over the 8,885 sections that use
one of E1's 23 ops (`per-op.tsv`) and the rest of the tier (458), in parts of at most 1,000 sections, one process at a time
through the guard; each part 4 to 10 s wall, peak RSS 1.12 GB (1.26 GB with F merged).

| tree | pass | fail | error | custom |
|---|---|---|---|---|
| E1 with D's API, before D's format engine (8,885 sections only) | 273 | 32 | 107 | 8,473 |
| E1 at `d786a15b5` with D's engine `952d3a28f` (9,343) | 4,204 | 103 | 265 | 4,771 |
| E1 merged with D at `8fc06947a` (canonical print generic on a failing `:verify`), `f15679dcf` | 4,525 | 57 | 263 | 4,498 |
| the same with F's `mlir2-F-attrs` at `1e674fd6f` merged (scratch, not committed) | 4,731 | 3 | 316 | 4,293 |

Per op (`f15679dcf`; sections that use the op: pass / fail / error / custom):
func.func 7,277: 3,297 / 6 / 170 / 3,804; llvm.func 1,555: 887 / 51 / 8 / 609; llvm.mlir.global 126: 76 / 0 / 3 / 47;
llvm.mlir.alias 24: 22 / 0 / 0 / 2; llvm.call 210: 111 / 0 / 7 / 92; llvm.invoke 25: 23 / 0 / 0 / 2; llvm.call_intrinsic 19:
13 / 0 / 1 / 5; llvm.icmp 35: 5 / 0 / 2 / 28; llvm.fcmp 6: 0 / 0 / 0 / 6; llvm.alloca 331: 108 / 0 / 5 / 218; llvm.landingpad
18: 16 / 0 / 0 / 2; memref.alloca_scope 9: 6 / 0 / 0 / 3; memref.dma_start 11: 10 / 0 / 0 / 1; memref.generic_atomic_rmw 5:
4 / 0 / 0 / 1; memref.prefetch 8: 4 / 0 / 2 / 2; memref.transpose 9: 7 / 0 / 0 / 2; vector.contract 60: 46 / 0 / 2 / 12;
vector.mask 56: 30 / 0 / 2 / 24; vector.outerproduct 13: 7 / 0 / 2 / 4; vector.transfer_read 232: 135 / 0 / 7 / 90;
vector.transfer_write 207: 101 / 0 / 6 / 100; bufferization.alloc_tensor 104: 35 / 0 / 0 / 69; arith.select 59: 32 / 0 / 0 / 27.
A section counts under every op it uses: its custom rows stop at another track's op (affine.for 490, linalg.generic 436,
scf.for 375, transform.named_sequence 251, ...). The fails left at `f15679dcf` are none of E1's ops' printers: nvvm's
declarative formats and F's type and attribute parsers (51), and the class below (3). Every error row of an E1 op matches its
section's `expected-error` line (by hand, `errs.py`: 247 of 263 rows match; the 16 that do not are D's and F's, among them
`Dialect/Func/invalid.mlir#21`, `@$invalid_function_name`, whose message is the lexer's, `@ identifier expected to start with
letter or '_'`, before `func.func`'s parser sees the token).

## Decisions

**DECISION 633-E1-1 (aliases).** An attribute written as an alias (`#map`, `#trait`) stays the alias in the forms, as the text
writes it; the parser's decisions look through it (`resolve-attr-alias`, D's `attr-alias-value`): what the C++ holds after
`parseAttribute` is the value, the alias only its spelling. A printer elides a default only when the form is the literal value
(`printTransferAttrs`'s minor identity, `ContractionOp`'s `kind`), so the print reads back to the same forms; `memref.transpose`
prints its map bare (`affine-map-text`, through the section's alias definitions). Alternative considered: resolving every alias at
read, which loses the text's alias and breaks mode `:full` and the canonical judge.

**DECISION 633-E1-2 (LLVM types from their text until F).** LLVM's ops decide on LLVM types (`isCompatibleType`, a struct's
bodies, an array's element type, `LLVMVoidType`, a function type's parts). Until F's type forms and accessors are loaded, E1 reads
these from the type's text with `LLVMTypeSyntax.cpp`'s keywords (`llvm-type-kind`, `llvm-struct-body`, `llvm-array-element-type`,
`llvm-array-num-elements`, `llvm-function-type-parts`), splitting at the top level the way `dispatchParse` reads. Each accessor
calls F's of the same name in `arbace.repr.mlir.attrs.llvm` when that namespace is loaded (resolved at run time, the names E1 asked
F for on the board, 08:38:07Z); the text fallback reads any form by its printed text, F's `dialect-type` forms included (the
scratch merge with F: E1's ops-test passes, the tier 4,731 pass).

**DECISION 633-E1-3 (`:verify`).** MLIR prints an op that fails `verify()` in the generic form, all it holds with it
(`AsmPrinter.cpp`, `verifyOpAndAdjustFlags`); the C++ printers rely on the verifier (a `cast<MemRefType>`, an argument
`body.getArgument(i)`). Each registration carries `:verify`: ODS's generated checks the printers rely on, in
`OpEmitter::genTraits`' order (the size traits of regions, results, successors and operands with `Operation.cpp`'s messages, then
OpInvariants' required attributes), then the op's own `verify()` port: `function_interface_impl::verifyTrait` for `func.func`
and `llvm.func`, `GlobalOp::verify`'s conditions on the op alone (the string's byte length against the i8 array, appending's
array, the alignment; not the type's validity, the parent, comdat), `DmaStartOp::verify`, `TransferReadOp::verify` and
`TransferWriteOp::verify` (a permutation map written as an alias skipped: the op's form holds no alias definitions;
DataLayout's sizes those of the builtin integer, float and index types), `OuterProductOp::verify` (with its ODS vector
constraint), `MaskOp::verify` (not the mask's expected type nor the passthru's). D's `canonical-text` prints the section generic
when one fails (`8fc06947a`). Type and attribute constraints (ODS predicates) are not E1's: K's predicate table and M's verifier.

**DECISION 633-E1-4 (the directives' calling convention).** The format engine calls a directive's parser with one argument per
format parameter, in order (`(f p & args)`: a bound value, or a literal's C++ text: `"{}"`, `AsmParser::Delimiter::Square`), and
binds what it returns, a vector with one entry per parameter (nil for a literal or a `ref`, nil for an optional group that found
nothing); the printer `(g q op & args)` takes the values. The C++-shaped functions behind DynamicIndexList are public with the C++
parameters (`parse-dynamic-index-list`, `print-dynamic-index-list`), as `scf.forall`'s C++ calls them.

**DECISION 633-E1-5 (`vector.mask`'s masked results).** `MaskOp::print` writes the masked op inline without its results
(`printCustomOrGenericOp`), and `ensureTerminator` yields them; the forms need the values named. The read names an unnamed
masked op's results `%vector.mask.N` (N the section's count of such masks, in the text's order, so every print of the section
reads back to the same names; `%vector.mask.N:K` for K results), and the printer leaves those names out; a result the text named is
printed. Mode `:full` prints the mask's region as it was written (D's `print-region`: its items and the text between them the
layer's), so `{ op }` and the long form on lines both print back byte for byte; canonically the block's front op inline, as
`MaskOp::print` at the pin does (also for the empty mask: `{ vector.yield }`).

**DECISION 633-E1-6 (errors).** `return parser.emitError(loc, msg)` is `emit-error!` (MLIR's `custom op 'NAME' ` prefix);
`return failure()` after a callee's diagnostic keeps the callee's; `if (failed(f())) return parser.emitError(...) << msg` reports
both (`chain-error!`, `or-chain-error`: the second in `:mlir/also`), and a failure with no diagnostic of its own (`return
failure()` from a parser that emitted none) is reported by the caller's message alone (`silent-failure!`).

**DECISION 633-E1-7 (string lengths).** `StringAttr::getValue().size()` counts bytes: a character below 0x100 is one byte (the
lexer's `\XX` escapes give such characters, `Token::getStringValue`), any other its UTF-8 length (`string-byte-length`), for
`llvm.mlir.global`'s inferred `!llvm.array<N x i8>` and its verifier.

**DECISION 633-E1-8 (printing what does not verify).** The printers are reached by invalid ops in mode `:full` (written custom,
printed custom whatever their verifier says). They print what they can instead of failing: `printFunctionSignature` prints a
signature argument the entry block lacks as an external signature does (`func.func @f(f32) { ^entry: ...` prints back as
written); `rank` is 0 for a type with no shape.

**Classes left** (not E1's printers): `llvm.func @f() {` `}` with an empty body (`Target/LLVMIR/llvmir-invalid.mlir#34-#36`): the
C++ parser reads an empty region and the printer omits it, so mode `:full` cannot print the written `{}`; those three sections
expect errors from `#llvm.target_features` (F's). Attributes a C++ parser adds (`GlobalOp::parse`'s `unnamed_addr`,
`visibility_`) are properties; a generic text that writes them as discardable attributes reads to other forms until the generic
reader splits inherent attributes into properties as `Operation::setAttrs` does (D's).

## E1b: the other dialects' C++ syntax the core tier uses (2026-12-08)

**The list.** From the read level's rows over the core tier (the measure below, on the base): each `custom` row names the first
op or `custom<Name>` directive the read could not structure; counted per op, the C++ ones not E2's (scf, affine, linalg), D's
(declarative formats, `llvm.getelementptr`'s property) or F's (attributes, types) gave the order of the ports (the top on the
board, 10:08:21Z): `transform.named_sequence` (737 sections at `7d6e45986`), `gpu.warp_execute_on_lane_0` (84), omp's clause
directives (`omp.map.info` 47, `omp.parallel` 42, `omp.wsloop` 36, `omp.teams` 23, `omp.task` 16, `omp.target` 13, ...),
`transform.sequence`'s `SequenceOpOperands` (30), then by count `DimensionList` (`shard.grid` 10, the test dialect 4), nvvm's mma
ops (20), rocdl's `CachePolicy` (9), `gpu.func` and `gpu.launch` (6), `omp.unroll_*` (4), `test.region_if` (4). Each port cites
its source as `;; FILE: Class::method` (the table above).

**Measured.** `.tmp/e1/measure/measure.sh TAG [TREE]`: `bin/repr-mlir check PART ROWS --level roundtrip --threads 4` (as
`arbace_tool -m arbace.repr.mlir check`) over the core tier's 9,343 sections in ten parts of at most 1,000, one guarded process at
a time; each part 3.4 to 15 s wall, peak RSS at most 1.39 GB; the base in a scratch worktree of `mlir2-1208` at `235bb4fa0` (D, F
and I merged), E1b at `85ae53487` (`235bb4fa0` merged).

| tree | pass | fail | error | custom |
|---|---|---|---|---|
| base `mlir2-1208` at `7d6e45986` (10:08:59Z-10:10:13Z) | 7,177 | 10 | 373 | 1,783 |
| E1b's first ports with `7d6e45986` merged (10:10:13Z-10:12:01Z) | 8,254 | 15 | 379 | 695 |
| base `mlir2-1208` at `235bb4fa0` (10:24:05Z-10:25:08Z) | 7,146 | 9 | 414 | 1,774 |
| E1b at `85ae53487`, `235bb4fa0` merged (10:29:24Z-10:30:35Z) | 8,415 | 11 | 422 | 495 |

From the base at `235bb4fa0` to E1b: custom to pass 1,268, custom to error 9, custom to fail 2, error to pass 1
(`Dialect/Linalg/standard.mlir#1`, `vector.outerproduct` through type aliases, DECISION 633-E1-9). The 9 new errors are sections
that expect errors, each read error the section's `expected-error`: `Dialect/Linalg/transform-ops-invalid.mlir#8-#13`
(`transform.sequence`'s body now read, the errors of `transform.structured.vectorize`, the dynamic index list,
`tile_using_for`, `fuse`, `fuse_into_containing_op`) and `IR/invalid-custom-print-parse.mlir#0-#2` (DimensionList's
`invalid dimension`, `Failed parsing dimension list. Did you mean an empty list? ...`, `expected ']'`). The 2 new fails,
`Dialect/Linalg/transform-op-peel-and-vectorize.mlir#0` and `Dialect/Linalg/vectorization/convolution-with-patterns.mlir#14`,
are E2's `section-ssa-names` (a CHECK line's `%arg0` shifting a built region's names), fixed on `mlir2-E2-ops` at `478efcba3`.

Per op (the sections whose first stop on the base was the op; pass / fail / error / custom on E1b; every row in
`.tmp/e1/measure/per-op-e1b.tsv`): `transform.named_sequence` 893: 866 / 2 / 0 / 25; `gpu.warp_execute_on_lane_0` 84: 84 / 0 /
0 / 0; `omp.map.info` `custom<MapClause>` 63: 47 / 0 / 0 / 16; `omp.parallel` `custom<PrivateReductionRegion>` 50: 40 / 0 / 0 /
10; `transform.sequence` `custom<SequenceOpOperands>` 36: 28 / 0 / 6 / 2; `omp.wsloop` `custom<ScheduleClause>` 24: 24 / 0 / 0 /
0; `omp.teams` 21: 21 / 0 / 0 / 0; `omp.taskloop.context` 17: 7 / 0 / 0 / 10; `omp.task` 16: 14 / 0 / 0 / 2; `omp.target` 12:
11 / 0 / 0 / 1; `shard.grid` `custom<DimensionList>` 10: 10 / 0 / 0 / 0; `nvvm.mma.sync` 10: 10 / 0 / 0 / 0; `omp.canonical_loop`
10: 1 / 0 / 0 / 9; `gpu.binary` `custom<OffloadingHandler>` 9: 4 / 0 / 0 / 5; `rocdl` `custom<CachePolicy>` 9: 9 / 0 / 0 / 0;
`nvvm.mma.sp.sync` 6: 6 / 0 / 0 / 0; `gpu.func` 4, `gpu.launch` 2, `nvvm.mma.block_scale` 2, `nvvm.mma.sp.block_scale` 2,
`test.region_if` 4, `omp.unroll_heuristic` 2, `omp.unroll_partial` 2: all pass; `test.custom_dimension_list_attr` 4: 0 / 0 / 3 /
1. By dialect: transform 929: 894 / 2 / 6 / 27; omp 297: 237 / 0 / 0 / 60; gpu 99: 94 / 0 / 0 / 5; nvvm 20, shard 10, rocdl 9:
all pass; test 8: 4 / 0 / 3 / 1; in all 1,372: 1,268 / 2 / 9 / 93. The 93 stop now at other tracks' ops: D's ODS properties 58
(`llvm.add`'s and the other arithmetic ops' `overflowFlags` 38, `llvm.getelementptr`'s `noWrapFlags` 20), the test transform
extension's ops absent from `mlir/ods.edn` 17 (`transform.test.fuse_consumer` 8, `transform.test_consume_operand` 5, ...), D's
defaults 12 (`transform.structured.promote` 10, `llvm.intr.dbg.declare` 2), D's buildable types 5 (`gpu.launch_func`), and one
C++ directive left (`test.optional_custom_attr`).

**DECISION 633-E1-9 (types written through aliases).** A C++ parser's `parseType` returns the aliased type; the forms keep the
written `(type-alias "n")`. The parsers' decisions see through it (`c/resolve-type-alias`, the type counterpart of 633-E1-1):
`vector.outerproduct`'s vector checks and its result type, nvvm's operand-type inference. The registered verifiers see the op's
form without the section's alias definitions (`asm/verify-failure` passes none), so `c/with-ods-verify` skips the port's own
`verify()` on an op that writes a type or an attribute through an alias (ODS's generated checks still run), rather than call it
invalid and print the section generic. Alternative considered: passing the section's aliases to `:verify` (a change to D's API,
proposed on the board).

**DECISION 633-E1-10 (the C++'s own oddities kept).** The ports follow the pin where it is odd, as the pinned tests' CHECK lines
expect: `MmaOp::parse` infers a fragment's PTX type with `isAccumulator` = `iter.index() < 2` (NVVMDialect.cpp:916-917; the
other parsers and every printer `>= 2`); its missing `)` is an error only when the type count is not 3; `MmaOp::print`'s
`regTypes` holds the first operand's type alone (operandIdx 0), so the elided PTX-type attributes are those A's first type
infers; `" " << name << "["` ... `"] "` prints two spaces between fragments. `UnrollHeuristicOp::parse` takes an optional
`-> ()` its printer never writes (mode `:full` keeps it).

**DECISION 633-E1-11 (`gpu.launch`'s dependencies without `async`).** `LaunchOp::parse` resolves the `[...]` dependencies with
the async token type `parseAsyncDependencies` left null when `async` is absent (GPUDialect.cpp:1010-1021), which fails in
`resolveSSAUse` (a prior use's type against a null one). E1 resolves them as `!gpu.async.token` (D's `resolve-operands` takes no
null type) and so accepts what MLIR rejects; no section of the pinned tests writes it (36 write `gpu.launch async`).

**DECISION 633-E1-12 (the attributes a C++ parser builds).** The C++ builds attributes by `get` (`IntegerAttr`, `EnumAttr`,
`#nvvm.mma_type`, omp's clause enums). The ports make the form the attribute's generic text reads to in the parser's context:
`(int N i32)` for `CachePolicy`'s integer, F's `(dialect-attr "rocdl" "pre_gfx12_cache_policy" {:value ["glc" "slc"]})` for its
enums (the form of `#rocdl<pre_gfx12_cache_policy glc|slc>`, its bits read by F's `parse-enum-field`, EnumsGen's FieldParser,
so the message for a bad bit is FieldParser's), `c/parse-attribute-text` of `#nvvm.mma_type<...>` and of omp's enums, so the
generic print reads back to the same forms whichever track registers the attribute.

**Left (C++ syntax).** On E1b's measure 25 sections still stop at C++ syntax not ported: `test.pretty_printed_region` (3) and
`test.parse_custom_operation_name_api`'s `custom<CustomOperationNameEntry>` (2) need `parseGenericOperationAfterOpName` and
`parseCustomOperationName`, which D's API does not have; acc's `custom<Var>` (4, `Target/LLVMIR/openacc-llvm.mlir`; OpenACC.cpp's
`parseVar` decides on the `acc::PointerLikeType` interface, and acc's other directives follow it); `test.optional_custom_attr`'s
`custom<OptionalCustomParser>` (2); one section each: the test dialect's `SwitchCases`, `CustomOptionalOperand`,
`DummyRegionRef`, `OptionalLoc` directives and `test.wrapping_region`, `test.string_attr_pretty_name`,
`test.single_no_terminator_custom_asm_op`, `test.polyfor`, `test.isolated_region`, `test.affine_scope`, `spirv.module`,
`spirv.func`, `shape.assuming`, `async.execute`. Not ported either: the nvvm mma ops' `verify()`, the verifiers of `gpu.func` and
`gpu.launch` beyond ODS's (their `:verify` is ODS's alone), omp's ops' verifiers but `omp.loop_nest`'s and
`omp.canonical_loop`'s.

## E1c: three follow-ups after D2 (2026-12-08)

On `mlir2-E1-ops` after `mlir2-1208` at `c70058c23` (D2 merged; the core tier 8,811 pass by D's measure).

- **`vector.contract`'s trait with an alias inside** (`Dialect/Vector/ops.mlir#0`, `#contraction_trait1 = {indexing_maps = ...,
  iterator_types = #iterator_types1}`): `ContractionOp::parse` reads the dictionary `parseAttribute` built, whose values are the
  aliases' values; the port resolves the outer alias and now the `iterator_types` value and its strings too (DECISION
  633-E1-1's look-through; the forms keep the alias). `ops-test`: the section and an error case (a bad iterator type inside the
  nested alias, `unexpected iterator_type (sideways)`), both failing without the fix with the roundtrip's message, and the
  control `mute-contract-nested-alias`.
- **omp's name hooks** (print-check): `NewCliOp::getAsmResultNames` (its generator found by `decodeCli` over the value's uses:
  `canonloop...` for `omp.canonical_loop`, `grid<k>`/`intratile<k>` for `omp.tile`, `fused`/`canonloop_fuse` for `omp.fuse`, else
  `cli`) and `CanonicalLoopOp::getAsmBlockArgumentNames` (`iv...`), both through `generateLoopNestingName` (the region walk in
  reverse post order, the components' skips, `_r`, `_d`, `_s`), ported line by line into `arbace.repr.mlir.ops.omp`. The hooks
  see where their op is and who uses a value through two tables the canonical printer builds in `rename`
  (`arbace.repr.mlir.asmprinter`'s `value-uses`, bound as `names/*parent-of*` and `names/*uses-of*`). `getAsmBlockNames`'s
  `^body_entry` is not ported (the printer has no block-name hook; the entry block's label is not printed by
  `CanonicalLoopOp::print`).
- **`#llvm.di_derived_type`'s `flags = Zero`** (print-check, `Dialect/LLVMIR/debuginfo.mlir`): `OptionalParameter<"DIFlags",
  "DIFlags::Zero">`'s second argument is its summary (`AttrTypeBase.td`: `class OptionalParameter<string type, string desc =
  "">`), so its default is `DIFlags()`, the value 0, and `AttrOrTypeFormatGen.cpp`'s print guard `!(flags == DIFlags())` leaves
  it out. F's `default-form` took a value-initialized default for absent; an enum parameter's (not a `std::optional`'s) is now
  the enum's value 0: `Zero` for DIFlags (`di_derived_type`, `di_composite_type`, `di_local_variable`), `None` for
  `di_compile_unit`'s `emissionKind`, `Default` for its `nameTableKind`. `bin/repr-mlir attrs`: two rows of the record change,
  `["llvm # di_compile_unit" :canonical 21]` to 17 and `:normalized 26` to 30: four sections write `emissionKind = None`
  (`Dialect/LLVMIR/inlining-loop-annotation.mlir#0`, `Dialect/LLVMIR/loop-metadata.mlir#1`, `Target/LLVMIR/llvmir-debug.mlir#11`,
  `Target/LLVMIR/loop-metadata.mlir#15`), which MLIR's printer leaves out; three control cases.
- **`vector.mask`'s masked op in mlir-opt's output** (found by the print-check once `Dialect/Vector/ops.mlir` read through):
  `MaskOp::print` calls `printCustomOrGenericOp`, which prints no results. The port printed a copy of the op without its read
  names, which lost the op's identity (how it was read), so the op printed generic. Now the op itself is printed, its results
  left out (`asm/print-custom-or-generic-op`'s new `results?` argument, D's API, additive), always for mlir-opt's output
  (`pr/*mlir-opt*`), and for the read level's canonical print unless the text named them (DECISION 633-E1-5).

Records: `test/mlir/print-results.edn` re-recorded (16 rows, every one an improvement: 12 fail to pass, of them E1c's
`Dialect/LLVMIR/debuginfo.mlir`, `Dialect/OpenMP/cli-canonical_loop.mlir`, `cli-unroll-heuristic.mlir`, `cli-unroll-partial.mlir`,
`Dialect/Vector/ops.mlir`, and D2's; 4 fail to fail that stop later, D2's and `Dialect/OpenMP/ops.mlir` now at
`omp.declare_simd`'s `custom<UniformClause>`), `test/mlir/attrs-results.edn` (the two rows above); the class `:name-hooks-uses`
of `test/mlir/divergences-print.edn` removed (its files pass); the controls `:broken-result-names-omp` and `:positive-omp-cli` in
`test/mlir/controls-print.edn`.

## E1d: the C++ syntax and the verifiers left (2026-12-08)

On `mlir2-E1-ops` after `mlir2-1208` at `6e7641191`, then `f4838db3c` (D3, L3, P, Q merged). The coordinator's four items:

1. **`omp.declare_simd`'s `custom<UniformClause>` and what `Dialect/OpenMP/ops.mlir` stops at next.** P had already ported
   `UniformClause` (`ops/omp_cli.ae`, merged with P), so E1d's copy was dropped before its commit (board, 11:54:00Z). With it
   `Dialect/OpenMP/ops.mlir` passes print-check, and still passes with E1d's verifiers (print-check at E1d's head with
   `f4838db3c` merged: 134 of 184, every row as at `f4838db3c` itself).
2. **The single-section items of E1b's Left list.** P holds `spirv.module`, `spirv.func`, `shape.assuming`, `async.execute`,
   `test.pretty_printed_region`, `CustomOperationNameEntry`, `OptionalCustomParser` and the test dialect's other ops (P's
   list, board 10:42:57Z; merged with P). E1d ported the two directives left over: `custom<CustomOptionalOperand>`
   (`test.oilist_custom`, `IR/traits.mlir#69` passes) and `custom<DummyRegionRef>` (`IR/region.mlir#7`, which then prints
   `{ ^bb0: }` as `{ }` and reads back blockless, the class `:empty-entry-block` of `test/mlir/divergences-read.edn`, P's DECISION
   633-P6 (a)), in `ops/test.ae` from `test/lib/Dialect/Test/TestFormatUtils.cpp` (`61055fe79`).
3. **acc's `custom<Var>`.** P's, with OpenACC's other directives (`ops/openacc.ae`).
4. **The verifiers not ported.** Each port read from the pin, with `ops-test` cases from the pinned invalid tests and controls:
   - `nvvm.mma.sync`, `nvvm.mma.sp.sync`, `nvvm.mma.block_scale`, `nvvm.mma.sp.block_scale` (`93d9d7b82`;
     `lib/Dialect/LLVMIR/IR/NVVMDialect.cpp`: `MmaOp::verify`, `MmaSpOp::verify`, `MmaBlockScaleOp::verify`,
     `MmaSpBlockScaleOp::verify`). Over the core tier's 255 such ops the 8 expected errors match and the 247 valid ones
     verify. The sparse and block-scale ops have no pinned invalid test: their error cases are one-attribute mutations of the
     pinned valid tests' first functions (DECISION 633-E1-16).
   - `gpu.func` and `gpu.launch` beyond ODS (`7cbce7be4`, `226651929`; `lib/Dialect/GPU/IR/GPUDialect.cpp`: `GPUFuncOp::verifyType`
     and `verifyBody` through `function_interface_impl::verifyTrait`, `LaunchOp::verify`, `LaunchOp::verifyRegions`). Over the
     pinned tests' sections that hold either op (220 files), judged whole: the 11 expected errors match, the 391 valid sections
     verify (396 at the final head); the 37 other expectations are other ops' (`gpu.dynamic_shared_memory`, `gpu.return`), ODS's attribute constraints,
     HasParent, or passes' errors.
   - omp's ops beyond `omp.loop_nest` and `omp.canonical_loop` (`404bf490f`, new namespace `arbace.repr.mlir.ops.omp-verify`,
     `ops/omp_verify.ae`): `lib/Dialect/OpenMP/IR/OpenMPDialect.cpp`'s `verify()` and `verifyRegions()` of 47 ops with their
     clause checks (`verifyReductionVarList`, `verifyPrivateVarList`, `verifyAlignedClause`, `verifyNontemporalClause`,
     `verifyLinearModifiers`, `verifySynchronizationHint`, `verifyNumTeamsClause`, `verifyDependVarList`, `verifyMapClause`,
     `verifyMapInfoDefinedArgs`, `verifyCopyprivateVarList`, `verifyDynGroupprivateClause`, `verifyOrderedParent`,
     `verifyAlignment`, ...), the loop transformations' (`NewCliOp::verify`, `TileOp::verify` with `checkApplyeesNesting`,
     `FuseOp::verify`, over `decodeCli` and `LoopTransformationInterface`'s operand roles), the interfaces' verifiers (`BlockArgOpenMPOpInterface`, `LoopWrapperInterface::verifyImpl`,
     `ComposableOpInterface::verifyImpl`), `include/mlir/Dialect/OpenACCMPCommon/Interfaces/AtomicInterfaces.td`'s
     `verifyCommon`, `verifyRegionsCommon` and `AtomicUpdateOpInterface`'s, the traits omp's ops carry (`SingleBlock`,
     `SingleBlockImplicitTerminator`, `HasParent`, `HasAncestor`, `AllTypesMatch`) and the ODS attribute and region constraints
     they use (`I64ArrayAttr`, `IntPositive`, `StrAttr`, `IntMinValue`, `SizedRegion`, `MaxSizedRegion`, omp.iterator's result),
     in the order `OpDefinitionsGen.cpp` and `IR/Verifier.cpp` run them. Over the pinned tests' sections that hold an `omp.` op
     (190 files), judged whole by `asm/verify-failure` at E1d's head with `f4838db3c` merged: 317 expected errors match, 0 other
     message, the 382 valid sections verify (0 false positives); 56 expectations are not caught: 49 are the LLVM IR
     translation's (`Target/LLVMIR/openmp-todo.mlir` 43, `openmp-llvm-invalid.mlir` 6, mlir-translate's, no verifier's), and 7
     are the Dialect tests' not ported (Left below). 60 sections that expect errors do not read (their errors are the
     reader's). Before the merge (P's `omp.tile` and `omp.fuse` formats not yet in) the same scan gave 302, 0, 374, 56.

The scans are scratch (`.tmp/e1/verify-scan.ae`'s `scan-sections`, `.tmp/e1/vsec-omp.ae`, `vsec-gpu.ae`, through the guard,
about 13 s each by `date -u`, under `GOMEMLIMIT=2500MiB`; their peak RSS was not measured); the cases they found are in
`ops-test`.

**D's ask** (board, 12:33:15Z): `ops/common.ae`'s `chain-error!` (a C++ parser's `return parser.emitError(loc) << msg` after a
callee's failure) now throws `asm/more-errors`, the second diagnostic in the error's `:mlir/more [[AT MSG]]` (D3's contract;
`:mlir/also` before, which nothing read). `ops-test`'s chained cases check both messages of `Dialect/LLVMIR/invalid.mlir#33` and
`#35` (`llvm.call`'s trailing types), with a control.

**The check.** `ops-test` (290 checks, 0 failing): the verify cases gain `:section` (the whole section's
`asm/verify-failure`: the engine's order, the section's forms bound), 24 omp error cases from `Dialect/OpenMP/invalid.mlir` and
`invalid-interface.mlir` (one per verifier family: atomic read, update, capture, compare; private and reduction lists; the loop
wrapper; composite nesting; map types; host_eval; workdistribute; cancel; declare_reduction's regions; private's copy region;
the iterator's step; loop_nest's parent; HasAncestor; AllTypesMatch; the block arguments; MaxSizedRegion; the critical
symbol; IntPositive), two valid functions of `Dialect/OpenMP/ops.mlir` (`@omp_target_host_eval`, `@omp_atomic_capture`), four
cases of the loop transformations from `invalid-tile.mlir` and `invalid-fuse.mlir` (`new_cli`'s generator, a tile's perfect
nest and rectangular nest, a complete fuse's generatees) with two valid functions of `cli-tile.mlir` and `cli-fuse.mlir`, the
gpu.launch cases moved to `:section`, and the chained cases. New controls: `:verify` pairs (a valid case judged by an error
case's message), `:verify-preorder` (the subject's section verified with each op's `:verify-regions` before its nested ops,
which must not give MLIR's message: `Dialect/OpenMP/invalid.mlir`'s `@omp_loop_invalid_nesting2`, whose `omp.simd` is
verified by its region's `omp.loop` first) and `:chained`.

**Proofs** (through the guard, at the head with `mlir2-1208` `6d621e8ff` merged; times from `date -u`): `bin/repr-mlir roundtrip
core-tier samples` 8,825 pass of 9,343, 0 unclassed (9 canonical-invalid, 18 custom-syntax, 2 empty-entry-block, 453
expects-errors, 36 format-engine), samples 10 of 10 (12:52:52Z-12:54:30Z, peak RSS 2.11 GB); its 12 "was :pass, now :fail" are
D3's (the same at `f4838db3c` alone: sections that expect errors, now read errors with mlir-opt's message, K's gap list, for
the record's re-recording); `ops-test` 290, 0 failing (peak 1.18 GB), `ops-test-e2` 73, `asm-test` 106; print-check 134 of 184
(12:51:46Z-12:52:45Z, peak 1.69 GB), every row as at `f4838db3c` itself (its 6 unclassified rows there too, none E1's), so
`test/mlir/print-results.edn` is not re-recorded by E1d (no row improves over the base; the 39 rows that differ from the record
are the merged tracks').

**DECISION 633-E1-13 (`verifyRegions` after the nested ops).** `IR/Verifier.cpp` verifies an op's invariants (the size traits,
OpInvariants, the traits' `verifyTrait`, `verify()`), then its regions' ops, then `verifyRegionInvariants` (the region traits,
the interfaces with `verifyWithRegions`, `verifyRegions()`). The order decides which message a test sees
(`Dialect/OpenMP/invalid.mlir`: a parent's `verifyRegions` fails only after its child's `verify` passed, #192-#203, #257, #305,
#321). `asm/verify-failure` (D's, additive, announced 12:18:27Z and in this note) now runs a registration's `:verify-regions` after
the op's nested ops; `:verify` keeps running before them. E1's earlier verifiers stay in `:verify` (none of them looks into
nested ops but `gpu.launch`'s, moved). Alternative considered: one `:verify` that walks the regions itself (the messages of
nested ops would come out of the parent's verifier, twice when the walk reaches them).

**DECISION 633-E1-14 (the IR around an op).** OpenMP's verifiers ask of the IR around the op: the parent op and its ancestors
(`getParentOfType`, HasParent, HasAncestor, the composite nesting), an operand's defining op and a value's users (`map.info`'s
members, `host_eval`'s uses, the atomic ops' operands), a symbol (`SymbolTable::lookupNearestSymbolFrom`: privatizers,
reductions, mappers, `omp.critical`'s name). The op forms carry none of it. `asm/verify-failure` binds `asm/*verify-forms*` to the
section's forms; `omp-verify` builds once per section (by identity) the parents, the values (scoped as the reader scopes them:
a region's names shadow, an isolated op's do not reach out) and the users, and asks of them. Outside `verify-failure` the
binding is nil and those checks are skipped, as `c/with-ods-verify` skips an op written through aliases (DECISION 633-E1-9).
`CriticalOp::verifySymbolUses` (SymbolUserOpInterface, which MLIR runs from the symbol table's verifier after the ops) runs at
the op, in its `:verify-regions`; no pinned test has another error between them.

**DECISION 633-E1-15 (ODS's constraints, locally).** The ODS checks omp's tests expect (`I64ArrayAttr`'s, `IntPositive`'s,
`StrAttr`'s, `IntMinValue`'s, `SizedRegion`'s, `MaxSizedRegion`'s, `AllTypesMatch`'s, the HasParent and HasAncestor traits) are
ported in `omp-verify` from the op records' constraints and traits (`asm/op-def`), for omp's ops alone, in ODS's order (the
attribute constraints, the region constraints, then the traits in declaration order); a generic implementation for every
dialect is K's predicate table's and M's verifier's (DECISION 633-E1-3). An untyped integer in an `I64ArrayAttr` (`[128]` in a
property) is i64, as ODS builds it. ODS's generic operand checks (an operand's type, `operandSegmentSizes`' count, an optional
group's size) are not ported (Left).

**DECISION 633-E1-16 (cases where the pin has no invalid test).** `MmaSpOp::verify`, `MmaBlockScaleOp::verify` and
`MmaSpBlockScaleOp::verify` have no `expected-error` in the pinned tests. Their cases take the pinned valid tests' first
functions (`Dialect/LLVMIR/nvvm-mma-sp.mlir`, `nvvm-mma-blockscale.mlir`, `nvvm-mma-sparse-blockscale.mlir`) as the valid case and
change one attribute for the error (the shape, `scale_vec_size`, the geometry), the message the C++'s `emitOpError` text. Likewise
`gpu.launch`'s "needs to be named when async keyword is specified" is never emitted at the pin (`getNumResults() == 0 &&
getAsyncToken()`: the token is the optional result, null without one): ported as the C++ reads, no case.

**Left.** Not ported, each an uncaught expectation of the pinned Dialect tests: `ComposableOpInterface`'s dominance checks
(`Dialect/OpenMP/invalid-interface.mlir#5`, "nested combined child op is part of a loop", `#6`, "doesn't unconditionally
execute"; they need the dominance info of the region tree), `TaskloopContextOp`'s bounds defined outside it or by pure,
regionless ops (`invalid.mlir#303`; it needs the ops' memory effects), ODS's generic operand checks (`#185`, `#285`, `#286`; not
an op's own, M's verifier), and `#91`'s "invalid kind of type specified" (`omp.atomic.update %x : i32`: the format's
`type($x)` parsed against the type interface `PointerLikeType`, `parseCustomTypeWithFallback`, a typed parse of the format
engine, D's; D3's typed parses cover the builtin classes). The LLVM IR translation's errors (49) are mlir-translate's.
print-check's rows in E1's dialects that still fail stop at other tracks' work: `gpu.wait`'s buildable type
(`Dialect/GPU/ops.mlir`, `sparse-roundtrip.mlir`) and `llvm.mlir.metadata_as_value`'s (`Dialect/LLVMIR/roundtrip.mlir`), and
`memref.distinct_objects`' `inferReturnTypes` (`Dialect/MemRef/ops.mlir`): D's engine; the test transform extension's ops
absent from `mlir/ods.edn` (`Dialect/Transform/test-dialect-injection.mlir` and the two `include/` files): H's.

## E1e: the core's hand verifiers (ML6, 2026-12-08)

On `mlir2-E1-ops` after `mlir2-1208` at `d7173be60`. The task: MLIR-SURVEY.md's ML6 hand verifiers of the core tier's dialects,
each ported from the pin with the pinned `invalid*.mlir` sections as cases.

**The frame** (`a9b0d2354`):
- `bin/repr-mlir verifier-census [--record]` (`make mlir-verifier-census`; `test/mlir/verifiers.ae`): every op of the core
  tier's 16 dialects whose ODS record has `hasVerifier` or `hasRegionVerifier` (`mlir/ods.edn`'s `:flags`), with the C++ its
  registration ports (`:verify-cpp`, `:verify-by`, which `arbace.repr.mlir.ops.verify-util/port!` sets) or a port outside the
  registry (`builtin.module`'s `ModuleOp::verify`, M's `arbace.mlir.verify`); `test/mlir/verifier-census.edn` holds the record,
  a plain run compares (exit 1 on a difference).
- `bin/repr-mlir verifier-scan [DIALECT...] [--load FILE]` (`make mlir-verifier-scan`): every section of the core tier
  (`.tmp/repr-mlir/lists/core-tier.tsv`, 9,343) read and judged whole by `asm/verify-failure` (the registrations' `:verify` and
  `:verify-regions` in IR/Verifier.cpp's order, the section's forms bound) against its `expected-error` texts: `match`, `other`
  (a failure none of them contains), `none`, and for a section that expects no error `false` (a false positive: exit 1) or
  `valid-ok`, per dialect (the expected error's op's dialect; a valid section under each dialect it holds). About 50 s, peak
  1.4 GB.
- Their negative controls, `test/mlir/controls-verifiers.edn`: the census without one op's port must differ from the record
  (2); a section judged by the scan's own judge with a verifier that fails everything must be `false`, with every
  registration's verifiers taken away `none`, with its expected texts replaced `other`, and as it is `match` or `ok` (6).
- `bin/repr-mlir verifier-cases FILE... [--load FILE]`: a group's cases and controls, `test/mlir/ops-e1e/GROUP.edn` (`ops-test`
  runs every such file): each case a whole section judged by `asm/verify-failure` (nil or a message containing the expected
  text); the controls `:verify` (a case judged against another's expectation) and `:mute-verify` (a case judged with the op's
  port taken away: ODS's checks alone), each of which must fail.
- `arbace.repr.mlir.ops.verify-util` (`ops/verify_util.ae`): the section's context moved out of `omp-verify` (parents,
  defining ops, users, block arguments, symbols, operand groups), `port!` (a registration's `:verify` composed after the one
  there, `:verify-regions` likewise, ODS's checks first, an alias-written op skipped, `:verify-cpp` cited) and the shaped
  types' queries.
- `FunctionOpInterface`'s "type of entry block argument" message quotes its types as the pin's diagnostic prints them
  (`Dialect/LLVMIR/func.mlir#6` was `other`, now `match`).

**The census before E1e:** 160 ops, 7 ported (E1's `vector.transfer_read`, `transfer_write`, `outerproduct`, `mask` (part),
`memref.dma_start`, `llvm.mlir.global` (part); M's `builtin.module`). By dialect (ported of total): affine 0/16, arith 0/10,
bufferization 0/3, builtin 1/2, cf 0/1, complex 0/2, func 0/1, linalg 0/16, llvm 1/37, memref 1/19, scf 0/10, tensor 0/15,
vector 4/28. The survey's 148 (§4, §14) counts the C++ definitions otherwise; the census counts ODS's flags (156 `hasVerifier`,
10 `hasRegionVerifier`, 6 ops with both), DECISION 633-E1-17.

**The scan before E1e** (13:09:30Z to 13:10:18Z, peak 1.41 GB): 74 match, 4 other, 2,095 none, 0 false over the core tier; of
the core dialects: vector 37 match / 190 none, memref 13 / 132, tensor 0 / 76, linalg 0 / 191, affine 0 / 69, scf 0 / 68,
arith 0 / 154, llvm 9 / 301 / 1 other, func 4 / 43 / 3 other, bufferization 0 / 25, cf 0 / 7, complex 0 / 4, builtin 0 / 3.
Many `none` rows are ODS constraints (K's predicate table and M's verifier, not run by `asm/verify-failure`), parser errors
and, for llvm, the LLVM IR translation's.

**E1d's Left items** (`ops/omp_verify.ae`): `ComposableOpInterface::verifyImpl`'s two dominance checks of a combined op, over
the region's blocks and their terminators' successors (`Block::isReachable` from the nested op's block's successors; dominance
as "every path from the entry to an exit block passes the nested op's block"), and `TaskloopContextOp::verifyRegions`' bounds
(`isValidBoundValue`: a value defined outside the region, else a regionless pure op with valid operands; `isPure` from the
op's ODS traits, `ConditionallySpeculatable` with `AlwaysSpeculatableImplTrait` and `NoMemoryEffect` or
`RecursiveMemoryEffects`; an op whose purity rests on its C++ (`getSpeculatability`, `getEffects`) taken as pure, so that no
valid op fails, DECISION 633-E1-18). The omp sections' scan: 317 to 320 matched (`invalid-interface.mlir#5`, `#6`,
`invalid.mlir#303`), the 382 valid sections still verify; `test/mlir/ops-e1e/omp.edn`: 8 cases (the three pinned sections,
five valid or invalid edits of them), 5 controls.

**The ports** (`9c6a19bbd`, then linalg's in the next commit): six groups, each ported by a sub-agent of E1 from the pin with the
brief `.tmp/e1/e1e-brief.md` (not committed: the rules of the work, the API, the judge), reviewed and wired by E1
(`arbace/repr/mlir/dialects.ae` requires them last, so that each port composes after the registration there). Every function
cites its C++ (file and function) above it; every op's registration names it (`:verify-cpp`), read by the census.
- `ops/verify_tm.ae` (tensor, memref): every op's `verify()`/`verifyRegions()`; OffsetSizeAndStrideOpInterface
  (`verifyOffsetSizeAndStrideOp`), ReshapeOpsUtils (`verifyReshapeLikeTypes`, `isReassociationValid`), `isRankReducedType`,
  `computeMemRefRankReductionMask`, the strided layouts' strides (`getStridesAndOffset` by a polynomial linearization of the
  affine layout; a layout with floordiv, ceildiv or mod unknown: its checks skipped), IndexedAccessOpInterface, CastOpInterface's
  `areCastCompatible`, `memref.global`'s Symbol visibility, `memref.copy`'s SameOperands traits; `memref.get_global`'s
  `verifySymbolUses`. Skipped: `memref.transpose`'s canonical-type comparison (needs `simplifyAffineExpr` on semi-affine
  expressions). Types in messages printed as MLIR uniques them (an identity layout, `offset: 0`, memory space 0 dropped).
- `ops/verify_vector.ae` (vector): the 24 ops' `verify()`, `isBroadcastableTo`, `inferStridedSliceOpResultType` and the
  integer-array helpers, contract's `verifyOutputShape` and dimension maps, the InferTypeOpInterface check of `vector.extract`
  and `vector.shuffle` (after `verify()`), `vector.mask`'s rest (`getExpectedMaskType` for the seven maskable ops, the
  passthru checks), `verifyLoadStoreMemRefLayout`. In E1's `ops/vector.ae`: the transfer ops' mask message quotes its types,
  `verify-outerproduct` leaves the non-vector operand to ODS. Skipped: IndexingMapOpInterface's `verifyImpl` on contract (no
  pinned expectation), DLTI sizes in `vector.bitcast` (the builtin defaults only), `StridedLayoutAttr::isIdentity`.
- `ops/verify_aac.ae` (affine, arith, complex): affine's ops with `isValidDim`/`isValidSymbol` and their helpers
  (`isTopLevelValue`, `getAffineScope`, `isDimOpValidSymbol`, `isMemRefSizeValidSymbol`; true, false or unknown, only a definite
  false fails), `verifyMemoryOpIndexing`, `AffineForOp::verifyRegions`, `AffineParallelOp`'s reductions; arith's `verify()`s
  (`verifyExtOp`, `verifyTruncateOp`, `ConstantOp`), CastOpInterface with each cast's `areCastCompatible`, and the traits
  `SameOperandsAndResultShape`/`Type`, `SameTypeOperands`, `Elementwise` on every arith op; complex's two.
- `ops/verify_scf.ae` (scf, cf, func, builtin, bufferization): scf's ten, RegionBranchOpInterface's
  `verifyTypesAlongControlFlowEdges` (scf.for, while, if, execute_region, index_switch), LoopLikeOpInterface,
  DestinationStyleOpInterface on forall, the structural traits of these ops (SingleBlock, SingleBlockImplicitTerminator,
  NoRegionArguments, HasParent/ParentOneOf, also of scf.yield, scf.condition, func.return); `cf.switch`, BranchOpInterface's
  `verifyBranchSuccessorOperands` (cf.br, cond_br, switch), cond_br's branch weights; `FuncOp::verifyRegions` with
  Bufferization's region-argument attributes, `func.call`'s and `func.constant`'s `verifySymbolUses`;
  `builtin.unrealized_conversion_cast`; bufferization's three. Not ported: BufferizationDialect::verifyOperationAttribute (a
  dialect attribute on any op).
- `ops/verify_llvm.ae` (llvm): the 37 ops' `verify()`/`verifyRegions()` and their helpers (`verifyAtomicMemOp`,
  `verifyStructIndices`, `verifyCallOpVarCalleeType`, `verifyOperandBundles`, `verifyComdat`, `verifyBlockTags`,
  `checkGlobalXtorData`, `verifyStructArrayConstant`, `verifyModuleFlagValue`), the symbol uses of call, invoke, addressof,
  dso_local_equivalent, blockaddress, ifunc, global_ctors/dtors, the dialect hooks of `llvm.func`'s arguments and results
  (LLVM's and NVVM's), the SymbolOpInterface parent check on llvm's symbol ops; E1's `verify-global` takes any 8-bit integer
  element. Not ported: `verifyCallOpDebugInfo` (the forms keep no locations), AccessGroup/AliasAnalysis interfaces (ODS fails
  first in the tests), `LLVMDialect::verifyOperationAttribute` (`llvm.data_layout`, needs `llvm::DataLayout::parse`).
- `ops/verify_linalg.ae` (linalg): the 16 ops' `verify()` (matmul and batch variants' broadcast maps, contract, map, reduce,
  transpose, broadcast, softmax, the winograd transforms, pack/unpack's common checker, index, yield) and, on the 91 ops with
  `LinalgOp::Trait`, `verifyStructuredOpInterface` (with IndexingMapOpInterface and the YAML ops'
  `verifyIndexingMapRequiredAttributes`), DestinationStyleOpInterface, the convolution, fill and contraction interfaces, in
  ODS's trait order. The YAML ops' indexing maps, iterators, interfaces and index attributes from `mlir/linalg-named-maps.edn`,
  generated from the pinned YAML (`bin/repr-mlir linalg-named gen-maps|check-maps`, `test/mlir/linalg_maps.ae`, through
  `arbace.mlir.linalg-yaml`'s reader; DECISION 633-E1-23). Not ported: the contraction interface's `isContractionBody` (no
  pinned expectation; it asks MemoryEffectOpInterface).

**The census after** (`test/mlir/verifier-census.edn`, recorded): 160 of 160 ported, by E1 5 (the earlier ports of the vector transfer ops, `outerproduct`, `mask` and
`memref.dma_start`, completed or fixed by E1e where noted), E1e 154, M 1. Every
dialect complete: affine 16, arith 10, bufferization 3, builtin 2, cf 1, complex 2, func 1, linalg 16, llvm 37, memref 19, scf
10, tensor 15, vector 28.

**The scan after** (14:02:56Z to 14:04:15Z, 79 s, peak 1.55 GB): 1,024 match, 18 other, 1,131 none, **0 false**; its 6
controls as they must be. Per dialect (match / other / none / false; valid sections that verify):

| dialect | before | after | valid |
|---|---|---|---|
| affine | 0 / 0 / 69 / 0 | 58 / 0 / 11 / 0 | 782 |
| arith | 0 / 0 / 154 / 0 | 72 / 0 / 89 / 0 | 3,139 |
| bufferization | 0 / 0 / 25 / 0 | 12 / 0 / 13 / 0 | 155 |
| builtin | 0 / 0 / 3 / 0 | 1 / 0 / 2 / 0 | 1,027 |
| cf | 0 / 0 / 7 / 0 | 4 / 0 / 3 / 0 | 108 |
| complex | 0 / 0 / 4 / 0 | 4 / 0 / 0 / 0 | 14 |
| func | 4 / 3 / 43 / 0 | 16 / 3 / 39 / 0 | 5,416 |
| linalg | 0 / 0 / 191 / 0 | 187 / 7 / 32 / 0 | 1,555 |
| llvm | 9 / 1 / 301 / 0 | 243 / 4 / 68 / 0 | 1,087 |
| memref | 13 / 0 / 132 / 0 | 114 / 2 / 29 / 0 | 1,097 |
| scf | 0 / 0 / 68 / 0 | 50 / 2 / 17 / 0 | 737 |
| tensor | 0 / 0 / 76 / 0 | 67 / 0 / 9 / 0 | 1,272 |
| vector | 37 / 0 / 190 / 0 | 168 / 0 / 59 / 0 | 1,085 |
| all | 74 / 4 / 2,095 / 0 | 1,024 / 18 / 1,131 / 0 | |

The 18 other, each a check MLIR emits first that is not a hand verifier (ODS's, K's table and M's verifier, or the core
verifier's): `Dialect/LLVMIR/invalid.mlir#39`, `#96`, `#98` (operand and type constraints), `Target/LLVMIR/arm-sme-invalid.mlir#2`
(arm_sme's PredOpTrait), `Dialect/MemRef/invalid.mlir#105` (IntPositive), `#124` (TypesMatchWith), `Dialect/SCF/invalid.mlir#28`
(Verifier.cpp's "empty block: expect at least a terminator"), `#44` (SizedRegion), `IR/invalid-func-op.mlir#4`, `#5` (the
Symbol interface's parent check, M's), `IR/invalid.mlir#20` (a parser error, redefinition), `Dialect/Linalg/invalid.mlir#32`,
`#38`, `#71`, `named-ops.mlir#6`, `#7` (ODS constraints), `named-ops.mlir#5` (property conversion at parse time),
`named-ops-fail.mlir#42` (arith.select's AllTypesMatch). The none rows left: ODS's constraints and traits, parser errors,
Verifier.cpp's structural errors, LLVM IR translation's and passes' errors; the groups' scans list them by section
(`.tmp/e1/*/scan*.txt`).

**The cases** (`test/mlir/ops-e1e/`; `bin/repr-mlir verifier-cases test/mlir/ops-e1e/*.edn`, 924 checks, 0 failing; also run
by `ops-test`, 1,214 checks, 0 failing): tm 245 cases (170 error, 75 valid), 43 controls (4 `:verify`, 39 `:mute-verify`);
vector 119 (94, 25), 30 (4, 26); aac 98 (71, 27), 17 (5, 12); scf 89 (78, 11), 28 (6, 22); llvm 125 (118, 7), 13 (4, 9); linalg
95 (88, 7), 9 (3, 6); omp 8 (4, 4), 5 (3, 2). The cases are the pinned sections (each label or comment names its file and
section) but for 36 written ones, each for a check no pinned test reaches or a valid variant (tm 8, llvm 3, linalg 20, omp 5:
edits of the pinned sections named in their labels).

**The other checks at E1e's head:**
- `bin/repr-mlir roundtrip core-tier samples` (13:53:30Z to 13:55:35Z, peak 2.30 GB): exits 0; core tier 8,834 pass of 9,343
  (8,825 at `d7173be60`), 0 unclassed; 9 recorded non-passes pass now (sections whose expected error the verifiers now give:
  `Dialect/Affine/invalid.mlir#26`, `#36`, `#37`, `Dialect/Func/invalid.mlir#4`, `Dialect/Linalg/invalid.mlir#18`, `#66`, `#182`,
  `Dialect/SCF/invalid.mlir#45`, `#56`), for the coordinator's re-record.
- `bin/repr-mlir print-check` (13:55:52Z, 59 s, peak 1.74 GB): 134 of 184, the same rows as at `d7173be60`; its 4 unclassified
  rows are P2's.
- `bin/repr-mlir bytecode check runs samples bytecode-tests core-tier` (13:57:03Z to 13:59:15Z, peak 2.49 GB): every count and
  every failure line as at E1e's start (runs 55 of 84, samples 15 of 16, bytecode-tests 68 of 69, core tier 6,580 of 6,588);
  its exit 1 is the record's (31 passing rows not in `test/mlir/bytecode-results.edn`, last recorded at L3, and SMT's 3 rows).
- `bin/repr-mlir verify-ods check` (13:59:22Z, 77 s, peak 1.68 GB): 0 false positives, the controls failing as they must; the
  results differ from `test/mlir/verify-ods-results.edn` (recorded at `6d621e8ff`) by two sections of B2 read now (unread 12 to
  10, clean 711 to 713), reading not verifying (likely E1d's `test.oilist_custom` and `DummyRegionRef` syntax, merged after the
  record); K's file, not re-recorded.
- omp's and gpu's section scans (E1d's): omp 320 matched, 382 valid verify; gpu 11 and 396, as at E1d's end.

**DECISION 633-E1-17 (the census's count).** The census counts the core tier's ops whose ODS record sets `hasVerifier` or
`hasRegionVerifier` (`mlir/ods.edn`'s flags: 156 and 10, 6 ops with both: 160). The survey's 148 (§4, §14) counted otherwise
(its rule is not recorded); the C++ definitions at the pin agree with the flags (`grep '^LogicalResult .*::verify\(Regions\)\?()'`
over the core dialects' `IR/*.cpp`). The census is the command's, recorded, so the count is reproducible.

**DECISION 633-E1-18 (purity and effects from ODS traits).** `isPure` (TaskloopContextOp's bounds, affine's `isValidSymbol`) and
`isMemoryEffectFree` (`memref.generic_atomic_rmw`) are read from the op's ODS traits: `ConditionallySpeculatable` with
`AlwaysSpeculatableImplTrait` (or `RecursivelySpeculatableImplTrait`) and `NoMemoryEffect` (or `RecursiveMemoryEffects`) pure,
no `ConditionallySpeculatable` or no memory-effect trait impure. An op whose answer rests on its C++ (`getSpeculatability`,
`getEffects`) is unknown, and an unknown never fails an op (taken as pure; in affine's three-valued rules it ends the check).
llvm's global initializers ask `hasNoEffect`, where an op with C++ effects counts as having them, as the C++ answers for the
ops of the pinned tests (0 false in the scan). Alternative considered: a table of each op's C++ effects (no source to derive it
from mechanically).

**DECISION 633-E1-19 (ops written through aliases, extending 633-E1-9).** A port of an op that writes a type or attribute
through an alias (`!name`, `#name`) runs on the op's copy with the section's alias definitions applied (verify-util's
`with-aliases-resolved`, through `port!`'s guard and `c/with-ods-verify`, `c/run-resolved`), when `asm/*verify-forms*` holds
the section; without it the port is skipped as before. The copy keeps every form that holds no alias identical, and the
context's questions translate copies and forms (`form-of`, `copy-of`), so a port sees the resolved op among its resolved
neighbours. It moved 11 vector.contract, 7 affine, 4 memref sections from none to match (and one affine false positive found
and fixed on the way, aac's own index now keyed by `form-of`), with 0 false. Alternative considered: passing the aliases to
`:verify` as an argument (a change to D's registration API).

**DECISION 633-E1-20 (symbol uses after the ops).** `asm/verify-failure` (D's, additive, board 13:49Z) runs a registration's
`:verify-symbol-uses` after every op of the section, in pre-order: SymbolUserOpInterface's `verifySymbolUses`, which MLIR's
SymbolTable trait runs in its region verification, after the table's ops (`detail::verifySymbolTable`). A nested symbol
table's uses are run with the module's, not at the nested table's exit: the order differs only when a section fails twice.
Found by E1d's omp cases (`llvm.call @foo` inside a wrapper that fails first in MLIR).

**DECISION 633-E1-21 (a port is silent where ODS fails first).** Where the ported C++ relies on an ODS invariant that MLIR
checks before `verify()` (an operand's type constraint, AllTypesMatch, a PredOpTrait, a region's size), the port evaluates that
condition and returns nil when it fails, without ODS's message (K's predicate table and M's verifier own it): the scan's
`other` rows stay the ones where ODS's own message is expected and not yet given by `asm/verify-failure`.

**DECISION 633-E1-22 (interface and trait verifiers in the groups).** The groups port the interface and trait verifiers the
pinned tests expect next to their ops' (OffsetSizeAndStride, RegionBranch, BranchOp, LoopLike, DestinationStyle, CastOp,
IndexedAccess, the LinalgStructured family; and SymbolOpInterface's parent and visibility checks, HasParent/ParentOneOf,
SingleBlock(ImplicitTerminator), NoRegionArguments, SameOperandsAndResultType/Shape, SameTypeOperands, Elementwise,
SameOperandsElementType/Shape on the groups' ops), in ODS's trait order. The last list overlaps M's `arbace.mlir.verify`
(same messages; under M's verifier its own run first). Alternative considered: leaving them to M (the scan could not judge
the ops' own verifiers behind them).

**DECISION 633-E1-23 (Linalg's YAML maps as a generated table).** The YAML named ops' indexing maps, iterator types,
interfaces and index attributes are a table of their own, `mlir/linalg-named-maps.edn`, generated from the pinned YAML through
`arbace.mlir.linalg-yaml`'s reader, each map read by repr/mlir (`bin/repr-mlir linalg-named gen-maps|check-maps`, with its
negative control), beside E2's `mlir/linalg-named-ops.edn`. Alternative considered: extending E2's table (E2's generator and
file).

**DECISION 633-E1-24 (the scan's expectations).** A section that expects its failure through FileCheck (`not mlir-opt ...`,
`Dialect/Linalg/named-ops-fail.mlir`) and has no `expected-error` is judged against its `CHECK` texts; an `expected-error-re` is
a pattern (its `{{...}}` parts regular expressions, ExpectedDiag's rule; one that is no valid pattern, the regex test's own
error cases, its text).

**Left.** The scan's 18 other and the none rows are ODS's, the core verifier's, parsers' and passes' (above); the ports'
skipped checks are listed per group above (strided layouts with floordiv/ceildiv/mod, `memref.transpose`'s canonical type,
DLTI sizes, `StridedLayoutAttr::isIdentity`, IndexingMapOpInterface on contract, `isContractionBody`, `verifyCallOpDebugInfo`,
`llvm.data_layout`, BufferizationDialect's operation attribute). M2's diag check is the judge of record: it needs to call the
three phases with the section's forms bound (board, 13:13Z and 13:49Z).

## E1f: ML6's verifier rows left to E1 and F (2026-12-08)

On `mlir2-E1-ops` after `mlir2-1208` at `e3bde2a86` (P2, L5, M2 and N6 merged). The task: the coordinator's four items of
ML6's verifier rows that M2's report left to E1 and to F (F's track finished, its rows E1's). The judge of record is M's
`bin/repr-mlir diag check --verify expects valid` (doc/mlir/VERIFY.md), `verifier-scan` beside it.

**1. The builtin attributes' and types' verifiers, where a parse's getChecked raises them.** New
`arbace/repr/mlir/builtin_checked.ae` (`arbace.repr.mlir.builtin-checked`), called by D's `arbace/repr/mlir/builtin.ae` (one
require, one-line calls, additive, board 15:2xZ) at the C++'s places, each check citing its C++:
- TypeParser.cpp: `parseComplexType`'s element (an integer or float type), `parseMemRefType`'s element
  (`BaseMemRefType::isValidElementType`) and its list (a layout after a memory space, two memory spaces, a layout of an unranked
  memref), `parseTensorType`'s element (`TensorType::isValidElementType`); the getChecked of the types built:
  `VectorType::verifyInvariants` (the generated `elementType` check, then `VectorType::verify`'s sizes), `MemRefType::verify`
  (the layout's `verifyLayout`: an affine map's dimensions against the rank, a strided layout's strides) and
  `isSupportedMemorySpace`.
- AttributeParser.cpp: `parseDecOrHexAttr`'s type (an integer literal of a float type through
  `Parser::parseFloatFromIntegerLiteral`: decimal refused with its note, hexadecimal without a minus and within the type's size;
  another non-integer type refused), `parseFloatAttr`'s type, `TensorLiteralParser::parseList`'s ranks, `parseElementsLiteralType`
  (shaped, static), `TensorLiteralParser::getAttr` (the shapes, zero elements, a complex type's counts, `getIntAttrElements`'
  signs, floats, `true`/`false` and ranges through `buildAttributeAPInt`, `getFloatAttrElements`, `getStringAttr`'s string tokens
  for any other element type, `getHexAttr` with `isValidRawBuffer`), `parseSparseElementsAttr`'s two literals,
  `parseDenseArrayAttr` with `DenseArrayElementParser`, `parseDistinctAttr`'s redefinition and
  `parseDenseResourceElementsAttr`'s shaped type.
A type or attribute the forms do not identify (a dialect's, an alias whose value the section has not defined) is not judged.
LLVMTypes.cpp's array and function verifiers, the struct's element check (literal: `getLiteralChecked` at the `<`; identified:
`trySetStructBody` at the body) and LLVMAttrs.cpp's `DIDerivedTypeAttr::verify` in F's `attrs/llvm.ae` (`register-verify!`, and
`parse-struct`). The generated `verifyInvariantsImpl` of every ODS def F's generated parser builds (`parse-def`'s getChecked):
new `arbace/mlir/def_invariants.ae` (`arbace.mlir.def-invariants`), each constrained parameter by K's predicate table, each
PredTrait's CPred by K's translator (DECISION 633-E1-26); `IR/test-verifiers-type.mlir`'s parameter and trait cases.

**2. A port's message at another op** (DECISION 633-E1-27, agreed with M on the board, 15:12Z and 15:16Z): a port's result is
nil, its message (at the op, as before), or `{:message MSG :at FORM :notes [[FORM MSG] ...] :more [MSG ...]}`: `:at` the op form
the error is emitted at, `:notes` attached to it (FORM nil: the error's place), `:more` further errors at the op after it.
`asm/port-results-at` (false until M's verifier takes the map; M sets it when its run-port does) gates the map: without it a
port gives its message (`asm/port-result`, applied by `verify-util/port!`), so every caller of the registry is unchanged until
then; `asm/port-message` gives the message of either; `asm/verify-result` the first failure as the port gave it
(`verify-failure` its message). `with-aliases-resolved` maps a result's forms back to the section's. Users:
`FuncOp::verifyRegions`' two errors at `returnOp` (`Func/invalid#2`, `#3`, `diagnostic-handler-verify-regex#2`),
`CallOp::verifySymbolUses`' two notes (`Func/invalid#1`), `GenericAtomicRMWOp::verify`'s `nestedOp->emitError`
(`MemRef/invalid#125`, at the `memref.alloc`); and in E1e's ports (`7a28ab173`) the notes and places they left out:
RegionBranchOpInterface's "region branch point" (at the op or the terminator; `SCF/invalid#9`, `#34`, `#39`, `#47`-`#49`),
`verifyAndGetTerminator`'s "terminator here" (`#40`, `#43`, `#46`, `#50`, `#63`), `IndexSwitchOp::verify`'s notes at the yield
(`#60`, `#61`), `ParallelOp::verify`'s check at the `scf.reduce` (`#24`), `InParallelOp::verify`'s at the
`tensor.parallel_insert_slice` (`#53`); llvm's `ReturnOp::verify` "when returning from function" (`LLVMIR/invalid#44`-`#46`),
`LandingpadOp::verify`'s note at the bitcast (`#110`), `GlobalOp`'s, `AliasOp`'s and `ComdatOp`'s `verifyRegions` and
`verifyBlockTags` at the nested op (`#147`, `#203`, `#169`, `#211`). `verify-util/at` builds `o->emitOpError(msg)`'s map.

**3. SymbolUserAttrInterface's symbol uses** (DECISION 633-E1-28): `asm/register-attr-symbol-user!` registers a dialect
attribute's `verifySymbolUses` (f op attr); `asm/attr-symbol-uses` runs them over the op's discardable attributes (the
dictionary's attributes, by name, that are not the op's inherent ones, `Operation::getDiscardableAttrs`), as
`detail::verifySymbolTable` does right after the op's own `SymbolUserOpInterface` (SymbolTable.cpp:509-518): in
`asm/verify-result`'s walk, and in M's `verify-symbol-users!` (M3, board 15:16Z). The one implementation at the pin,
`TestSymbolRefAttr::verifySymbolUses` (TestAttributes.cpp:231, `lookupNearestSymbolFrom` from the op itself), in F's
`attrs/test.ae`: `IR/test-verifiers-attr.mlir#1`.

**4. InferTypeOpInterface and the Linalg port's second diagnostic.** `verifyInferredResultTypes`' "failed to infer returned
types" follows `refineReturnTypes`' message as the result's `:more` (`vector.extract`, `vector.shuffle`: `Vector/invalid#24`,
`#25`): verifier-side, E1's. The Linalg rows are the reader's: `elementwise/invalid#4`, `#5`'s "unable to parse elemwise op"
(LinalgOps.cpp:4996-4999, after `parseNamedStructuredOp`'s failure) now chained by E2's `ops/linalg.ae` (one `try`, announced,
E2 finished); `Linalg/invalid#181`'s `expected-warning @unknown` ("could not cast operand of type 'f16' to 'vector<4xf16>'",
`convertScalarToDtype`'s warning while the region builder runs inside the parse) needs a warning channel in the reader (D's
`lex`/`asm`) and E2's region builder to emit it: left, D's and E2's.

Also `test.crashing_return`'s `TestCrashingReturnOp::verify` (TestOpDefs.cpp:1346, `Func/invalid#27`), and `index.casts`' and
`index.castu`'s CastOpInterface verifier (`impl::verifyCastInterfaceOp` over their `areCastCompatible`, IndexOps.cpp:553, :569,
in E1e's `cast-compatible?` of `ops/verify_aac.ae`; `Dialect/Index/index-errors#0`-`#3`, `d59871abb`).

**DECISION 633-E1-25 (the builtin checks in the reader, at MLIR's places).** MLIR raises these errors while it parses (the
parser's own checks and the getChecked of each type and attribute it builds), and the first is the section's first
diagnostic; so they are the reader's, thrown at the C++'s place (`arbace.repr.mlir.builtin-checked`, called from `builtin.ae`,
F's `parse-def` and `attrs/llvm.ae`), not a pass over the read forms. What the forms do not identify (a dialect's type or
attribute, an alias the section has not defined) is never judged. Consequence: the read level's 72 expects sections that read
before now stop at their expected error (`:pass` to `:expects-errors`, the coordinator's re-record of
`test/mlir/read-results.edn`); no other row changes. Alternative considered: a verifier over the forms after the read
(rejected: the C++ reports at the parse, before any verifier, and with the parse's locations).

**DECISION 633-E1-26 (the defs' generated invariants from ODS).** A def's `verifyInvariantsImpl` (AttrOrTypeDefGen.cpp:367-415)
is generated code, so it is not ported by hand: each parameter whose type is a constraint is checked by K's predicate table
(`verify-ods/use-expr`, the table's leaves), and a constraint only defs use (the table holds the ops') by K's translator on the
constraint's whole condition; each PredTrait's `CPred` by the translator with the parameters bound by their C++ types
(`unsigned`, `int64_t`, `ArrayRef<int64_t>`, `Type`, `Attribute`); a refusal, or a predicate that throws on a value, is not
judged. `parse-def` loads the namespace (and the table) only for a def that has such a parameter or trait
(`requiring-resolve`: `arbace.mlir.preds` requires the reader, so the reader cannot require it).

**DECISION 633-E1-27 (a port's result map).** As in item 2: one map shape for every phase (`:verify`, `:verify-regions`,
`:verify-symbol-uses` and the attributes' symbol uses), gated by `asm/port-results-at` so that the two tracks' merges land in
either order (M reads the vars through `ns-resolve`). Alternatives considered: an exception with the op in its data (rejected:
the ports return, the verifier decides what to emit), a second registry key per phase for "the op it is emitted at"
(rejected: the notes and further errors need the same channel).

**DECISION 633-E1-28 (SymbolUserAttrInterface by dialect attribute).** The registry is keyed by the attribute's dialect and
mnemonic (the forms' `(dialect-attr D M PARAMS)`); the discardable attributes are the dictionary's minus the op's ODS inherent
attributes, walked by name (DictionaryAttr's order). Only the test dialect implements the interface at the pin.

**The cases** (`test/mlir/ops-e1e/e1f.edn`, made by `.tmp/e1/e1f-gen.py`, not committed, from the pinned sections as
`arbace.mlir.corpus.split` splits them): `bin/repr-mlir verifier-cases` (and `ops-test`) gains the kinds `:read` (the section's
read error, nil when it reads), `:read-more` (the reader's further errors) and `:result` (the first failure as its port gives it
with `asm/port-results-at` set: the message, the op it is emitted at, its notes' and further errors' messages), and the controls
`:expect` (a subject against the control's own expectation: a result without its `:at`, notes or further errors), `:mute-read`
(`builtin-checked/*checked*` false), `:mute-def-verify` (`attrs/*verify-defs*` false) and `:mute-attr-symbol-user`. 118 cases
(79 reads: the 72 sections the diag check gains at the read, and 7 valid sections; 2 Linalg `:read-more`; 30 results; 7 sections
judged whole), 38 controls, each of which fails as it must. A result case judges its notes' messages, not the op each is
attached to (the diag check judges their lines once M's verifier takes the map).

**Measured** (logs in the worktree's `.tmp/e1/logs/`, not committed; under the guard, one process at a time, the host loaded):
- `bin/repr-mlir diag check --verify expects valid` (M's, the judge of record). Before, at `e3bde2a86` (14:50:47Z, 479 s,
  peak 2.58 GB): expects 1,744 pass, 149 fail, 145 refused, 3 custom, 682 left; valid 4,704 pass, 0 fail; classes 131
  not-ported, 9 ods-invariants, 4 op-verifier, 3 reader-diverges, 2 verifier-self-test, 145 ods-refused, 6 custom-not-ported,
  682 left-to-passes. After, at `10fd34fe8` (16:48:29Z, 732 s, peak 2.54 GB): expects 1,824 pass, 71 fail, 145 refused, 0 custom,
  683 left; valid 4,707 pass, 0 fail (0 false positives); classes 57 not-ported, 7 ods-invariants, 4 op-verifier, 1
  reader-diverges, 2 verifier-self-test, 145 ods-refused, 0 custom-not-ported, 683 left-to-passes. Row by row: 79 rows `:fail`
  to `:pass`, all E1f's (invalid-builtin-attributes 37, invalid-builtin-types 12, LLVMIR/types-invalid 7, test-verifiers-type 6,
  invalid-dense-array-attr 4, Index/index-errors 4, dense-elements-hex 3, Linalg/elementwise/invalid 2, MemRef/invalid 2,
  Func/invalid 1, attribute 1), none worse; the merge's D5 moved the 6 custom rows (4 pass, 1 left, `Vector/invalid#234` reads
  now and fails at the reader's SSA type resolution, D's). The rows of items 2-4 that wait for M's run-port (M3, board 15:16Z):
  Func/invalid#1, #2, #3, diagnostic-handler-verify-regex#2, Vector/invalid#24, #25, MemRef/invalid#125, test-verifiers-attr#1,
  SCF/invalid's 15 and LLVMIR/invalid's 8 (#44-#46, #110, #147, #169, #203, #211): 31 rows, 30 of them `:result` cases of
  `e1f.edn` (the map gives MLIR's diagnostics: message, place, notes, further errors) and `test-verifiers-attr#1` a whole
  section's; whether M's check matches each note at its line is M's to measure once it takes the map. One run of four (at
  `d59871abb`) failed `IR/test-verifiers-type#9` with "Attempting to call unbound fn": the diag check reads on several threads,
  and `requiring-resolve` found `def-invariants/verify-invariants` interned but unbound while another thread loaded it; fixed
  in `10fd34fe8` (`attrs/loaded-resolve`: an unbound var resolved again under `RT/REQUIRE_LOCK`, which the loader holds).
- `bin/repr-mlir roundtrip` (at `7a28ab173`, 16:16Z, 236 s, peak 2.42 GB): core tier 8,814 of 9,343, conversion 782 of 785,
  samples 10 of 10; exit 1 on 72 rows `:pass` to `:expects-errors`, exactly the 72 expects sections the diag check gains at the
  read (each a read error now, "the section expects errors"; for the coordinator's re-record of `test/mlir/read-results.edn`), no
  other row. The two commits after it change a verifier and how the reader resolves `verify-invariants`, not what it reads.
- `bin/repr-mlir verifier-scan` (at `10fd34fe8`, 17:01Z, 99 s, peak 1.60 GB): 1,030 match, 18 other, 1,072 none, 0 false, 6 of 6
  controls (E1e: 1,024, 18, 1,131, 0); the none to unread moves are the sections that stop at the read now, the match gains
  index's casts. `--corpus core-conversion` (16:14Z): 9 none, 0 false.
- `bin/repr-mlir verifier-census` (16:33Z): 160 of 160, as recorded, its 2 controls failing as they must.
- `bin/repr-mlir ops-test` (at `10fd34fe8`, 17:00Z, 13 s, peak 1.44 GB): 1,370 checks, 0 failing (E1e's 1,214, E1f's 156:
  118 cases, 38 controls).
- `bin/repr-mlir print-check`: at `e3bde2a86` with E1f (15:46Z) 174 of 184, as recorded; at `10fd34fe8` (17:02Z, 87 s, peak
  2.00 GB) 175, controls 20 of 20, the one difference `IR/properties.mlir` passing (D5's `custom<UsingPropertyInCustom>`, merged
  with `mlir2-1208` at `eb79417a8`; P3's record follows on `mlir2-1208`).
- With M3 (`mlir2-M-verify` `796228c51`, run-port taking the map and calling `asm/attr-symbol-uses`) merged on a trial branch
  over `99e3fa68d` (this branch after `mlir2-1208` `d651f058f`; the trial `44a4c8e3b`, not kept,
  `test/mlir/verify-ods-results.edn` taken from M3): `diag check --only` the 31 rows (17:05Z, 19 s): 31 of 31 pass, every
  diagnostic matched at its line; the whole check (17:05:57Z, 590 s, peak 2.59 GB): expects 1,932 pass, 134 fail, 3 refused,
  654 left; valid 4,707 pass, 0 fail; against `10fd34fe8` no row that passed fails, the 31 rows `:fail` to `:pass`, the rest
  of the moves M3's own (the ODS half beyond the core tier: 142 `:refused` rows judged, 43 of them pass; 29 `:left` rows
  judged, 28 pass; `Bufferization/invalid#18`-`#23` `:fail` to `:pass`).

**Left.** The 31 rows above until M3 is merged (they pass with it: the trial above; M3 sets `asm/port-results-at`).
`Linalg/invalid#181`'s warning (D's reader diagnostics have no warning; E2's region builder would emit it). `MemRef/invalid#16`
(`memref.transpose`'s canonical type, E1e's skipped `simplifyAffineExpr`, and M's terminator check before the nested op's
verifier). `LLVMIR/invalid#116` (`llvm.data_layout`'s descriptor, E1e's left). Of the other not-ported rows:
`IR/invalid-properties` (5, the properties' `setFromAttr` messages, D's), `IR/invalid-file-metadata` (5, the file metadata
resources, the reader's), `IR/test-branch-types-compatible` (3, the test dialect's RegionBranchOpInterface),
`IR/test-verification-order` (3, remarks), `IR/traits` #76, #78 (the test types' and attributes' traits), `IR/invalid-func-op`
#8, #9 and `nvvm.mlir#1`, `rocdl.mlir#21` (dialect attribute verifiers on ops), `tbaa-invalid#2`, `IR/dynamic#16`,
`pm_event_invalid` (2, nvvm's).

## E1g: the not-ported rows left to E1 (2026-12-08)

On `mlir2-E1-ops`, `mlir2-1208` `92848aa8b` merged (the coordinator's OK, 17:52:10Z: M3 and E1f with the records) at
`e3c44a614`. The task: the coordinator's list of E1f's not-ported rows, NVVM's and transform's left to M (M4), with the judge of
record M's `bin/repr-mlir diag check --verify expects valid` (doc/mlir/VERIFY.md).

**1. The test dialect's verifiers** (new `arbace/repr/mlir/ops/verify_test.ae`, `arbace.repr.mlir.ops.verify-test`):
- `test.result_type_with_trait` and `test.attr_with_trait` (TestOpDefs.cpp's `ResultTypeWithTraitOp::verify`,
  `AttrWithTraitOp::verify`): `Type::hasTrait` and `Attribute::hasTrait` read from the ODS def's traits (`mlir/ods.edn`'s
  `:traits` of the type or attribute def); a builtin type or attribute has none of the test dialect's (`IR/traits#76`, `#78`).
- `test.verifiers` (`TestVerifiersOp::verify`, `verifyRegions`): their remarks, "success run of verifier" and "success run of
  region verifier", at the op (`IR/test-verification-order` #1-#3; DECISION 633-E1-29).
- In `ops/verify_scf.ae`: `test.region_types_compat` and `test.loop_types_compat` (TestOpDefs.cpp:1484-1540,
  `RegionBranchOpInterface` with `areTypesCompatible`, integer types compatible with each other, and `LoopLikeOpInterface`'s
  verification for the loop), the region-branch port of E1f taking a compatibility predicate (`IR/test-branch-types-compatible`
  #1, #3, #4).

**2. The dialects' attribute hooks** (DECISION 633-E1-30):
- `verifyOperationAttribute` (Verifier.cpp:299-309: on an op's entrance, before `verifyInvariants`, each discardable attribute
  whose name's dialect has the hook): `asm/register-op-attribute-verifier!` and `asm/verify-op-attributes` in D's `asm.ae`, called
  by `verify-result` before each op's `:verify`; one registry, M's NVVM and ROCDL ports move onto it (board 17:31:59Z). E1g
  registers the test dialect's (`test.invalid_attr`, TestDialect.cpp:381) and LLVM's (LLVMDialect.cpp:4544:
  `llvm.data_layout` a string `llvm::DataLayout::parse` takes, through R2's port
  `arbace.mlir.llvm-import.datalayout/parse-error`, resolved by `attrs/loaded-resolve`; `LLVMIR/invalid#116`).
- `verifyRegionArgAttribute` and `verifyRegionResultAttribute` (FunctionInterfaces.h's `function_interface_impl::verifyTrait`,
  each dictionary's attributes by name: a dialect attribute, then its dialect's hook): `register-region-attr-verifier!` in
  `ops/function.ae`, the test dialect's (TestDialect.cpp:388, :398; `IR/invalid-func-op` #8, #9).
- A port's result map may carry `:remarks [[FORM-or-nil MSG] ...]` (mlir::emitRemark at FORM's op, nil the port's op); a map
  of remarks alone is a success. It reaches a verifier only when the verifier takes remarks (`asm/port-remarks-at`, which M's
  `run-port` sets with M4, as it sets `port-results-at`), else it is nil; `asm/*port-remarks*` collects a success's remarks
  for `verify-result`'s callers.

**3. `memref.transpose`'s canonical type** (`ops/verify_tm.ae`, MemRefOps.cpp's `TransposeOp::verify`; DECISION 633-E1-31):
`inferTransposeResultType` (the input's strides and offset, `MemRefType::getStridesAndOffset`, permuted by
`applyPermutationMap` into a `StridedLayoutAttr`) and the result type, each through `canonicalizeStridedLayout`
(`makeStridedLinearLayoutMap`, K's `affine-simplify`'s `simplify-affine-expr` and `canonical-strided-layout-expr`), compared as
MLIR uniques them: shape, element type, memory space and the stored layout (`[:strided STRIDES OFFSET]` or `[:map MAP]`, MAP
MLIR's built map; no layout written is the identity map of the rank, which an identity strided layout is not). The message
prints the result type as written and the canonical one, their maps as MLIR built them (`affine/*built-print*` bound to
`affine-simplify`'s print). With the port, `MemRef/invalid#16`'s error is the transpose's: the terminator check M's verifier
makes at the block's exit comes after the op's verifier, as in Verifier.cpp, so nothing of M's moves.

**4. The reader's own checks** (D's files, additive, announced on the board 17:41:57Z):
- `tbaa-invalid#2`: `attrs/register-hand-class!` and `hand-class` (a C++ attribute class of no ODS def whose `classof` the
  dialect writes by hand, checked by `class-check!` as a def's class is); `attrs/llvm.ae` registers `TBAANodeAttr`
  (LLVMAttrs.cpp:226: a type descriptor or a root). The two further errors are D3's (`parse-var!`'s chain).
- `IR/invalid-file-metadata` #6-#10: `generic.ae`'s file metadata parse makes Parser.cpp's dialect resources' checks
  (`parseDialectResourceFileMetadata`: the dialect loaded, at its name, with an `OpAsmDialectInterface`: builtin, test and
  ml_program at the pin; `parseResourceHandle`'s `declareResource`, ml_program's default declares nothing; builtin's and
  test's `parseResource`, `ParsedResourceEntry::parseAsBlob`: `Token::getHexStringValue`, then 4 bytes of alignment, a power of 2).
  `generic/*check-resources*` turns them off for the controls.
- `Linalg/invalid#181`: `asm/*reader-warnings*` and `asm/reader-warning!` (the read's warnings, [LOC-or-nil MSG], nil an unknown
  location), and E2's region builder (`ops/linalg.ae`'s `convert-scalar-to-dtype`) emits `convertScalarToDtype`'s warning
  through it; the matmul's two casts emit it twice, as MLIR does. M binds it around the read (agreed, board 17:31:59Z).

**Not E1's** (argued on the board, 17:41:57Z): `IR/invalid-properties` #1-#5, the Property arguments' `convertFromAttribute`
in `setPropertiesFromAttr` (ODSSupport.cpp's "expected IntegerAttr", ..., prefixed "for `NAME`: ", OpDefinitionsGen.cpp:1445),
M's `verify-properties-conversion` (it converts the op's ODS attributes, not its `:properties`); `IR/dynamic#16`
(`test_dyn.one_result`, a `DynamicDialect` op that only M's `dynamic-ops` table registers); `rocdl.mlir#21`, `nvvm.mlir#1` and
`pm_event_invalid` (M4's ports).

**DECISION 633-E1-29 (test.verifiers' re-verification left out).** `TestVerifiersOp::verify` calls `mlir::verify` on its
operand's defining op, `verifyRegions` on each nested op: ops the Verifier has verified already (a defining op before its use,
the nested ops before `verifyRegions`), so they succeed and only repeat what was emitted (a nested `test.verifiers`' remarks
again, which `-verify-diagnostics` matches to the same expectation). The port emits each remark once; its
`hasOneBlock` checks follow `SizedRegion<1>`'s and `SingleBlock`'s, verified before it.

**DECISION 633-E1-30 (the dialects' hooks as registries).** Each dialect hook MLIR calls by the attribute name's dialect is a
registry keyed by that dialect (verifyOperationAttribute in `asm.ae`, one for every track: M's NVVM and ROCDL move onto it;
verifyRegionArgAttribute and verifyRegionResultAttribute in `ops/function.ae`, keyed [DIALECT :arg|:result]); a dialect
registers what it ports, and an attribute of a dialect with no registration is not judged (MLIR's default hooks succeed).
The remarks ride on the result map (633-E1-27) behind their own switch, `port-remarks-at`: a verifier that does not take them
sees a success. Considered: a remark channel apart (a dynamic list the ports write): rejected, the map already carries the
places, and M's run-port is the one place that emits.

**DECISION 633-E1-31 (memref types compared as MLIR stores them).** `canonicalizeStridedLayout` returns the type itself for
an identity layout, so a `StridedLayoutAttr` whose map is the identity stays strided and differs from the default layout
(the identity `AffineMapAttr`); the port keeps the stored layout's kind ([:strided ...] or [:map ...]) and compares maps as
`affine-simplify` builds them (MLIR's uniqued expressions: `=`). A layout the port cannot reduce to strides (the C++ asserts)
is skipped.

**DECISION 633-E1-32 (the reader's checks where MLIR's parser makes them).** The dialect resources' checks are the parser's
(Parser.cpp), so they are the read's, in `generic.ae`'s file metadata parse, at MLIR's places (the dialect's name, the key,
the value); the hand-written `classof` is the generated parser's `parseAttribute<T>` check, so it joins `class-check!`; the
warning is the region builder's, which runs while the op is parsed, so it is the read's, through a channel the check binds
(`*reader-warnings*`: a dynamic var, nil by default, so a read nobody listens to is unchanged). The six sections the reader
now rejects are `:expects-errors` sections of the read level.

**The cases** (`test/mlir/ops-e1e/e1g.edn`, made by `.tmp/e1/e1g-gen.py`, not committed): 29 cases (branch 5, traits 4,
verifiers 2 `:result` with remarks, func-attrs 2, op-attrs 2 with a valid `llvm.data_layout`, transpose 3, tbaa 3 with
`:read-more`, metadata 6, warnings 2) and 28 controls, each failing as it must: `:verify` per group, `:mute-verify`
(test.region_types_compat, test.loop_types_compat, both trait ops, test.verifiers, memref.transpose), and the new modes
`:mute-region-attr`, `:mute-op-attr`, `:mute-hand-class`, `:mute-resources`, `:mute-warnings`, and `:expect` controls that
name a note's or a remark's op wrongly. New kind `:read-warnings` (the read's warnings' messages). `:result` cases now judge
the op each note and remark is attached to ([OP-NAME-or-nil MSG], nil the failing op's own place): E1f's 18 cases with notes
name their ops, each the op on its pinned `expected-note` line (`.tmp/e1/notes-where.py`), and a control naming the wrong one
must differ (`e1g-note-place`). `test-verification-order` #0 and #2 are not cases: their errors are ODS's operand types (M's).
`verifier-scan`'s FileCheck expectations with `{{...}}` blocks are judged as patterns (`IR/print-op-on-diagnostic#0`).

**Measured** (logs in the worktree's `.tmp/e1/e1g/logs/`, not committed; under the guard, one process at a time):
- `bin/repr-mlir diag check --verify expects valid`. Before: the coordinator's record at `92848aa8b` (17:52:10Z): expects 1,933
  pass, 133 fail, 3 refused, 654 left; classes 93 not-ported, 37 op-verifier, 3 ods-refused, 1 reader-diverges, 2
  verifier-self-test, 654 left-to-passes; valid 4,707 pass, 0 fail. After, at `8b8c9e690` (18:00:38Z, 588 s, peak 2.59 GB):
  expects 1,947 pass, 119 fail, 3 refused, 654 left; classes 79 not-ported, 37 op-verifier, 3 ods-refused, 1 reader-diverges,
  2 verifier-self-test, 654 left-to-passes; valid 4,707 pass, 0 fail (0 false positives). 14 rows `:fail` to `:pass`, none
  worse: test-branch-types-compatible #1, #3, #4, traits #76, #78, invalid-func-op #8, #9, MemRef/invalid#16,
  tbaa-invalid#2, invalid-file-metadata #6-#10. A first run at `e3c44a614` (17:52:54Z) had `IR/test-verifiers-op#0` (valid)
  fail: test.verifiers' remarks-only map reached today's run-port as an error with no message; `8b8c9e690` gates it
  (`port-remarks-at`).
- With M's three agreed calls on a scratch copy of M's `verify.ae` and `diag/check.ae` (`.tmp/e1/e1g/trial-m.py`, reverted,
  never committed; at `80ba9c065`, `mlir2-1208` `408e09002` merged, which brings no input of these checks): run-port takes
  `:remarks` and sets `port-remarks-at`, `on-entrance-op!` calls `asm/verify-op-attributes` first, the check binds
  `*reader-warnings*` around the read, and a valid section run without `-verify-diagnostics` is judged on its errors alone
  (mlir-opt prints remarks and warnings and exits 0: `test-verifiers-op.mlir`'s RUN line). The whole check (18:12:05Z, 530 s,
  peak 2.59 GB): expects 1,952 pass, 114 fail; classes 75 not-ported, 0 reader-diverges, the rest as above; valid 4,707 pass,
  0 fail; against `8b8c9e690` exactly 5 rows `:fail` to `:pass`: test-verification-order #1-#3, LLVMIR/invalid#116,
  Linalg/invalid#181.
- `bin/repr-mlir verifier-scan` (18:23:33Z, 94 s, peak 1.65 GB): 1,041 match, 18 other, 1,055 none, 0 false, 6 of 6 controls;
  before, on a checkout of `408e09002` (18:25:24Z): 1,030, 18, 1,072, 0. The 17 sections that left `none`: 11 match (the 14
  diag rows less the six the reader rejects, plus LLVMIR/invalid#116, which `asm/verify-failure` reaches through
  `verify-op-attributes`, test-verification-order#1 through test.verifiers' ODS counts, and print-op-on-diagnostic#0), 6
  unread (read errors now). `--corpus core-conversion`: 9 none, 0 false.
- `bin/repr-mlir verifier-census`: 160 of 160, as recorded, its 2 controls failing as they must.
- `bin/repr-mlir ops-test` (18:27:10Z, 11 s, peak 1.48 GB): 1,428 checks, 0 failing (E1e's 1,214, E1f's 157, E1g's 57).
  `verifier-cases` on `e1f.edn` alone: 157 of 157, on `e1g.edn` 57 of 57.
- `bin/repr-mlir roundtrip` (18:27:28Z, 130 s, peak 2.52 GB): core tier 8,808 of 9,343, conversion 782 of 785, samples 10 of
  10; exit 1 on 6 rows `:pass` to `:expects-errors`, the sections the reader now rejects (tbaa-invalid#2,
  invalid-file-metadata #6-#10; each "read error ... (the section expects errors)", for the coordinator's re-record of
  `test/mlir/read-results.edn`), no other row.
- `bin/repr-mlir print-check` (18:30:03Z, 70 s, peak 2.06 GB): 178 of 184, 6 refused, OK (as recorded).

**Left.** Until M4 lands the three calls: test-verification-order #1-#3, LLVMIR/invalid#116, Linalg/invalid#181 (they pass
with them: the trial). M's: invalid-properties #1-#5, dynamic#16 (argued above), rocdl#21, nvvm#1, pm_event_invalid (3) and
the other NVVM rows. With the hook in place, `Bufferization/invalid` #5 and #17 (BufferizationDialect's
verifyOperationAttribute, `bufferization.writable` and `bufferization.manual_deallocation`) are a registration away.

## E1i: the IR mlir-opt holds, for the oracle's judges (2026-12-08)

On `mlir2-E1-ops`, `mlir2-1208` `bd207af75` (P4: the user's oracle record judged) merged at `cffa76148`. The task: the
reader-side classes P4 found in the user's record of Homebrew's mlir-opt 23.1.7, each `:deferred` in
`test/mlir/divergences-oracle.edn` or `-oracle-canonical.edn`: `:verifier-memoized-maps` (187 generic rows),
`:inherent-attr-kind` (1 + 1), `:default-dialect-foreach` (2 canonical), `:reader-undeclared-value` (1 + 1).

**1. The IR mlir-opt holds** (new `arbace/mlir/held_ir.ae`, `arbace.mlir.held-ir`; DECISION 633-E1-34). The judges printed
the reader's forms; mlir-opt prints the IR it holds after `performActions` has parsed and verified the text. `held` is that IR,
from the forms, in MLIR's order, each stage a port that models it:
- the parse's resolution: track M's `arbace.mlir.verify/build` (TopLevelOperationParser's resolution of every use, finalize's
  `use of undeclared SSA value name`, deferred locations, and track K's parse-time checks), with the case's flags
  (`allow-unregistered-dialect`, `no-implicit-module`); its first error is a rejection, a verdict as the reader's own errors are
  (`samples/read-samples.mlir#9`: `%a` and `%b` used, never defined, rejected at 4:27 as mlir-opt does). A failure of the port
  that is not a parse error gives no verdict (the section printed as read);
- the ops' creation: `Operation::create`'s `setAttrs` gives each inherent attribute to the generated `setInherentAttr`, a
  `dyn_cast_or_null` to the property's storage class (OpDefinitionsGen.cpp:1627-1632, Operation.cpp:301-318 at the pin), so a
  value of another class leaves the property null: `created-op` removes it (K's `verify-ods/stored?` decides the class; which
  dictionary as K's `with-storage` has it: a custom op's properties, a generic op's dictionary without `<{...}>`; an alias use
  resolved first, a class the table does not know kept). `Dialect/LLVMIR/inlining.mlir#2`: `function_entry_count = 42 : i64` on
  `llvm.func`, whose property is `OptionalAttr<LLVM_FunctionEntryCountAttr>` (LLVMOps.td:2042), gone, as in mlir-opt's print;
  the call's `branch_weights = dense<42> : vector<1xi32>` stays, as it must: `branch_weights` is inherent to `llvm.invoke`,
  `llvm.cond_br` and `llvm.switch` (LLVMOps.td:744, 1135, 1228), not to `llvm.call`, where it is discardable;
- the verifier's side effects: a registry in D's `asm.ae` (additive, announced on the board 19:28Z: `register-verify-effect!`,
  `verified-forms`, and `map-ops`, the forms' walker over every region and block, post-order, metadata kept), applied to IR
  that resolved. `ops/verify_linalg.ae` registers the 57 static ops of LinalgNamedStructuredOps.yaml: their generated
  `getIndexingMaps` (structuredOpIndexingMapsFormat, mlir-linalg-ods-yaml-gen.cpp:623-637) reads `linalg.memoized_indexing_maps`
  first (`getAttrOfType<ArrayAttr>`: any array is the answer), else builds the static maps, binds their symbols to the index
  attributes and simplifies them (:913-925, E1e's `bind-symbols`), and sets the array on the op as a discardable attribute;
  verifyStructuredOpInterface asks every structured op's maps (LinalgInterfaces.cpp:1323-1343), so every such op of IR that
  verifies holds it. The rank polymorphic ops (rankPolyStructuredOpIndexingMapsFormat) memoize nothing. The generic print shows
  the attribute with its maps' aliases; the named ops' custom print elides it (printNamedStructuredOp's elidedAttrs, already in
  `ops/linalg.ae`), and ML7's alias pass is a dummy print through the same printers, so the canonical print and its aliases do
  not move (`_check/same-memoized-maps-elided`).

`arbace.mlir.oracle-canonical/our-print` (P's, announced) prints `held`'s forms in both judges: three lines. The reader's
forms are unchanged: the read, print-check, the round trip and diag see what they saw.

**2. transform.foreach's default dialect** (D's `asm.ae`, one entry of `default-dialect-table` removed, announced 19:28Z;
DECISION 633-E1-35). ForeachOp has a static `getDefaultDialect` in its `extraClassDeclaration` but does not declare
OpAsmOpInterface (TransformOps.td:624-630 at the pin), and the parser and printer ask the interface
(`dyn_cast<OpAsmOpInterface>`), so its region has no default dialect: mlir-opt prints `transform.split_handle` there
(`Dialect/Linalg/multisize-tiling-full.mlir` #0, #1). Every other entry of the table declares the interface at the pin.
`asm/*default-dialects*` (nil by default) lets a caller put an entry back, for the control.

**Controls** (`:kind :model-off`, both judges' controls files; the judges' control loops take it, `held-ir/call-with-off`): each
model turned off must fail against its subject's own reference, each with a check that passes:
`_control/model-off-verify-effects` (convert-conv2d-to-img2col#0's generic print without its `#map` and
`linalg.memoized_indexing_maps`), `_control/model-off-inherent-kind` (inlining#2, both modes: `function_entry_count` printed),
`_control/model-off-resolve` (read-samples#9, both modes: printed where mlir-opt rejects),
`_control/model-off-default-dialect-foreach` (canonical: `split_handle` printed bare at line 16).

**Measured** (through the guard, one process at a time; logs in the worktree's `.tmp/e1/e1i/logs/`, not committed):
- `oracle pack` (19:35:44Z) then `oracle ingest` of the user's `mlir-oracle-results.tar.xz` (SHA-256 `13995614...`): manifest
  `04b7ca89...`, 7,523 cases, the pin `test/mlir/oracle-pin.edn` byte for byte the committed one.
- `oracle judge --record` (19:37:30Z, 70 s) and `--canonical --record` (19:38:40Z, 83 s, peak 1.75 GB), then both plain
  (19:41:47Z-19:44:22Z): ok. Generic 5,598 pass, 382 fail, 1,543 expected-error (was 5,325, 571, 1,627); canonical 5,905
  pass, 75 fail, 1,543 expected-error (was 5,817, 79, 1,627); 0 unclassed; 25 and 21
  controls and checks behave. Against the records before: generic 189 rows `:fail` to `:pass`, exactly the three classes' ids
  (187 + 1 + 1); canonical 4 (inlining#2, multisize-tiling-full #0, #1, read-samples#9); in both, 84 rows `:expected-error`
  to `:pass` (both reject), 78 by the resolution (35 with mlir-opt's message, 46 at its line and column with a message M words
  without the custom parser's `custom op 'X'` prefix), 6 by E1g's reader checks (633-E1-32: tbaa-invalid#2,
  invalid-file-metadata #6-#10, which mlir-opt rejects earlier, on the stock registry's unknown `test` dialect); no row worse.
  The four classes are taken out of the divergences files (16 to 13 generic, 17 to 14 canonical).
- `print-check` (19:44:22Z, 71 s, peak 2.02 GB): 178 of 184, 6 refused, OK (as recorded).
- `ops-test` (19:45:33Z, 11 s): 1,428 checks, 0 failing.
- `diag check --verify expects valid` (19:46:26Z, 377 s, peak 2.59 GB): expects 1,947 pass, 119 fail, 3 refused, 654 left;
  valid 4,707 pass, 0 fail: as recorded.
- `roundtrip` (19:52:43Z, 121 s, peak 2.59 GB): core tier 8,808 pass, 533 expects-errors, 2 empty-entry-block; conversion 782
  of 785; samples 10 of 10; ok: no row moves (the reader's forms are unchanged; the foreach entry reads nothing the corpus
  writes bare).
- Where each stage acts (2026-12-09T07:26:24Z, 39 s, peak 1.52 GB; the stock registry, as the judges; `.tmp/e1/e1i/probe-census.ae`,
  not committed): of the 7,025 sections the reader reads, the resolution rejects 79 (read-samples#9 and the 78 above); the
  creation's drop changes 3 (inlining#2, and `Dialect/Vector/invalid.mlir` #35 and #111, whose `kind` of another kind mlir-opt's
  custom parser rejects: expected errors either way); the verifier's side effect 190 (the class's 187, and `Linalg/invalid.mlir`
  #60, #97, #98, which the verifier rejects: nothing printed).

**Combined with P5** (2026-12-09, the coordinator's RESUME: one writer of the oracle's records, classes and controls). On
`mlir2-E1-ops`: `mlir2-1208` `9b3c69451` merged at `1382d8afa` (no file changed: its re-record after E1g is E1i's for those
six rows), `040da55e8` (N9) at `ce7ac6b09`, and P5's final head `mlir2-P-print` `f4e8d4d25` at `b6f8cef4c`, resolved by whole
marker lines: the class files P5's less E1i's four closed classes; the controls files the union (P5's `:broken` and `:record`,
E1i's `:model-off`); `our-print` with P5's `g/*allow-unregistered*` binding and the held-ir stage; both control loops take the
three kinds. One refinement of `held`: with `mlir-very-unsafe-disable-verifier-on-parsing` the verifier runs only in the
printer's own verification (AsmPrinter.cpp:2094-2120, verifyOpAndAdjustFlags), which a generic print skips, so a generic print of
such a section gets no verifier side effect (IR/print-unsafe-null-operand.mlir#0, the one case with the flag, has no Linalg op:
it passes either way, by P5's `<<NULL VALUE>>`).
- `oracle judge --record` and `--canonical --record` (07:47:35Z-07:50:14Z), then both plain (07:50:24Z-07:53:01Z, 67 s and
  90 s, peak 1.80 GB): ok. Generic 5,980 pass, 0 fail, 1,543 expected-error; canonical 5,980 pass, 0 fail, 1,543
  expected-error; 0 unclassed. Every control as it must: generic 38 (P4's 20, P5's 10 `:broken`, `:full-registry` on vcix#1
  and 2 `:record`, E1i's 5), canonical 35 (P4's 15, P5's 12 `:broken` and 2 `:record`, E1i's 6). Against P5's records
  (5,714 / 189 / 1,620 and 5,899 / 4 / 1,620): 189 and 4 rows `:fail` to `:pass` (E1i's classes), 77 `:expected-error` to
  `:pass` in each (both reject by the resolution; the 78th, IR/invalid-unregistered.mlir#0, P5's already); against E1i's
  alone (5,598 / 382 / 1,543 and 5,905 / 75 / 1,543): 382 and 75 `:fail` to `:pass` (P5's classes); no row worse either way.
- On the combined tree (07:53:15Z-08:04:58Z, one guarded process): `print-check` 179 of 184, 5 refused, OK (P5's record:
  print-unsafe-null-operand passes); `ops-test` 1,428 checks, 0 failing; `diag check --verify expects valid` (487 s, peak
  2.59 GB) expects 1,947 pass, 119 fail, 3 refused, 654 left, valid 4,707 pass, 0 fail; `roundtrip` (128 s) core tier 8,808 pass,
  533 expects-errors, 2 empty-entry-block, conversion 782 of 785, samples 10 of 10, ok: no row moves.
- `mlir2-1208` `60981d63b` (Q5, P5, N10) merged at `d119b6a83` (08:06:36Z-08:13:11Z): both judges plain hold their records byte
  for byte (38 and 35 controls as they must); print-check 179 of 184, OK; ops-test 1,428, 0 failing; roundtrip ok, no row moves.

**DECISION 633-E1-34 (the IR mlir-opt holds, a stage between the read and the print).** What mlir-opt prints is the IR after
its parse and verifier, so the judges print that, made by the ports that model each stage, in MLIR's order. Options: (a) a stage
of its own, `held-ir`, called by the judges (chosen): the reader's forms stay the text's, which the round trip, mode `:full`,
print-check and diag compare with the text, and each stage reuses its track's port (M's resolution, K's storage test, E1's
verifiers); (b) in the reader (D's `state->op` dropping the attribute, the reader adding the memo): the forms would no longer
read back to the text, and the memo is not the parse's; (c) in the printer (P's): the printer prints what it is given, as
AsmPrinter does, and would have to re-derive the parse. The resolution's other rejections count as verdicts too: 78 sections
mlir-opt rejects and the reader read now reject as well.

**DECISION 633-E1-35 (a default dialect is the interface's).** An op's regions have a default dialect only when the op
implements OpAsmOpInterface (OpAsmParser's and AsmPrinter's `dyn_cast<OpAsmOpInterface>`), whatever static method its class
declares; the table lists the ops whose ODS declares the interface and leaves the dialect to C++. Option considered: keeping
transform.foreach for its static method, which the user's record refutes (#0, #1).

**Left.** Nothing of the oracle's text judges: combined with P5 neither has a failure. A generic op's `<{...}>` holding an inherent attribute of another kind fails mlir-opt's parse
(`setPropertiesFromAttr`), K's `verify-properties-conversion` at the resolution: left as K has it.

## E1j: the read cell's deferred rows (2026-12-09)

On `mlir2-E1-ops`, `mlir2-1208` `3280daa76` (E1i merged) fast-forwarded. The task: the MLIR row's read cell reads
16,254 pass / 5 by design / 122 deferred (1,187 n/a) at `mlir2-row` `b7b39bb25`; list the 122 by class and by owner, as
`bin/reap` judges them, post the list on the board, and take E1's: the custom parsers and printers they need.

**1. The list** (`.tmp/e1/e1j/list-deferred.ae`, not committed: reap.main's own `judge-cell` on `[:mlir :read]` of the row's
`test/reap/cells.edn`, its records and classes read from the row's tree; no `bin/reap` run). Of the 122:
- read (`test/mlir/read-results.edn`), 2, `:tier-2-op`: `Conversion/ControlFlowToSCF/invalid.mlir#0` (`spirv.mlir.loop`) and
  `unknown-cf-op.mlir#0` (`spirv.Variable`): SPIR-V's C++ parsers, custom ops, E1's;
- diag (`test/mlir/diag-results.edn`), 120, the verifier's, M's: `:not-ported` 79 (NVVM's, ROCDL's and Bufferization's attribute
  and op verifiers, the transform dialect's match ops, Linalg's transform ops, `IR/invalid-properties`, `IR/dynamic`,
  `IR/test-verification-order`), `:op-verifier` 37 (NVVM's target checks, `wmma`, `ldmatrix`, `structured.interchange`),
  `:ods-refused` 3 (`test.fallthrough_br` twice, `arm_sme.intr.read.horiz`), `:reader-diverges` 1 (`Linalg/invalid.mlir#181`);
- D's: none. `:custom-syntax`, `:custom-cpp`, `:format-engine`, `:custom-directive`, `:canonical-invalid` (read) and
  `:custom-not-ported` (diag) hold no row.
With M5's diag record (`mlir2-M-verify` `bd4419ae3`) in place of the row's, the same judge gives 16,570 / 5 / 2 (991 n/a): M5
closes the 120; the 2 left were E1's. Posted on the board at 08:20:12Z.

**2. SPIR-V's five ops** (`arbace/repr/mlir/ops/spirv.ae`, track P's file, an E1j section appended after P's registry, announced
on the board; DECISION 633-E1-36). Each a hand port at the pin of what the two sections use:
- `spirv.mlir.loop` (ControlFlowOps.cpp: `parseControlAttribute`, `LoopOp::parse`, `LoopOp::print`): `control(KEYWORD)`, else
  `#spirv.loop_control<None>`; `-> TYPES` by `parseTypeList` (not `parseOptionalArrowTypeList`: no parenthesized list); the
  region without entry arguments, printed with its terminators;
- `spirv.BranchConditional` (`BranchConditionalOp::parse`, `print`): the condition resolved as `i1`, the optional weights
  `[T, F]` each an `IntegerAttr` of `i32` (`invalid kind of attribute specified` else), the two successors with their operands,
  `operandSegmentSizes` `[1, nT, nF]`; the print without an attribute dictionary, as the C++'s;
- `spirv.Variable`, `spirv.Load`, `spirv.Store` (MemoryOps.cpp: `VariableOp`, `LoadOp`, `StoreOp`, `parseMemoryAccessAttributes`,
  `printMemoryAccessAttribute`): the storage class by SPIRVParsingUtils.h's `parseEnumStrAttr` (a string, symbolized; its two
  messages), `spirv::PointerType::get(T, SC)` as the text SPIRVDialect.cpp's `print(PointerType)` gives, `!spirv.ptr<T, SC>`
  (the forms hold SPIR-V's types opaque), `["ACCESS"(, ALIGN)?]` with `Aligned`'s alignment, Variable's `init(%v)` resolved to
  the pointee and its `storage_class` from the result type, its decorations by P's `parse-variable-decorations` and
  `print-variable-decorations`; Store's attribute dictionary printed after its type, as the C++ does;
- the enums from SPIRVBase.td: StorageClass (an I32 enum), LoopControl and MemoryAccess (bit enums: `None` 0, `|`-joined
  cases trimmed, stringified in the attribute's declaration order, as EnumsGen generates them).

**3. Cases and controls** (`test/mlir/ops_e1.ae`, `test/mlir/controls-ops-e1.edn`): 12 section cases, judged by the read
level's judges (9 pinned sections of `Dialect/SPIRV/IR/control-flow-ops.mlir` and `memory-ops.mlir`, E1's own Load/Store
section, the two rows), 4 with their forms written out (the loop's control, the weights, a Variable's `bind`, the pointer type
Load and Store build); 8 error cases (the pinned `expected spirv.ptr type`, `invalid memory_access attribute specification:
"Volatile|Something"`, `expected 2 operands`; E1's own for the storage class's two messages, `expected ','` after `Aligned`, the
loop's control keyword, a weight's kind); 8 negative controls, each must differ: each of the five printers muted
(`:mute-printer`, the loop's twice, once on the row), a case's forms against another's, a parser's message against another's.
The pinned SPIR-V files' other sections, read once by a probe (`.tmp/e1/e1j/probe-spirv.ae`, not committed): every
parse-level `expected-error` among the sections that use the five ops is MLIR's message; the rest are the verifiers'
(SPIR-V's, not ported: tier 2) or `spirv.mlir.selection`'s (not ported: no row needs it).

**Measured** (through the guard, one process at a time, 2026-12-09):
- `bin/repr-mlir roundtrip --record` (08:30:02Z-08:33:10Z, 10,138 sections in 113 s, 2.5 GB peak): exactly the two rows move,
  `:fail` to `:pass`; core-conversion 784 of 785 (1 `:printer-elides`), core tier 8,808 pass, 2 `:empty-entry-block`, 533
  `:expects-errors`, samples 10 of 10; `:tier-2-op` closed in `test/mlir/divergences-read.edn` (a header line says so).
- `bin/repr-mlir diag check --verify expects valid` (08:33:27Z-08:43:11Z): expects 1,947 pass, 119 fail, 3 refused, 654 left,
  valid 4,707 / 0, no row moved, every control as it must: `test/mlir/diag-results.edn` holds as recorded (no re-record: M5's
  record, `bd4419ae3`, is the next).
- `bin/repr-mlir ops-test` (08:28:58Z-08:29:13Z): 1,460 ok, 0 failing (1,428 before: the 32 E1j lines).
- Then `roundtrip` plain (08:43:26Z, holds the new record, every control as it must), `print-check` (179 of 184, 5 refused,
  25 controls), `ops-test` again, the oracle bundle packed and the user's record ingested (08:47:45Z-08:48:15Z), both oracle
  judges plain (generic and canonical: ok, 5,980 pass, 0 fail, 1,543 expected-error, holding their records; ended
  08:50:41Z).
- The read cell, by reap.main's `judge-cell` over the row's `cells.edn` with this tree's records: 16,256 / 5 / 120 (1,187 n/a),
  the 120 M's; with M5's diag record in place, 16,572 / 5 / 0 (991 n/a).
- On the merged tree (mlir2-1208 `7d8081b9b`, M5 and Q6 in, merged at `257bbc3c6`; then `a95a772e3`, P6, Q6b and the oracle
  judges' re-record after M5, merged at `d43aa9c69`; both clean), again one process at a time (09:07:00Z-09:21:00Z):
  `roundtrip` plain ok (core-conversion 784 of 785, core tier 8,807 pass, 2 `:empty-entry-block`, 534 `:expects-errors`:
  M5's `Dialect/LLVMIR/nvvm-target-invalid.mlir#1` now rejected at the read, as its record says; samples 10 of 10; the two
  rows `:pass`); `ops-test` 0 failing; `print-check` 180 of 184 (P6's), 26 controls; `diag check --verify expects valid` ok at
  M5's record, expects 2,263 pass, 2 fail (`:verifier-self-test`), 0 refused, 458 left, valid 4,707 / 0; both oracle judges
  ok at their re-record, 5,981 pass, 0 fail, 1,542 expected-error each. The read cell, by `judge-cell` over the row's
  `cells.edn` (mlir2-row `bd8258eb7`, the same file at D's `e6f44a606`) with `d43aa9c69`'s records: 16,571 / 5 / 0 (992
  n/a), D's 16,569 / 5 / 2 at `7d8081b9b` with the two rows passing.

**DECISION 633-E1-36 (SPIR-V's ops the two rows need, in SPIR-V's file).** D5 left the two rows `:deferred` as tier 2's (MLS3
(a)); the coordinator's E1j brief gives custom ops' rows to E1, so the two are taken. Ported: the five ops the two sections
write in a C++ form, each whole at the pin (both bit enums whole, Load's and Store's memory access whole, Variable's
initializer and decorations), and nothing else of SPIR-V's C++ syntax (`spirv.mlir.selection`, the other memory ops, SPIR-V's
verifiers stay tier 2's: no row of the cell needs them). Placed as a section of P's `ops/spirv.ae`, with its own registry lines,
beside the helpers it calls (`parse-enum-keyword-attr`, `parse-variable-decorations`, `print-variable-decorations`,
`spirv-type?`, `top-level-split`). Rejected: a namespace of E1's own (it would need a line in `dialects.ae`'s load list and P's
private helpers by var); generalizing P's `function_control` helpers into the bit-enum ones (P's lines changed in a parallel
track's file: the new `symbolize-bit-enum` and `stringify-bit-enum` stand beside them).

**Left.** None of the read cell's deferred rows is E1's: the 120 were the verifier's, M's, and M5's record closed them (0 left on
the merged tree). Of SPIR-V's C++ syntax, what no row of the matrix holds.

## E1k: tier 2 measured (2026-12-09)

The coordinator's E1k brief: tier 2 (MLS3 (a): "the core tier for all four cells, then tier 2, read and print for every dialect,
after the row"), measured first, the matrix unchanged (no `cells.edn`, matrix, scores or crops edit, no corpus counted in a cell;
whether tier 2 enters the row is the user's call). Measured at `009a7723f` (mlir2-1208 `6f4fa081e`, next merged at `063184d1c`,
with E1j), through the guard, one process at a time; nothing recorded.

**The corpus.** `test/mlir/corpora.edn`'s `:mlir-test-all` (tier 2, listed and not owed): `bin/repr-mlir corpus list mlir-test-all
--sections` (21,103 sections, the survey's 2,937 files), less the files of `test/mlir/corpus-tier.tsv` and
`test/mlir/corpus-conversion.tsv` (the core tier's and the core conversions', measured by the read cell): 1,731 files, 10,975
sections, among them Integration's and mlir-runner's files (their eval corpora read here as text). The round trip's list
(ID FILE START END EXPECTS, as `bin/lib/repr-mlir/read.bash`'s `read_list` writes the core tier's, EXPECTS `y` when the section
has an expected-* line) and the diag check's (ID FILE START END KIND CORPUS, as `bin/lib/repr-mlir/diag.bash` writes it: kinds
pass, parse-print and execution, or an expected-* line; 8,671) made from it by awk; then `arbace_tool -m arbace.repr.mlir check
LIST ROWS --level roundtrip --threads 4` (09:25:17Z-09:27:17Z, 2.1 GB peak) and `arbace_tool -m arbace.mlir.diag.check LIST ROWS
LIST test/mlir yes "" partial ""` (`--verify`, 09:29:50Z-09:41:36Z, 2.0 GB peak; its "not recorded" problems and the core tier's
controls' absence expected: a measurement).

**Read and print** (the round trip: `:full` printed back byte for byte, the `.ae` read back, the generic print read again, the
canonical print read again): 9,904 pass, 354 n/a (the reader rejects a section that expects errors), 717 not passing:

| kind | sections | what | owner | at b198ac3bd (below) |
|---|---|---|---|---|
| custom C++ parser not ported | 292 | 29 ops: spirv 192 (SpecConstant 64, mlir.selection 38, EntryPoint 32, CompositeInsert 15, 15 more 43), pdl_interp.func 49, emitc 45 (func 24, expression 9, do 7, include, if, for), shape.function_library 4, test 2 | E1 | 262 pass; 13 at their expected errors (sections that expect errors, now read up to MLIR's message); 6 fail, MLIR's own unreadable prints (the table below); 11 custom: Rewrite/pdl-bytecode.mlir's `pdl_interp.get_value_type`, behind `pdl_interp.func` before (its TypesMatchWith transformer getGetValueTypeOpValueType, D's) |
| `custom<NAME>` directive not registered | 110 | spirv 58 (ImageOperands 52, SwitchOpCases 6), transform 23, emitc 22, pdl 7 | E1 (C++ pairs) unless D | 97 pass, 13 at their expected errors (D's directives3, merged) |
| format engine | 100 | a type with no resolver 95 (arm_sme 63, spirv atomics 20, arm_sve 12), a TypesMatchWith transformer 5 | D | 100 pass (D's, merged) |
| no parser, no ODS record | 25 | transform.test.* (the test extension) | H or E1 | 25 custom here; in the ODS table on mlir2-D-format3 629dc04e7 (D's, decision (a): 25 of 25 pass there) |
| read error, valid section | 144 | E1's alias bug 61 (vector.transfer_read/write, memref.global), spirv.GlobalVariable 1; not MLIR 52 (Target/Wasm); `#gpu.loop_dim_map`'s bare affine maps 17; example tools' dialects 14 (toy, transform.my) | E1; corpus; attribute syntax; by design | 78 pass (the alias bug's 61 with spirv.GlobalVariable's, loop_dim_map's 17); 66 held for the user (Target/Wasm 52, Examples' Toy 10 and transform 4) |
| fail | 46 | `:full` layer 17 (spirv.module with an empty body 16, irdl.dialect 1), canonical print in a valid section 4, canonical print of a section expecting errors 18, a nil form printed 5, the test dialect's C++ attribute and type parsers 2 | P; M and P; E1 | 18 pass (P8's 17, the test dialect's typedefs 1); 27 fail (P's and M's: canonical prints 22, nil forms 5); 1 custom: mlir-tblgen/op-format.mlir#0, past CompoundAAttr, at the test dialect's `custom<CustomDirectiveOperands>` (D's) |

**The verifier** over tier 2: expects 4,178 (927 pass, 736 fail, 1,107 refused by the ODS half, 187 custom, 1,221 left),
valid 4,493 (4,277 pass, 82 fail: E1's alias bug 59, the verifier's false positives 16 (tosa.cond_if 4, wasmssa.import_global 3,
transform.smt.constrain_params 3, smt.check 1, spirv.Tosa.AvgPoolND 1, ...), at resolution 7; 134 custom); by
`divergences-diag.edn`'s classes: not-ported 602, ods-refused 1,107, op-verifier 79, reader-diverges 111, ods-invariants 4
(M's and K's), custom-not-ported 321 (the read refusals again), left-to-passes 1,221 (n/a).

Posted on the board 2026-12-09T09:42:37Z (two lines, "E1k (1)"). The ports (E1k (3)) follow, most sections first.

**The split** (the coordinator, after the measurement): E1's, in order, (1) the alias bug (61, and P's spirv.GlobalVariable),
(2) the custom C++ ops (292), (3) the test extension's ops (25) and the test dialect's C++ attribute and type parsers (2), (4)
`#gpu.loop_dim_map`'s bare affine maps (17); D's the `custom<NAME>` directives (110) with the format engine's 100; the Wasm 52 and
the example tools' 14 held for the user. Tier 2 enters no cell: nothing recorded for it but this table, updated as ports land.

**(1) The alias bug.** MLIR's `parseType` returns the aliased type (`!memrefA` is only a spelling); these parsers checked the
spelling: `vector.transfer_read` and `vector.transfer_write` (VectorOps.cpp: TransferReadOp::parse, TransferWriteOp::parse:
`requires memref or ranked tensor type`, `requires vector type`, the permutation map, the padding's and the mask's types),
`memref.global`'s `custom<GlobalMemrefOpTypeAndInitialValue>` (MemRefOps.cpp: parseGlobalMemrefOpTypeAndInitialValue, its
message and the initial value's tensor type), and E1j's `spirv.Variable`, `spirv.Load` and `spirv.Store` (MemoryOps.cpp:
VariableOp::parse, the pointer's parts; LoadOp and StoreOp: PointerType::get of the aliased type, the storage class in the
printers); P's `spirv.GlobalVariable` (SPIRVOps.cpp: GlobalVariableOp::parse) held the same bug, fixed by P8 with spirv.ae's
`seen` (mlir2-1208 82b481d8b, merged here first). Each now sees through the alias (DECISION 633-E1-9, as vector.outerproduct's
port has since E1b: `c/resolve-type-alias`, in spirv.ae P's `seen` over it), the forms keeping the spelling (operands, results,
attributes), so `:full` prints the text back. Cases: six sections (the transfers through aliases and their spelled-out twin,
memref.global in Integration/GPU/CUDA/sm90's spelling, spirv.Variable, spirv.Load and spirv.Store, spirv.GlobalVariable in
Target/SPIRV/physical-storage-buffer's spelling) and three error cases (each check still refusing a wrong aliased type, in the
aliased type's words); nine controls (each printer or the directive muted, the alias's forms against the spelled-out twin's, one
check's message against another's).
Measured on tier 2's 63 sections the bug held: 60 pass, the two that expect errors still rejected (by the same message, now about
the aliased type), Target/SPIRV/physical-storage-buffer.mlir#0 at its next op (spirv.EntryPoint, (2)); the verifier on them: 62 of
62 pass. The core tier re-proved after mlir2-1208 `82b481d8b` (P8) was merged (`be1999f71`), 10:18:57Z-10:38:00Z, through the
guard, one process at a time: ops-test 1,728 ok (328 controls), 0 failing (run again after the Load and Store case); the round trip 9,343 sections, 8,807 pass, 2
empty-entry-block, 534 expects-errors (core-conversion 785: 784 pass, 1 printer-elides; samples 10 of 10; 12 controls hold);
print-check 184 files, 181 pass, 3 refused (27 controls hold; P8's gain); diag `--verify expects valid`: expects 2,723, 2,263
pass, 2 fail, 458 left, valid 4,707 of 4,707; the oracle record (llvm 23.1.7, SHA-256 `13995614...`, unchanged pin) judged
generic and canonical: 7,523 sections, 5,983 pass, 1,540 expected-error each. Nothing worse.

**(2) SPIR-V's C++ ops.** The rest of SPIR-V's custom C++ syntax, appended to `arbace/repr/mlir/ops/spirv.ae` after E1j's
section (P's file; its lines unchanged, the two requires `l` and `pr` added and announced on the board): ControlFlowOps.cpp's
SelectionOp (`spirv.mlir.selection`, `control(...)` and the yielded values), MemoryOps.cpp's CopyMemoryOp with
parseSourceMemoryAccessAttributes and printSourceMemoryAccessAttribute, SPIRVOps.cpp's parseOneResultSameOperandTypeOp and
printOneResultOp (GL.FClamp, UClamp, SClamp, NClamp, SmoothStep, Fma; the generic fallback when an operand's type is not the
result's), parseArithmeticExtendedBinaryOp and its printer (IAddCarry, ISubBorrow, SMulExtended, UMulExtended),
CompositeInsertOp, EntryPointOp, ExecutionModeOp, ExecutionModeIdOp, INTELSubgroupBlockWriteOp, SpecConstantOp,
SpecConstantCompositeOp, EXTSpecConstantCompositeReplicateOp and SpecConstantOperationOp (its inline generic op); ExecutionModel
and ExecutionMode from the ODS table's enums, SelectionControl from SPIRVBase.td:3984-3986. Every type a parser inspects is seen
through an alias (P's `seen`, DECISION 633-E1-9). Cases: nine sections, eleven error cases (the pinned structure-ops.mlir's where
it has them), three canonical cases (below); 19 controls (15 printers muted, one parser's message against another's, each
canonical case's run against another's expectations: the ops-test's new mode `:canonical`).

Measured on tier 2's 2,117 SPIR-V sections (the round trip, 10:41:55Z-10:42:09Z) and 1,149 (the verifier, 10:42:09Z-10:43:23Z), against
E1k's measurement: the round trip 1,913 pass (1,724 before), 86 custom (272: none a C++ op now; `custom<NAME>` directives 62 and
the format engine's 24, D's), 111 error (102: the ten new are sections that expect errors, now read up to their expected
error), 7 fail (19: the three canonical cases' four sections below, and three of P's and M's); the verifier, valid 376 pass (354),
3 fail, 2 custom; expects 182 pass (171), 99 fail, 363 refused (323: forty reach the ODS half now), 51 custom, 73 left. Nothing
worse.

MLIR's own printer prints three of these ops so that its parser does not take the text back (kept faithful, as P's four,
DECISION 633-P8):

| op | the print | why it does not read back | sections |
|---|---|---|---|
| `spirv.INTEL.SubgroupBlockWrite` | `spirv.INTEL.SubgroupBlockWrite %ptr, %value : i32` | INTELSubgroupBlockWriteOp::print (SPIRVOps.cpp:1502-1505) prints no storage class; ::parse (1478-1500) reads it first with parseEnumStrAttr (`expected attribute value` at the pointer). The pinned CHECK lines (Dialect/SPIRV/IR/group-ops.mlir:119, :127) expect the print as it is | `Dialect/SPIRV/IR/group-ops.mlir#12`, `#13`, `Target/SPIRV/subgroup-block-intel.mlir#0` |
| `spirv.CopyMemory` with one memory access | `spirv.CopyMemory  "Function" %a,  "Function" %b ["Volatile"],  ["Volatile"] : f32` | printSourceMemoryAccessAttribute (MemoryOps.cpp:106-132) prints `, ` always and falls back to the target's `memory_access` and `alignment` when the op has no `source_memory_access`; CopyMemoryOp::parse (481-520) reads the second list as `source_memory_access`, so the print reads back to an op with both. The CHECK line (Dialect/SPIRV/IR/memory-ops.mlir:686) matches it through `%{{.*}}` | `Target/SPIRV/memory-ops.mlir#5` |
| `emitc.expression ... noinline` | `emitc.expression %a, %b : (i32, i32) -> i32 {` | ExpressionOp::parse (EmitC.cpp:487-531) sets `do_not_inline` on `noinline` (491-493); ExpressionOp::print (533-546) prints neither the keyword nor an attribute dictionary, so the print reads back without it | `Dialect/EmitC/ops.mlir#0`, `Target/Cpp/expressions.mlir#0` ((2)-(4), below) |

**(2) The other C++ ops, (3) the test dialect's C++ attribute and type, (4) `#gpu.loop_dim_map`'s maps.** A new namespace,
`arbace/repr/mlir/ops/tier2.ae`, required by `dialects.ae` after D's `ops.directives3` (one line, announced on the board):
EmitC.cpp's ExpressionOp (:487 parse, :533 print: the operands shadowed in the region when they are unique, the entry block's
arguments written when they recur, `noinline` as `do_not_inline`; its default dialect emitc, EmitC.td:620-622), ForOp (:653,
:699), FuncOp (:808, :820), IfOp (:920, :950), IncludeOp (:1044, :1033) and DoOp (:1807, :1755: an empty body gets an unnamed
block, `emplaceBlock`); PDLInterp.cpp's FuncOp (:215, :227); Shape.cpp's FunctionLibraryOp (:1235, :1261) and FuncOp (:1315,
:1327, the library's functions); TestOpDefs.cpp's TestWithBoundsRegionOp (:940, :955) and ConversionFuncOp (:1015, :1028); the
function-like ones over E1's port of function_interface_impl (`ops/funclike.ae`). (3): TestAttributes.cpp's CompoundAAttr
(:37-61) and TestTypes.cpp's CompoundAType (:152-178), `#test.cmpnd_a<1, !test.smpla, [5, 6]>`, through attrs' `register-def!`
(the list's loop `while (!*parser.parseOptionalInteger(i))` dereferences an empty optional when no integer follows, which C++
leaves undefined: taken as the list's end); the test extension's 25 ops go into the ODS table (D's, the coordinator's decision
(a)). (4): attrs.ae's `:affine-map` field (F's file; the coordinator's approval, announced on the board) as
`FieldParser<AffineMap>` (DialectImplementation.h:196-203: `parseAffineMap`, the bare map) and printed bare (`$_printer <<
$_self`); before it read an attribute, `affine_map<...>`, which MLIR does not take there. Only `#gpu.loop_dim_map`'s `map` and
`bound` reach the case: of `mlir/ods.edn`'s three defs with an `AffineMap` parameter, builtin's `affine_map` is read by builtin's
parser and `sparse_tensor.encoding` by its own C++ parser (`attrs/sparse_tensor.ae`). Cases: fourteen sections (the pinned
tests' spellings, by file), seven error cases (the parsers' messages, and loop_dim_map's map written as an attribute), one
canonical case (below); 18 controls (each printer muted; the new mode `:mute-def`, a dialect def's printer printing `<>`, for
CompoundA's two and loop_dim_map; one parser's message against another's; the canonical case against SubgroupBlockWrite's).

Measured on tier 2 whole (E1k's two lists, 10,975 sections and 8,671) at `b198ac3bd`, after mlir2-1208 `2e53b863d` was merged
(`624252945`: D's tier-2 format engine and `ops/directives3.ae`, L10; `dialects.ae`'s two new lines both kept, D's first): the
round trip 10:55:22Z-10:56:47Z (2.2 GB peak), the verifier 10:56:47Z-11:09:22Z (2.1 GB peak), through the guard, nothing
recorded. The round trip: 10,459 pass (9,904 at E1k's measurement), 37 custom (527), 446 error (498), 33 fail (46); by the
measurement's kinds, the table's last column. The verifier: valid 4,459 pass (4,277), 22 fail (82), 12 custom (134); expects 964
pass (927), 740 fail (736), 1,229 refused by the ODS half (1,107), 8 custom (187), 1,237 left (1,221). No section that passed
passes no longer, at either level. The four expects sections that fail now (custom before), `Dialect/EmitC/invalid_ops.mlir#48`,
`#50`, `#65`, `#84`, are read now and expect C++ verifiers not ported (emitc.return's, emitc.func's, emitc.global's and
emitc.field's `verify`: the class op-verifier). One port fixed on the way: emitc.do's empty body (`Target/Cpp/do.mlir#0`'s
`emitc_do_with_empty_body`, `:full` printing an item more than it read) is DoOp::parse's `emplaceBlock`, an unnamed block
(`b/ensure-block`, as spirv.module's since P8), not `asm/from-empty-region`, whose `{}` merge is for a printer that prints no
region.

The core tier re-proved at `b198ac3bd` (`.tmp/e1/e1k/proofs-t2.sh`, 10:55:07Z-11:30:39Z, through the guard, one process at a
time): ops-test 1,810 ok (365 controls), 0 failing; the round trip 9,343 sections, 8,807 pass, 2 empty-entry-block, 534
expects-errors (core-conversion 785: 784 pass, 1 printer-elides; samples 10 of 10; its controls hold); print-check 184 files,
181 pass, 3 refused, OK; diag `--verify expects valid`: expects 2,723, 2,263 pass, 2 fail, 458 left, valid 4,707 of 4,707 (its
controls hold); the oracle record (Homebrew LLVM 23.1.7, SHA-256 `1399561447c0...`, unchanged) judged generic and canonical:
7,523 sections, 5,983 pass, 1,540 expected-error each. The same numbers as at the alias fix: nothing worse.

## 23.1.7 against the pin

None found. The VM's LLVM 23.1.7 (`/usr/lib/llvm23`) has no MLIR (no `mlir-opt`, no headers, no library), so no oracle run was
possible; every port was read from the pinned 23.1.5 sources alone (`.tmp/mlir/src/llvm-project-23.1.5.src/`). One port first
written from memory was corrected to the pin: `MaskOp::print` prints the block's front op whenever the block has one (not
`getMaskableOp`'s, which needs two). E1b the same: none found, every port read from the pinned sources; the messages of its error cases are
the pinned tests' `expected-error` texts. E1d the same: every verifier read from the pin; the cases' messages are the
pinned tests' `expected-error` texts, or, where the pin has no invalid test (DECISION 633-E1-16), the C++'s `emitOpError` text. E1e
the same: every verifier read from the pin by E1 and its six sub-agents; no case's message comes from 23.1.7. E1f the same:
none found; every check and port read from the pinned sources (TypeParser.cpp, AttributeParser.cpp, BuiltinTypes.cpp,
BuiltinAttributes.cpp, AttrOrTypeDefGen.cpp, LLVMTypes.cpp, LLVMAttrs.cpp, SymbolTable.cpp, ControlFlowInterfaces.cpp, SCF.cpp,
LLVMDialect.cpp, IndexOps.cpp and the test dialect's); the cases' messages are the pinned tests' `expected-error` and
`expected-note` texts. E1g the same: none found; every port and check read from the pinned sources (TestOpDefs.cpp,
TestDialect.cpp, TestDynDialect.cpp, MemRefOps.cpp, BuiltinTypes.cpp, BuiltinAttributes.cpp, LLVMDialect.cpp, LLVMAttrs.cpp,
Parser.cpp, Token.cpp, Verifier.cpp, FunctionInterfaces.h, Arith's Utils.cpp, Diagnostics.cpp); the cases' messages are the
pinned tests' `expected-error`, `expected-note`, `expected-remark` and `expected-warning` texts.
E1i the same: none found; every model read from the pinned sources (Operation.cpp, OpDefinitionsGen.cpp, Parser.cpp,
mlir-linalg-ods-yaml-gen.cpp, LinalgInterfaces.cpp, LLVMOps.td, TransformOps.td); the user's record of Homebrew's mlir-opt
23.1.7 agrees with the pin on every row that moved. E1j the same: none found; every port read from the pinned sources
(ControlFlowOps.cpp, MemoryOps.cpp, SPIRVParsingUtils.h, SPIRVDialect.cpp, SPIRVBase.td); the pinned cases' messages are the
SPIR-V tests' `expected-error` texts, E1's own the C++'s `emitError` texts.
E1k the same: none found; every port read from the pinned sources (SPIRVOps.cpp, ControlFlowOps.cpp, MemoryOps.cpp,
SPIRVBase.td, EmitC.cpp, EmitC.td, PDLInterp.cpp, Shape.cpp, TestOpDefs.cpp, TestAttributes.cpp, TestTypes.cpp,
DialectImplementation.h, AffineParser.cpp); the pinned cases' messages are the tests' `expected-error` texts, E1's own the
C++'s `emitError` and `emitOpError` texts; the three unreadable prints (the table in (2)) are the pin's printers, and the pinned CHECK
lines that cover two of them (group-ops.mlir:119, :127; memory-ops.mlir:686) expect them as they are.
