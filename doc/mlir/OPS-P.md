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

## P2 (the coordinator's message of 2026-12-08, after P's merge at 6d621e8ff)

P2 took ML7's print where P left it: the printer's rows (E2 and F finished, their files open to P, each edit announced on
the board), the dialect attributes and types those rows need, the test dialect's transform extension in the ODS table, the
bytecode in print-check, and two cleanups.

### The printer (`arbace.repr.mlir.asmprinter`, `print.ae`, `asm.ae`)

- A block's or region's argument's location prints without its alias (`printTrailingLocation(arg.getLoc(), /*allowAlias=*/false)`:
  `print.ae`'s `*arg-loc*` and `arg-loc-suffix`, asm's `print-region-argument`), and AliasInitializer visits it as one that
  cannot be deferred (IR/locations.mlir's CHECK-ALIAS lines).
- A sparse attribute prints as `printSparseElementsAttr`: a splat's indices `[1, rank]`, the indices with no hex, an empty one
  `sparse<>` (IR/parser.mlir:787).
- A generic op's inherent attributes go to its properties as `Operation::create`'s `setInherentAttr` puts them
  (`split-inherent`), an op written without result names prints `%__unnamedN` names as AsmState's fallback does
  (`name-results`; IR/pretty-region-args.mlir), and `getAsmBlockNames` names blocks (`:asm-block-names`;
  IR/pretty_printed_region_op.mlir).
- A dense array's float elements stay `(float S)` forms after `printFloatValue`'s normalization (they printed quoted), and an
  `i0`'s value prints (no sign bit to test).
- `print-forms`: a section's forms printed as `print-section` prints its text's; print-check's `mlir-opt` reads a `.mlirbc`
  input (BytecodeReader's magic `ML\xEFR`) with L's reader (`arbace.repr.mlir.bytecode/read-bc`, its diagnostics at `FILE:0:0`)
  and writes `-emit-bytecode` (with `-emit-bytecode-version=`, `-emit-bytecode-producer=`, `-elide-resource-data-from-bytecode`)
  with L's writer, so the class `:bytecode`'s rows are verdicts now. L's simulated `mlir-opt` (`bytecode.ae`'s `opt-print`,
  announced to L) prints through `print-forms` too, `-mlir-print-local-scope` passed, `asm/canonical-text` the fallback where
  the asmprinter throws (L's class `:run-print-aliases`: debuginfo.mlir's `#di_...` aliases hoisted).

### Dialect attributes and types (`arbace/repr/mlir/attrs/`, F's registry, each a namespace of its own)

| namespace | the C++ ported (llvmorg-23.1.5) | the forms |
|---|---|---|
| `attrs.sparse-tensor` | `SparseTensorDialect.cpp`'s `SparseTensorEncodingAttr::parse/print/verify`, `inferLvlToDim` (permutations, block sparsity), `SparseTensorDimSliceAttr`, the types' `custom<LevelRange>`; `Detail/DimLvlMapParser.cpp`, `Detail/LvlTypeParser.cpp` | `(dialect-attr "sparse_tensor" "encoding" {:lvlTypes [TEXT ...] :dimToLvl MAP :lvlToDim MAP :posWidth :crdWidth :explicitVal :implicitVal :dimSlices [...]})`, defaults absent; a level type as `LevelType::toMLIRString` writes it |
| `attrs.complex` | `ComplexDialect.cpp`'s `NumberAttr::parse/print` | `(dialect-attr "complex" "number" {:real (float S T) :imag (float S T)} (complex T))` |
| `attrs.quant` | `Quant/IR/TypeParser.cpp`'s `parseType/printType` (any, uniform per tensor, per axis, sub-channel, calibrated, quantile), the storage types' bounds | `(dialect-type "quant" KIND {...})`, the ns doc lists the keys; `verifyInvariants` not ported |
| `attrs.xegpu` | `XeGPUDialect.cpp`'s `TensorDescType`, `MemDescType`, `MemLayoutAttr` | `(dialect-type "xegpu" "tensor_desc" {:shape :elementType :encoding :layout})`, a default-only encoding dropped |
| `attrs.async` | `Async.cpp`'s `ValueType::parse/print` | `(dialect-type "async" "value" {:valueType T})` |
| `attrs.test` (F's, additive) | `TestTypes.cpp`'s `custom<CustomTypeA/B>`, `FooString`, `BarString`, `TestAttributes.cpp`'s `TrueFalse`, `TestParamTwo`'s printer, `TestTypeAPFloat`'s parser | `attrs.ae`'s `field-of` knows `APFloatParameter` (`{:f :apfloat}`, printed by printFloat) |

### The ODS table and the ops

- `mlir/ods.edn` holds `mlir/test/lib/Dialect/Transform/TestTransformDialectExtension.td` (41 `transform.test_*` ops, 2
  attributes, 2 types), through the generator's input list only (`bin/lib/repr-mlir/ods.bash`'s `ods_prepare`, the header;
  `arbace/mlir/ods.ae` unchanged): `ods gen`, then `ods check` byte for byte with a fourth table control
  (`transform-ext-produce-param-format`). The file read alone by llvm-tblgen `--dump-json` (23.1.7 on the host) and by Arbace's
  TableGen compares `equal` (`test/mlir/ods_oracle.py compare`), and with one `opName` edited `differs`;
  `test/mlir/ods-oracle-results.edn` has no row for it (the full oracle is by hand).
- `ops/test_syntax.ae`: `transform.test_transform_op` (`TestTransformDialectExtension.cpp`'s `TestTransformOp`, defined in C++
  alone: an optional StringAttr message) and `test.with_versioned_properties` (`prop-dict attr-dict` over the op's own
  `parseProperties`/`printProperties`, `TestDialect.cpp`'s `customParseProperties`: `1 | 2`).
- `ops/names.ae`'s `smt.int.constant` name hook is gone (`ops/smt.ae`'s, loaded after it, always answered).

### P2's controls

print-check's 20 (`test/mlir/controls-print.edn`; P2's seven: `:arg-loc-alias`, `:sparse-splat`, `:inherent-split`,
`:block-names`, `:unnamed-results`, `:bytecode-input` twice); the attrs check's 29 new cases and three swaps
(`test/mlir/controls-attrs.edn`: errors of each port's parser, normalizations, a printer reading its parameter); the bytecode
check's four (`test/mlir/controls-bytecode.edn`'s `:printer-broken`: no alias hoisted fails debuginfo.mlir's run, float array
elements quoted fail Builtin's attrs.mlir; with their checks); ops-test-p's cases, diagnostics and controls for the two ops
(`mute-test-transform-op-printer`, `mute-versioned-properties-printer`, `generic-versioned-properties-value2`); the ODS table's
`transform-ext-produce-param-format`.

### P2's first measure (before the merges of D4 and L4)

On mlir2-P-print with mlir2-1208 `5ef230404` merged (N5's head), through the guard `.tmp/mlir2/run.sh`, times from `date -u`:

| check | result | when (2026-12-08) |
|---|---|---|
| `bin/repr-mlir print-check` | 160 of 184 pass, 15 fail, 9 refused, 0 unclassified (134 and 4 unclassified at 6d621e8ff); controls 20 of 20 hold; `test/mlir/print-results.edn` re-recorded | 13:50:27Z-13:51:33Z; recorded 13:51:40Z-13:52:47Z |
| `bin/repr-mlir roundtrip` (core tier, 9,343 sections) | 8,832 pass (8,825 in d7173be60's record), 9 canonical-invalid, 10 custom-syntax, 2 empty-entry-block, 454 expects-errors, 36 format-engine, 0 unclassed; 8 rows fail to pass (the extension's ops: Linalg/match-ops-invalid#2, transform-op-match#0-2, #4, transform-op-tile#2, transform-tile-and-fuse#1, SCF/transform-ops#13); 1 row pass to expects-errors, IR/invalid-custom-print-parse.mlir#5, which now gives MLIR's `expected attribute of type 'builtin.float', but found attribute '5 : i64'` (TestTypeAPFloat's parser; the kind of D3's 12); `read-results.edn` is the coordinator's to re-record | 13:48:37Z-13:50:21Z |
| `bin/repr-mlir attrs` | the run equals the record (re-recorded by P2 at 13:17:56Z-13:18:16Z: complex, quant, sparse_tensor, test.ap_float rows), 26,560 symbols; controls hold | 13:52:52Z-13:53:08Z |
| `bin/repr-mlir ops-test-p` | 95 ok, 0 failing | 13:53:13Z-13:53:18Z |
| `bin/repr-mlir ods check` | the table the generator's, byte for byte; 4 table controls as they must | 13:40:36Z-13:42:19Z |
| `bin/repr-mlir bytecode check runs` | 60 of 84 (55 at the base): debuginfo.mlir:1, SMT/integers.mlir:1, Builtin/Bytecode/attrs.mlir:1, versioned_op_with_native_properties.mlir:15 and :27 pass; 15 controls and checks as they must; the full check (runs, samples, bytecode-tests, core-tier) has no row from pass to fail (13:30:27Z-13:33:47Z, before the merge); its record and its now empty classes (`:run-print-aliases`, `:prop-custom-print`, `:complex-dense-print`) are L4's | 13:53:18Z-13:53:32Z |
| `bin/repr-mlir eval` (mliri, after the sparse_tensor encoding became structured) | 588 of 619 runs, beside 286 of 286, floats 41 of 41, as N5's record | 13:43:20Z-13:44:25Z |

The print rows that changed against the committed record (it was E2's, before P): 53 to pass, among them P2's IR/{locations,
parser, pretty-region-args, pretty_printed_region_op, properties-bytecode-roundtrip}, SparseTensor/{roundtrip,
roundtrip_encoding}, Quant/{parse-calibrated, parse-uniform, quantile-types}, XeGPU/ops, mlir-tblgen/attr-or-type-format-roundtrip,
Transform/{test-dialect-injection, include/test-interpreter-external-symbol-def-invalid,
include/test-interpreter-library/definitions-self-contained}, Builtin/Bytecode/{attrs, types}, Bytecode/{empty_attr,
external_resources, general, operand_segment_sizes, resources, resources_elision, unregistered_dialect, versioning/versioned_attr,
versioning/versioned_op_with_native_properties}; Quant/Bytecode/types refused to fail (class `:bytecode`: quant's bytecode
encoding is not in L's writer); the reasons of eight others (Async/runtime now stops at async.runtime.store's format, PDL,
PDLInterp, SMT/basic, WasmSSA/{if, local}, and the two `cmp`/`llvm-strings` refusals, class `:byte-tools`).

### After the merges of D4 and L4

mlir2-P-print merged mlir2-1208 at `ec0f2933c` (D4: the format engine's last refusals, TOSA's anonymous enums in
`mlir/ods.edn`, 633-D7) and mlir2-L-bytecode at `4f0e09f18` (L4: the runs' SSANameState names, 633-L9; the composite native
properties; quant's encoding), both local. L4's `opt-print` and P2's met in `bytecode.ae`: resolved by whole marker lines, P2's
`asmprinter/print-forms` branch taken only under L4's `*ssa-names*` (L4's control `_control/run-smt-integers-names-read`,
the names as read, prints the canonical text alone and still fails), `run-controls` binding L4's `bd`, `bq`, `*ssa-names*` and
P2's `ap`. Then:

- DECISION 633-P5's stand-in is gone (D4's table: asm's `state->op` populates `nan_mode`).
- The two merges together lost rows that neither lost alone, both fixed by P2 (announced): D4's `arbace.repr.mlir.props` knows
  ArrayProp, IntArrayProp and OptionalProp, as families of its own shape, which L4's `bytecode_props.ae` took for its own
  ("its coding and its family differ": bytecode-samples #3-#6, IR/test-op-property-predicates), so `value-family` takes a
  composite family of props' for none and L4's own answer as before; and D4's engine now reads ptr.gather, whose mask
  operand's type came out as the result's (`vector<4xf32>`): format.ae's `tablegen-strings` skipped a TypesMatchWith's
  `[{...}]` transformer (ptr's four masked ops, the only ones of the table), so the resolver had none. The block is read and
  `ShapedType::clone(i1)` is known; L's bytecode check saw it (Ptr/ops.mlir, Target/LLVMIR/ptr.mlir: forms differ at the
  op's type), print-check could not (the custom form prints no operand type).
- `attrs.smt` (new): BitVectorAttr (`SMTAttributes.cpp:104-146`, the literal's own APInt width, sext or range-checked trunc, the
  type required, printed signed), the form `(dialect-attr "smt" "bv" {:value N} (dialect-type "smt" "bv" {:width W}))` that
  D4's `infer-bv-constant` reads; `ops/names.ae`'s smt.bv.constant `c<N>_bv<W>` (D's new unclassed row
  Dialect/SMT/bitvectors.mlir).
- GPU (Dialect/GPU/ops.mlir): `custom<AllReduceOperation>` in `ops/directives2.ae`; GPU_IndexOp's names read from the enum's
  form (every dimension was named x); KernelTableAttr::get's sort (`attrs/gpu.ae`); a qualified ArrayRef parameter printed by
  `operator<<(ArrayRef<T>)`, comma-separated (`attrs.ae`: it printed an ArrayAttr's brackets, `<[[...]]>`, which the re-read
  refused); MMAMatrixType's element type as a transformer (`format.ae`).
- test.with_nice_properties (`ops/test_syntax.ae`, `TestDialect.cpp:99-113`) and the test dialect's MyStructProperty and
  MyStructProperty2 as a string's family for prop-dict (`props.ae`, MyPropStruct's asAttribute and setFromAttr, the code
  checked text for text).
- `mlir-opt` tests BytecodeReader's magic itself: print-check loads no bytecode namespace for a text input.

Controls: attrs (BitVectorAttr's six cases and a swap of its value; the kernel table's order and its qualified list),
ops-test-p (gpu.all_reduce, test.with_nice_properties: cases, diagnostics, `generic-all-reduce-op`,
`mute-nice-properties-printer`, `generic-nice-properties-label`), format-test (ptr.gather's mask and MMA's element: generic
cases, transformer cases, `_control/transformer-wrong-ptr-mask`, `_control/transformer-wrong-mma-element`).

### P2's measure

On mlir2-P-print at the commit after `58a9ae242` (mlir2-1208 `ec0f2933c` and mlir2-L-bytecode `4f0e09f18` merged), through
the guard `.tmp/mlir2/run.sh`, times from `date -u` (2026-12-08):

| check | result | when |
|---|---|---|
| `bin/repr-mlir print-check` | 174 of 184 pass, 1 fail, 9 refused, 0 unclassified; controls 20 of 20 hold; `test/mlir/print-results.edn` re-recorded: against P2's first record 14 rows fail to pass (Async/runtime, GPU/ops, GPU/sparse-roundtrip, LLVMIR/roundtrip, MemRef/ops, PDL/ops, PDLInterp/ops, Ptr/ops, Quant/Bytecode/types, SMT/{array, basic, bitvectors}, WasmSSA/custom_parser/{if, local}) and IR/properties' reason (now custom<UsingPropertyInCustom>) | 14:20:31Z-14:21:46Z (recorded) |
| `bin/repr-mlir roundtrip` (core tier, 9,343 sections) | 8,865 pass, 9 canonical-invalid, 1 custom-directive, 10 custom-syntax, 2 empty-entry-block, 454 expects-errors, 2 format-engine, 0 unclassed; 41 recorded non-passes pass now; 1 row pass to expects-errors, IR/invalid-custom-print-parse.mlir#5 (as at P2's first measure: MLIR's own diagnostic); samples 10 of 10 | 14:21:54Z-14:24:10Z |
| `bin/repr-mlir attrs` | the run equals the record, 26,560 symbols; controls hold | 14:17:02Z-14:17:20Z |
| `bin/repr-mlir ops-test-p` | 105 ok, 0 failing | 14:18:11Z-14:18:16Z |
| `bin/repr-mlir format-test` | 186 ok | 14:16:54Z-14:16:59Z |
| `bin/repr-mlir ods check` (after the D4 merge; the table unchanged since) | the table the generator's, byte for byte; 4 table controls as they must | 13:54:38Z-13:56:21Z |
| `bin/repr-mlir bytecode check runs samples bytecode-tests core-tier` | runs 66 of 84 (L4's record 57), samples 27 of 28, bytecode-tests 74 of 74, core tier 6,608 of 6,609 (L4's 6,585 of 6,586); no row from pass to fail, 0 unclassed; 9 run rows fail to pass (versioned_op_with_native_properties.mlir:15 and :27, Builtin/Bytecode/attrs.mlir:1, LLVMIR/debuginfo.mlir:1, LLVMIR/roundtrip.mlir:1, Ptr/ops.mlir:1, SMT/{array, basic, bitvectors}.mlir:1) and 28 new rows pass (the files D4's engine reads now); the controls and checks as they must | 14:24:21Z-14:27:09Z |

## P3 (the coordinator's message of 2026-12-08, after P2's merge at af4e1f11f; on mlir2-1208 e3bde2a86)

### The canonical judge (`bin/repr-mlir oracle judge --canonical`)

G's oracle bundle (doc/mlir/ORACLE.md) records two runs of Homebrew's mlir-opt 23.1.7 a case: `--mlir-print-op-generic` (mode
`g`, judged by G's `oracle judge`) and the canonical print (mode `c`, `cNNNNN.c.{out,err,rc}`), which was recorded but not judged.
P3 judges it, in files of its own: the namespace `arbace.mlir.oracle-canonical` (`arbace/mlir/oracle_canonical.ae`) and
`bin/lib/repr-mlir/oracle-canonical.bash`, which `oracle.bash` sources (one line), dispatches to on `judge --canonical` (one
line) and calls from `oracle selftest` (two lines: the stub's mode `c`, then the judge). The bundle's owner is L6 (pack,
`run.sh`, ingest, the manifest; the board, 2026-12-08T14:56:34Z): the judge reads `manifest.tsv` by its header's column names
(`id`, `case`, `flags`, `expects-errors`) and the results as `cNNNNN.c.*`, so a bundle v2 that adds columns or modes leaves it
as it is.

- Our print: the case's text read by `arbace.repr.mlir.generic/parse-section` with every dialect registered
  (`arbace.repr.mlir.dialects`) and printed by `arbace.repr.mlir.asmprinter/print-forms` as mlir-opt prints with no pass and the
  case's parse flags (`no-implicit-module` the only one that changes the print): the implicit module, SSANameState's names,
  the aliases, the custom forms.
- The verdicts, per case: an op in a custom form no port reads, `:not-read` (no verdict); no result, or `timeout`, `:fail`;
  mlir-opt exits non-zero: both reject `:pass` (the reason names both first errors, `L:C: message`, and a census line counts
  how many agree at line and column), the section expects errors `:expected-error`, else `:fail` (`mlir-opt rejects, we print
  it`, or `... our printer fails`); mlir-opt prints: we reject `:fail` (`we reject what mlir-opt prints`), our printer throws
  `:fail` (`our printer fails on what mlir-opt prints`), else the two prints compared byte for byte, `:pass` or `:fail` with
  the first differing line (`line N: ours ... | theirs ...`, `(the final newlines alone)` when only they differ).
- Rows: `test/mlir/oracle-canonical-results.edn` (`--record`; the real record's only), the self-test's in
  `.tmp/mlir-oracle/selftest/oracle-canonical-results.edn`, labelled SELF-TEST in its header. A plain run compares with the
  record (a recorded `:pass` that fails now, a case not recorded) and fails on a `:fail` outside the classes.
- Classes, `test/mlir/divergences-oracle-canonical.edn`: those of the judge's rules (`:oracle-rejects`, `:oracle-timeout`,
  `:version-23.1.7` empty until the record, `:reader-rejects`, `:printer-fails`). A printed difference is in none: each one the
  first record shows is unclassed until fixed or classed by a DECISION.
- Controls, `test/mlir/controls-oracle-canonical.edn`, judged from the same record: 3 `:cross` (a case's print against another
  case's mlir-opt print), 5 `:token` (the print with one token changed against its own reference: the name of a value without
  uses, an alias's name, an integer, a keyword, a block label: each what a normalisation would hide), 4 `:same`.
- The self-test (`bin/repr-mlir oracle selftest`): G's chain (run.sh under busybox with the stub, ingest, synthetic results), the
  synthetic mode `c` being ML7's own canonical print (`arbace.mlir.oracle-canonical selftest`: a stub mlir-opt returning our
  print; a case we do not print exits 1), ingested with `--self-test`, then G's judge and the canonical judge with `--record`.
  `oracle.bash`'s timeout check read `results/c00007.g.rc`, which run.sh does not write (`mlir-oracle-results/`): fixed, it
  prints `timeout`.

DECISION 633-P7 (a): the canonical judge normalises nothing: our canonical print and mlir-opt's stdout are compared byte for
byte, both read as Latin-1 (a byte a character, as the reader reads). Each candidate, and why it is not one:
- SSA value and block names: ML7 prints SSANameState's names (getAsmResultNames, getAsmBlockArgumentNames, getAsmBlockNames,
  the numbering and the conflicts' `_N`), checked by print-check's CHECK lines; a renaming would hide a wrong name (the
  `:token` control on `%cast_0`, a value without uses, is exactly what an alpha-renaming hides).
- The implicit module: printed by ML7 as parseSourceFileForTool makes it (`module-of`), not unwrapped.
- The final newlines: performActions prints the op, printTopLevelOperation's newline, then `os << '\n'`; ML7 prints the same
  two (`print-forms`). The judge names a difference in them alone, it does not hide it.
- Aliases (`#map`, `!tuple`, the dialects' getAlias): AliasInitializer and AliasState are ported, names and order; the
  `:token` control on `#map` checks the judge sees an alias's name.
- Locations: mlir-opt prints none without `--mlir-print-debuginfo`, and neither does ML7; nothing to normalise.
- Float spellings, `dense<...>`, elided resources: ported (printFloatValue, the dense printers); differences are findings.
- The case file's path: mlir-opt's canonical stdout has none (the location is not printed). It appears only in mlir-opt's
  diagnostics on stderr, which the judge never compares: the path is taken off for the reason's `L:C: message` alone (the
  run's, not the print's).
Options: (a) byte for byte; (b) G's generic judge's normalisations (trailing newlines, unwrap, alpha-renaming), which would
hide the differences ML7 claims to have ported; (c) a per-class normalisation decided after the record. (a): the printer's
claims are byte claims (print-check's CHECK lines, ops-test-p's round trips), and a difference the record shows is classed, not
hidden.

### print-check's last rows

- `cmp` and `llvm-strings` (`arbace.mlir.lit.tools`'s `tool-cmp` and `tool-llvm-strings`, not in lit's default table so no
  other suite's refusals change; print_check's suite names them): `cmp -s` (the only form the corpora use) compares bytes,
  exit 0, 1, or 2 for a missing file; llvm-strings is `llvm/tools/llvm-strings/llvm-strings.cpp` at the pin (runs of at least
  `--bytes` isPrint-or-tab characters, `-f`, `-t o|d|x`, `-a` ignored; `--help`, `--version` refused).
  Dialect/Builtin/Bytecode/builtin_fixed.mlir passes (L's writer's bytes equal `builtin_fixed_0.mlirbc`), and
  Bytecode/bytecode_producer.mlir. L's bytecode check keeps its own two in its pipeline runner (`bytecode.ae`'s `run-stage`):
  L may take these instead.
- `-mlir-print-value-users` (IR/AsmPrinter.cpp: `OperationPrinter::printUsersComment` of an op and of a block argument,
  `printValueUsers`, `printUserIDs`; `SSANameState::numberValuesInOp`'s `operationIDs` for an op with no result, taken from
  the value counter; `printOperationID`): `asmprinter`'s `use-lists` builds each value's uses in MLIR's use-list order (a new
  use at the head; an op's operands become uses when the op is created, after its regions, so in post-order; a block's
  arguments are defined at its header and an op's results when it is created; a use before the definition is the placeholder's,
  whose uses `replaceAllUsesWith` moves head first, ending in their own order), and `users-comments` the texts, keyed by the
  renamed forms; asm.ae's `*op-comment*` (after the op's location, not for an op printed inline) and `*block-comments*` (at a
  block's start, at its ops' indent) print them. test.custom_result_name's `getAsmResultNames` registered
  (`TestOpDefs.cpp:654`). IR/print-value-users.mlir passes.
- IR/properties.mlir: D5's (`custom<...>` with property parameters, `ops/test_props.ae`; the coordinator, 2026-12-08), not P's.
- The other six, classed (`test/mlir/divergences-print.edn`), DECISION 633-P8 (a): Dialect/IRDL/test-cmath.mlir
  `:irdl-dynamic` (`--irdl-file` loads IRDL dialects as dynamic dialects with their constraints' verifiers: a loader and a
  verifier, not a print; reading cmath's ops as unregistered would print the same text and check nothing the option asks),
  IR/print-unsafe-null-operand.mlir `:unverified-ir` by design (the `<<NULL VALUE>>` is a dropped forward reference's
  placeholder captured in scf.if's OperationState: a pointer's state, which forms named by text cannot hold),
  Pass/run-reproducer.mlir `:pass-pipeline` (the reproducer's cse and canonicalize pipeline), mlir-opt/commandline.mlir
  `:tool-cli` (`--show-dialects` and `--help-hidden`, the tool's interface; the second needs every registered option's help),
  mlir-rewrite/simple.mlir and Examples/transform-opt/external-decl.mlir `:other-tools`. Options: (a) these classes; (b) accept
  the flags and print what a parse alone prints (stand-ins that check nothing the options ask); (c) keep them `:options`
  unargued. Controls (`test/mlir/controls-print.edn`, 24 hold): `:positive-cmp`, `:broken-producer-cmp` and
  `:broken-producer-llvm-strings` (`-emit-bytecode-producer` ignored: cmp exits 1, llvm-strings has no `MyCustomProducer`),
  `:broken-use-order` (the uses in the text's order: `// users: %r, %s, %p, %p_0, %q` prints otherwise).

### P3's measure

On mlir2-P-print after merging mlir2-1208 e3bde2a86 (698dd5a50), through the guard, times from `date -u` (2026-12-08):

| check | result | UTC |
|---|---|---|
| `oracle pack` (to stage the bundle here) | 7,523 cases, manifest SHA-256 `04b7ca89...` (G's ORACLE.md names `86a81731...`: the manifest moved with the reader's `expects-errors` since; L6's) | 14:56:23-14:56:48 |
| our canonical print over the bundle | 7,077 of 7,523 printed in 95.6 s (peak RSS 1.6 GB): 412 reader errors (all `expects-errors` sections), 10 custom forms not read, 24 printer exceptions (all `expects-errors`: invalid IR MLIR's verifier rejects) | 14:56:55-14:58:40 |
| `oracle selftest` (SELF-TEST) | G's judge 7,513 pass, 10 not-read, ok; canonical judge 7,489 pass (412 both reject, all at the same line:col), 24 expected-error, 10 not-read, ok; 12 canonical controls behave (3 cross and 5 token fail, 4 same pass); G's 14 too; 4 min 40 s, peak 1.7 GB | 14:59:50-15:04:30 |
| the judge's negative test | one token of Dialect/Tensor/ops.mlir#0's `c.out` changed (`tensor.kast`): `was :pass, now :fail`, `_check/same-tensor` fails, unclassed, exit 1 (restored after) | 15:04:54-15:06:09 |
| `oracle judge --canonical` with no record | exit 3 | 15:06 |
| print-check `--record` | 177 of 184 pass, 6 refused, 1 fail (IR/properties.mlir, D5's), 0 unclassified; controls 24 of 24; 3 rows pass now (bytecode_producer, builtin_fixed, print-value-users) | 15:15:58-15:17:39 |
| roundtrip | core tier 8,874 pass, 454 expects-errors, 10 custom-syntax, 2 format-engine, 2 empty-entry-block, 1 custom-directive; samples 10 of 10; exit 1 on the one known row, IR/invalid-custom-print-parse.mlir#5 pass -> expects-errors (P2's, the coordinator's re-record) | 15:17:52-15:21:46 |
| format-test | 186 ok | 15:21:57-15:22:06 |
| ops-test-p | 105 ok, 0 failing | 15:22:06-15:22:14 |
| attrs | equals the record (26,560 symbols), controls hold | 15:22:20-15:22:42 |

After merging mlir2-1208 546ba85e5 (D5, the records after M2 and N6; 546bb3fa5):

| check | result | UTC |
|---|---|---|
| roundtrip | exit 0: core tier 8,886 pass, 455 expects-errors, 2 empty-entry-block; core-conversion 782 of 785; samples 10 of 10 | 15:23:36-15:28:29 |
| print-check `--record` | **178 of 184 pass**, 6 refused, 0 fail, 0 unclassified; controls 24 of 24; IR/properties.mlir passes (D5's) | 15:28:34-15:30:27 |
| format-test | 218 ok | 15:30:31-15:30:45 |
| ops-test-p | 105 ok, 0 failing | 15:30:45-15:30:58 |
| attrs | equals the record (26,560 symbols), controls hold | 15:30:58-15:31:27 |
| `oracle selftest` (SELF-TEST) | the stub's timeout `timeout`; G's judge 7,523 pass; canonical judge 7,499 pass (413 both reject, all at the same line:col), 24 expected-error, 0 not-read (7,086 printed); the 26 controls of both judges behave; 8 min, peak 1.7 GB | 15:31:31-15:39:30 |

## P4 (the coordinator's message of 2026-12-08: the user's oracle record; on mlir2-1208 a734cb112)

The record: Homebrew's mlir-opt 23.1.7 (the pin is 23.1.5) on Darwin 25.6.0 arm64, bundle v2 (`f17ae327`), 7,523 cases,
2026-12-08T18:01:35Z-18:04:55Z, `.tmp/mlir-oracle-out/mlir-oracle-results.tar.xz` (SHA-256 `13995614...`, 9,351,640 B; read in
place, its location 633-G1's); `oracle pack` here gave v2 `f17ae327`, `oracle ingest` the pin mlir2-1208 a734cb112 commits.

### The first judging, and what it showed

At c80d119b1: the generic judge (G's) 3,433 pass, 2,456 fail, 1,634 expected-error, its `_check/same-cfg` failing; the canonical
judge (P3's) 5,739 pass, 152 fail, 1,632 expected-error. The generic judge compared G's read-level print
(`arbace.repr.mlir.print/section-text`, which keeps the source's spellings so that the read level round-trips) with mlir-opt's
`--mlir-print-op-generic`, modulo an alpha-renaming and the implicit module. Its 2,456 failures were mostly AsmPrinter's own
choices that G's print does not make: the aliases mlir-opt hoists (`#map = ...`), the entry block's label it leaves out
(printRegion's `shouldAlwaysPrintBlockHeader`), the blank line before `{-#`, the `// pred:` comments, APFloat's spellings
(`1.000000e+00` for `1.0`), one result group per op (`%0:4` for `%a, %b, %c, %d`). A prototype of the normalisations the
coordinator named (aliases expanded in both texts, blank lines dropped, an entry label without arguments dropped, each licensed
by AsmPrinter.cpp) passed 903 of the 2,456 and left 1,553, most of them floats (about 400), comments and groups, each needing a
normalisation that reaches past layout into values. ML7's generic print (the port of AsmPrinter.cpp's printGenericOp, P1-P3)
equalled mlir-opt's byte for byte on 1,858 of the 2,456 with none. DECISION 633-P9.

The second finding was the registry: 110 or so failures in both judges were test-dialect ops (IR/attribute.mlir, IR/traits.mlir,
test.constant, test.producing_br, test.custom_result_name, test.polyfor, ...) that ML7 printed as registered (properties
`<{...}>`, custom forms, getAsmResultNames' names) and Homebrew's mlir-opt, which has no mlir/test/lib, as unregistered
(`{...}`, generic, `%0:4`); 16 sections with custom-form transform test ops (`transform.test_consume_operand`, the census's
misses, L7's "stock-unknown-custom") were not read here and rejected there. DECISION 633-P10.

### The judges after P4

- `oracle judge` (generic, `arbace/mlir/oracle.ae`): ML7's generic print (`arbace.mlir.oracle-canonical/our-print` with
  `generic?`) against `g.out`, byte for byte, with the canonical judge's verdicts (`oracle-canonical/judge-case`). G's
  `rename`, `unwrap` and `normal` are gone (in git); its self-test stub is the canonical one's, which now writes both modes'
  outputs (ML7's own prints); `synthetic-rename` and `wrap-module` stay for the bytecode self-test (L's prep).
- Both judges read and print with the oracle's registry: `asm/*stock*` (asm.ae, D's file, announced; default false, nothing
  else changes): `op-def` and the new `op-entry` (the registry's `.get`) return nil for an op of the test dialect or of a
  `Test*.td` file; op-parser, op-printer, resolve-op-name, default-dialect-of and asmprinter's hooks go through them;
  `unknown-op!` rejects such an op's custom form (`custom op 'X' is unknown`; the test dialect's `Dialect `test' not found`).
- mlir-opt's diagnostics name the case by the Mac's absolute path: `first-error` (both judges, and L's bytecode judge through
  `arbace.mlir.oracle/first-error`) keeps `L:C: message`; both judges refuse to record a reason that names a case's path.
- No normalisation in either judge. The classes are by root cause, each argued from the pin's sources; none is a 23.1.7
  difference (`:version-23.1.7` stays empty: every difference the record shows is the pin's behaviour).

### The record's classes

`test/mlir/oracle-results.edn` (generic) and `test/mlir/oracle-canonical-results.edn`, classes `divergences-oracle.edn` and
`divergences-oracle-canonical.edn` (goi's format, `:ids` by root cause, the first difference of each case):

| class | kind | generic | canonical | whose |
|---|---|---|---|---|
| `:printer-generic-alias-order`: DummyAliasOperationPrinter::printGenericOp visits regions, then types, then attributes (AsmPrinter.cpp:747-768); ML7 in print order | deferred | 345 | - | P |
| `:printer-alias-uniquing`: two forms of one affine map, two aliases | deferred | 4 | - | P |
| `:printer-region-arg-attr-alias`: printRegionArgument visits no argument attribute (AsmPrinter.cpp:816-824); ML7 aliases a func.func argument's attribute | deferred | - | 36 | P |
| `:verifier-memoized-maps`: the YAML named ops' getIndexingMaps sets `linalg.memoized_indexing_maps` when the verifier calls it (mlir-linalg-ods-yaml-gen.cpp:623-637), called by verifyStructuredOpInterface (LinalgInterfaces.cpp:1323-1343); 55 ops | deferred | 187 | - | D, E1 or E2 |
| `:reader-unregistered-op`: VCIX ops (registerAllDialects has no VCIX; mlir-translate registers it), read without --allow-unregistered-dialect | deferred | 17 | 17 | D |
| `:reader-undeclared-value`: a use never defined (read-samples.mlir#9) | deferred | 1 | 1 | D |
| `:inherent-attr-kind`: setInherentAttr's dyn_cast drops `function_entry_count = 42 : i64` (LLVMOps.td:2042) | deferred | 1 | 1 | D, P |
| `:printer-attr-default-param`: `isOptimized = false`, an OptionalParameter at its default (AttrOrTypeFormatGen.cpp:55-70) | deferred | 6 | 6 | D's attribute engine |
| `:printer-llvm-nested-type`: dispatchPrint (LLVMTypeSyntax.cpp:25-32): `!llvm.ppc_fp128` a FloatType, a struct of `!ptr.ptr` compatible | deferred | 3 | - | the LLVM type port |
| `:printer-dense-literal`: hexadecimal and typed elements literals printed as written | deferred | 2 | 2 | P |
| `:printer-segment-sizes`: an AttrSizedOperandSegments op's operandSegmentSizes, zeros, when the generic text omits it | deferred | 4 | - | P |
| `:unverified-ir`: `<<NULL VALUE>>` and the generic fallback (verifyOpAndAdjustFlags, AsmPrinter.cpp:2094) | deferred | 1 | 1 | P |
| `:printer-switch-cases`: printSwitchOpCases' last printNewline (ControlFlowOps.cpp:681-702) | deferred | - | 1 | the cf port |
| `:printer-default-valued`: a DefaultValuedAttr at its default elided (OpFormatGen.cpp:2051-2058) | deferred | - | 5 | D's format engine |
| `:printer-increase-indent`: linalg.map/reduce's region after increaseIndent (LinalgOps.cpp:1697-1705) | deferred | - | 5 | P |
| `:default-dialect-foreach`: transform.foreach is no OpAsmOpInterface (TransformOps.td:624-630); asm.ae's table gives it `transform` | deferred | - | 2 | D |
| `:printer-forall-normalized`: scf.forall's `in` when the bounds are constants 0 and 1 (SCF.cpp:1102-1106, 1309-1317) | deferred | - | 2 | the scf port |
| fails in all | | **571** | **79** | |

The overlap: 55 cases fail in both judges. 28 of them fail for the same root cause in both (`:reader-unregistered-op` 17,
`:printer-attr-default-param` 6, `:printer-dense-literal` 2, `:inherent-attr-kind`, `:reader-undeclared-value`,
`:unverified-ir`). In the other 27 the first difference differs: 26 are `:printer-region-arg-attr-alias` in canonical mode and
`:printer-generic-alias-order` in generic mode (two alias bugs of the same pass), and 1 is a Linalg region's indentation
(canonical) where the generic print's first difference is the memoized maps. 516 fail in generic mode only (the alias order 345,
the memoized maps 186, ...): a custom print elides what the generic one shows. 24 fail in canonical mode only, all custom
printers' (`:printer-default-valued` 5, `:printer-increase-indent` 4, `:printer-region-arg-attr-alias` 10, foreach 2, forall 2,
switch 1).

### P4's measure

On mlir2-P-print at mlir2-1208 a734cb112 (fast-forward), through the guard, times from `date -u` (2026-12-08):

| check | result | UTC |
|---|---|---|
| `oracle pack`, `oracle ingest` | v2 `f17ae327`; the pin equal to a734cb112's `test/mlir/oracle-pin.edn` (not committed here) | 18:24:15 (the manifest), 18:24:42 (the results unpacked): the files' times |
| `oracle judge --record`, then plain | 5,325 pass, 571 fail, 1,627 expected-error, 0 unclassed; 20 controls and checks hold; ok (four runs 5 min 23 s, peak 1.74 GB) | 18:54:31-18:59:54 |
| `oracle judge --canonical --record`, then plain | 5,817 pass (494 both reject, 484 at the same line and column), 79 fail, 1,627 expected-error, 0 unclassed; 15 hold; ok | (same run) |
| `oracle judge` (plain, final classes) | ok (58 s, peak 1.48 GB) | 19:00:43-19:01:41 |
| `oracle judge --canonical` (plain) | ok (65 s, peak 1.74 GB) | 19:01:41-19:02:46 |
| format-test | 218 ok | 19:02:46-19:02:52 |
| ops-test-p | 105 ok, 0 failing | 19:02:52-19:02:59 |
| attrs | equals the record (26,560 symbols), controls hold | 19:02:59-19:03:25 |
| print-check | 178 of 184 pass, 6 refused, controls 24 of 24, OK (unchanged: `*stock*` is false outside the oracle) | 19:03:25-19:04:45 |
| roundtrip | exit 0: core tier 8,814 pass, 527 expects-errors, 2 empty-entry-block; core-conversion 782 of 785; samples 10 of 10 (peak 2.49 GB) | 19:04:45-19:07:39 |
| `oracle selftest` (SELF-TEST) | the stub writes ML7's prints in both modes (7,005 cases printed, 113.9 s); generic judge 7,523 pass; canonical judge 7,499 pass (494 both reject, all at the same line:col), 24 expected-error; both judges' controls behave; the bytecode part (L6's) ok, its controls behave (peak 2.42 GiB) | 19:07:39-19:12:27 |
| `oracle judge --record`, both, again (the records' headers name 633-P10), then plain | the same rows; ok | 19:12:40-19:16:48 |

## P5 (the coordinator's message of 2026-12-08, after P4's merge; on mlir2-1208 bd207af75, then 9b3c69451 merged)

The oracle's printer gaps by count, the engines' and ports' too, and VCIX's registration; then the coordinator's two findings from
P4's merge (the plain judges did not hold their record; the test dialect's resources under the stock registry). Each fix sits
behind a rule of a `*broken*` knob (`ap/*broken*` in asmprinter, the new `asm/*broken*` for the printers below it, the judge's own
`oracle-canonical/*broken*`), and a control of `:kind :broken` breaks it on a case that passes, which must then fail.

### The fixes

| class (P4) | the fix | the pin (llvmorg-23.1.5) | rule | cases (generic + canonical) |
|---|---|---|---|---|
| `:printer-generic-alias-order` | asmprinter's `dummy-generic!`: DummyAliasOperationPrinter's walk of a generic print, the op's location, its regions (block arguments' types and locations, then the ops), then the operand and result types, then `getAttrs()` (properties' inherent attributes and the discardable ones, sorted by name); the alias numbering is the stable sort of AliasInitializer, so the visiting order decides `#map` against `#map1` | AsmPrinter.cpp:747-768, 773-797 | `:generic-alias-order` | 345 + 0 |
| `:printer-region-arg-attr-alias` | `asm/*alias-unvisited*` around printRegionArgument's attribute dictionary: the attributes print, their aliases are not collected (an external function's argument attributes, printed by printOptionalAttrDict, still are) | AsmPrinter.cpp:816-824; CallInterfaces.cpp:100-145 | `:arg-attrs-visited` | 0 + 36 |
| `:printer-alias-uniquing` | the alias keys uniqued as MLIR's storage pointers are: an integer of the forms is a Long wherever it is held (`(affine-map 0 0 [0])` held an Integer in one place and a Long in another, two keys for one map) | AsmPrinter.cpp's AliasInitializer (keys by pointer) | `:alias-uniquing` | 4 + 0 |
| `:printer-segment-sizes` | norm-op's `default-segment-sizes`: an AttrSizedOperandSegments/ResultSegments op without the property holds zeros (`array<i32: 0, ...>`, as many as the ODS groups), printed by the generic form | OpDefinitionsGen.cpp:527-545, 1535-1560 | `:segment-sizes` | 4 + 0 |
| `:printer-dense-literal` | an `(int X)` element (a hexadecimal literal) is its integer; `(dense-typed T ELEMS)` of an integer or float element type is a dense literal, printed literal first | AsmPrinter.cpp:2518-2530; TensorLiteralParser | `:int-elements`, `:dense-typed` | 2 + 2 |
| `:printer-increase-indent` | `asm/increase-indent`, `decrease-indent` (currentIndent: the newlines and regions after it one level deeper, the op's own item where it began; printRegion's `}` at the item's depth), used by linalg.map/reduce's long form and transform.foreach_match's symbols instead of written spaces | AsmPrinter.cpp:431, 434; LinalgOps.cpp:1695-1706, 1904-1915; TransformOps.cpp:1391-1404 | `:increase-indent` | 0 + 5 |
| `:printer-attr-default-param` | attrs.ae's `default-form`: an OptionalParameter's value-initialized scalar default, `bool()` false and `unsigned()`, `uint64_t()`, ... 0, so genPrintGuard leaves out `isOptimized = false`, `line = 0` (the parser drops them alike) | AttrTypeBase.td:370-372; AttrOrTypeFormatGen.cpp:59-70 | `:scalar-defaults` | 6 + 6 |
| `:printer-llvm-nested-type` | attrs/llvm.ae: isCompatiblePtrType (a `!ptr.ptr` whose memory space is `#llvm.address_space` or `#nvvm.memory_space` is LLVM-compatible, so its struct prints without the prefix); `ppc_fp128` is a FloatType, which dispatchPrint prints whole (`!llvm.ppc_fp128`) | LLVMTypes.cpp:750-756; LLVMTypeSyntax.cpp:25-32; LLVMTypes.td:370-371; PtrDialect.td:82-98 | `:llvm-nested-types` | 3 + 0 |
| `:printer-default-valued` | format.ae's integer default `{}` is 0 (DefaultValuedAttr<I64Attr, "{}">: split_reduction's `insert_split_dimension = 0` elided); linalg.pack/unpack leave out an empty `outer_dims_perm` in mlir-opt's print (`pr/*mlir-opt*`; the read level keeps DECISION E2-6) | OpFormatGen.cpp:2040-2060; LinalgOps.cpp:5531 | `:brace-zero`, `:empty-outer-dims` | 0 + 5 |
| `:printer-forall-normalized` | scf.ae's isNormalized: getConstantIntValue of a dynamic bound, the ConstantLike op that defines it, through verify-util's context over the forms printed (print-top binds `asm/*verify-forms*`); before P5 a divergence by design in scf.ae's docstring | SCF.cpp:1102-1106, 1309-1317 | `:forall-constants` | 0 + 2 |
| `:printer-switch-cases` | directives.ae: cf.switch's cases end with printNewline | ControlFlowOps.cpp:701 | `:switch-newline` | 0 + 1 |
| `:unverified-ir` | asmprinter's `null-operands` under `-mlir-very-unsafe-disable-verifier-on-parsing` (opts-of's `:verifier-off?`): an operand that names no value of the regions around its op but one its op's own regions define is a forward reference the definition replaces before the op exists (the op's operands are the parser's state, the op made after its regions), so the op holds a null value, printed `<<NULL VALUE>>`, its type `<<NULL TYPE>>`; a null operand fails the verifier, so the whole print is generic. The verifier's other failures are not run (the flag is in one case of the bundle) | Parser.cpp:1052-1056; Verifier.cpp:290-292; AsmPrinter.cpp:2094-2120 | `:null-operands` | 1 + 1 |
| `:reader-unregistered-op` | the registry below | RegisterAllDialects.cpp:113-160; Parser.cpp:1541-1553 | `:allow-unregistered` | 17 + 17 |

### VCIX and the registry

mlir-opt registers no VCIX: registerAllDialects (RegisterAllDialects.cpp:113-160, called by mlir-opt.cpp:331) lists 46 dialects,
and vcix is registered only by mlir-translate (include/mlir/Target/LLVMIR/Dialect/All.h:31, 52). It is the oracle tool's registry,
as the test library was under 633-P10, so it goes under `asm/*stock*`: asm.ae's `stock-dialects` (those 46 and builtin) and
`dialect-registered?`; under `*stock*` op-def and op-entry give nil for an op of a dialect not among them, `unknown-op!` refuses its
custom form, and `registered-dialect?` (dialect resource sections, opaque symbols) answers by it. The reader refuses a generic op of
an unregistered dialect unless the case has `-allow-unregistered-dialect` (generic.ae's `*allow-unregistered*`, bound by
`our-print` from the case's flags; `registered-op-hook`, set by asm.ae), with the parser's message at the token after the name.
The 17 VCIX sections then pass in both judges as both rejecting, at mlir-opt's 8:19. Controls: `_control/broken-stock-registry-vcix`
(the case read as with `-allow-unregistered-dialect`, `:allow-unregistered`: printed where mlir-opt rejects, must fail; both judges)
and `_control/full-registry-vcix` (generic: printed with the pin's registry, must fail). `b/*allow-unregistered-dialect*` (builtin's,
OpaqueAttr/OpaqueType's check, bound by the diag check) stays apart: unifying it with the new flag would change the diag check's
reading of generic ops, E1's record.

The coordinator's second finding: IR/invalid-file-metadata.mlir#8, #9 and #10 passed as both rejecting at different places
(mlir-opt at 6:5 `dialect 'test' is unknown`, ours at 7:21 `expected hex string blob for key 'invalid_blob'`): under `*stock*`
`registered-dialect?` still knew the test dialect for `{-# dialect_resources #-}` (Parser.cpp:2844-2850 asks getOrLoadDialect). A
registry gap within 633-P10's scope: `registered-dialect?` now follows `*stock*`, and the three reject at 6:5 with mlir-opt's message.

The one row that moved from `:expected-error` (1,621 at 9b3c69451's record, 1,620 now) is IR/invalid-unregistered.mlir#0
(`"unregistered_dialect.op"() : () -> ()`, which expects `operation being parsed with an unregistered dialect`): now `:pass` in both
judges, both rejecting at 4:26 with that message.

### The record held byte for byte

The coordinator's first finding: after E1g six sections went from `:expected-error` to `:pass` and the plain judges still said "ok"
against the stale records, because a plain run compared only the recorded `:pass` rows. Now both write their rows as `--record`
writes them (`oracle-canonical/record-text`) and compare that text with the record byte for byte, header and all (`check-record!`,
the first line that differs named), as verify-ods and preds do; the recorded-`:pass` check and the classes' stay. Controls of
`:kind :record` (both files): the run's own text with one row changed, its result swapped (IR/core-ops.mlir#0) or a character added
to its reason (IR/print-unsafe-null-operand.mlir#0), must compare different, and does.

### print-check's `:unverified-ir`

Re-classed `:deferred` first (test/mlir/divergences-print.edn; the coordinator's call on DECISION 633-P8): a gap is work owed,
never by design. Then closed: asmprinter's simulated mlir-opt maps `--mlir-very-unsafe-disable-verifier-on-parsing` to
`:verifier-off?`, and `print-section` (print-check's) and `print-forms` (the oracle's) both apply `unverified` (null-operands, the
generic fallback). IR/print-unsafe-null-operand.mlir's CHECK lines (`"scf.if"(<<NULL VALUE>>)`, `<<NULL TYPE>>`) pass, its print
equal to the oracle's `c.out` byte for byte; the class is removed (a note in the file's header), print-results.edn re-recorded
(one row, `:refused` to `:pass`), and `:broken-null-operands` (controls-print.edn) must fail and does.

### P5's measure

On mlir2-P-print, through the guard, times from `date -u`:

| check | result | UTC |
|---|---|---|
| the classes' cases (`.tmp/p/p5`'s per-class judging, before the full runs) | each class's ids pass: alias order 345 + uniquing 4 (generic), argument attributes 36, increaseIndent 5, segment sizes 4, dense 2 + 2, default parameters 6 + 6, DefaultValued 5, forall 2, switch 1, LLVM types 3, unverified IR 1 + 1, VCIX 17 + 17 | 2026-12-08 |
| both judges, plain, after the fixes (on bd207af75) | generic 5,714 pass, 189 fail, 1,620 expected-error; canonical 5,899 pass, 4 fail, 1,620 expected-error; every `:broken` control fails as it must | 19:44:15-19:46:18 (2026-12-08) |
| after mlir2-1208 9b3c69451 merged: `oracle judge --record`, `--canonical --record`, then both plain | the same counts; 0 unclassed; canonical's 518 both reject, 508 at the same line and column (505 before: invalid-file-metadata #8-#10); the plain runs equal their records byte for byte; 33 generic and 29 canonical controls and checks behave | 19:47:27-19:51:28 (2026-12-08) |
| format-test | 218 ok | 07:26:41-07:26:48 (2026-12-09) |
| ops-test-p | 105 ok, 0 failing | 07:26:48-07:26:54 |
| attrs | the run differed from the record, by P5's scalar defaults alone: `llvm # di_compile_unit` canonical 17 to 11, normalized 30 to 36 (a text that writes `isOptimized = false` is now normalized, as MLIR prints it without); `llvm # di_global_variable_expression` canonical 14 to 13, normalized 5 to 6; re-recorded (26,560 symbols), two controls added (`isOptimized = false` normalized, `= true` canonical), then plain: equal, the controls hold | 07:26:54-07:27:18; 07:39:44-07:40:34 |
| print-check | first 178 of 184 pass, 6 refused (`:unverified-ir` refused for its option); after the option was mapped and print-section took `unverified`: 179 pass, 5 refused, one row moved (IR/print-unsafe-null-operand.mlir `:refused` to `:pass`), re-recorded, 25 of 25 controls hold (with `:broken-null-operands`), then plain: OK | 07:27:18-07:28:26; 07:40:34-07:43:02 |
| roundtrip | exit 0, no row moves against read-results.edn: core tier 8,808 pass, 533 expects-errors, 2 empty-entry-block; core-conversion 782 of 785 (1 printer-elides, 2 tier-2-op); samples 10 of 10 | 07:28:26-07:31:21 |
| `oracle selftest` (SELF-TEST) | the stub's 6,981 cases printed (114.5 s); generic judge 7,523 pass; canonical judge 7,499 pass (518 both reject, all at the same line and column), 24 expected-error; the bytecode part ok; 74 controls and checks behave, no FAIL | 07:31:21-07:36:21 |
| both judges, plain, at the end | generic 5,714 / 189 / 1,620, canonical 5,899 / 4 / 1,620; equal to their records byte for byte; every control behaves | 07:43:02-07:45:00 |

format-test, ops-test-p, roundtrip and the self-test ran before `print-section` took `unverified` and the simulated mlir-opt
mapped the verifier's option (07:39); both are inert without `--mlir-very-unsafe-disable-verifier-on-parsing`, which only
print-check's one file passes, and print-check and both judges ran again after them.

## P6 (the coordinator's message of 2026-12-09, after P5's acceptance; on mlir2-P-print f4e8d4d25)

Three items: L9's `:textual-print` rows, the printer's gaps the bytecode judge found; print-check's five refused files; the two
flags of unregistered dialects, left apart until E1i lands.

### L9's `:textual-print`: the standalone print

The bytecode writer writes an attribute or type of a dialect with no encoding of its own as its print (BytecodeWriter.cpp:890:
`Attribute::print`, `Type::print`, each with an AsmState of its own: no alias, DistinctState from 0). L's writer printed the
forms (`arbace.repr.mlir.print`'s `attr-str`, `type-str`), which keep the text's spellings where MLIR's attribute does not; L9
classed the 30 rows (ten cases, three versions each) `:textual-print`, deferred to the printer.

`asmprinter/standalone-text KIND X` is that print: the attribute or type as MLIR holds it (`norm-attr`, `norm-type`: an integer
parameter written without a type an i64 IntegerAttr, an APFloat printed as APFloat prints it, a dense literal of one value its
splat) printed by mlir-opt's printer (the canonical print's hook with no alias table, its DistinctState fresh). It prints
`#llvm.loop_interleave<count = 1 : i64>`, `#gpu.select_object<1 : i64>`, DLTI's `index = 64 : i64`,
`#complex.number<:f64 1.000000e+00, 0.000000e+00>`, and the nested LLVM types P5 fixed (`!llvm.func<!llvm.ppc_fp128 ()>`,
`struct<(!ptr.ptr<...>)>` unprefixed), each as the oracle's record has it. Its knobs (`ap/*broken*`): `:standalone-raw` (the
forms printed as read), `:dense-splat` (a dense literal of one value kept whole, `norm-dense` and `dense-text`: L9's `:no-splats`
control), `:distinct-ids` (the forms' distinct ids: L9's `:text-distinct-ids` control).

ops-test-p holds seven standalone cases, each against mlir-opt's print in the oracle's record (the case named), and a control
each (`:standalone-broken`, controls-ops-p.edn: the case printed with the rule broken must differ): `:standalone-raw` for the five
attributes, `:llvm-nested-types` for the two LLVM function types.

The writer is L's (`bytecode_write.ae`'s `textual-entry`, on mlir2-L-bytecode, not on the base): its `:asm` becomes
`(ap/standalone-text kind form)` under L's two knobs mapped (`:text-distinct-ids` to `:distinct-ids`, `:no-splats` to
`:dense-splat`), the `:dids` still from the forms' print. Tried on scratch merges, not for merge (the patch for L in P's
worktree, `.tmp/p/p6/l-writer.patch`): on L's 55f5fb304, L's full judge, plain: 29 of the 30 rows pass; the 30th,
bc-v0/Target/LLVMIR/ptr.mlir#0, fails for another cause (`ptr.ptr_add`'s attributes lost at version 0, L's `:props-below-v5`);
no row that passed in L's record moves; 18 rows move `:rejected` to `:not-read` (Dialect/LLVMIR/tbaa-invalid.mlir#2 and
IR/invalid-file-metadata.mlir#6-#10, three versions each): the base's, P5's stock registry and E1g, not the print. Then on L's
477aa4012 (L9 committed, 60981d63b merged) with P6's head, the ten cases: the same 29 pass, the 30th's write now equal (its read
alone fails, at version 0), and all 43 of L's controls and checks behave (`:no-splats` through `:dense-splat`).

### print-check's refused files

mlir-rewrite/simple.mlir passes: `arbace.repr.mlir.rewrite` ports mlir-rewrite (mlir/tools/mlir-rewrite/mlir-rewrite.cpp:
RewritePad, getOpRange, simpleRename, markRanges, its options), print-check's suite runs it (`:tools`, a ToolSubst). Its parts:
AsmParserState's operation definitions from the reader's positions (the op's name at `:mlir/at`; its last token's end, new, at
`:mlir/end`: generic.ae's and asm.ae's op metadata, Parser.cpp:1338-1340's `getLastToken().getEndLoc()`; its result groups'
names at theirs), in the order the parser finalizes them (an op after its regions' ops); llvm::RewriteBuffer's offsets
(RewriteBuffer.cpp:84-107, RewriteBuffer.h:100-115, DeltaTree.cpp's getDeltaAt, read from the pinned tarball: they are not in the
extraction); Regex::sub over the FileCheck crop's port of llvm::Regex (Regex.cpp:137-226). Its control, `:broken-rewrite-op-range`
(controls-print.edn): an op's range from its name, its result groups not taken (getOpRange, :38-47), so RANGE's
`<%{{.*}} = ["test.concat"]` fails.

The other four stay refused, each classed by its root cause with the pin's lines (test/mlir/divergences-print.edn):
`:irdl-dynamic` (Dialect/IRDL/test-cmath.mlir: MlirOptMain.cpp:109-112 and 390-419, IRDLLoading.cpp:691 and after,
IRDLVerifiers.cpp: the dynamic dialects with their verifiers, a port of about a thousand lines, deferred), `:pass-pipeline`
(Pass/run-reproducer.mlir: MlirOptMain.cpp:141-143, 517-522, 590, 84-86 and 367, PassCrashRecovery.cpp:492 and 518, then CSE.cpp
and Canonicalizer.cpp: the pass manager and two passes), `:tool-cli` (mlir-opt/commandline.mlir: MlirOptMain.cpp:145-148,
736-741, 752-753, 707, and llvm::cl's whole hidden help) and `:other-tools`, now mlir-transform-opt alone
(Examples/transform-opt/external-decl.mlir: mlir-transform-opt.cpp:72-74, 298-308, 314-318, 325, 330, TransformOps.cpp:2012-2020
and 3048: the transform interpreter and its library linking). The last three are n/a by the user's D633-13 (a).

### The two flags

Left apart (the coordinator's call): E1i has not landed; the unification is proposed to the coordinator, with the diag rows it
would move, once it has.

### P6's measure

On mlir2-P-print, through the guard, times from `date -u` (2026-12-09):

| check | result | UTC |
|---|---|---|
| ops-test-p, the standalone cases first (on f4e8d4d25) | 7 cases equal to the oracle's prints, 7 controls differ as they must, 0 failing | before 07:52:41 (71db526dc's commit) |
| L's full bytecode judge on a scratch merge of L's 55f5fb304 | above: bc-default 5,380 pass / 4 fail (5,370 / 14 recorded), bc-v5 5,380 / 4, bc-v0 5,306 / 78 (5,297 / 87); no passing row lost | 07:55:39-08:01:30 |
| print-check `--record` (before the merge) | 180 of 184 pass, 4 refused; one row moved (mlir-rewrite/simple.mlir `:refused` to `:pass`); 26 of 26 controls hold | 08:04:58-08:06:04 |
| after mlir2-1208 60981d63b merged (8decb0135): print-check, plain | 180 pass, 4 refused (`:irdl-dynamic`, `:other-tools`, `:pass-pipeline`, `:tool-cli`), equal to its record; 26 of 26 controls hold | 08:06:57-08:08:04 |
| ops-test-p | 119 ok, 0 failing | 08:08:04-08:08:10 |
| format-test | 218 ok | 08:08:10-08:08:15 |
| attrs | the run equals the record (26,560 symbols); the controls hold | 08:08:15-08:08:39 |
| roundtrip | exit 0, no row moves: core tier 8,808 pass, 533 expects-errors, 2 empty-entry-block; core-conversion 782 of 785; samples 10 of 10 | 08:08:39-08:11:10 |
| oracle judge, plain | 5,714 pass, 189 fail, 1,620 expected-error, equal to its record byte for byte; ok | 08:11:10-08:12:07 |
| oracle judge `--canonical`, plain | 5,899 pass, 4 fail, 1,620 expected-error, equal to its record; ok | 08:12:07-08:13:16 |
| `oracle selftest` (SELF-TEST) | generic 7,523 pass; canonical 7,499 pass, 24 expected-error (518 both reject, all at the same line and column); the bytecode part ok; no FAIL | 08:13:16-08:17:46 |
| L's judge, `--only` the ten cases, on L's 477aa4012 with P6's head and the patch | 29 rows pass, the 30th fails at its read alone; 43 controls and checks behave | 08:18:00-08:19:04 |

## P7 (the coordinator's message of 2026-12-09, after P6's acceptance; on mlir2-P-print d058c7d5f)

Three items: the one unregistered-dialect flag, proposed with the diag rows it would move; the print cell's 19 deferred rows,
listed by class and owner, P's taken; the review of L's add-locs move when L posts it.

### The one flag

MLIR has one flag, `MLIRContext::allowsUnregisteredDialects`, read by parseGenericOperation (AsmParser/Parser.cpp:1541-1553: an
op neither registered nor of a registered dialect, refused at the token after its name), OpaqueAttr::verify
(BuiltinAttributes.cpp:440), OpaqueType::verify (BuiltinTypes.cpp:321) and the bytecode reader (BytecodeReader.cpp:2048). The
reader had two: P5's `g/*allow-unregistered*` (the generic op) and builtin's `b/*allow-unregistered-dialect*` (the opaque checks).
Since P7 builtin's is the one: generic's is gone, its check reads builtin's; the oracle's judges bind it from the case's flags
(`arbace/mlir/oracle_canonical.ae`), mlir-rewrite binds it true, the diag check as before, and print-check's mlir-opt from
`-allow-unregistered-dialect`. L's bytecode reader keeps its `:allow-unregistered` option and M's verifier its opts' flag: each
is given the flag by its caller, as MLIR's reader takes the context's.

It moves no diag row: the diag check (`--verify expects valid`, plain, held to its record) at d058c7d5f and with the one flag gave
both expects 1,947 pass / 119 fail / 3 refused / 654 left and valid 4,707 / 0, the same classes, the controls failing as they
must; `rows.edn` the same but one row's detail (IR/invalid-unregistered.mlir#0's stage `:resolve` to `:read`: the refusal now
the read's, as mlir-opt's is), not a field of the record. So it was built (2c60357d6). In both oracle text judges two rows
improve, IR/invalid-unregistered.mlir#1 and #2, `:expected-error` to `:pass` ("both reject" at mlir-opt's 4:31: the judge's
print now refuses an opaque attribute or type without the case's flag, as OpaqueAttr::verify and OpaqueType::verify do); both
records re-recorded with that justification (96a56f7df). asm-test: D3's error cases gain parseGenericOperation's refusal without
the flag, at 1:26, with its control (the same text read with the flag: no error).

### The print cell's 19 deferred

Listed by `reap.main`'s own `judge-cell` over mlir2-row 321789d57's `cells.edn` and records (print 17,153 / 99 / 19, 537 n/a, as
the row reads), posted on the board (2026-12-09T08:44:20Z):

| source | class (file) | owner | rows |
|---|---|---|---|
| read-results | `:tier-2-op` (divergences-read.edn) | E1 (E1j) | 2: Conversion/ControlFlowToSCF/invalid.mlir#0 (spirv.mlir.loop), unknown-cf-op.mlir#0 (spirv.Variable) |
| print-results | `:irdl-dynamic` (divergences-print.edn) | P | 1: Dialect/IRDL/test-cmath.mlir (mlir-opt's `--irdl-file`) |
| bytecode-results | `:pass-not-simulated` (divergences-bytecode.edn) | L | 16: `-test-bytecode-roundtrip` 12, `-pass-pipeline` 2 (bytecode-lazy-loading.mlir:1-2), `-canonicalize` 2 (i1_roundtrip.mlir:2-3) |

D's and M's: none. E1j has since read its two (the board, 2026-12-09T08:51:56Z).

### mlir-opt's `--irdl-file`

`arbace.repr.mlir.irdl` (`arbace/repr/mlir/irdl.ae`) ports, at llvmorg-23.1.5: MlirOptMain.cpp:390-417's loadIRDLDialects (the
file read, then the dialects loaded before the input is read, :667-669); IRDLLoading.cpp's loadDialects (checkCorrectAnyOf over
the module, its error at the module op; the types' and attributes' verifiers, getAttrOrTypeVerifier and irdlAttrOrTypeVerifier;
the ops' createVerifier with getSegmentSizes, irdlOpVerifier and irdlRegionVerifier, one ConstraintVerifier for both, both run);
IRDLVerifiers.cpp's ConstraintVerifier (a variable assigned once, then compared) and its constraints (is, base by reference or by
name, the dynamic parametric types and attributes, any, any_of without emitting then its own message, all_of stopping at its first
failure, the region constraint with its `see the operation` note); IRDLOps.cpp's getVerifiers and IRDLSymbols.cpp's
lookupSymbolNearDialect; ExtensibleDialect.cpp's DynamicDialect::parseType and parseAttribute (the keyword, `expected dynamic
type` for a name the dialect does not define, typeOrAttrParser's parameters, the definition's verifier through getChecked at the
symbol data's start).

The reader's side: builtin's `*dynamic-dialects*` (nil but while mlir-opt runs with `--irdl-file`) holds the loaded dialects; a
dynamic dialect counts as registered (its symbols parsed by its definitions, not kept opaque; its generic ops read without
`-allow-unregistered-dialect`; its resources' dialect known). A dynamic type or attribute is held as the opaque form of
DynamicType::print's text (the name, then typeOrAttrPrinter's `<...>` of the parameters each printed as Attribute::print prints
it, asmprinter's `standalone-text`), its parameters in the form's metadata, so every printer prints it as MLIR does. The
verifier's side: after the read, `verify-ops` walks the module (pre-order, the first failing op) and runs a defined op's IRDL
verifier, or Verifier.cpp:399-402's error for an op its dynamic dialect does not define. The builtin types' and attributes'
abstract names (`builtin.integer`, `builtin.f32`, `builtin.dense_typed_elements`, ...) are BuiltinTypes.td's and
BuiltinAttributes.td's mnemonics. Kept as the pin has them: getBases' `hasAny = false; hasAny &= ...` (an any_of's arguments
never count as `irdl.any`), the `is` bases never gathered, DynParametricAttrConstraint's `NAME.DIALECT` in its message, the
`expected type, got attribute '` message without its closing quote, the count message's parameters and constraints in that order.

Checks: print-check's Dialect/IRDL/test-cmath.mlir passes (its RUN line's two mlir-opt runs, the second reading the first's
print; FileCheck's lines), with the control `:broken-irdl-unloaded` (asmprinter's `:irdl-unloaded`: the option taken, the file not
loaded, so the cmath ops are refused). ops-test-p adds the pin's four `--irdl-file -verify-diagnostics` tests
(Dialect/IRDL/test-type.mlir, testd.mlir, cyclic-types.mlir, variadics.mlir: 89 sections, outside the corpus's tiers), each
section read and verified with its IRDL file loaded and judged against its expected-* lines by arbace.mlir.diag: 89 of 89, with
three controls (irdl's `:irdl-no-verify` on testd.mlir and variadics.mlir, test-type.mlir with cyclic-types.irdl.mlir loaded),
each failing as it must. `:irdl-dynamic` is closed. The tests' FileCheck lines on the output of the passing sections are not
judged there (print-check's mlir-opt has no `-verify-diagnostics`). An op's diagnostics are at its name's token, never its first
result's (Parser.cpp:1529 parseGenericOperation's srcLocation, :2085 and :2181 parseCustomOperation's opLoc; L's finding on
add-locs, 2026-12-08T18:34:50Z); `-verify-diagnostics` checks lines only, so ops-test-p's `irdl loc` case checks the column
(`%0 = "testd.eq"() : () -> i64` at 2:8), with the control `irdl-loc-results-eq` (irdl's `:loc-results`, the first result's
place, 2:3: it must differ and does).

### L10's add-locs, reviewed

L moves the parser's location rules into asmprinter's add-locs (L10, announced 2026-12-09T09:30:33Z, the diff posted at
09:41:55Z): an op at its name's token, and linalg's built regions as LinalgOps.cpp builds them. P's review (the board, P7 (3)):
OK to commit. Each rule matches the pin: Parser.cpp:1263 (parseOperation's `loc`, errors only), :1529, :2085 and :2181;
fillStructuredOpRegion :151 and :161, buildGenericRegion :1116-1134, TransposeOp::parse :2067-2069 and BroadcastOp's
(buildIdentityRegion over the operands), addBodyWithPayloadOp :1546-1580. The diff tells a parser-built region by its arguments
having no position, and our reader supports that test: written arguments carry `:mlir/at` (generic.ae's ssa-use), built ones
and built ops none (linalg.ae, build.ae). One minor point, not blocking: the values' locations are one flat map in walk order, so an
operand defined in a block listed later would take a stale same-named value's location. ASMPRINTER.md's Locations paragraph goes
with L's commit (the text given to L).

### P7's measure

On mlir2-P-print, through the guard, times from `date -u` (2026-12-09):

| check | result | UTC |
|---|---|---|
| diag check, `--verify expects valid`, plain, at d058c7d5f and with the one flag | both expects 1,947 pass / 119 fail / 3 refused / 654 left, valid 4,707 / 0, equal to the record; controls as they must | before 08:42 (the board's 08:44:20Z) |
| both oracle text judges with the one flag, `--record` then plain (96a56f7df) | 5,982 pass, 0 fail, 1,541 expected-error each; two rows `:expected-error` to `:pass` (IR/invalid-unregistered.mlir#1, #2) | before 08:53:45Z (the board) |
| print-check `--record` with `--irdl-file` (815017321) | 181 of 184 pass, 3 refused (`:other-tools`, `:pass-pipeline`, `:tool-cli`); one row moved (Dialect/IRDL/test-cmath.mlir `:refused` to `:pass`); 27 of 27 controls hold | 09:06:31-09:07:40 |
| after mlir2-1208 392fa9a8a merged (7fe5bc11b): print-check, plain | 181 pass, 3 refused, equal to its record; 27 of 27 controls hold | 09:08:30-09:09:41 |
| ops-test-p | 0 failing; the four IRDL tests 89 of 89 sections, three controls differ as they must | 09:09:41-09:10:02 |
| format-test | 218 ok | 09:10:02-09:10:08 |
| asm-test | ok | 09:10:08-09:10:13 |
| attrs | the run equals the record; the controls hold | 09:10:13-09:10:37 |
| roundtrip | exit 0: core tier 8,807 pass, 534 expects-errors, 2 empty-entry-block; core-conversion 782 of 785; samples 10 of 10 | 09:10:37-09:13:15 |
| oracle judge, plain | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 09:13:15-09:14:23 |
| oracle judge `--canonical`, plain | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 09:14:23-09:15:47 |
| `oracle selftest` (SELF-TEST) | generic 7,523 pass; canonical ok; the bytecode part ok (bc-default 206 pass, 10 rejected); no FAIL | 09:15:47-09:21:44 |
| the op's location at its name (irdl's op-loc): ops-test-p, print-check | 0 failing (the `irdl loc` case and its control); print-check 181 of 184 equal to its record, 27 controls | 09:22:27-09:24:07 |

## P8 (the coordinator's message of 2026-12-09, after P7; on mlir2-P-print 13d8732b4)

Tier 2's printer share of E1k's measure (doc/mlir/OPS-E1.md, "E1k: tier 2 measured", on mlir2-E1-ops; its rows in m2-e1's
`.tmp/e1/e1k/rows-base.tsv`, read in place): 21 fails, 17 of mode `:full`'s layer (spirv.module with an empty body 16,
irdl.dialect 1) and 4 canonical prints of valid sections; and spirv.GlobalVariable's alias. Tier 2 enters no cell: nothing is
recorded for it, and the core tier must not get worse. The 21 rows (and the alias's) were rerun by the round trip alone
(`arbace_tool -m arbace.repr.mlir check LIST ROWS --level roundtrip`, LIST in E1k's format, scratch in `.tmp/p/p8/`).

### `:full`'s layer: an empty body

The reader keeps a region read as `{}` in the op's item when the op's form holds that empty region (asm.ae's
parse-custom-operation, D2); the printer prints `{` then the blocks then `}`, a block with no label and no ops printing nothing.
Two parsers broke the pairing by putting a block of their own in the empty region:

- spirv.module (`ModuleOp::parse`, SPIRVOps.cpp:1661-1663: "Make sure we have at least one block", `body->push_back(new Block())`): the
  port made the block with build's new-block, which names it `^bb0`, so the printer printed a label the text does not have (an
  item printed more than read per empty body, 3 for 2 in `module.mlir#1`; `Target/SPIRV/module.mlir#1`-`#4`, `mlir-translate.mlir#0`-`#3`, the ModuleCombiner's
  `basic.mlir#1`-`#3`, SPIRVToLLVM's two, `structure-ops.mlir#64`, `abi-interface.mlir#2`, `graph-debug-info-negative.mlir#0`: 16).
  Now `b/ensure-block`, the unnamed entry block build's other users add (`if (region->empty()) createBlock`).
- irdl.dialect and irdl.operation (IRDL.cpp:58-68, parseSingleBlockRegion: an empty region gets `new Block()`; its printer,
  70-74, prints no region when the first block is empty): the reader saw a region that is not the one it read, so `{` and `}`
  stayed two items, and the printer printed none (`Dialect/IRDL/invalid_names.irdl.mlir#0`, 60 spans read, 56 items printed).
  The new `asm/from-empty-region` marks the region a parser makes from one read as `{}` (metadata, equality unchanged), and the
  merge takes it as it takes the empty region itself.

Both are read-side and print nothing new: a form that has no such region is untouched.

### spirv's types written through aliases

E1's DECISION 633-E1-9: a C++ parser's parseType returns the aliased type, the forms keep `(type-alias "n")`, and the decisions
see through it. spirv.ae's P part now decides through one helper, `seen` (`c/resolve-type-alias`): GlobalVariableOp::parse's
`expected spirv.ptr type` (`Target/SPIRV/physical-storage-buffer.mlir#0`, `!set_0_ptr = !spirv.ptr<...>`: it now reads up to
`spirv.EntryPoint` at 52:3, E1's custom C++), ConstantOp::parse's TensorType and arm.tensor tests and ConstantOp::print's
`isa<ArrayType, StructType>` (else a struct constant written `: !s` prints without its type and does not read back),
CompositeExtractOp's getElementType walk and its messages (the type a diagnostic streams is the aliased one). E1 found the
GlobalVariable line at the same time (board 09:50:10Z); E1's E1j ops in the same file (spirv.Variable, Load, Store: `ptr-parts`
on a written type) are E1's to fix, told on the board.

### The four canonical prints: MLIR's own

Each of the four is MLIR's printer printing text MLIR's parser does not take back, the port printing as the pin does:

| section | the print | why it does not read back |
|---|---|---|
| `Dialect/WasmSSA/custom_parser/if.mlir#0` | `} "else "{` | printElseRegion (WasmSSAOps.cpp:36-42) prints `printKeywordOrString("else ")`, quoted for its space (AsmPrinter.cpp:2369); parseElseRegion (28-34) reads the string `else `, not `else`, skips the region and then expects `>` (6:12). The file's CHECK lines expect `} "else "{` and `}> ^bb1`, and print-check passes the file: the port prints MLIR's text. |
| `Dialect/OpenACC/acc-compute-lowering-loop-device-type.mlir#0` | `acc.loop gang vector([#acc.device_type<nvidia>]) control(...)` | printDeviceTypeOperandsWithKeywordOnly (OpenACC.cpp:2745-2762) prints keyword-only device types with no operands as `([..])`; parseDeviceTypeOperandsWithKeywordOnly (2683-2742) wants a comma after `]` and at least one operand (8:52, `expected ','`). The section writes the attribute in the dictionary (`vector = [#acc.device_type<nvidia>]`). |
| `Analysis/DataFlow/test-dead-code-analysis.mlir#0` | `scf.if %cond { } else { } {tag = "test_if"}` | IfOp::print (SCF.cpp:2073-2096) prints its regions without terminators when the if has no results, and OperationPrinter::print(Block *) (AsmPrinter.cpp:3902-3906) drops the yield with its discardable attributes (`scf.yield {then}`); the read builds the implicit yield without them: other forms, as `:printer-elides`'s case. |
| `Dialect/OpenMP/canonicalize.mlir#9` | `omp.target kernel_type(generic) { ... llvm.store %c1, %arg0 ...` | printBlockArgRegion (OpenMPDialect.cpp:1539-1567) prints the region with printEntryBlockArgs false; the interface's verify (OpenMPOpsInterfaces.td:164-171) accepts at least the clauses' count of arguments, so the section's `^bb0(%arg0: !llvm.ptr)` is valid and its argument is left out. MLIR's parser then refuses `%arg0` (Parser.cpp:926, `use of undeclared SSA value name`): no value of that name is defined (the print names the function's argument `%x`, as the section does), whatever the region's traits (corrected in P9: IsolatedFromAbove makes no name scope; only a parser's enableNameShadowing does, Parser.cpp:2314). Until P9 the reader read it to a block without the argument; since P9 it refuses it as MLIR does (doc "P9"). |

No port changes; for tier 2's entry, if the user takes it, they would be by-design classes: `:printer-elides` for the dead-code
section (an attribute the printer leaves out), and a new one, MLIR's printer printing text its parser rejects, for the other three
(the OpenMP one only once the reader rejects undeclared names; until then "other forms").

### P8's measure

On mlir2-P-print, through the guard, one process at a time, times from `date -u` (2026-12-09):

| check | result | UTC |
|---|---|---|
| the 21 rows and the alias's, round trip alone, at 13d8732b4 with the two `:full` fixes | 17 of the `:full` rows pass; the 4 canonical rows as above | 09:47:02-09:47:08 |
| the same 22 at 6dd668a13 | 17 pass; the 4 canonical rows; `Target/SPIRV/physical-storage-buffer.mlir#0` `custom` (spirv.EntryPoint at 52:3, E1's) | 09:54:05-09:54:12 |
| ops-test-p (6dd668a13) | 0 failing: 8 new section cases, 2 new error cases, 8 new controls differ as they must (`:section-broken` with `:full-from-empty` 2, `:spirv-module-bb0` 2, `:spirv-alias-unresolved` 3; an `:error` control) | 09:53:27-09:53:51 |
| print-check | 181 of 184 pass, 3 refused, equal to its record; 27 of 27 controls hold | 09:54:39-09:56:27 |
| format-test, asm-test | ok, ok | 09:56:27-09:56:45 |
| attrs | the run equals the record; the controls hold | 09:56:45-09:57:22 |
| roundtrip | exit 0: core tier 8,807 pass, 534 expects-errors, 2 empty-entry-block (P7's); core-conversion 784 of 785 (P7's 782 plus E1j's two, merged at f36e9df4e); samples 10 of 10 | 09:57:22-10:01:15 |
| oracle judge, plain | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 10:01:15-10:02:34 |
| oracle judge `--canonical`, plain | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 10:02:34-10:03:58 |

Nothing recorded (tier 2 has no records; the core tier's are unchanged).

## P9 (the coordinator's message of 2026-12-09, after P8's acceptance; on mlir2-P-print from 1d10760ab, fast-forwarded to mlir2-1208 8faf00ae2; mlir2-1208 074c22a0f merged at ac32b71a3)

The reader's SSA name scopes, owed work: until P9 the read was syntactic (the uses never looked up, the blocks' forward
references never checked), and the diag check's verifier (`arbace.mlir.verify`, track M's) made the resolution again over
the forms after the read. P9 ports OperationParser's value and block tables into the reader, at the pin
(`mlir/lib/AsmParser/Parser.cpp` at llvmorg-23.1.5), so that their errors come in the parse's order and stop it there.

### `arbace.repr.mlir.names`

| MLIR (Parser.cpp) | the port | hooked in |
|---|---|---|
| OperationParser's constructor (:888): the top level's isolated scope | `scopes`, made when the reader first asks (the parser state's slot 14, `l/ssa-scopes`) | |
| `pushSSANameScope` (:982-990) | `push-scope!` | `g/parse-region-body` after its empty check (`{}` with no entry arguments pushes nothing, :2294), `isolated` from `asm/parse-region`'s `enable-name-shadowing` |
| `popSSANameScope` (:992-1022): the region's blocks referenced and never defined, `reference to an undefined block` at each, sorted; the region's definitions dropped, or the isolated scope | `pop-scope!` | `g/parse-region-body` at its `}` |
| `addDefinition` (:1026-1068): `redefinition of SSA value '%x'` + `previously defined here`; a forward reference replaced, `definition of SSA value '%x#N' has type T` + `previously used here with type U` | `define!` | `g/parse-block-args` (after each argument's location, :2540-2547), `define-results!` (parseOperation's result groups once the op is made, :1343-1352, types from the op's `:type`), `define-entry-args!` |
| `resolveSSAUse` (:1120-1163): `use of value '%x' expects different type than prior uses: T vs U` + `prior use here`; `reference to invalid result number`; a placeholder | `use!` | `g/generic-operation` (after the operand count, :1516-1521), `asm/resolve-operand` (CustomOpAsmParser::resolveOperand, :1800), `ssa-use-and-type-list` (parseOptionalSSAUseAndTypeList, :1208) |
| `parseRegionBody`'s named entry arguments (:2335-2362): `region entry argument '%x' is already in use` + `previously referenced here` (getReferenceLoc: a placeholder too) | `define-entry-args!` | `g/parse-region-body` |
| `getBlockNamed` (:2487-2497) | `block-use!` | the generic successors (`parseSuccessor`, :1374), `asm/parse-successor` |
| `parseBlock`'s definition (:2404-2440): `redefinition of block '^bb'` | `block-def!` | `g/parse-labeled-block` (its HashSet of names gone) |
| `finalize` (:914-930): `use of undeclared SSA value name` at each placeholder left, sorted; then the top scope popped | `finalize!` | `g/parse-section` at `:eof` |

Several errors MLIR emits at once (the sorted ones) are the first thrown and the rest in its `:mlir/more`. A type in a
diagnostic is quoted (DiagnosticArgument::print). Types compare as MLIR's uniqued types do: the same form, else the same once
aliases are followed and the spellings MLIR uniques made one (`unique-form`, as track M's `canon`), else the same canonical
print; a type a port leaves unknown (nil) is any type.

A value a parser builds (ops/build.ae's fresh names, `b/build-op!`) is a Value in MLIR, never an UnresolvedOperand: only a
symbol with a place in the text (`:mlir/at`) is resolved (`asm/resolve-operand`).

### A generated parser's resolution comes last

A generated parser resolves its operands at its end, after genParserTypeResolution's check of the types a transformer
resolves others' from (OpFormatGen.cpp:1701-1727, `'dest' must be fixed-length vector ..., but got ...`), which the reader
makes as K's parse-time hook on the finished op (`g/op-parsed-hook`, DECISION 633-M10). So the uses of an op the format engine
parses are kept in its frame (index 6) and resolved after the hook, then the results' count (parseOperation's, after the op):
`Dialect/Vector/invalid.mlir`'s `@invalid_from_elements_scalable` (`%b: i32` beside `f32`) gives MLIR's type error, not the
use's. What stays apart: a syntax error in the op's trailing location, or `setPropertiesFromAttribute`'s (K's third check)
in the same op as a use's error would come first here, the use's in MLIR (no section has both).

### Track M's verifier

`arbace.mlir.verify` keeps its own resolution over the forms (forms that come from elsewhere: bytecode, a parser's prep);
the reader now throws first, so on text its resolution sees only valid names. `test/mlir/verify_unit.ae` (announced on the
board): `run-case` renders a reader error as the diag check does, its notes and `:mlir/more` with it, so M's name cases are
judged on the reader with their wants unchanged; `successors-in-non-terminator`'s want is the same error in the diagnostic
shape; `name-shadowing` reads test.isolated_region's custom form (its generic form's region is no isolated scope: MLIR says
`redefinition of SSA value '%0'`), its forms then made to shadow (`shadowed`: the reader names the argument apart, `%arg0`),
and `control-shadow` keeps M's table's check at the custom text's places (3:24, note 2:3).

### Type comparison: told apart only when surely two

Types compare in three steps: the same form; else the same once the aliases are followed and the spellings MLIR uniques made
one (`canon`), or the same canonical print; else `may-be-one?`: an opaque body the same but for whitespace, float parameters of
one value (`1.0`, `1.000000e+00`), a dialect type's parameter one side leaves out (its default, which MLIR's builder fills in),
an opaque body that names a `!` or `#` with the same mnemonic (an alias or a nested dialect type MLIR uniques and the text does
not show). A type a port leaves unknown (nil) is any type. So a valid section is never refused for a spelling: tier 2's valid
sections that needed it were `Dialect/SPIRV/Transforms/canonicalize.mlir#8` and `#9`, `Dialect/Tosa/ops.mlir#0` and
`availability.mlir#0`, `Dialect/XeGPU/xegpu-vector-linearize.mlir#9` and `Target/SPIRV/constant.mlir#0`.

### The oracle judges

`our-print` (arbace/mlir/oracle_canonical.ae) reads with K's parse-time hook (`with-parse-time`, over
`chk/install-parse-time-hook!`, a public fn added to arbace/mlir/diag/check.ae, announced on the board 11:01:05Z), so a reader
error after a K failure is that failure, where mlir-opt stops (DECISION 633-M10); and it binds `names/*broken*` to `names/knobs` under held-ir's `:resolve` model, so the
control `_control/model-off-resolve` still turns the resolution off.

### Cases and controls

`test/mlir/ops_p.ae`'s 17 `names-cases`, each judged as `mlir-opt -verify-diagnostics` judges its `expected-*` lines: undeclared
(one, two), redefinition and a block argument's, the notes, the type of a prior use, the type of a definition (a forward
reference's), an invalid result number, an entry argument in use, an undefined block, a block's redefinition, the name scope
(a region's, sibling regions'), the isolated region (test.isolated_region), forward references, format types first
(`Dialect/Vector/invalid.mlir`'s `@invalid_from_elements_scalable`), uniqued spellings, opaque types apart. Their 18 negative
controls in `test/mlir/controls-ops-p.edn` (`:names-broken`: the knob `names/*broken*`'s rules `:undeclared`, `:redefinition`,
`:types`, `:spellings`, `:result-number`, `:undefined-blocks`, `:block-redefinition`, `:entry-args`, `:notes`, `:scopes`, and
asm's `:operands-first`) must each make its case disagree; every case but forward references (a placeholder its definition
replaces, the positive side of `:types`' controls) has one.

### What moved

`test/mlir/read-results.edn`, the round trip's core tier and samples (re-recorded from a passing whole run, below): 33 rows from
pass to a non-pass, each MLIR's own error at its place:

- 30 rows pass -> error, class `:expects-errors` (n/a): sections that expect errors, which the reader now rejects with
  Parser.cpp's own error (the diag check matched each of them already, through track M's resolution after the read):
  `Dialect/Affine/invalid.mlir#44`; `Dialect/Arith/invalid.mlir#29`, `#46`, `#50`; `Dialect/Bufferization/invalid.mlir#1`;
  `Dialect/SCF/invalid.mlir#38`, `#64`; `Dialect/Tensor/invalid.mlir#51`; `Dialect/Vector/invalid.mlir#58`, `#210`, `#231`, `#233`,
  `#234`; `IR/invalid-builtin-types.mlir#21`; `IR/invalid-ops.mlir#6`, `#12`; `IR/invalid.mlir#0`, `#17`, `#18`, `#20`, `#23`, `#27`,
  `#28`, `#29`, `#30`, `#42`, `#64`, `#70`; `IR/token-type.mlir#11`; `IR/traits.mlir#73`.
- `IR/invalid.mlir#7`, pass -> fail, class `:canonical-invalid`: MLIR's printer leaves out the entry block's header, so the
  canonical print's branch back to the entry block names a block the print does not define (the evidence below).
- `samples/read-samples.mlir#9`, pass -> error, class `:rejected-by-mlir`: `%a` and `%b` are undeclared (finalize, Parser.cpp:914-930),
  as mlir-opt rejects it in the user's oracle record.
- `IR/print-unsafe-null-operand.mlir#0`, pass -> fail, class `:rejected-by-mlir`: under its RUN line's
  `-mlir-very-unsafe-disable-verifier-on-parsing` the op holds a null operand (addDefinition replaces the forward reference before the
  op exists, Parser.cpp:1052-1056), which MLIR prints as `<<NULL VALUE>>`; the generic print resolves the operands after the regions
  (Parser.cpp:1519), where the region's `%c` is out of scope: an undeclared use, in mlir-opt as in the reader.

`IR/invalid.mlir#7`'s evidence. The section, `mlir/test/IR/invalid.mlir:60-66` at the pin, is `func.func
@block_first_has_predecessor` whose body is `^bb42: cf.br ^bb43` then `^bb43: cf.br ^bb42`: its entry block has a label and a
predecessor. MLIR's parser reads it (parseBlock takes a label on the region's first block, `mlir/lib/AsmParser/Parser.cpp:2404-2412`);
the error the section expects, `entry block of region may not have predecessors` at 3:1, is the verifier's, after the parse (the user's
records `test/mlir/oracle-results.edn` and `oracle-canonical-results.edn`: `:expected-error` at 3:1). Printed, func.func's body goes
through `printRegion(body, /*printEntryBlockArgs=*/false, /*printBlockTerminators=*/true)`
(`mlir/lib/Interfaces/FunctionImplementation.cpp:195-200`), and OperationPrinter::printRegion
(`mlir/lib/IR/AsmPrinter.cpp:3946-3974`) prints the entry block's header only when `shouldAlwaysPrintBlockHeader`, `(printEmptyBlock &&
entryBlock->empty()) || (printEntryBlockArgs && entryBlock->getNumArguments() != 0)` (:3966-3968), false here (the entry block holds
`cf.br`, and printEntryBlockArgs is false), so `print(entryBlock, false, ...)` (:3969; the label is printed only under printBlockArgs,
:3849-3865) drops `^bb42:` while the second block's `cf.br` still names the entry block (SSANameState numbers every block of the region,
:1667-1683: `^bb0` for the entry block). The print, read again, leaves that name a forward reference no block defines:
popSSANameScope's `reference to an undefined block` (`mlir/lib/AsmParser/Parser.cpp:992-1008`, the error at :1008). Ours prints the same
structure: `func.func @block_first_has_predecessor() {` / `  cf.br ^bb43` / `^bb43:` / `  cf.br ^bb42` / `}`, the entry block's
header left out by the port of the same rule, and the reader stops at 4:9, `reference to an undefined block`. The texts differ only in
the block names and the comment: our forms keep the source's names (`^bb43`, `^bb42`) where SSANameState renumbers (`^bb1`, `^bb0`)
and print(Block *) adds `// pred: ^bb0` (:3873-3875); mlir-opt's print, `  cf.br ^bb1` / `^bb1:  // pred: ^bb0` / `  cf.br ^bb0`,
read again by `mlir-opt` fails at the same place, line 4 column 9 (`^bb0` in `  cf.br ^bb0`), with the same message. That `mlir-opt |
mlir-opt` result is derived from the pin's source: no mlir-opt here, and mlir-opt prints this IR only with its parse-time verifier off
(`-mlir-very-unsafe-disable-verifier-on-parsing`), since the verifier rejects it. The cause is `:empty-entry-block`'s, printRegion's
elided entry header; the row stays in `:canonical-invalid` until the coordinator's proposal to main (2026-12-09) is decided.

`:rejected-by-mlir` (test/mlir/divergences-read.edn) is n/a by the user's ruling 633-D25 (a) (2026-12-09), as the bytecode level's
`:rejected-by-both`, which holds the same two sections.

Each of the 30 rows' first error is MLIR's at its place: the diag check (with K's parse-time hook) passes every one of these sections at
the read stage, its first error matched at its line with its text, every expected diagnostic emitted (Vector#234 at the resolve
stage: the 'dest' constraint first, below). One row's reason is not MLIR's first error: `Dialect/Vector/invalid.mlir#234`'s round trip
reads without K's parse-time hook (the read level has none: DECISION 633-M10 keeps K's checks outside the reader), so its reason is
the use's error (2090:28) where mlir-opt's first is the 'dest' constraint (2090:3); n/a either way. The coordinator decided (2026-12-09) to leave the read level without K's hook: the round trip's
reason for this row stays the use's error, the diag check's and the oracle judges' (which read with the hook) mlir-opt's 'dest'.

`test/mlir/oracle-bytecode-results.edn` (L's record, announced): 99 `:rejected` rows (33 sections at bc-default, bc-v0 and bc-v5)
change their reason alone, their status and mlir-opt's part unchanged: 87 name the same place and message as before with "our reader
rejects" for "the parse's resolution rejects it" (the reader now rejects the names held-ir resolved after it), 12 (Arith#36, LLVMIR#124,
Vector#161, #162 at the three runs) now give K's parse-time failure at mlir-opt's own place, as the text judges' rows above. Every one of
the 99 now names mlir-opt's line and column.

`test/mlir/bytecode-results.edn` (L's record): `samples/read-samples.mlir#9`'s 7 text rows (unversioned, v0 to v5) stay `:rejected`
(`:rejected-by-both`), their reason now the reader's error at 4:27, mlir-opt's place in the user's record.

`test/mlir/oracle-results.edn` and `oracle-canonical-results.edn`: 4 rows each change their reason alone and stay `:pass`, both
reject: our error is now K's parse-time failure, at mlir-opt's place, where mlir-opt stopped (DECISION 633-M10), where it was a
later reader error before: `Dialect/Arith/invalid.mlir#36` (5:10 'lhs' must be ..., was 5:46 expected operation name in quotes),
`Dialect/LLVMIR/invalid.mlir#124` (6:63, the access_groups constraint, was 9:3 custom op 'llvm.metadata' is unknown),
`Dialect/Vector/invalid.mlir#161` and `#162` (9:51 and 5:51, the alignment constraint, were 9:115 and 5:115 custom op 'into' is
unknown).

### The other levels' readers

- The bytecode judge's text read (`arbace/mlir/oracle_bytecode.ae`'s `case-forms`, L's, announced) goes through K's parse-time hook
  as the text judges' does (`oc/with-parse-time`, a public fn of oracle_canonical.ae that `our-print` uses too): without it
  `Dialect/Vector/invalid.mlir#234`'s rows gave the use's error (5:28) where mlir-opt stops at the 'dest' constraint (5:3).
- The bytecode check's `text-row` (`arbace/repr/mlir/bytecode.ae`, L's, announced): a text the reader rejects with one of the name
  errors above is the `:rejected` row of DECISION 633-L17 (mlir-opt rejects the text; ours too), as the writer's refusal made it
  before; any other reader error is still no row (the read level's). Without it `samples/read-samples.mlir#9`'s seven text rows
  (unversioned and at versions 0 to 5) had gone and `_check/row-undeclared-rejected` failed.
- format-test's and asm-test's harnesses (`test/mlir/format_unit.ae`, D's, and `test/mlir/asm_unit.ae`, announced) run with the name
  scopes off (`names/*broken*` bound to `names/knobs`): their cases are fragments whose operands nothing defines
  (`%0 = arith.addi %a, %b : i32`), which MLIR's parser refuses too; they judge the custom syntax, the names cases above the names.
  No case or control changes.

### P9's measure

The speed: the reader at most 5% slower than 1d10760ab's on the core tier's read (`g/parse-section` alone over its 9,343 sections,
single thread, one warm-up then 3 passes; passes 1 and 2 kept, pass 0 noisy), 3 rounds alternating base and P9, after the last change to
the reader: base 27,820, 27,192, 26,043, 25,826, 26,191, 26,918 ms (mean 26,665); P9 26,921, 26,908, 27,275, 26,602, 25,909, 25,525 ms
(mean 26,523): -0.5%, no hot-path change needed (11:28:31-11:39:54). P9 reads 8,779 sections, base 8,809: the 30 expects sections
above.

On mlir2-P-print, through the guard, one process at a time, times from `date -u` (2026-12-09); the tree mlir2-1208 074c22a0f merged
(ac32b71a3) with the edits above:

| check | result | UTC |
|---|---|---|
| ops-test-p | 0 failing: 17 names cases, their 18 controls differ as they must | 12:23:33-12:24:03 |
| diag test | 108 of 108 | 12:24:03-12:24:11 |
| diag check `--verify expects valid` | expects 2,723: 2,265 pass, 0 fail, 458 left (the reader's error 561 sections, every first error matched); valid 4,707 of 4,707; equal to its record (M's, unchanged); 11 controls fail as they must | 12:24:11-12:37:24 |
| roundtrip (before the record) | the 33 rows above move, nothing else, 0 unclassed: core-tier 9,343: 8,775 pass, 1 canonical-invalid, 2 empty-entry-block, 564 expects-errors, 1 rejected-by-mlir; core-conversion 784 of 785, 1 printer-elides; samples 9 of 10, 1 rejected-by-mlir | 12:37:24-12:40:54 |
| format-test, asm-test (the harnesses with the names off) | ok (291), ok (108); before, 88 and 17 failures, all undeclared operands | 12:57:26-12:57:40 |
| oracle judge, plain (our-print through with-parse-time) | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 12:58:47-13:00:14 |
| oracle judge `--canonical`, plain | 5,983 pass, 0 fail, 1,540 expected-error, equal to its record; ok | 13:00:14-13:01:52 |
| print-check | 184 files: 181 pass, 3 refused, equal to its record; 27 of 27 controls hold | 12:52:40-12:54:37 |
| attrs | the run equals the record (26,560 symbols); the controls hold | 12:54:37-12:55:12 |
| ops-test, ops-test-e2 | 0 failing, 0 failing | 12:55:26-12:55:50 |
| roundtrip `--record`, then plain | rc 0; then ok, equal to the record | 13:09:47-13:12:55, 13:21:42-13:24:43 |
| oracle judge `--bytecode --record`, then plain | the 99 reason-only rows above; then ok: bc-default and bc-v5 5,381 pass, 3 fail, 2,139 rejected; bc-v0 5,307 pass, 77 fail, 2,139 rejected; every non-pass classed; its controls hold | 13:12:55-13:18:57, 13:24:43-13:32:05 |
| bytecode check `--record` (runs, samples, bytecode-tests; then `--version 0` to `5` samples bytecode-tests), then plain (default, v0, v5) | samples#9's 7 rows' reason; then ok: text 32 of 33 pass, 1 rejected by mlir-opt and by ours; bytecode-tests 74 of 74; the runs' 3 `:pass-not-simulated` as recorded; controls hold | 13:18:57-13:21:42, 13:32:05-13:33:55 |
| bytecode check core-tier, plain | 6,619 rows as recorded but one: `IR/print-unsafe-null-operand.mlir#0`'s reason, L11's new wording of the writer's contract (not P9's: the reader reads it; for L's next record) | 13:33:55-13:37:18 |
| tier 2's read (E1's 10,975-section list), P9 against the names off on the same tree | 477 throw against 458: 19 newly, all expects sections, no valid one; 15 at MLIR's expected error; 4 not (below) | 12:55:50-12:56:33, 13:37:18-13:37:57 |

Tier 2's 4 sections whose first error is not MLIR's (no record holds tier 2): `Dialect/OpenACC/invalid.mlir#68` and
`Dialect/OpenMP/invalid.mlir#91` expect `invalid kind of type specified`, the typed parse of a type-interface constraint
(PointerLikeType) the format engine's check-type-kind! does not make, so the use's error comes first; `Dialect/ArmSVE/invalid.mlir#1`
and `#4` expect `'result' must be ...` and `'source' must be ...`, genParserTypeResolution's check of a transformer's variable
(OpFormatGen.cpp:1701-1727), which the reader makes through K's hook for vector.from_elements but not for arm_sve.convert_from_svbool and
convert_to_svbool's TypesMatchWith transformers, so the use's error comes first (read with K's hook too). Both are the format engine's,
D's (D-format4 takes the type-interface check).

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
  posted to D. Removed by P2 after D4's merge (ec0f2933c, 633-D7: the table holds every anonymous enum): asm's
  `state->op` populates `nan_mode` itself; ops-test-p's tosa.argmax case against its generic text passes without it.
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

- DECISION 633-P9 (a): the generic judge prints with ML7 (asmprinter's `-mlir-print-op-generic`, the port of
  AsmPrinter.cpp's printGenericOp) and compares byte for byte, as the canonical judge does (633-P7). Options: (a) that; (b) G's
  read-level print with normalisations licensed by AsmPrinter.cpp (aliases expanded, the entry label, blank lines, the `// pred:`
  comments, APFloat's spellings, result groups); (c) both, one judge each. (a): the read-level print keeps the source's spellings
  by design (it round-trips the text), so judging it against mlir-opt means undoing AsmPrinter's choices one by one, and the
  normalisations past layout (a float's value, a result group's split) are where a real difference could be swallowed; on the
  record the prototype of (b)'s layout normalisations left 1,553 of 2,456 failing, while ML7's print equalled mlir-opt's on 1,858
  of them with none. The generic print shows an op's whole state (properties, discardable attributes, every type, every region),
  so the generic judge still sees the reader's forms in full, through the faithful printer; a printer gap is then a class like
  any other (work owed). G's controls stay (`:mutate-use`, `:cross`, `:same`), `_check/same-cfg` passes now, and P4 adds
  `:token` and `:full-registry` controls and checks on aliases, a resource blob and a test op.
- DECISION 633-P10 (a): the text judges read and print with the oracle's registry, Homebrew's: no mlir/test/lib
  (mlir/tools/mlir-opt/mlir-opt.cpp:339-344 at the pin registers the test dialect and the test transform extension only under
  MLIR_INCLUDE_TESTS), so the test dialect's ops and those of a `Test*.td` file are unregistered (`asm/*stock*`), as L6's bytecode
  judge already writes them (`bytecode-dialects/*stock*`). Options: (a) that; (b) class the test ops' differences; (c) take the
  sections out of the bundle. (a): the judge's job is to model the oracle; (b) would class as a gap what is the judge's own
  misreading of mlir-opt, and (c) would lose 110 or so sections that the stock mlir-opt reads (their generic forms with
  --allow-unregistered-dialect). Controls: `:full-registry` (the same case printed with the pin's registry, its test library)
  must fail and does: IR/attribute.mlir#0 (generic and canonical) and IR/traits.mlir#58 (canonical, getAsmResultNames' `%a, %b, %c,
  %d` against `%0:4`).

## What is left

After P3 and D5's merge, print-check's 6 non-passes (178 of 184 pass), each in an argued class
(DECISION 633-P8): `:irdl-dynamic` (IRDL's loading and its verifiers, a later item), `:unverified-ir` (by design),
`:pass-pipeline`, `:tool-cli` and `:other-tools` (outside the parse-and-print set's sense). `:unverified-ir` was re-classed
`:deferred` by the coordinator's call (P5) and then closed by P5's fix.

After P4 (the user's record), the oracle's printer gaps were P's next print work; P5 closed them all, with VCIX's registration
(doc "P5"). What the judges still fail is the reader's, E1i's (taken 2026-12-08T19:19:11Z): the memoized Linalg maps (187
generic), the default dialect of transform.foreach (2 canonical), the undeclared value (1 + 1), the inherent attribute's kind (1 +
1). print-check's `:unverified-ir` is closed (179 of 184 pass); its 5 non-passes are `:irdl-dynamic`, `:pass-pipeline`,
`:tool-cli` and `:other-tools` (2). Open choices: the reader's two flags of unregistered dialects (`b/*allow-unregistered-dialect*`,
OpaqueAttr's, bound by the diag check; P5's `g/*allow-unregistered*`, bound by the oracle) could be one, MLIR's one context flag,
at the cost of moving the diag check's record (E1's); `null-operands` models the parser's dropped placeholder and the verifier's
null-operand failure only, not the verifier at large under `--mlir-very-unsafe-disable-verifier-on-parsing`. L may take
`arbace.mlir.lit.tools`' cmp and llvm-strings for its bytecode check's own two.

After P6: print-check 180 of 184 (mlir-rewrite ported); its 4 non-passes classed by root cause with the pin's lines, of which
`:irdl-dynamic` alone is work owed (IRDL's dynamic dialects with their verifiers, about a thousand lines of the pin), the other
three n/a by the user's call. L9's `:textual-print` waits on L's writer taking `asmprinter/standalone-text` (the patch in "P6").
The two flags of unregistered dialects stay apart until E1i lands; then P proposes their unification to the coordinator with
the diag rows it would move.

After P7: print-check 181 of 184 (`--irdl-file`, IRDL's dialects ported); its 3 non-passes are n/a by the user's D633-13 (a). The
reader has one unregistered-dialect flag, builtin's, as MLIR has one.

After P8: tier 2's printer share is done: the 17 `:full` rows pass; the 4 canonical rows are MLIR's own prints, by design if
tier 2 enters the row (doc "P8"); spirv's P-owned parsers see through type aliases. Open, others': the reader's SSA scope check
(`use of undeclared SSA value name`, which `Dialect/OpenMP/canonicalize.mlir#9` would need to be rejected as MLIR rejects it), and
the same alias look-through in E1j's spirv.Variable, Load and Store.

After P9: the reader resolves the SSA names as OperationParser does (doc "P9"), 30 expects sections now rejected by the reader with
MLIR's own error and 3 more rows non-passes by MLIR's own rules, `:rejected-by-mlir` n/a by the user's 633-D25 (a). Open, the
user's: `IR/invalid.mlir#7` sits in `:canonical-invalid` (deferred) though its cause is MLIR's printer, printRegion's elided entry
header (the same as `:empty-entry-block`'s, n/a by 633-D20 (a) (3)); the coordinator proposes it to main as n/a with that class's
reason (2026-12-09; the evidence in "What moved"). Decided by the coordinator (2026-12-09): the read level stays without K's
parse-time hook, so `Dialect/Vector/invalid.mlir#234`'s round-trip reason stays the use's error where mlir-opt's first is the 'dest'
constraint (n/a either way); the unit harnesses' names off accepted, a binding scoped to each harness's `main`, never a default. Others': D's format engine for tier 2's 4 sections above; L's record for
`IR/print-unsafe-null-operand.mlir#0`'s core-tier bytecode reason (L11's wording).
