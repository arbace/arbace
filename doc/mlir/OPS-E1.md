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
(`{:parse (fn [p state]) :print (fn [q op]) :verify (fn [op] -> nil or MSG) :default-dialect D}`) or its directives with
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
| `arbace.repr.mlir.ops.gpu` (E1b) | `gpu.warp_execute_on_lane_0`, `gpu.func`, `gpu.launch`; directives `AsyncDependencies`, `LaunchDimType`, `LaunchFuncOperands`, `OffloadingHandler` | `lib/Dialect/GPU/IR/GPUDialect.cpp`: `WarpExecuteOnLane0Op::parse`/`print`/`verify`, `GPUFuncOp::parse`/`print` (`parseAttributions`, `printAttributions`), `LaunchOp::parse`/`print` (`parseSizeAssignment`, `printSizeAssignment`), `parseAsyncDependencies`, `parseLaunchDimType`, `parseLaunchFuncOperands`, `parseOffloadingHandler` and their printers |
| `arbace.repr.mlir.ops.omp` (E1b) | `omp.loop_nest`, `omp.canonical_loop`, `omp.unroll_heuristic`, `omp.unroll_partial`; 25 directives (`omp.NAME`): `AllocateAndAllocator`, `ClauseAttr`, `LinearClause`, `AlignedClause`, `ScheduleClause`, `OrderClause`, `GrainsizeClause`, `NumTasksClause`, `HeapAllocClause`, `DynGroupprivateClause`, `Copyprivate`, `DependVarList`, `AffinityClause`, `SynchronizationHint`, `MapClause`, `MembersIndex`, `CaptureType`, `IteratorHeader`, `TargetOpRegion`, `InReductionPrivateRegion`, `InReductionPrivateReductionRegion`, `PrivateRegion`, `PrivateReductionRegion`, `TaskReductionRegion`, `UseDeviceAddrUseDevicePtrRegion` | `lib/Dialect/OpenMP/IR/OpenMPDialect.cpp`: `LoopNestOp`, `CanonicalLoopOp` (`::parse`/`print`/`verify`), `UnrollHeuristicOp`, `UnrollPartialOp` (`::parse`/`print`), the clauses' `parse*`/`print*` functions and `parseBlockArgRegion`'s family |
| `arbace.repr.mlir.ops.nvvm` (E1b) | `nvvm.mma.sync`, `nvvm.mma.sp.sync`, `nvvm.mma.block_scale`, `nvvm.mma.sp.block_scale` | `lib/Dialect/LLVMIR/IR/NVVMDialect.cpp`: `MmaOp::inferOperandMMAType`, `MmaOp`, `MmaSpOp`, `MmaBlockScaleOp`, `MmaSpBlockScaleOp` `::parse`/`print` with their helpers (`parseMmaOperand`, `printOperandList`, `processOperandFragments`, `parseMmaTypeSignature`, `inferAndSetMultiplicandTypes`); not their `verify()` |
| `arbace.repr.mlir.ops.rocdl` (E1b) | directive `rocdl.CachePolicy` | `lib/Dialect/LLVMIR/IR/ROCDLDialect.cpp`: `parseCachePolicy`, `parseCachePolicyEnum`, `printCachePolicy`, `printCachePolicyEnum` (the enums by F's `FieldParser`) |
| `arbace.repr.mlir.ops.test` (E1b) | `test.region_if` | `test/lib/Dialect/Test/TestOpDefs.cpp`: `RegionIfOp::parse`/`print` |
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

## 23.1.7 against the pin

None found. The VM's LLVM 23.1.7 (`/usr/lib/llvm23`) has no MLIR (no `mlir-opt`, no headers, no library), so no oracle run was
possible; every port was read from the pinned 23.1.5 sources alone (`.tmp/mlir/src/llvm-project-23.1.5.src/`). One port first
written from memory was corrected to the pin: `MaskOp::print` prints the block's front op whenever the block has one (not
`getMaskableOp`'s, which needs two). E1b the same: none found, every port read from the pinned sources; the messages of its error cases are
the pinned tests' `expected-error` texts.
