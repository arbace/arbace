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

## What is left

After P3 and D5's merge, print-check's 6 non-passes (178 of 184 pass), each in an argued class
(DECISION 633-P8): `:irdl-dynamic` (IRDL's loading and its verifiers, a later item), `:unverified-ir` (by design),
`:pass-pipeline`, `:tool-cli` and `:other-tools` (outside the parse-and-print set's sense). The canonical judge waits for the
user's record (`oracle judge --canonical` exits 3 until one is ingested); its first real run classes every printed difference
or fixes it. L may take `arbace.mlir.lit.tools`' cmp and llvm-strings for its bytecode check's own two.
