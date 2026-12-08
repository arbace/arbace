# The print cell's C++ custom syntax (queue 633, track P, ML7)

Track P of queue 633 (MLIR burst 2, the print cell of ML7) ports by hand the C++ custom parsers, printers and `custom<...>`
directives that kept files of the parse-and-print set (the 184 files of `bin/repr-mlir print-check`, `test/mlir/print_check.ae`)
from reading, from llvm-project at the pin llvmorg-23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the pin of
`test/mlir/corpora.edn`), on the custom-syntax API of track D (`arbace.repr.mlir.asm`, doc/mlir/ASM-API.md). Each port cites
its source as `;; FILE: Class::method` (paths under `mlir/` at the pin). Re-scoped with E2 (the board, 2026-12-08): P takes the
reader's blockers, E2 the printer's; the record `test/mlir/print-results.edn` stays E2's.

## As built

### The namespaces

All are required by `arbace.repr.mlir.dialects` (P's block of lines), so loading it registers them.

| namespace | file | what (the C++ ported) |
|---|---|---|
| `arbace.repr.mlir.ops.test-syntax` | `ops/test_syntax.ae` | the test dialect's ops with a C++ parser the parse-and-print files use: `test/lib/Dialect/Test/TestOpDefs.cpp` (AffineScopeOp, IsolatedRegionOp, SingleNoTerminatorCustomAsmOp, StringAttrPrettyNameOp with its `getAsmResultNames`), `TestOpsSyntax.cpp` (ParseIntegerLiteralOp, ParseWrappedKeywordOp, ParseB64BytesOp, PolyForOp with `getAsmBlockArgumentNames`, PrettyPrintedRegionOp, WrappingRegionOp, `parseOptionalLoc`, `parseCustomOperationNameEntry`), `TestFormatUtils.cpp` (`parseSwitchCases`, `parseOptionalCustomParser`), `TestDialect.cpp` (`getParseOperationHook`: test.dialect_custom_printer, test.dialect_custom_format_fallback, test.default_dialect), TestOps.td's `test.block_names` (`getAsmBlockNames`, registered as data for E2's printer) |
| `arbace.repr.mlir.ops.pdl` | `ops/pdl.ae` | `lib/Dialect/PDL/IR/PDL.cpp` (`parseOperationOpAttributes`), `lib/Dialect/PDLInterp/IR/PDLInterp.cpp` (`parseCreateOperationOpAttributes`, `parseCreateOperationOpResults`, ForEachOp) |
| `arbace.repr.mlir.ops.smt` | `ops/smt.ae` | `lib/Dialect/SMT/IR/SMTOps.cpp` (eq and distinct's `parseSameOperandTypeVariadicToBoolOp`, RepeatOp, IntConstantOp with `getAsmResultNames`), with `lib/AsmParser/Parser.cpp`'s `parseOptionalInteger` and `llvm/lib/Support/StringRef.cpp`'s `consumeInteger` (the APInt's width) and `APInt.cpp`'s signed print |
| `arbace.repr.mlir.ops.wasmssa` | `ops/wasmssa.ae` | `lib/Dialect/WasmSSA/IR/WasmSSAOps.cpp` (FuncOp, GlobalOp, GlobalImportOp, `parseImportOp`, `parseElseRegion`) |
| `arbace.repr.mlir.ops.tosa` | `ops/tosa.ae` | `lib/Dialect/Tosa/IR/TosaOps.cpp` (IfOp, WhileOp, `parseVariableOpTypeOrInitialValue`, `parseWithEnumHandling` and `parseAttrEntryWithEnumHandling` with their printers `printWithEnumHandling` and `printWithNanPropagationHandling`: rescale, apply_scale, resize, argmax, max_pool2d, max_pool2d_adaptive, clamp, maximum, minimum, reduce_max, reduce_min and the four block-scaled ops); the enums' cases from `TosaOpBase.td:490-518` |
| `arbace.repr.mlir.ops.omp-cli` | `ops/omp_cli.ae` | `lib/Dialect/OpenMP/IR/OpenMPDialect.cpp` (`parseLoopTransformClis`: omp.tile, omp.fuse; `parseUniformClause`: omp.declare_simd), beside E1b's `ops/omp.ae` |
| `arbace.repr.mlir.ops.amdgpu` | `ops/amdgpu.ae` | `lib/Dialect/AMDGPU/IR/AMDGPUOps.cpp` (`parseMNKDimensionList`) |
| `arbace.repr.mlir.ops.ml-program` | `ops/ml_program.ae` | `lib/Dialect/MLProgram/IR/MLProgramOps.cpp` (`parseTypedInitialValue`, `parseTokenOrdering`) |
| `arbace.repr.mlir.ops.sparse-tensor` | `ops/sparse_tensor.ae` | `lib/Dialect/SparseTensor/IR/SparseTensorDialect.cpp` (`parseLevelRange`, IterateOp, CoIterateOp, `parseOptionalDefinedList`, `parseUsedCoordList`, `printInitializationList`) |
| `arbace.repr.mlir.ops.shape` | `ops/shape.ae` | `lib/Dialect/Shape/IR/Shape.cpp` (AssumingOp, ConstShapeOp, ReduceOp) |
| `arbace.repr.mlir.ops.async` | `ops/async.ae` | `lib/Dialect/Async/IR/Async.cpp` (ExecuteOp, FuncOp over E2b's function-like helpers, `parseAwaitResultType`) |
| `arbace.repr.mlir.ops.openacc` | `ops/openacc.ae` | `lib/Dialect/OpenACC/IR/OpenACC.cpp`'s seventeen custom directives (Var, AccVar, VarPtrType, RecipeSym, NumGangs, DeviceTypeOperandsWithSegment, WaitClause, DeviceTypeOperands, DeviceTypeOperandsWithKeywordOnly, OperandWithKeywordOnly, OperandsWithKeywordOnly, CombinedConstructsLoop, GangClause, LoopControl, BindName, RoutineGangClause, DeviceTypeArrayAttr; `acc::PointerLikeType` as the types `OpenACCDialect::initialize` attaches it to), `OpenACCCG.cpp`'s ComputeRegionOp |
| `arbace.repr.mlir.ops.spirv` | `ops/spirv.ae` | `lib/Dialect/SPIRV/IR/SPIRVOps.cpp` (ConstantOp with `getAsmResultNames`, AddressOfOp's `getAsmResultNames`, CompositeExtractOp with `getElementType`, FuncOp, GlobalVariableOp with `printVariableDecorations`, ModuleOp), `SPIRVParsingUtils.{h,cpp}` (`parseEnumKeywordAttr`, `parseEnumStrAttr`, `parseVariableDecorations`), `ArmGraphOps.cpp` (GraphARMOp, GraphEntryPointARMOp), `SPIRVTosaOps.cpp` (`parseSPIRV_I32_1DArmTensor`), `SPIRVTypes.cpp` (CompositeType's element and count, from the opaque type's text); the enums' cases (addressing and memory models, function control) from `SPIRVBase.td` |

### P's additions to `arbace.repr.mlir.asm` (D's file, announced on the board, additive)

- `get-num-results`, `get-result-name`: `CustomOpAsmParser::getNumResults` and `getResultName`, from the results as written,
  kept at index 5 of the custom op's frame (`[nm name-loc start depth empties results]`, index 4 D2's empties; D's
  request at the merge of c70058c23).
- `set-location!` and the trailing location's fallback to the state's location (`parse-custom-operation`): an op whose parser
  sets its own location (test.pretty_printed_region's `loc(...)` inside its text).
- `print-op` and `print-custom-or-generic-op`: an op read in its custom form whose printer no port registers (an op whose
  C++ parser alone exists, test.dialect_custom_printer's parse hook) prints generic canonically and as its name alone in mode
  `:full` (its text kept by the reader's items), where it threw before (IR/parser.mlir#0, IR/locations.mlir#0 at the read
  level).

### The checks

`bin/repr-mlir ops-test-p` (`make mlir-ops-test-p`; `test/mlir/ops_p.ae`, ns `mlir.ops-p`, on the tools' host): 39 sections
in the custom syntax of P's ports (the pinned tests' texts, each citing its file, or P's own), each judged by the read level's
judges (`arbace.repr.mlir/check-section`: mode `:full` byte for byte, the `.ae`, the generic print read again, the canonical
print read again), five of them also against the forms of the generic text `mlir-opt -mlir-print-op-generic` prints
(smt.int.constant `-42` as `214 : ui8`, spirv.Constant, shape.const_shape's index tensor, test.parse_b64's decoded string,
tosa.argmax's populated `nan_mode`); 9 diagnostics against MLIR's messages (the pinned `expected-error` lines: SMT
bitvector-errors.mlir:73, SparseTensor invalid.mlir:1048's parser message, SPIR-V composite-ops.mlir:199, structure-ops.mlir:467,
586, 736, Tosa verifier.mlir:853; TOSA's `invalid nan_mode value` and OpenACC's `expected compute construct name`, which no
pinned test checks); and 32 negative controls (`test/mlir/controls-ops-p.edn`), each of which must fail: `:forms` (two cases'
forms compared; 3), `:error` (a case's diagnostic against another's message; 4), `:mute-printer` (a case judged with its op's
printer replaced by one that prints nothing after the name: the canonical print must not read back; 10: wrapping_region,
smt.int.constant, tosa.while_loop, tosa.clamp, sparse_tensor.iterate, shape.reduce, async.execute, spirv.module,
spirv.ARM.Graph, acc.compute_region), `:mute-directive` (the same with one custom directive's printer; 10: acc.NumGangs,
acc.WaitClause, acc.GangClause, acc.LoopControl, acc.Var, acc.BindName, omp.UniformClause, sparse_tensor.LevelRange,
tosa.VariableOpTypeOrInitialValue, ml_program.TypedInitialValue), `:generic-edit` (the expected generic text with one value
changed must give other forms; 5). The run takes about 6 s (peak RSS 1.07 GB).

### The measure

`bin/repr-mlir print-check` (E2's; ML7's lit verdicts of the 184 files, the canonical printer as `mlir-opt`), on P's branch and
on the integration head it merged, both through the guard `.tmp/mlir2/run.sh` (GOMEMLIMIT 2500MiB, nice 15):

| tree | print-check: the 184 files | read level (`bin/repr-mlir roundtrip`): core tier, 9,343 sections |
|---|---|---|
| mlir2-1208 `c561349be` (the base) | 107 pass, 57 fail, 20 refused (32.4 s; 2026-12-08T12:14:29Z-12:15:07Z) | 8,812 pass, 13 custom-cpp, 17 custom-directive, 435 expects-errors, 0 unclassed; exit 0 (12:15:07Z-12:17:36Z) |
| mlir2-P-print `57c82105e` (it merged) | 134 pass, 30 fail, 20 refused; controls 13 of 13 hold (87.4 s, wall 1m44s, user 67 s, peak RSS 1.61 GB; 12:08:53Z-12:11:37Z with the guard's wait) | 8,836 pass, 0 custom-cpp, 2 custom-directive, 438 expects-errors, 1 unclassed (2m30s wall, user 234 s, peak RSS 2.04 GB; 12:11:41Z-12:14:12Z) |
| mlir2-1208 `6e7641191` (the base before) | 102 pass, 62 fail, 20 refused (11:59:12Z-11:59:58Z) | 8,811 pass, 1 unclassed (12:05:04Z-12:07:34Z) |
| mlir2-P-print `7d5066477` (it merged) | 127 pass, 37 fail, 20 refused; controls 11 of 11 hold (12:00:02Z-12:01:26Z) | 8,835 pass, 2 unclassed (12:02:10Z-12:04:55Z) |

The 27 files that pass on P's branch and not on its base (none the other way, the logs' lists of non-passes compared):
AMDGPU/ops, Affine/ops, Async/ops, MLProgram/ops, OpenACC/{ops, ops-cg, ops-cg-privatization}, OpenMP/{ops, cli-fuse,
cli-tile} (the last two with E1c's name hooks), SMT/integers, SPIRV/IR/{asm-op-interface, experimental-ml-ops,
tosa-ops-dynamic, tosa-ops}, Shape/ops, Tosa/{controlflow, ops, variables},
Transform/include/test-interpreter-external-concurrent-source, Transform/test-smt-extension, WasmSSA/custom_parser/{global,
import} (under `Dialect/`), IR/{custom-print-parse, print-op-custom-or-generic, test-region-branch-op-verifier, wrapping_op}.
At the read level 28 rows changed, all from `:custom` (the reader's refusal): 24 pass, 3 give the errors their sections
expect, as MLIR words them (IR/invalid-custom-print-parse.mlir#3 `expected attribute value`, IR/invalid.mlir#74-75 `expected
bare identifier or keyword`), and 1 is unclassed, IR/test-region-branch-op-verifier.mlir#1 (DECISION 633-P6 below); no row
that passed fails. Commands: `REPR_MLIR_SRC=$main/.tmp/mlir/src .tmp/mlir2/run.sh bin/repr-mlir print-check [--no-controls]`
and `.tmp/mlir2/run.sh bin/repr-mlir roundtrip`, in the branch's worktree and in a `git archive` of the base.

## Decisions

- DECISION 633-P1 (a): a location the C++ takes from the source position (`getEncodedSourceLoc`: `parseOptionalLoc` without a
  specifier, test.pretty_printed_region's built ops) is the unknown location. Options: (a) unknown-loc; (b) a `loc("file":l:c)`
  made from the reader's offset, which a reprint moves, so the canonical print would not read back to the same forms; (c) refuse
  the op. (a): the forms hold no source position, and the files' CHECK lines never test it.
- DECISION 633-P2 (a): smt.int.constant's value is held as the C++ builds it, `IntegerAttr::get(ctx, APSInt(value))`, an
  unsigned APSInt of `parseInteger`'s width: `-42` is `(int 214 ui8)`, as `-mlir-print-op-generic` prints `214 : ui8`. Options:
  (a) that; (b) a signed `(int -42)`, which the generic print would not match.
- DECISION 633-P3 (a): test.parse_b64's bytes are the string attribute's value read as UTF-8; bytes that are not UTF-8 are
  refused (`:custom-cpp`), never altered. Options: (a) that; (b) a Latin-1 reading, which keeps every byte but prints other
  text than MLIR's escapes; (c) a dense byte attribute, another attribute than the C++'s.
- DECISION 633-P4 (a): spirv.ARM.Graph's GraphType is held as the function type's form `(fn ins outs)`: it prints as a
  FunctionType does and reads back as one (there is no reader of a graph type). Options: (a) that; (b) an opaque builtin type,
  which the generic print would print otherwise.
- DECISION 633-P5 (a), a stand-in: the eight TOSA ops whose `nan_mode` is
  `DefaultValuedAttr<Tosa_NanPropagationModeAttr, "::mlir::tosa::NanPropagationMode::PROPAGATE">` get `nan_mode =
  #tosa.nan_mode<PROPAGATE>` from P's parser when the text leaves it out, the op `Operation::create`'s populateDefaultAttrs
  makes in C++. The engine's populator (format.ae's `class-default`) cannot build it: `mlir/ods.edn`'s `:enums` holds no record
  of the anonymous `Tosa_I32Enum<...>` of the attribute's EnumParameter, so asm's `state->op` refused 'the default value of
  nan_mode' (Tosa/constrained_shapes.mlir, which passed before P's printer printed argmax in its custom form, and Tosa/ops.mlir).
  Options: (a) the stand-in, to be removed when the table holds the enum; (b) leave the refusal until the table's generator
  records anonymous enums (one pass lost meanwhile); (c) parse the EnumParameter's `:def` text in the populator (D's file, a
  guess at the case strings the table does not hold). (a): the same forms as C++'s, no recorded pass lost; the table's fix is
  posted to D.
- DECISION 633-P6 (a), the coordinator's to confirm: IR/test-region-branch-op-verifier.mlir#1
  (`test.switch_with_no_break %arg case 0 { ^bb: } ...`, `custom<SwitchCases>`: each case region one empty block with no
  arguments and no terminator) is classed `:empty-entry-block` `:by-design` at the read level: MLIR's `printRegion` leaves
  out an entry block without arguments, so the print is `case 0 {\n}`, and that reads back as a region with no block,
  other forms than the text's (the file's CHECK lines pass: print-check). Options: (a) the class; (b) print the empty entry
  block's header, which MLIR does not; (c) leave it unclassed. E1d adds the class to `test/mlir/divergences-read.edn` on its branch with IR/region.mlir#7, the same case (the board,
  2026-12-08T11:59:00Z); P does not add it again.
- The isolated region's argument (test.isolated_region, `parseRegion` with `enableNameShadowing`) is named apart in the forms
  (a fresh `%argN`, its uses in the region renamed) so that the generic print names two values two ways and reads back; the
  canonical printer names it as the operand again (`:shadow-region-args`, E2b's), and P's printer gives the argument the
  operand's name in the names-kept print. test.wrapping_region's wrapped op's results, which the text does not name
  (`parseGenericOperation` parses no result list), are fresh `%N`, as the generic print names them.
- OpenACC's quirks kept as the C++ has them: `parseDeviceTypeOperandsWithKeywordOnly` drops the keyword-only device types of
  `([dt, ...], %a : T)` (it assigns them only without `(`), `parseGangClause`'s `needCommaBetweenValues` is not reset between
  the `{...}` groups, `parseDeviceTypeArrayAttr` reads `)` only after a `[...]`, and `printLoopControl` prints two spaces
  before `step`.
- Messages where the C++ fails silently (a `failure()` with no diagnostic): WasmSSA's `parseImportOp` (here `expected 'from'`,
  `expected 'as'`), shape.const_shape's non-integer element (`expected an array of integers`), TOSA's attribute entry that is not
  `keyword =` (`expected valid keyword`); and the WasmSSA builder's message (`mlir::emitError`'s, here the parser's). The
  pinned tests check none of them.

## What is left

No file of the 184 is refused for a C++ parser or a `custom<...>` directive any more (`:why :custom-cpp` and
`:custom-directive` gone from print-check's logs). The 50 non-passes, by what blocks them:

- The format engine (D's `format.ae`, 13 files, class format-refusal): a buildable type (gpu.wait's AsyncTokenType: GPU/ops,
  GPU/sparse-roundtrip; llvm.mlir.metadata_as_value: LLVMIR/roundtrip; pdl.types' RangeType: PDL/ops), a type transformer
  (pdl_interp.extract, smt.array.broadcast, smt.apply_func), `inferReturnTypes` (memref.distinct_objects, ptr.ptr_add,
  smt.bv.constant, wasmssa.local and local_get: WasmSSA/custom_parser/{local,if}), an ODS property array
  (test.with_properties: IR/properties).
- Ops the table does not hold (3, op-unknown): `transform.test_consume_operand`, `transform.test_transform_op`
  (`mlir/test/lib/Dialect/Transform/TestTransformDialectExtension.td`, not in `mlir/ods.edn`): the table's generator first,
  then their C++ syntax, if any, is the next reader work of this kind.
- The printer (E2's): IR/{locations, parser, pretty-region-args, pretty_printed_region_op}, SparseTensor/roundtrip (`#COO`
  printed without its alias definition), SparseTensor/roundtrip_encoding, XeGPU/ops, Quant/{parse-calibrated,
  parse-uniform, quantile-types} (FileCheck).
- Attributes and types (F's): Async/runtime (`!async.value`'s C++ parser), mlir-tblgen/attr-or-type-format-roundtrip
  (TestTypeWithFormat's printer).
- The bytecode (L's, 15), the options and other tools (7: mlir-opt's flags, mlir-rewrite, Pass/run-reproducer,
  Examples/transform-opt), printed-generic (1).

At the read level the two `:custom-directive` rows left are E1d's (`custom<DummyRegionRef>`, IR/region.mlir#7;
`custom<CustomOptionalOperand>`, IR/traits.mlir#69, on the board 2026-12-08T11:54:00Z), and the rest of `:custom` are the
format engine's and the transform test ops above.

Notes for the integration: `smt.int.constant`'s `getAsmResultNames` is ported twice, P's in `ops/smt.ae` (with its parser)
and E2b's in `ops/names.ae`; `register-op!` merges, so the one loaded last (P's, `dialects.ae`'s order) is used, and both
give the pinned CHECK lines' names (`%c184467440737095516152`): one of them can go. The `nan_mode` stand-in of DECISION
633-P5 goes when `mlir/ods.edn` records TOSA's anonymous enums.
