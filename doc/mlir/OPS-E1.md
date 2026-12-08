# Track E1: the core dialects' C++ custom syntax (queue 633, ML4)

As built on `mlir2-E1-ops` (base `mlir2-1208` at `679399aee`), against the custom-syntax API of `doc/mlir/ASM-API.md` (track D,
`arbace.repr.mlir.asm`, and its format engine `arbace.repr.mlir.format`). E1 ports by hand the C++ parsers and printers that
MLIR's operations of the core dialects keep in C++ (`hasCustomAssemblyFormat`), and the C++ functions behind the
`custom<Name>(...)` directives of their declarative formats. scf's, affine's and linalg's ops are track E2's; dialect attributes
and types (`#llvm.linkage<...>`, `!llvm.ptr`, ...) track F's. Every port cites its source as `;; FILE: Class::method`, paths
under `mlir/` at the pin, llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of `test/mlir/corpora.edn`), and follows
it line by line: the same decisions in the same order, the same messages at the same token.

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
| `arbace.repr.mlir.ops.directives` | `DynamicIndexList`, `GEPIndices`, `InsertExtractValueElementType`, `ShuffleType`, `LLVMLinkage`, `OpBundles`, `llvm.SwitchOpCases`, `cf.SwitchOpCases`, `IndirectBrOpSucessors`, `GlobalMemrefOpTypeAndInitialValue` | `lib/Interfaces/ViewLikeInterface.cpp`: `parseDynamicIndexList`, `printDynamicIndexList` (public, C++-shaped, for C++ parsers that call them: E2's `scf.forall`); `LLVMDialect.cpp`: `parseGEPIndices`/`printGEPIndices`, `getInsertExtractValueElementType`, `parse`/`printInsertExtractValueElementType`, `parse`/`printShuffleType`, `parse`/`printLLVMLinkage`, `parse`/`printOpBundles` (`parseOneOpBundle`, `printOneOpBundle`, `resolveOpBundleOperands`), `parse`/`printSwitchOpCases`, `parse`/`printIndirectBrOpSucessors`; `ControlFlowOps.cpp`: `parse`/`printSwitchOpCases`; `MemRefOps.cpp`: `parse`/`printGlobalMemrefOpTypeAndInitialValue`, `getTensorTypeFromMemRefType` |
| `arbace.repr.mlir.ops.common` | (shared) | `lib/IR/OpDefinition.cpp`: `impl::ensureRegionTerminator`; `tools/mlir-tblgen/OpDefinitionsGen.cpp`: `addSizeCountTrait` and the traits' `verifyTrait` messages of `lib/IR/Operation.cpp`; the forms' accessors (attributes, types, affine maps) |

## The check: `bin/repr-mlir ops-test` (`make mlir-ops-test`)

`test/mlir/ops_e1.ae` (namespace `mlir.ops-e1`), on the tools' host, about 2 s, peak 0.8 GB:
- **sections** (30): each op's custom syntax read and judged by the read level's own judges (`arbace.repr.mlir/check-section`):
  mode `:full` printed back byte for byte, the `.ae` text read again, the generic print read again to the same forms, the
  canonical print read again to the same forms; a case may also state its expected forms (2). A case that needs another track's
  port (`:engine`, D's format engine; `:llvm-attrs`, F's attributes) is listed as left when that port is not loaded.
- **errors** (12): the parsers' diagnostics against MLIR's messages (`custom op 'NAME' MSG`), as the pinned tests expect them.
- **verify** (14): each registration's `:verify` on a valid op (nil) and on an invalid one (the C++ verifier's message).
- **negative controls** (14, `test/mlir/controls-ops-e1.edn`): each judges a case against another case's reference by the same
  judge and must fail (`:forms`, `:full` with another case's layer, `:error`, `:verify`, `:mute-printer`: the op's printer replaced
  by one that prints nothing after the name, so its canonical print must not read back).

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

## 23.1.7 against the pin

None found. The VM's LLVM 23.1.7 (`/usr/lib/llvm23`) has no MLIR (no `mlir-opt`, no headers, no library), so no oracle run was
possible; every port was read from the pinned 23.1.5 sources alone (`.tmp/mlir/src/llvm-project-23.1.5.src/`). One port first
written from memory was corrected to the pin: `MaskOp::print` prints the block's front op whenever the block has one (not
`getMaskableOp`'s, which needs two).
