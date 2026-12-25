# mliri: MLIR's programs run at their own level

mliri is ML8's interpreter (doc/mlir/MLIR-SURVEY.md §7, §14's ML8 row, MLS11 (a)): an MLIR module runs at the level its author
wrote it, with no lowering pipeline. This page is the as-built record of its foundation (queue 633, track N, 2026-12-08).

## 1. The shape

- **repr/mlir hands the module over as its generic print.** `arbace.mlir.mliri` (`arbace/mlir/mliri.ae`, on the tools' host)
  reads a test file with `arbace.repr.mlir/read-section` and prints its forms with `arbace.repr.mlir.print/section-text`; that text
  is all the driver sees. A file repr/mlir does not read is not run (its row is `:unread`, the reader's stop its reason); since
  mlir-verify-road-1224 neither is one the verifier refuses, as mlir-opt verifies on parse (its row `:unread`, the error with
  `:verify true`; doc/mlir/VERIFY.md, "The roads"; `REPR_MLIR_VERIFY_OFF=mliri` the control).
- **The light driver** is Go forms: the package `go/arbace/mliri` (`mliri.ae` and `mliri/`: the parser, the printer, the engine,
  the ops, the runtime utilities) and the command `test/mlir/mliri-driver/go/arbace/mliridriver` (`print FILE`, `run [OPTIONS]
  FILE`). It is built as wai's and x86i's are: the two packages and `go/arbace/libm` printed by `bin/build-go --print-only` into a
  module, then `go build` by TamaGo's go (`bin/repr-mlir eval build`; `.tmp/mliri/mliridriver`, keyed by the forms' digest and Go's
  `VERSION`). No Arbace build, nothing re-seeded; `go/arbace/mliri*` is a crop path (`bin/lib/version.bash`'s `arbace_crop_paths`).
- **Faults.** A run that does what MLIR leaves undefined and mliri can see (a load or store out of its memref, a slice out of its
  source, `memref.copy` between shapes that differ, an unsupported op or type) stops with exit status 1 and `mliri: ...` on
  stderr, never a Go panic (an internal error would be exit 70: none in the record); an integer division by zero or overflow
  stops as SIGFPE does (136), a failed `cf.assert` as the runtime's `abort` (134), a run over `--max-steps` with 124.
- **Its Go was written in a module copy and converted** by repr/go's native reader in mode `:full` (`bin/repr-go read --full --goos
  linux --goarch amd64 ./mliri ./mliridriver`, the two packages at once: 20 s, 2.2 GB peak), so the forms keep the comments that
  cite the pinned sources; the build prints them in the lines layout (the same code; the comments are the forms' record).
- **The :beside check.** The driver's parser is held to Arbace's reader: for every module it reads, `mliridriver print` prints its
  structures back in repr/mlir's generic print, and repr/mlir reads that print again; the row passes when the forms are equal
  (`asm/normalize`) and the text is the same bytes (`test/mlir/eval-beside.edn`), and since N2 when its walk of the ops
  (`mliridriver walk`: each op's index in pre-order and its name) is Arbace's (`arbace.mlir.mliri/walk-text`), the keys of the
  runtime verification's side tables (§4).
- **The runs.** For each RUN line of the file with an `mlir-runner` stage (lit's reader, `arbace.mlir.corpus.runs`: the script,
  the substitutions, the shell's commands), the runner's `-e` (default `main`) and `-entry-point-result` (default `f32`,
  JitRunner.cpp's) name the entry and how its result prints; the `mlir-opt` stage before it is skipped (MLS11 (a)), but for the
  passes whose semantics the program does not carry by itself (below); the FileCheck stage after it judges the run's stdout (and
  its stderr after it when the runner's stage merges `2>&1`) with the line's own arguments, `%s` the test file, by
  `arbace.filecheck`; the exit status as lit's pipefail and `not` want it. A row is `FILE#LINE`, LINE the RUN line's first.
  Since N5 the runner stage's environment prefix (`env NAME=VALUE ...`, lit's `%mlir_src_dir` the source tree) goes to the
  driver as `--env NAME=VALUE`, and `--sparse-codegen` when the stage's sparsifier options say `enable-runtime-library=false`
  (§4, SparseTensor).

## 2. The engine

`interp.go`: each function is prepared once, its SSA names given frame slots (a region's block arguments and results first, so a
block may use a value of a block written after it; nested regions see their parents' names), each op given its semantics from a
table filled by the ops' files; a run walks the blocks (`branch`, `yield`, `return` as flows), a call gets a fresh frame. Values:
`Val{U, R}`, a scalar's bits in U (integers zero-extended from their width, index as int64 bits, a float's bits), the rest in R
(`*Vec` row-major elements, `*MemRef` a strided view over a `*Buffer` for memrefs and tensors alike, `*Cplx`, `*Fn`, `[]Val` LLVM
aggregates). A tensor is a view never written once made: the ops that change one make a copy.

The ops (the census of the families' readable programs drove the order):

- builtin (`unrealized_conversion_cast`), ub (`poison`), func (`func`, `call`, `call_indirect`, `constant`, `return`), cf (`br`,
  `cond_br`, `switch`, `assert`), scf (`for` with its unsigned form, `while`, `if`, `execute_region`, `index_switch`, `parallel`
  with `reduce`, `forall` with `in_parallel`), affine (`for`, `if`, `apply`, `min`, `max`, `load`, `store`; since mlir-ops-1225 `vector_load` and `vector_store` as vector.load and vector.store at the map's results, `prefetch` as nothing, `parallel` without reductions as scf.parallel in order, with reductions refused), index (its
  arithmetic, comparisons and casts);
- arith: every integer op at every width up to 64 with two's-complement wrap (`*_extended`, the division family with their faults,
  shifts past the width as the mathematical value: poison in MLIR), the float ops with IEEE semantics (each result rounded to its
  type: f16 and bf16 through float64 and round-to-nearest-even with subnormals; `minimumf`, `maximumf`, `minnumf`, `maxnumf` with
  their NaN and signed-zero rules; `truncf`'s rounding modes), the casts, `select`, `cmpi`, `cmpf` (all 16 predicates), dense
  constants (splat, nested, hex blobs, complex, sparse), all elementwise over vectors and tensors;
- math through `go/arbace/libm` (musl's and ARM's optimized routines, as the host's C library computes the lowering's calls); the
  f32 functions libm has no f32 port of (exp2, log2, log10, erf, erfc, cbrt) computed in f64 and rounded once;
- complex (values as `*Cplx`; every op as ComplexToStandard lowers it since N4, §4; before N4 `pow` alone, the rest Go's `math/cmplx`);
- memref (`alloc`, `alloca` with static strided layouts, `dealloc`, `load`, `store`, `cast`, `subview` with rank reduction,
  `reinterpret_cast`, `transpose`, `collapse_shape`, `expand_shape`, `copy`, `global`, `get_global`, `realloc`, `atomic_rmw`,
  `extract_strided_metadata`, ...), bufferization (`to_tensor`, `to_buffer` the identity, `alloc_tensor`, `clone`,
  `materialize_in_destination`), tensor (`empty`, `extract`, `insert`, `from_elements`, `splat`, `generate`, `extract_slice`,
  `insert_slice`, `parallel_insert_slice`, `pad`, `concat`, `reshape`, `collapse_shape`, `expand_shape`, `cast`, `dim`, `rank`);
- vector (`print`, `broadcast`, `splat`, `from_elements`, `step`, `extract`, `insert` with dynamic and poison positions,
  `shape_cast`, `transpose`, `bitcast` of any widths, `reduction`, `multi_reduction`, `scan`, `constant_mask`, `create_mask`, `fma`,
  `interleave`, `deinterleave`, `shuffle`, `extract_strided_slice`, `insert_strided_slice`, `outerproduct`, `contract` (any maps,
  the operands promoted to the accumulator's type), `load`, `store`, `maskedload`, `maskedstore`, `expandload`, `compressstore`,
  `gather`, `scatter`, `transfer_read` and `transfer_write` with permutation maps, broadcast dimensions, masks in
  inferTransferOpMaskType's order, padding, and `in_bounds` dimensions accessed as the lowering's plain vector access does);
- linalg: every structured op run as `linalg.generic` is defined (the generic print holds a named op's built region), the maps of
  the named ops that print none from their definitions: fill, matmul, matvec, vecmat, dot, batch_matmul, transpose, broadcast,
  reduce and the elementwise ones from the ops' C++ and ODS, and mmt4d and the convolutions (conv_1d, conv_2d, conv_3d, conv_1d_nwc_wcf,
  conv_2d_nhwc_hwcf, conv_3d_ndhwc_dhwcf) as LinalgNamedStructuredOps.yaml's `static_indexing_maps`, their symbols bound by the
  `strides` and `dilations` attributes (`index_attr_map`, `default_indices`); `linalg.index`; `linalg.pack` and `linalg.unpack`
  (LinalgRelayoutOps.td: the outer dimensions permuted by `outer_dims_perm`, the inner tiles of `inner_dims_pos`, static or dynamic,
  pack's padding past the source's end);
- llvm: constants, `call` (the module's functions or the runtime utilities), `return`, undef/poison/zero, `insertelement`,
  `extractelement`, `shufflevector`, `insertvalue`, `extractvalue`, the vector reductions (`fadd` and `fmul` ordered from their
  start value), `matrix.multiply` and `matrix.transpose` (column-major, or row-major with the runner's
  `-matrix-default-layout=row-major`), the integer and float arithmetic as arith's.

`vector.print` prints as VectorToSCF's DecomposePrintOpConversion and VectorToLLVM's VectorPrintOpConversion lower it: `( `,
`, `, ` )` per dimension (a 0-d vector as `( x )`), then the op's punctuation (none when it prints a string); integers below 64
bits sign-extended (i1 and unsigned ones zero-extended), index unsigned, f32 and f64 by printF32/printF64 (`%g`, a negative NaN as
`-nan`), f16 and bf16 through float.

## 3. The runtime utilities (`runtime.go`)

Ports of `mlir/lib/ExecutionEngine/CRunnerUtils.cpp`, `RunnerUtils.cpp` and their headers at llvmorg-23.1.5: `printI64`,
`printU64`, `printF32`, `printF64`, `printF16`, `printBF16`, `printOpen`, `printClose`, `printComma`, `printNewline`,
`printString` (vector.print's strings), `printFlops` (stderr), `rtclock`, `nanoTime`; `printMemref*` (the unranked
`printMemref{I8,I16,I32,I64,F16,BF16,F32,F64,Ind,C32,C64}` and the ranked `_mlir_ciface_printMemref{N}d*`):
`impl::printMemRef`'s header (`Unranked Memref base@ = 0x... rank = R offset = O sizes = [...] strides = [...] data = `) and
MemRefDataPrinter's layout (printFirst, print, printLast, the indentation by rank, a rank-0 memref in brackets), the elements as
std::ostream writes them (int8 as a char, the floats as `%g`, complex as `(re,im)`); `printMemrefShape*`; `verifyMemRef*`
(`impl::verifyMemRef`: the shapes, then the elements with the relative tolerances 1e-12 for f64 and 1e-6 for f32, at most ten
reports on stderr, the count of errors). `base@` prints a deterministic address of mliri's own allocator (64-byte steps from
`0x55c0d0000000`): the tests match it with a regex. A float's `%g` is C's (glibc's), written out in `FormatG`.

## 4. The pipeline's semantics

A RUN line's mlir-opt passes are skipped; where a pass gives the program a semantics it does not have alone, the harness maps it:

| pass | taken as |
|---|---|
| `-test-cf-assert` | the driver's `--assert-no-abort`: `cf.assert` prints its message (as `puts`) and goes on; without it a failed assert prints and aborts (exit 134) |
| runner `-matrix-default-layout=row-major` | the driver's `--matrix-row-major` |
| `-generate-runtime-verification` | the driver's `--runtime-verification TABLE` (below) |
| `-test-math-polynomial-approximation`, `math-expand-ops` (a pass of its own or a `-pass-pipeline`'s leading passes) | run on the forms at prepare (§18): `arbace.mlir.math-approx`, `arbace.mlir.math-expand` on the shared greedy driver; `enable-avx2` refused (x86.avx.rsqrt), the pass skipped |
| `-test-arith-emulate-wide-int` | nothing to do (the emulation keeps the values), but a CHECK prefix that checks the emulated representation is `:pipeline-representation` (by design) |

### The runtime verification (N2)

`-generate-runtime-verification` (mlir/lib/Transforms/GenerateRuntimeVerification.cpp at the pin) walks the module, and before
each op that implements `RuntimeVerifiableOpInterface` (mlir/include/mlir/Interfaces/RuntimeVerifiableOpInterface.td) inserts its
external model's checks, each a `cf.assert` whose message `DefaultErrMsgGenerator` writes: `ERROR: Runtime op verification
failed`, the op printed (verbose level 1, the default: `Operation::print` with `elideLargeElementsAttrs(16)`, `skipRegions`,
`useLocalScope`; level 0 leaves it out), `^ ` and the check's message, `Location: ` and the op's location. mliri runs the same
checks before the op, in the same order:

- the checks are Go, ports of the three external models: mlir/lib/Dialect/MemRef/Transforms/RuntimeOpVerification.cpp
  (assume_alignment, atomic_rmw, cast with its rank, sizes, offset and strides, copy, dim, expand_shape, generic_atomic_rmw,
  load, store, subview with its offsets and last positions), mlir/lib/Dialect/Tensor/Transforms/RuntimeOpVerification.cpp
  (cast, dim, extract, extract_slice, insert) and mlir/lib/Dialect/Linalg/Transforms/RuntimeOpVerification.cpp (every structured
  op: the loop ranges from the operands' shapes, then each operand's indexing map at the first and last iteration, never
  negative, its largest value plus one equal to the dimension, at most it for a map result that is not a lone dimension);
  `go/arbace/mliri/rv.ae`;
- the op's text and location are Arbace's, not the driver's: `arbace.mlir.mliri/rv-table` prints each such op with repr/mlir's
  canonical printer (`arbace.repr.mlir.asmprinter/print-top` with `:local-scope?`, `:skip-regions?` and `:elide-elements 16`,
  the module's names as `AsmState` numbers them, `rename`) and its location as the parser gives it (`add-locs`:
  `loc("PATH":LINE:COL)`, PATH the test file as lit names it), into the side table `gen/NAME.rv.tsv` (`INDEX`, `NAME`, the text,
  the location; `\\`, `\t` and `\n` escaped), INDEX the op's place in the module's pre-order walk of the generic print; the
  driver's `--runtime-verification TABLE` (`--rv-verbose N` for the pass's `verbose-level`) attaches each row's checks to the
  op at that index and refuses a table whose names are not the module's; the :beside check holds the walk (§1), so the indices
  are Arbace's;
- a failed check is a failed `cf.assert` (`-test-cf-assert`: the message by `puts`, then on), and the op runs after it as the
  lowered program would, undefined: mliri lets it run and, where its access faults (exit 1), gives its results zeros (the
  tests print nothing of them);
- two driver changes the tests needed: `builtin.unrealized_conversion_cast` of an LLVM memref descriptor to a memref (the
  aligned pointer's buffer, found by its address when it was made of an integer: the buffers are registered by address), and
  slots for results an op has but its text does not bind (`memref.load %m[%i] : memref<1xf32>` with no `%x =`).

All 27 runs pass (MemRef 20 of 20, Tensor 8 of 8, Linalg's runtime-verification.mlir); the class `:runtime-verification` is gone.
Its controls: `:no-rv` (the run without the checks must fail: load's and Linalg's), `:rv-mutate` (the side table with one text
changed must fail: subview's sizes, tensor.cast's name), a `:swap-check` (load's output against store's CHECK lines) and
`:walk-mutate` (the driver's walk with one op's name changed must differ from Arbace's).

### The floats (N2)

Every builtin float type runs: the driver's table `Semantics` (`go/arbace/mliri/apfloat.ae`) is APFloat's `fltSemantics`
(llvm/lib/Support/APFloat.cpp:71-118 at the pin, extracted from the pinned tarball): the exponent range, the precision, the
width, the non-finite behaviour (IEEE, NaN only, finite only), the NaN encoding (IEEE, all ones, negative zero), and whether
the type has a zero, a sign, denormals, an explicit integer bit. A value is a float64 (exact for every type but f80 and
f128, which are refused, §19); its bits decode as `initFromIEEEAPInt` does, and a value converts to a type as
`IEEEFloat::convert` with `rmNearestTiesToEven` does (`normalize`'s rounding, `handleOverflow`: an infinity, a NaN where the
type has none, the largest finite value where it has neither; the all-ones NaN pattern an overflow, but at a precision of one,
`isSignificandAllOnes`; zeros canonicalized, `makeSmallestNormalized` where there is no zero; a NaN's payload kept, a
signaling one made quiet, the negative-zero encoding's NaN converted to a positive one). An operation on a type narrower than
f64 runs in float64 and rounds once: for +, -, *, /, sqrt and the remainder that is the correctly rounded result (53 bits are
at least 2p+2 for every such type); `math.fma` is computed exactly (a rational) and rounded once, as `fusedMultiplyAdd`;
`arith.sitofp`/`uitofp` round the integer once (`convertFromAPInt`). `vector.print` of a type other than f16, bf16, f32 and f64
is `printApFloat` (mlir/lib/ExecutionEngine/APFloatWrappers.cpp:83: the value as a double, `%lg`), as VectorToLLVM's
`emitScalarPrint` lowers it. `arith.flush_denormals` and `math.isnormal` ask the table (`isDenormal`). A float literal is read
as MLIR's parser reads it (`parseFloatFromLiteral`: the text as a double, then converted to the type), for f32 too (before N2
f32 was read correctly rounded from the decimal: the same values on the corpus).

The :beside check holds the table to Arbace's: `mliridriver semantics` prints it, and each type's row (`semantics:TYPE`)
passes when its fields are `arbace.repr.mlir.apfloat/table`' (every builtin type; since L2's unification at the
merge, the printer's and the bytecode's one table): 18 of 18. Beside it the values: for each type of at most 8 bits
(11 types) `mliridriver floats TYPE` prints every bit pattern as a double and a set of probes (each value, its neighbours,
the midpoints and theirs, zeros, the far ranges, infinities and NaNs where the type has them) converted to the type, and
`floats:TYPE` passes when each line is apfloat's `convert-bits`'s, a NaN against a NaN: 11 of 11. The NaNs' own bits
are rows of their own (`floats-nan:TYPE`): 11 of 11 since N3. Until N3, 7 were the class `:arbace-apfloat-nan`: Arbace's
`convert` made every NaN the canonical quiet one with the source's sign, where APFloat keeps the payload and makes the FNUZ NaN
positive. N3 fixed it at the source, `arbace.repr.mlir.apfloat`'s `convert-nan` (IEEEFloat::convert, APFloat.cpp:2450-2560 at
the pin): the payload shifted by the precisions' difference (`shiftRight` on a narrowing, not from a NaN-only type;
`tcShiftLeft` on an extension), to a NaN-only type `makeNaN(false, sign)`, from the negative-zero encoding to another
`makeNaN(false, false)`, x87's integer bit set, a signaling NaN made quiet (`makeQuiet`), the trailing significand masked as
`convertIEEEFloatToAPInt` does; the class is gone. Its only other caller, `parse-literal`, converts a double read from a
decimal, never a NaN, so the printer's and the bytecode's results cannot move (§5). The driver's `d` lines are now
`convertToDouble`'s bits (`toF64Bits`), which `printApFloat` prints too: f8E8M0FNU's NaN, whose significand is the integer
bit alone (initFromIEEEAPInt sets it, APFloat.cpp:3746-3751), lands on double's integer bit and is cleared by the bit
layout, so it converts to +Inf's bits at the pin, as both sides now give (the row `floats:f8E8M0FNU` passes on that line
either way; before, both gave the quiet NaN). The negative control `floats-nan-canonical-rule` (§6) judges the same lines
with the old rule (`canonical-nan-convert`, kept in mliri for it): 7 types' rows must fail, and do. Two bugs of the driver's
first table the check found: the all-ones overflow rule applied at a precision of one (f8E8M0FNU's 2^127 made a NaN), and
the finite-only types' NaN and infinity probes (APFloat's `llvm_unreachable`: taken out of the probes).

The six runs pass: Arith's and Math's `test-apfloat-emulation*.mlir` (`--convert-arith-to-apfloat`,
`--convert-math-to-apfloat`: the pipeline skipped, the ops run with APFloat's semantics at the program's own level) and
`test-arith-expand-truncf-extf.mlir` (f4E2M1FN's truncf and extf; `--arith-expand="include-f4e2m1=true"`'s lowering
gives APFloat's conversion on its cases).

### Linalg's YAML ops (N2)

A named op's body is its region in the generic print (repr/mlir builds it from mlir/linalg-named-ops.edn's assignments, as
the generated regionBuilder does); what the print does not hold is a YAML op's indexing maps and index attributes. Before N2
the driver restated the maps of mmt4d and six convolutions in Go; since N2 none is restated: `arbace.mlir.mliri/linalg-yaml-table`
reads the pinned LinalgNamedStructuredOps.yaml through `arbace.mlir.linalg-yaml/read-configs` (the reader that made
mlir/linalg-named-ops.edn, whose sha256 of the YAML it requires, and whose ops it requires to name each op) and writes
`WORK/linalg-yaml.tsv`, a line per op whose maps are not rank-polymorphic (57 of the YAML's 81: every convolution,
depthwise convolution, pooling, quantized and mmt4d op, matvec, vecmat, dot, fill_rng_2d...; the elementwise ones'
`affine_map<() -> ()>` stay the driver's, built for the operands' rank): its static indexing maps as the YAML writes them and
each index attribute's symbols (its index_attr_map) and default_indices. Every run gets it (`--linalg-yaml`); the driver runs
any op the table names as a structured op. The :beside check's `linalg-yaml` row holds it: `mliridriver linalg-yaml TABLE`
prints the table as the driver parsed it (its maps by its own printer), byte for byte Arbace's. The YAML ops beyond the
Integration tests' top level (their tests are in Linalg/CPU/ArmSVE and SparseTensor/CPU) are run by mliri's own test,
`test/mlir/mliri-own/yaml-ops.mlir` (listed in test/mlir/mliri-files.txt as `@` and its path in the checkout):
pooling_nhwc_max, pooling_nhwc_sum with strides, depthwise_conv_1d_nwc_wc and quantized_matmul against values computed by
hand. Controls: `:no-yaml` (a convolution's run without the table must fail), `:yaml-mutate` (the depthwise map shifted must
fail), `:break` on pooling_nhwc_max and quantized_matmul, `:yaml-echo-mutate` (mmt4d's map in the driver's print changed must
differ).

### fma, and the ArmSVE tests at a fixed vscale (N3)

`vector.fma` rounds once, as `math.fma` does since N2: each lane's a*b+c computed exactly and rounded to the element type
(`fmaExact`: f64's by Go's `math.FMA`, correctly rounded; a narrower type's the exact rational rounded once). Before N3 the
lanes were float64's FMA rounded again to the type, which is double rounding: mliri's own `test/mlir/mliri-own/fma.mlir`
holds an f32 case computed by hand where it is wrong (a = 2^-8 (1 + 2^-15), b = 2^-8 (1 - 2^-15), c = 256 + 2^-15: a*b + c =
256 + 3*2^-16 - 2^-46, once rounded 256 + 2^-15; through float64 the midpoint 256 + 3*2^-16, then a tie to even, 256 +
2^-14) and an f64 case whose fused result differs from the product rounded first (a = 1 + 2^-30, b = 1 - 2^-30, c = -1:
-2^-60, not 0). Its negative control `fma-twice` runs it with `--fma-twice` (the old rule) and must fail.

`Integration/Dialect/Linalg/CPU/ArmSVE` (8 files, 13 runs) joins the list. Their runner is `%mcr_aarch64_cmd`, which
mliri's `runner-substitutions` takes as the pin's mlir/test/Integration/lit.local.cfg makes it (configure_aarch64_mcr_cmd:
`mlir-runner`, an emulator before it only when the build names one). Their pipelines (`-transform-interpreter` with
scalable `vector_sizes`, `-arm-sve-legalize-vector-storage`, `-convert-vector-to-llvm="enable-arm-sve"`) are skipped as
every pipeline is; the programs themselves hold no scalable vector type, only `vector.vscale`, which the driver gives a fixed
value: 4 at the start since N12 (512-bit vectors, 633-N9 (b), §15; 1 before, SVE's minimum, 128-bit vectors; `--vscale N`
another), changed by `setArmVLBits` as
ArmRunnerUtils.cpp's setArmVectorLength does at the pin (a power of two from 128 to 2048 bits, else its message and abort;
vscale = bits / 128): pack-scalable-inner-tile.mlir and pack-unpack-scalable-inner-tile.mlir set 256 bits and print tiles
of 2 x 8 rows. The negative control `break-vscale` breaks `vector.vscale` on the first and must fail. Two driver bugs the
files found: `linalg.reduce`, `linalg.map`, `linalg.transpose` and `linalg.broadcast` carry no operandSegmentSizes (reduce
is SameVariadicOperandSize; the others have one init), and the driver took all their operands as inputs (reduce_1d's and
reduce_2d's crash); now `unsegmented` splits them after LinalgStructuredOps.td. 12 of the 13 runs pass; 1d-depthwise-conv.mlir
reads a tensor.empty's undefined contents (the class `:undefined-contents`, by design, §5).

### Scalable vectors (N4)

`Integration/Dialect/Vector/CPU/ArmSVE` (9 files, 12 runs) joins the list; unlike Linalg/CPU/ArmSVE's, its programs hold scalable
vector types themselves (`vector<[2]xi64>`, `vector<[4]x8xi8>`, `vector<[32]xi8>`), masks of them and SVE's masked arithmetic.

**DECISION 633-N4 (a): a scalable dimension `[N]` holds N × vscale elements, vscale the run's (633-N3 (a): 1 at the start,
4 since N12 by 633-N9 (b), §15; `--vscale N` another, `setArmVLBits` changes it during the run).** The shape is taken at each use of the type (`vshape`,
`numElems`: vector.print, broadcast, constants, masks, loads and stores), so a program that calls `setArmVLBits(256)` then
works on vectors twice as long, as on the hardware; a value made before the change keeps its lanes (SVE leaves such a value
undefined; no test holds one across a change). The positions that are scalable scale with it: `vector.scalable.extract` and
`insert`'s `pos` (VectorOps.td: a multiple of the sub-vector's minimum, times vscale when it is scalable, as
`llvm.vector.extract`), `vector.constant_mask`'s sizes on a scalable dimension (its verifier allows 0 or the whole minimum: none
or every lane). New ops: `llvm.intr.vscale`, `llvm.intr.stepvector` (0, 1, ... as `vector.step`), `vector.scalable.extract`
and `insert`, and ArmSVE.td's `arm_sve.masked.{addi,subi,muli,divi_signed,divi_unsigned,addf,subf,mulf,divf}` (the operation
on the active lanes, "inactive lanes will keep the value of the first operand"; the divisions are SVE's SDIV and UDIV, which
give 0 for a zero divisor and wrap the signed minimum divided by -1). Justified by the CHECK lines of
transfer-read-scalable-non-trailing.mlir (one run reads a `[4]x8` tile at 128 bits, 16 bytes per printed half, then at 256
bits, 32: before N4 the second read printed the first half's rows), test-scalable-deinterleave.mlir (`setArmVLBits(256)`, then
`llvm.intr.stepvector`), vector-contract-bfmmla.mlir and vector-contract-i8mm.mlir (each contraction at 128 and 256 bits in one
run): 12 of 12 pass, and Linalg/CPU/ArmSVE's 12 of 13 still. No program holds another SVE intrinsic (the contractions'
`smmla`, `bfmmla` are the pipeline's lowering of `vector.contract`, which mliri runs as written); none is classed. Controls:
`scalable-unscaled` (`--scalable-unscaled`, the rule before N4: every scalable dimension at its minimum) must fail
transfer-read-scalable-non-trailing.mlir, `break-create-mask-scalable` (`--break vector.create_mask`) sve.mlir's scalable
masked addition.

### complex (N4)

**DECISION 633-N4 (b): every complex op is computed as -convert-complex-to-standard lowers it at the pin**
(`mlir/lib/Conversion/ComplexToStandard/ComplexToStandard.cpp`, `ComplexCommon/DivisionConverter.cpp`): each pattern's arith
and math ops in its order on the element type, each rounded to it, over mliri's own kernels (the math ops' libm functions, f32's
own where libm has one), with the pattern's selects: `computeAbs` (max · sqrt(1 + (min/max)^2), its square root and reciprocal
square root forms, `min` when the result is NaN); exp with StableHLO's two cases (exp(x/2) · cos y · exp(x/2) when exp(x)
overflows, a zero imaginary part when y is 0); expm1 with cephes' cosm1 polynomial (fmas, the cut at (π/4)^2 = 0.61685); log
(log |z|, atan2); log1p after the larger part; sin and cos from 0.5·e^y and 0.5/e^y; sqrt (ACM 363717.363780) and rsqrt with
their infinities, NaNs and zeros; sign; tanh from expm1(±2x) with its overflow limit ±1, tan as -i tanh(-y + ix); atan2,
pow and powi made of the other ops' patterns as the conversion makes them (powi through sitofp); mul with `fastmath<contract>`
as two fmas; eq and neq as oeq-and and une-or. `complex.div` is Smith's range reduction with its three special cases, the
pass's default `complex-range=improved`; `--complex-range basic` gives the algebraic formula (convert-complex-to-llvm's default).
The math functions are the C library's, as `-convert-math-to-libm` makes them: a pipeline whose `-convert-math-to-llvm` runs
first computes `math.expm1` as exp(x) - 1 and `math.log1p` as log(1 + x) (MathToLLVM.cpp), which mliri does not follow (§7).
Proof: Complex/CPU/correctness.mlir (1 run) passes still, and mliri's own `test/mlir/mliri-own/complex.mlir` (1 run, its
pipeline `-convert-complex-to-standard -convert-math-to-libm -test-lower-to-llvm`) holds the range handling, computed by hand
(CPython's cmath for the mathematical values, decimal for exp(710)): exp(710 + iπ/4) = 1.57967e+308 in both parts (exp(710)
overflows), expm1(1e-15) and log1p(1e-15) = 1e-15 (exp(z) - 1 and log(1 + z): 1.11022e-15), tanh(400 + i) = (1, 0) and
tan(1 + 400i) = (0, 1) (sinh/cosh: inf/inf), (1e300 + 1e300i) / itself = (1, 0) (the algebraic formula: nan), sqrt(-4) and
(1 + i)^2 with the formula's 1.22465e-16 real part (2 cos(π/2)), f32's sqrt(-4) with -8.74228e-08, and the other ops on
ordinary values. Controls: `complex-naive` (`--complex-naive`: Go's math/cmplx, the formulas before N4) and
`complex-range-basic` must fail it.

### Async/CPU, and the order of what runs in parallel (N4)

`Integration/Dialect/Async/CPU` (4 files, 11 runs) joins the list: test-async-parallel-for-1d.mlir and -2d.mlir and two
microbenchmarks. Their programs hold no async op: the RUN lines' `-async-parallel-for` turns each `scf.parallel` into blocks
dispatched by `async.execute` into the runtime's thread pool (`-async-to-async-runtime`, AsyncRuntime.cpp), and mliri runs the
`scf.parallel` itself.

**DECISION 633-N4 (c): what the program runs in parallel, mliri runs one task after another, each to its end, the submitting
code first: scf.parallel's iterations in the lexicographic order of their induction variables; when async.execute is read, its
body queued at the execute and the queue run in submission order (FIFO, as AsyncRuntime.cpp's thread pool takes its tasks)
whenever the code waits on a token, value or group not yet available, and before the entry returns.** This is a single worker
that starts when the caller blocks, one of the interleavings AsyncRuntime.cpp allows (mlirAsyncRuntimeExecute hands the body to
the pool and the caller goes on; mlirAsyncRuntimeAwaitToken blocks it). It agrees with the source order on async-parallel-for's
sequential dispatch (`async-dispatch=false`: the caller launches blocks 1 to n-1 in a loop, runs block 0 itself, then awaits the
group: 0, 1, ..., n-1). Justified by the CHECK lines: the Async/CPU files print each memref after a loop nest whose iterations
write disjoint elements ("verify that we process each element of the iteration space once"), so they hold any order that runs
every iteration once (the default `async-dispatch=true`'s halving dispatch orders the blocks otherwise, unseen);
`mlir-runner/async.mlir` (outside Integration, below) prints the memref's state in program order, [1, 0, 0, 0]
before the outer execute, [1, 2, 0, 0] in its body, the no-op body's thread id before the inner body's [1, 2, 3, 0] (the inner
depends on the no-op's token), [1, 2, 3, 4] after the inner await and again in main after the outer's, which this order gives
(main reaches its await, the outer body runs; it awaits the inner, the queue runs the no-op then the inner), as would running each
body at its execute; an order that lets a caller pass an await before the body ran fails main's last line. The thread ids are
FileCheck variables (`[[THREAD0:.*]]`, main's `[[MAIN]]` matched twice), so one id for every task matches. All 11 runs pass; the
control `parallel-twice` (`--parallel-twice`: each iteration's body run twice, a dispatcher that launches a block twice) must
fail test-async-parallel-for-1d.mlir.

The ops themselves (`async.execute`, `await`, `create_group`, `add_to_group`, `await_all`, `async.func`, `call`, `return`,
`runtime.await`, `runtime.is_error`) are in the five `mlir-runner/async*.mlir` files, outside Integration, which repr/mlir reads
since P's merge (mlir2-1208 d4edd53d5: Async.cpp's ExecuteOp and FuncOp parsers, `custom<AwaitResultType>`); they join the list
(5 runs, all pass; `ops_async.go`), as `-async-to-async-runtime`, `-async-func-to-async-runtime` and AsyncRuntime.cpp make them:
a token or value is available or not, in the error state or not; a group (`create_group N`) is available when N tokens were
added and all are, in the error state when one is; `add_to_group` gives the token's rank. In DECISION (c)'s order an execute's
body is queued with the frame's values as they are at the execute (its captures), and when the code waits, the first queued task
whose dependencies and operands are available runs (a task whose dependency is a task suspended further up, waiting itself, is
passed over, as a pool's worker takes another task; none runnable is a deadlock, a failure); an `async.func` runs at its
`async.call`, in the caller, since its coroutine starts there and suspends only at an await, which the queue satisfies. The
error state, after AsyncToAsyncRuntime.cpp: in a coroutine (an execute's or an async.func's body, not the functions it calls) a
failed `cf.assert` ends it with its token and values in the error state, without the message (AssertOpLowering branches to the
coroutine's set-error block), an await of an operand in the error state likewise, and a task whose dependency or operand is in
the error state does not run its body; outside a coroutine such an await is cf.assert's "Awaited async operand is in error
state". `mlirAsyncRuntimePrintCurrentThreadId` prints `Current thread id: 1` on the caller's thread and `2` in a queued task
(the worker), FileCheck variables in async.mlir and async-group.mlir. The control `async-no-wait` (`--async-no-wait`: an await
goes on without running the queue, the tasks run when the entry returns) must fail async.mlir: main's last print is [1, 0, 0, 0].

### tosa.max_pool2d (N4)

Tosa/CPU's one file, test-maxpool-dynamic.mlir, reads since P's merge (tosa's C++ syntax). Its pipeline is
`tosa-infer-shapes,tosa-to-linalg-named,tosa-to-linalg,tosa-to-arith`; mliri runs `tosa.max_pool2d` as MaxPool2dConverter
(TosaToLinalgNamed.cpp at the pin) lowers it (`ops_tosa.go`): the NHWC input padded by `pad` [top, bottom, left, right] with the
initial value, the output filled with it, then `linalg.pooling_nhwc_max` (`_unsigned` for an unsigned element) with `kernel`,
`stride` and dilation 1, each output element the maximum of the initial value and its window in the window's order
(arith.maximumf, NaN propagating; `nan_mode = IGNORE` keeps the accumulator for a NaN input, the converter's compare and select).
The initial value is APFloat::getLargest's negative for a float, 0 for an unsigned integer, the signed minimum for a signless
one. The static and the dynamic shapes give the same 16 values (1 of 1 run); the control `break-max-pool2d` must fail it.

### The target families (N4)

Vector/CPU/ArmNeon (2 files, 2 runs: both pass), Vector/CPU/ArmSME (15 files, 23 runs: 1 passes), Linalg/CPU/ArmSME (6 files, 6
runs: 2 pass), Vector/CPU/X86 (6 files: 3 unread at x86.avx512's formats, 3 without a run of mliri's) and its AMX (7 files, no
run), LLVMIR/CPU/X86 (2 files, 2 runs) join the list. **DECISION 633-N4 (d): what needs the target's own state or intrinsics
is the class `:target-intrinsics` (deferred), not emulated in N4:** ArmSME's 26 failing runs need SME's streaming mode (its own
vector length, `setArmSVLBits` and `arm_sme.streaming_vl`, vscale in a streaming function being SVL / 128; which functions are
streaming is the pipeline's `-enable-arm-streaming`), its tiles (a vector of two scalable dimensions printed row by row,
VectorToArmSME.cpp's VectorPrintToArmSMELowering: the FileCheck failures "is on the same line as previous match") and
`vector.mask` around `vector.outerproduct`; X86's runs are `mlir-translate | %lli` on the LLVM IR (AMX needs Sapphire Rapids
or Intel SDE), no mlir-runner, and LLVMIR/CPU/X86's two are `llvm.inline_asm` of x86 assembly. None is small: 38 rows (28 runs
and the 10 files without a run), §5. Since N7 (§10) the tiles' print and vector.mask are mliri's: 9 of ArmSME's runs left the
class, the streaming vector length's 17 are in it. Since N8 (§11) the streaming mode and its vector length are mliri's: 16 of
those 17 left the class, load-store-128-bit-tile.mlir#8 stays (633-N8 (c)).

### SparseTensor (N5)

`Integration/Dialect/SparseTensor/CPU` joins the list: 104 files, 380 runs (each RUN line a variant of one program: the runtime
library on and off, vector lengths, `%{run_sve}`). mliri runs a program with encoded tensors at its own level, as the
sparsifier's code computes it (`sparse.go`, `ops_sparse.go`, `sparse_io.go`, `sparse_kernel.go`), the stored set included,
since `sparse_tensor.print`'s CHECK lines check the storage (§8, the survey).

**SP1, the storage** (`sparse.go`; ExecutionEngine/SparseTensor/Storage.h, SparseTensorType.h and SparseTensorDialect.cpp at the
pin). A value of an encoded type is its storage: each level's positions and coordinates, the values, the dimension and level
sizes. `#sparse_tensor.encoding` is parsed from the attribute's text: `map` with its level expressions (`d`, `d floordiv k`, `d
mod k`: the block maps, lvlToDim their inverse), the level types `dense`, `batch`, `compressed`, `loose_compressed`, `singleton`,
`structured[n, m]` with `nonunique`, `nonordered` and `soa`, `posWidth`, `crdWidth`, `explicitVal`, `implicitVal`, and the
dimension slices `#sparse_tensor<slice(offset, size, stride)>`. A tensor is built from its entries in level order (a stable sort,
none for a nonordered level) by a port of SparseTensorStorage's `fromCOO` (`appendCrd`, `finalizeSegment`: a dense level's
positions implicit, compressed's and loose_compressed's segments, singleton's coordinates, n:m's blocks of N). Batch levels keep
one storage per batch (each batch's lengths, printed nested). Insertions (`tensor.insert`) are pending until `sparse_tensor.load`
or a read finishes them, as the sparsifier's insertion code orders them. The ops: `convert` (dense to sparse stores the nonzeros,
genIsNonzero's test: a float compared `une`, so a NaN is stored and -0.0 is not; a sparse source or a `sparse<...>` constant
stores every listed entry, explicit zeros included; sparse to dense writes the entries over zeros; element types cast as genCast),
`print` (PrintRewriter's format: `nse`, `dim`, `lvl`, each field in foreachField's order, an AoS COO segment's coordinates
interleaved at its start level, batches nested, complex values as `( re, im )`), `load`, `number_of_entries`,
`has_runtime_library` (true unless the pipeline's `enable-runtime-library=false`: the harness passes `--sparse-codegen`),
`values`, `positions`, `coordinates`, `lvl`, `reinterpret_map`, `foreach` (the stored entries in level order; over a dense tensor
every element in the order its map gives; over a `sparse<...>` constant its listed entries sorted), `concatenate` (a non-dense
result keeps the nonzeros), `assemble` and `disassemble` (per batch; an AoS COO's coordinates deinterleaved; n:m's coordinate
count), `sort` (SparseBufferRewriting.cpp's algorithms ported one by one: insertion sort, quick sort with its pivot choice, heap
sort and the hybrid with its depth limit; `perm_map`, `ny`, the jointly sorted buffers; unsigned compares), `push_back` (the
capacity doubled until it fits); and the tensor ops on encoded tensors: `tensor.dim`, `empty`, `cast`, `extract`, `insert`,
`collapse_shape`, `expand_shape`, `reshape` (the entries' coordinates relinearized), `extract_slice` (the entries in the slice at
the slice's coordinates), `pad` (the entries moved by the low padding; the padding value must be zero),
`bufferization.alloc_tensor` with and without `copy`, `dealloc_tensor`.

**SP2, the inputs** (`sparse_io.go`; File.cpp, File.h and MapRef at the pin). `sparse_tensor.new` reads Matrix Market's
coordinate files (`real`, `integer`, `complex`, `pattern`; `general` and `symmetric`, whose entries are read as listed:
the reader at the pin records the property and mirrors nothing) and
the extended FROSTT format, with SparseTensorReader's checks (the element kind against the file's, the sizes against a static
type) and its stable sort into level order. The file is `getTensorFilename(i)`, the environment's `TENSOR{i}`: the harness
(`arbace.mlir.mliri`) passes the runner stage's environment prefix (`env TENSOR0="%mlir_src_dir/test/Integration/data/wide.mtx"
...`, lit's `%mlir_src_dir` the source tree) as `--env NAME=VALUE`; a name not set is the runtime's message and exit 1.
CRunnerUtils' `rtsrand`, `rtrand` and `shuffle`: **DECISION 633-N5 (b): `rtsrand` is std::mt19937 exactly (its standard
seeding) and `rtrand` libstdc++'s uniform_int_distribution (Lemire's nearly divisionless method for a range below 2^32);
`shuffle` is a Fisher-Yates shuffle on that generator, not std::shuffle's own draws:** the one test that uses them
(sparse_generate.mlir) prints only the number of entries the shuffled coordinates make, which any permutation gives; std::shuffle's
draws are the library's, not the C++ standard's.

**SP3, the kernels** (`sparse_kernel.go`; Merger.cpp, Sparsification.cpp, CodegenEnv.cpp and SparseTensorRewriting.cpp at the
pin). A structured op with an encoded operand or result is a sparsifier kernel. **DECISION 633-N5 (a): mliri evaluates the
kernel at every point of its iteration space with the presence of each value, the semantics of Merger's lattices, not the
loops the sparsifier generates:** a sparse operand's value is present where stored; a dense operand's, an invariant's and an
index's everywhere; a conjunction (mulf, muli, andi, divisions by an invariant, shifts, a dense op) where all its operands
are; a disjunction (addf, addi, subf, subi, ori, xori, complex.add, complex.sub) where one is, a one-sided point computing that
side alone (subtraction's right side negated); a comparison where one is, the other read as zero; `sparse_tensor.unary`,
`binary`, `reduce` and `select` by their regions (an empty region: absent; `left_identity`, `right_identity`). A point whose
yield is absent, or only the output's own read, is not visited: a dense output keeps its value if the payload uses the
output's argument and is zero otherwise (Sparsification.cpp's `genBuffers` fills it; before 2026-12-22 mliri kept it always), a
sparse output stores nothing, and from inputs none of which is encoded, without a reduction loop, what is not zero alone
(`genInsertionStore`). Of equal coordinates at a last level that is not unique a kernel, `foreach` and a conversion see the first
(SparseTensorIterator.cpp's `DedupIterator`); a position or a coordinate past its width stops the run (`checkOverflowCast`), as
`foreach`'s `order` on a tensor that is not a sparse constant does (`ForeachRewriter`, unreachable there). A sparse output that materializes in the kernel (`tensor.empty`, `alloc_tensor` without `copy`) reads as zero, a
custom reduction's identity, until written; another keeps its stored set. Before it, the pre-sparsification rewrites mliri
applies as the pass does: FoldInvariantYield (a zero yielded into a materializing sparse output stores nothing),
GenSemiRingSelect (an `arith.select` of two block arguments on a dense or invariant condition: present where either side is,
the other zero), GenSemiRingReduction (a sparse input's prod, and, min or max reduction feeds the implicit zeros in), and the
scalarized custom reduction (a `sparse_tensor.reduce` of the output's read under reduction loops starts each output point at
its identity, not the output's value). The stored set is the lattices' because each lattice point is a conjunction of
presences the point's evaluation decides, and optimizeSet's straightforward copy is the "only the output's read" state;
the values are the same scalar ops. What differs is the order of a reduction: mliri reduces in the iteration space's
lexicographic order, the sparsifier in its loops' order (§7).

Measured by hand after each stage (the dev driver on the 380 runs, each output checked by the oracle's FileCheck 23.1.7;
`date -u` of each list): before N5, 4 pass; SP1's storage, convert, print and the tensor ops 72 (13:05:47Z), with concatenate,
assemble, sort and push_back 96 (13:08:58Z), with the batch levels and foreach over constants 104 (13:11:38Z); SP2 108
(13:14:23Z: most of `getTensorFilename`'s 49 runs go on to a kernel); SP3's kernels 352 (13:18:56Z), with the
pre-sparsification rewrites, `tensor.pad` and the slices 380 (13:26:42Z).

## 5. Results (2026-12-08, N5: SparseTensor/CPU; on mlir2-1208 at c188b9418)

`bin/repr-mlir eval` (`make mlir-eval`; one guarded process; the driver's light build 1.4 s warm; the record at N5 13:30:34Z to
13:32:06Z): the 289 files of `test/mlir/mliri-files.txt` (the top level of Integration/Dialect's Arith/CPU, Complex/CPU,
ControlFlow, LLVMIR/CPU, Linalg/CPU, Math/CPU, MemRef, Standard/CPU, Tensor, Tosa/CPU and Vector/CPU: 118; Linalg/CPU/ArmSVE: 8;
since N4 Vector/CPU/ArmSVE: 9, Async/CPU: 4, the target families: 38, mlir-runner's async files: 5; since N5 SparseTensor/CPU:
104; mliri's own yaml-ops.mlir, fma.mlir and complex.mlir), 286 read by repr/mlir, 619 runs, **588 pass**, 31 fail, every
non-pass in a class (28 runs and 10 files without a run `:target-intrinsics`, deferred; 3 by design; 3 files unread); the
:beside check 286 of 286 (its walks too); beside it 41 of 41: the Linalg YAML table 1 of 1, the float semantics 18 of 18, values
11 of 11, NaN bits 11 of 11. By family (runs passing / runs; files unread):

| family | runs | unread files |
|---|---|---|
| Arith/CPU | 30 / 31 | 0 |
| Complex/CPU | 1 / 1 | 0 |
| ControlFlow | 1 / 1 | 0 |
| LLVMIR/CPU | 3 / 3 | 0 |
| Linalg/CPU | 29 / 30 | 0 |
| Linalg/CPU/ArmSVE | 12 / 13 | 0 |
| Math/CPU | 5 / 5 | 0 |
| MemRef | 20 / 20 | 0 |
| Standard/CPU | 3 / 3 | 0 |
| Tensor | 8 / 8 | 0 |
| Tosa/CPU | 1 / 1 | 0 |
| Vector/CPU | 59 / 59 | 0 |
| Vector/CPU/ArmSVE (N4) | 12 / 12 | 0 |
| Async/CPU (N4) | 11 / 11 | 0 |
| Vector/CPU/ArmNeon (N4) | 2 / 2 | 0 |
| Vector/CPU/ArmSME (N4) | 1 / 23 | 0 |
| Linalg/CPU/ArmSME (N4) | 2 / 6 | 0 |
| Vector/CPU/X86 and X86/AMX (N4) | 0 / 0 | 3 (10 without a run) |
| LLVMIR/CPU/X86 (N4) | 0 / 2 | 0 |
| mlir-runner's async files (N4) | 5 / 5 | 0 |
| SparseTensor/CPU (N5) | 380 / 380 | 0 |
| mliri-own | 4 / 4 | 0 |

History: at the foundation's base (7d6e45986) 98 files were read and 100 of 134 runs passed; with the integration head f841552a7
merged (E1b's transform ops, E1's alias fix, E2's linalg regions: 17 more files read) and the convolutions, mmt4d, pack and unpack,
124 of 159 (track N); with the runtime verification (§4), 151 of 159; with the floats (§4), 157 of 159; with the YAML ops'
table (§4) the same, and mliri's own test of them, 158 of 160; with D2's merge (vector.shuffle's inferReturnTypes: shuffle.mlir
and 0-d-vectors.mlir read) and the 0-d masks (`vector.constant_mask [0]` and `vector.create_mask` of 0 on `vector<i1>`: the
element is the one size's, 0 or 1; mliri gave 1), 160 of 162 (N2). N3 on 6e7641191: Arbace's APFloat NaN rules fixed at the
source (§4, the floats; the class `:arbace-apfloat-nan` gone, 41 of 41 beside), vector.fma rounded once and mliri's own fma.mlir,
Linalg/CPU/ArmSVE (§4: 12 of 13, reduce's operand split fixed): 173 of 176. The rows that changed: the 7 `floats-nan:` rows
fail to pass; 13 ArmSVE runs, 8 ArmSVE files and fma.mlir's run and file new; the two FileCheck reasons that named the host's
source path now name the file under mlir/test (`unhost`). `bin/repr-mlir bytecode check`, `bytecode check core-tier`,
`print-check` and `attrs` print the same bytes with and without N3's change to `arbace.repr.mlir.apfloat` (run both ways on
6e7641191; their differences from their records, D2's ODS properties among them, are the merge's, not N3's): `convert-nan` is
reached only through `convert-bits` of a NaN, and `parse-literal`, its one caller outside mliri, converts a double read from a
decimal, never a NaN. N4 on c561349be (mlir2-1208 after N3's merge): scalable vector types (§4), ComplexToStandard's formulas
and mliri's own complex.mlir, Async/CPU, the target families: 202 of 233. The rows that changed: 70 new rows in
`eval-results.edn` (57 runs: Vector/CPU/ArmSVE 12, Async/CPU 11, the target families 33, complex.mlir 1; 3 unread X86 files; 10
files without a run) and 49 in `eval-beside.edn` (the new files read), none of the 176 earlier rows changed (Complex/CPU/
correctness.mlir passes with the new formulas, Linalg/CPU/ArmSVE's 12 of 13 with the scaled shapes). Then, merged with
mlir2-1208 at f4838db3c (P's reader: tosa's and async's C++ syntax): Tosa/CPU's test-maxpool-dynamic.mlir reads (its row
`:unread` to absent, its run new and passing: tosa.max_pool2d as `-tosa-to-linalg-named` lowers it, §4), and mlir-runner's five
async files join the list (5 rows, all pass): 208 of 239; `eval-beside.edn` 6 rows more. N5 on c188b9418 (mlir2-1208 after N4's
merge): SparseTensor/CPU (§4): 588 of 619. The rows that changed: 380 new rows in `eval-results.edn` (SparseTensor/CPU's runs,
all `:pass`) and 104 in `eval-beside.edn` (its files, all `:pass`); none of the 239 earlier rows changed. A plain run after
the record (13:32:21Z to 13:34:00Z) exits 0: every row as recorded, 65 of 65 controls ok, no non-pass outside a class. N6 on
5ef230404 (mlir2-1208 after N5's merge): mliri's own branches.mlir (§9), the 290th file: **589 of 620**, beside 287 of 287; the
rows that changed: its run and its :beside row, new and passing, none other (the record 14:21:20Z to 14:22:43Z); 66 controls
(`break-cond-br`), all ok.

The non-passes by class (`test/mlir/divergences-eval.edn`):

| class | kind | rows |
|---|---|---|
| `:unread-custom` | deferred | 3 files (X86's mask-compress.mlir, sparse-dot-product.mlir and vp2intersect-i32.mlir at x86.avx512's formats) |
| `:target-intrinsics` | deferred | 28 runs and 10 files without a run (§4, the target families) |
| `:pipeline-representation` | by design | 1 run |
| `:transform-not-preserving` | by design | 1 run |
| `:undefined-contents` | by design | 1 run |
| `:unread-error` | deferred | none (kept for the reader's regressions) |

`:transform-not-preserving`: test-matmul-masked-vec.mlir's transform script vectorizes an 8x4 matmul with vector sizes [4, 4, 2], so
the transformed program computes four rows and the CHECK lines expect zeros in the other four; the program itself computes eight.
`:undefined-contents`: ArmSVE/1d-depthwise-conv.mlir casts `%input_init`, a tensor.empty, into the convolution's input, not
`%input`, the linalg.fill of 5 into it; at the program's level the convolution reads undefined contents (mliri's tensor.empty
holds zeros), and one-shot-bufferize writes the fill in place into tensor.empty's buffer, so the compiled program reads 5s.

## 6. The negative controls

`test/mlir/controls-eval.edn`, run with every eval: `:positive` (a passing run must pass), `:swap-check` (a run's output judged by
another test's CHECK lines must fail), `:break` (the run again with one op's semantics broken by `--break OP`: its first result
made wrong, a tensor's first element too; for an op without results its first operand, or when that is a memref the first element
of its last memref operand after it ran; arith.addi, arith.mulf, vector.contract, vector.print, vector.reduction,
vector.transfer_read, scf.for, linalg.conv_2d_nhwc_hwcf, linalg.mmt4d, linalg.pack, linalg.matmul on tensors: each must fail its
program), `:beside-mutate` (the driver's print with one token changed must read to other forms); since N2 the runtime verification's
`:no-rv`, `:rv-mutate` and `:walk-mutate` (§4), and the floats' `:semantics-mutate` (the driver's table with one field of a
type changed must differ from Arbace's: f8E4M3FN's maximum exponent, f8E5M2FNUZ's NaN encoding, f4E2M1FN's non-finite
behaviour) and `:floats-mutate` (a decoded pattern changed must differ), and the YAML ops' (§4); since N3 `:floats-nan-rule`
(`floats-nan-canonical-rule`: the floats-nan rows judged with the canonical-NaN rule Arbace's APFloat port had before N3 must
fail: 7 types' do) and `:driver-flags` (`fma-twice`: mliri's own fma.mlir run with `--fma-twice`, fma rounded through float64
as before N3, must fail: its f32 lane is 256 + 2^-14, not 256 + 2^-15) and the `:break` of `vector.vscale` on
pack-scalable-inner-tile.mlir (`break-vscale`); since N4 `scalable-unscaled` and `break-create-mask-scalable` (scalable
vectors), `complex-naive` and `complex-range-basic` (complex.mlir) and `parallel-twice` (Async/CPU), all five `:driver-flags` or
`:break` (§4); then `async-no-wait` (mlir-runner/async.mlir, `--async-no-wait`) and `break-max-pool2d`
(test-maxpool-dynamic.mlir, `--break tosa.max_pool2d`). Since N5 SparseTensor's 19 (§4): `positive-sparse-print` and
`positive-sparse-new`; `sparse-dense-levels` (sparse_vector_ops.mlir with `--sparse-dense-levels`, every compressed level read as
dense: the storage printed differs) and `sparse-dense-levels-print` (sparse_print.mlir so: its entries no longer fit dense
levels, the build refuses them); `sparse-disjunctive` (sparse_out_mult_elt.mlir with `--sparse-disjunctive`, the product's
lattice a disjunction: each side alone stored); a `:break` per op family, `sparse_tensor.convert`, `print`, `load`, `assemble`,
`sort`, `concatenate`, `foreach`, `new`, the kernels' `unary`, `binary`, `reduce` and `select` (a body op run by its regions has
its present result perturbed) and the pre-sparsification rewrites' `arith.select` (GenSemiRingSelect) and `arith.minsi`
(GenSemiRingReduction); the break perturbs a sparse tensor's first stored value. `disassemble` and `push_back` have none: the
break perturbs the first result, which no test at the pin checks (disassemble's positions; push_back's buffer, whose values
line in sparse_rewrite_push_back.mlir is `// CHECK (`, without the colon, no directive). Since N6 `break-cond-br` (branches.mlir,
§9: cf.cond_br's condition perturbed). Since N7 (§10) `break-vector-mask` and `mask-ignored` (mask.mlir; `--mask-ignored`: the
maskable op run unmasked, vector.mask's rule before N7 had one), `mask-ignored-outerproduct` (ArmSME's outerproduct-f32.mlir#20),
`no-arm-sme-tile-print` (tile-fill.mlir) and `no-arm-sme-masked-outerproduct` (outerproduct-f64.mlir#17; `--no-arm-sme`: the run
as if its pipeline had no -test-lower-to-arm-sme), `break-index-cmp`, `break-complex-sqrt` and `complex-fast-all` (enums.mlir;
`--complex-fast-all`: every complex op as if its fastmath were fast, the flags' reading before N7), `break-memref-reshape` and
`vector-print-format` (reshape.mlir, R2's two gaps). 76 controls, all as they must be.
A first choice of swap pair, reductions-i32 against reductions-i64's CHECK lines, passed: the two tests print the same values; the
control uses reductions-f32's. A first `:break` on a linalg op over memrefs changed nothing (the op has no result and its first
operand is a memref): the rule for such ops above came from it.

## 7. Divergences kept by design

- Out-of-range shifts, `fptosi`/`fptoui` out of range and the like are poison in MLIR; mliri gives a fixed value (the
  mathematical shift; saturation; NaN to 0). A program whose output depends on poison has no defined output.
- `vector.contract` and `vector.fma`-free contractions multiply then add, each rounded (no fused multiply-add: the JIT may fuse
  `llvm.fmuladd` on a host with FMA). `vector.fma` and `math.fma` are fused (rounded once) for every type since N3, as an
  aarch64 or x86-64-with-FMA host runs `llvm.intr.fmuladd` and `llvm.intr.fma`; a host without FMA unfuses `fmuladd`.
- `vector.vscale` is 4 (512 bits, since N12, §15) unless the program calls `setArmVLBits` (§4); a program whose output depends on
  the vector length prints the emulator's default's (the pin leaves the length to the hardware or the emulator; no verdict depends on it, 633-N9 (b), §12). In SME's streaming mode (since N8, §11) it is the SVL's, 2 (256 bits, the emulator's default, 633-N8
  (b)) unless the program calls `setArmSVLBits`. A scalable value made before `setArmVLBits` keeps its lanes (SVE leaves it undefined).
- The complex ops' math functions are the C library's (libm's ports), as `-convert-math-to-libm` makes them: a pipeline whose
  `-convert-math-to-llvm` runs first gives `math.expm1` as exp(x) - 1 and `math.log1p` as log(1 + x), less accurate near 0
  (correctness.mlir's three digits do not see it); the same holds for the math ops themselves.
- What runs in parallel runs in one order (DECISION 633-N4 (c)); a program whose output depends on the interleaving (a data
  race) prints that order's.
- The f32 math functions without an f32 port in libm are computed in f64 and rounded once.
- A sparsifier kernel's reduction runs in its iteration space's lexicographic order (DECISION 633-N5 (a)), the sparsifier's in
  its loops' order over the levels (with `reassociate-fp-reductions` and vector lengths, other groupings): a float reduction can
  differ in its last bits (none at the printed digits of the corpus's 380 runs).
- `shuffle` is a Fisher-Yates shuffle on the run's mt19937, not std::shuffle's own draws (DECISION 633-N5 (b)).
- `base@` addresses are mliri's own.
- `arith.fptosi`/`fptoui` of any float type truncate toward zero (the op's semantics); `--convert-arith-to-apfloat`'s
  runtime (`_mlir_apfloat_convert_to_int`) rounds to nearest, ties to even: a program whose output depends on the difference
  has another output after that pass (none in the corpus).
- A NaN or an infinity converted to a finite-only type (f4E2M1FN, f6E2M3FN, f6E3M2FN) is APFloat's `llvm_unreachable`:
  mliri gives zero for a NaN and the largest finite value for an infinity.

## 8. Next

m2g (§9) is done for the whole set, and since N7 (§10) the Linalg YAML ops' cases and the op counts of every run held equal at
both levels; since N8 (§11) the sparsifier's kernel ops run by spEval compiled too: the ops that still run their own exec in an
AOT program are the wrappers composed at run time (by design) and the unsupported ops of failing runs (X86's inline assembly,
ArmSME's memref.view); a program stays one module's (633-N8 (e)). The next burst starts from: x86.avx512's format
transformers (the three X86 files unread, whose runs are lli's on the target's intrinsics anyway); ArmSME's last run (since N8,
§11, the streaming vector length is mliri's and 16 of the 17 runs pass: load-store-128-bit-tile.mlir#8 wants memref.view's
bytes and VL >= SVL, 633-N8 (c)); GPU's CPU paths; then §7.3's later rows. SparseTensor/CPU is done (N5, §4: 380 of 380); left of it: SparseTensor/GPU (CUDA's
cuSPARSE and the sparsifier's GPU codegen, the GPU burst's) and `SparseTensor/python` (no mlir-runner run); in mliri, a
scalarized custom reduction into a dense output of rank above 0 starts every output point at the identity, the sparsifier
only the points its outer loops visit (over a compressed level, the stored ones): no run at the pin has one (its dense
reduction outputs are scalars).

Since N11 (§14): the X86 runs (lli's) are planned; x86's dot, mask.compress and vp2intersect and
memref.view's bytes are mliri's; load-store-128-bit-tile.mlir#8 passes at VL 512 (633-N9 (b), settled) and AMX's seven are
`:pin-rejects`, n/a (the user, 2026-12-09);
`:target-intrinsics` keeps rsqrt (a CPU's approximation) and the three inline-asm runs (repr/asm's assembler at prepare, then
AVX and AVX-512 in x86i: 633-N11 (f)). The next burst starts from those, GPU's CPU paths, then §7.3's later rows.

Since N13 (§16): the three inline-asm runs pass at both levels (repr/asm's assembler at prepare, x86i's EVEX and AVX families);
`:target-intrinsics` keeps rsqrt.mlir#1 alone, until its port: the user's ruling **633-D22 (a)** (2026-12-09) has VRSQRTPS
recorded on the main host's CPU (AMD EPYC 7763, Zen 3; the recorder `test/mlir/rsqrt/recorder/`, dbe142bf5) and that record
ported into x86i, with mliri's and m2g's `x86.avx.rsqrt` through it (§17). Then GPU's CPU paths, then §7.3's later rows.

Since §17 (633-D22 (a) ported): `:target-intrinsics` holds no row; the eval and AOT cells' deferred share is 0. The next burst
starts from GPU's CPU paths, then §7.3's later rows.

### SparseTensor: the survey (N4) and the plan (done in N5, §4)

Measured on N4's driver: `Integration/Dialect/SparseTensor/CPU`, 104 files, all read by repr/mlir, 380 runs (each file's RUN
lines are its variants: the runtime library on and off, vector lengths, ArmSVE's `%{run_sve}`; one program, one output); 4 pass
(sparse_codegen_dim.mlir's, whose output holds no storage); 376 stop at their first missing piece: `sparse_tensor.convert` 299,
the runtime's `getTensorFilename` 49, `sparse_tensor.load` 10, `assemble` 7, `print` 4, `sort` 3, `push_back` 3, `rtsrand` 1.
The ops the files hold that mliri lacks, by files: `sparse_tensor.convert` 83, `print` 69, `yield` 14, `new` 13, `reduce` 5,
`unary` 4, `binary` 4, `concatenate` 4, `foreach` 3, `load` 3, `assemble` 3, `number_of_entries` 2, `has_runtime_library` 2,
`values`, `sort`, `select`, `reinterpret_map`, `push_back`, `disassemble` 1 each; besides, `linalg.generic` (53 files) and the named
ops (matmul, the convolutions, pooling, dot, quantized_matmul: 14) on encoded tensors, complex<f32> and complex<f64> (4 files,
N4's formulas), and 8 data files in `mlir/test/Integration/data` (Matrix Market `.mtx`, FROSTT `.tns`).

What decides the work: the CHECK lines check storage, not only values. `sparse_tensor.print` (69 files) prints `nse`, the
dimension and level sizes, each level's `pos[l]` and `crd[l]` and the `values` (SparseTensorRewriting.cpp's PrintRewriter), so a
run passes only when its stored entries, explicit zeros included, are the ones the sparsifier's code stores. A dense value with
an encoding is not enough; the stored set must follow the sparsifier's iteration.

- **SP1, the storage.** A value of an encoded tensor type holds its stored entries in level order with the encoding's layout
  (`#sparse_tensor.encoding`: dimToLvl and its block maps, the level types dense, compressed with nonunique and nonordered,
  loose_compressed, singleton with soa, n_out_of_m; posWidth, crdWidth; explicitVal and implicitVal), as SparseTensorStorage.h
  lays out positions, coordinates and values. With it: `convert` (dense to sparse dropping the zeros, sparse to sparse keeping
  the stored entries, sparse to dense), `print`, `number_of_entries`, `values`, `positions`, `coordinates`, `load` (a no-op at
  the program's level), `has_runtime_library` (either answer gives one output), `reinterpret_map`, `assemble`, `disassemble`,
  `concatenate`, `foreach` (stored entries in level order), `sort`, `push_back`.
- **SP2, the inputs.** `sparse_tensor.new` and `getTensorFilename(i)` reading the file lit names in `TENSOR{i}` (the RUN line's
  `%{env}`), with SparseTensorReader's rules (Matrix Market's symmetric, complex and pattern headers, FROSTT's extended
  format); `rtsrand` and its companions (CRunnerUtils.cpp's).
- **SP3, the kernels.** A linalg op with encoded operands runs as the sparsifier's code iterates: an output's stored entries are
  those of Merger.cpp's lattices (a conjunction for a product, a disjunction for a sum), `sparse_tensor.unary`'s and `binary`'s
  present and absent regions, `reduce`'s and `select`'s; values are computed as today. This is the bulk: most of the 380 runs
  print a sparse result.
- **The proof** is the 380 runs' CHECK lines (positions, coordinates and values exactly); the controls: an encoding's level type
  changed (compressed read as dense) must fail a print, a product's lattice made a disjunction must fail a kernel's stored set.
- **Order and size.** SP1 and SP2 first (the files whose results are dense or whose inputs are converted and printed: the 299
  convert stops move to their next piece), then SP3; each measured by the runs it brings before the next. Out of scope: the
  sparsifier's code options (vector lengths, parallelization, OpenMP), which change the code, not the stored set; a reduction
  the pipeline reassociates can differ in its last bits, beyond `%g`'s six digits.

## 9. m2g, the AOT level (N6, ML10)

MLS13 (a) (doc/mlir/MLIR-SURVEY.md §8): the eval programs compiled to Go and built by TamaGo's go, in the way of w2g (doc/wasm/WAI.md
§9, `bin/lib/wai/aot.bash`). The unit is the module mliri runs, the generic print repr/mlir hands the driver (§1). `mliridriver m2g
FILE OUT` (`go/arbace/mliri/m2g.ae`, `M2GTranslate`) writes a file of package mliri that registers, under the SHA-256 of the module's
text, one Go function for each region of the module's functions (a function's body and every region nested in it, in a walk's
order). An AOT program is the driver built with that file beside mliri's printed sources; it runs a file as the driver does
(`run [OPTIONS] FILE`): it parses the text, and when the text's hash names a compiled module it attaches the functions
(`Region.native`, run by `runRegion` in place of the interpreter's block loop) after checking that the module's regions have the
compiled shape (blocks, arguments, ops, slots, successors).

**What is written and what is generated** (DECISION 633-N6 (a)):

1. **written by m2g**: a region's blocks as labels, each op's step (the step count and its limit, `--max-steps`, the current op
   for the faults), the choice between the op's inlined case and its own `exec`, the region's exits (a yield's or a return's flow
   returned, a branch's flow, cf.switch's or a branch op's that runs its own exec, taken by a `switch` over the blocks to their
   label), and `cf.br` and `cf.cond_br` as the moves of their operands into the successor's arguments, one parallel assignment,
   and a `goto`;
2. **every other op** its case, the interpreter's own semantics, as `M2GCases` (`go/arbace/mliri/m2gcases.ae`) holds it, called in
   place with its operand and result slots made constants (the placeholders `M2G_ARG_N`, `M2G_RES_N`, `M2G_NARGS`, `M2G_NRES`).
   mliri's semantics are not one switch, as wai's are, but closures registered by the package's init functions (`reg(NAME, CASE)`),
   many made by helpers (`elementwise`, `intBin`, `floatBin`, `floatUn`; the ArmSVE masked ops by a loop over a literal;
   `wrapSparse`'s wrappers over an earlier registration read back from `ops`). So the table is generated by `mliridriver m2g-cases`
   (the generator, `test/mlir/mliri-driver/go/arbace/mliridriver/m2gcases.ae`), which runs the init functions symbolically, as Go would (files in name order,
   statements in order, the last registration of a name the one that holds): a helper's call runs its body with its parameters
   bound to the call's arguments, a range over a composite literal runs once per element, `ops[NAME]` reads the table as it
   stands; a case is the registered function literal with the helpers it went through expanded, each parameter replaced by its
   argument converted to the parameter's type, `(T)(ARG)`, when the argument is pure (a function literal, a function, a constant
   that is not a float, a call of a function returning a function literal with pure arguments), a captured snapshot of `ops[NAME]`
   by the case it held. A registration it cannot express is listed as refused (`M2GRefused`) and its op runs its own exec: **402
   cases, 0 refused.** The alternatives: calling the registered closures from the compiled code (no generation, but then the
   compiled program differs from the interpreter only by its block loop); hand-written Go for each op (the second semantics the
   brief rules out); the closures' text copied without expanding their helpers (their captured parameters unbound).
3. **a kernel body's ops**: a structured op's region (a linalg or sparse_tensor op's) is compiled as every region is, and its ops
   with a case also get that compiled case as their `exec`, assigned when the region is attached: the sparsifier kernels (§4,
   SparseTensor) run their bodies op by op through `exec` (`spEval`, the lattices' presence rules around each op), not through the
   region, so without it their arithmetic would be the interpreter's closures in an AOT program. The ops `spEval` itself
   interprets (`sparse_tensor.unary`, `binary`, `reduce`, `select`: their regions are the kernel's, compiled) have no case and
   are counted as their own exec (until N8: since, registered ops with cases, §11).

**The runtime's guard** (DECISION 633-N6 (b)). An op runs its inlined case only when its semantics at run time are the table's:
its name has an entry, its registration was made by the entry's statement (`Init`, FILE:LINE of the init function's call, as
`runtime.Callers` reports it at registration: `regAt`) and the function it runs is the registered one (the same code pointer), not
a wrapper. `--break OP` (eval's controls) and the runtime verification's checks (`-generate-runtime-verification`, §4) are
wrappers composed at run time: such an op runs its own exec in the compiled region and is counted (`own exec`). A Linalg YAML
op has no registration (the structured engine with the YAML table's maps, §4); until N7 it ran its own exec too, since N7 its case
is generated from the maps' table and guarded by the run's table (§10, DECISION 633-N7 (d)).
Rejected: the name alone (a wrapper or a stale table's case would run silently: eval's `:break` controls would pass at AOT); the
closure's entry line from `runtime.FuncForPC` (not reliable for a closure: 58 against 57 measured in a probe).

**The table's check.** `bin/repr-mlir eval m2g gen` writes the table from mliri's printed sources (their lines are the ones the
driver and the programs are built from) into `go/arbace/mliri/m2gcases.ae`; `bin/repr-mlir eval m2g check` makes it again and
compares it with the committed one as data, entry by entry (the file is printed from its forms, so its layout is the printer's),
and runs its negative controls, `test/mlir/controls-m2g.tsv`, each of which must make the check fail: a generated case changed in
the table (vector.fma's operands exchanged), a registration's line changed, an entry's imports changed, a case's body changed in
mliri's source (vector.print's), a line added above the registrations of a file (62 entries move). `eval --aot` runs the check first
and refuses to build from a stale table.

**The programs and the cache** (DECISION 633-N6 (c)). `bin/repr-mlir eval --aot` (`bin/repr-mlir aot`, `bin/lib/repr-mlir/aot.bash`)
prepares the files as eval does (`arbace.mlir.mliri prepare`, the same list, plan and runs), then for each run builds its module's
program unless cached and runs it beside the interpreter's run (the brief's one program per run, read as each run on a program of
its own module's). A program is kept in `.tmp/mliri/aot/progs/KEY` (since N10 the worktrees' shared `MAIN/.tmp/mliri-aot/KEY/PK`, §13), KEY the SHA-256 of
mliri's key (`mliri_key`: the forms' digest of `go/arbace/mliri`, `go/arbace/libm` and the driver, with Go's `VERSION`), the
module's text and m2g's options (the controls'), so a file's RUN lines, which run one module, share one program, and any change
to mliri or the module builds again; the build module (`.tmp/mliri/aot/mod`, the printed one) is kept by mliri's key. Each build
is `go build -p 1 -trimpath` by TamaGo's go under `MLIRI_AOT_GOMEMLIMIT` (1500MiB), timed, its peak RSS from `/usr/bin/time -v`
(`.tmp/mliri/aot/work/builds.tsv`); a run of the whole set keeps only its own programs. Rejected: one program for all modules
(w2g's sharing by shape: not needed at a build's median 1.3 s, §9.1); a program per RUN line (the same program built again for each of a file's
variants: 620 builds for 290).

**The clock** (DECISION 633-N6 (e)). Both runs of the check, the interpreter's and the AOT program's, are on the driver's step
clock (`--step-clock`: `rtclock` and `nanoTime` read the run's op count, a microsecond an op): the two Async/CPU microbenchmarks
print their elapsed time, which differs between any two runs of the same level (their CHECK lines do not read it), and on the
step clock they print alike at both levels, which also holds the levels' op counts equal. eval's own runs keep the wall clock.
Rejected: masking the time's lines (a rule per test); classing the five runs as a divergence (their digest would change at
every run, so the record could not be compared).

**The judge.** `arbace.mlir.mliri/judge-aot`: a run passes when its test's CHECK lines and lit's exit status pass it (the same
judge as eval's), its module ran compiled (`MLIRI_AOT_STATS`: a compiled module attached and no region run by the interpreter),
and it is eval's run: the same verdict and the same stdout (its digest, the first 16 hex digits of its SHA-256, kept in the row).
A run that fails as eval's does is `"as eval: REASON"`, classed by eval's classes (`:as-eval/CLASS`); a difference between the
levels or a run not compiled is `"m2g: ..."`, classed by `test/mlir/divergences-eval-aot.edn` or a failure. Rows in
`test/mlir/eval-aot-results.edn` (`[ID RESULT REASON DIGEST]`); `--only LIST` and `--essential` judge their rows against the
record.

**A digest per architecture** (2026-12-10). A NaN an invalid operation makes is the target's default NaN, its sign the hardware's:
x86's has the sign bit set and prints `-nan`, arm64's has not and prints `nan`, in mliri's runs as in MLIR's own on each target
(Complex/CPU/correctness.mlir's complex.pow test checks `nan` alone: "Ignoring the sign of nan as that can't be tested in platform
agnostic manner", llvm-project issue 58531). Its run #1 printed `nan nan` for complex.pow((0,0), (-1,0)) on arm64 (digest
`ae0728ad7b54874b`, the record's, made on the Mac VM) and `-nan -nan` on amd64 (`863c5ffc9f31626a`, the essential gate's night of
2026-12-09 on main's host; the arm64 output with those two lines signed digests to it), the rest equal. Not fusion: the program built
with every fused multiply-add off (`-gcflags=all=-d=fmahash=n`, 1,755 sites) printed the same on arm64. The hardware's NaN is the
target's behaviour, which an interpreter of the target's semantics keeps (masking the sign would hide a sign the other NaNs print
faithfully: sparse_sign's `-nan`), so such a row's DIGEST is a map of each architecture's digest, `{:amd64 D :arm64 D}`, the judge
comparing the entry of the architecture the programs were built for (`MLIRI_AOT_ARCH`, `go env GOARCH`, set by
`bin/lib/repr-mlir/aot.bash`) and `--record` setting that entry alone. One row holds one: correctness.mlir#1.

**The subset** (DECISION 633-N6 (d)). The whole set is run by hand (`bin/repr-mlir eval --aot`) and recorded; the essential subset
`test/mlir/eval-aot-essential.txt` (`--essential`, `make mlir-eval-aot-essential`) is fixed by a rule: every file a control of eval
or of m2g names (subject or other), then for each family (a file's directory) its files in the list's order until it has at least
4 runs or none is left: 80 files, 149 runs, every family with a run, SparseTensor/CPU (16 files, 61 runs), Async/CPU, the ArmSVE
families, complex and mliri's own branches.mlir among them.

**branches.mlir** (`test/mlir/mliri-own/branches.mlir`, N6). No file of the list has a cf branch (their loops are scf's until the
pipeline lowers them), so the written branches had no test: mliri's own test runs loops of blocks (a sum, Euclid's gcd, Fibonacci
with the arguments shifted, Collatz with one block reached from both sides of a cond_br with other operands, exchanges of a block's
arguments passed back to it), a recursion with two returns, cf.switch with a default and case operands, and scf.execute_region's
blocks; its CHECK lines are computed by hand. It is eval's 290th file (its row and its :beside row pass; eval's control
`break-cond-br`), and m2g writes 15 branches in it.

### 9.1 Results

2026-12-08, N6 on 5ef230404 (mlir2-1208 after N5's merge), each command one guarded process. `bin/repr-mlir eval --aot --record`,
cold (no program cached; Go's build cache warm for the standard library and libm), 14:35:06Z to 14:43:13Z: the 290 files, 287
read, **620 runs at AOT, 589 pass, equal to eval**: every run's verdict and stdout digest eval's, every module run compiled (no
region run by the interpreter); the 31 failing runs and the 13 rows without a run are eval's own, the runs' reasons `"as eval:
..."`, all in eval's classes (`:target-intrinsics` 38 rows: 28 runs and 10 files without a run; `:unread-custom` 3 files;
`:pipeline-representation`, `:undefined-contents`, `:transform-not-preserving` 1 run each), none in
`test/mlir/divergences-eval-aot.edn` (no class needed); 71 controls ok (57 of eval's that run at AOT, 14 of m2g's). In the
programs, 4,490 regions compiled over the runs and their controls, 28,807 ops running their case compiled (3,245 of them in kernel
bodies, through their exec too), 541 ops (static, over the plan's runs) running their own exec: Linalg's YAML ops (conv_2d 63,
conv_2d_nhwc_hwcf 58, conv_3d 22, conv_2d_nchw_fchw 16 and the rest: their bodies are the table's maps, §4), the ops `spEval`
interprets (sparse_tensor.binary 59, reduce 45, unary 43, select), the runtime verification's wrapped ops (memref.cast 30,
tensor.cast 21, tensor.dim 19, memref.subview, memref.load), and the ops mliri does not support (vector.mask 24 and
arm_sme.streaming_vl 15 in ArmSME's files, llvm.inline_asm in X86's: their exec is the unsupported op's fault, and their runs fail
at both levels, `:target-intrinsics`). Then plain: the whole set (programs cached)
14:45:05Z to 14:46:07Z, exit 0, every row as recorded (the digests too); `--essential` 14:43:31Z to 14:44:04Z, exit 0, 80 files,
149 runs, 139 pass, 10 as eval; `bin/repr-mlir eval` 14:44:09Z to 14:44:56Z, exit 0, its records unchanged by N6's runtime hooks;
`bin/repr-mlir eval m2g check` exit 0, 402 cases, 0 refused, its 5 controls ok.

**Cost.** 287 programs built (275 modules, 12 controls), each `go build -p 1` of package mliri with the module's file and the
driver: 395.0 s in all, median 1.29 s, 90th percentile 2.01 s, at most 2.78 s; peak RSS 345 MiB (at most 354 MB a build, under
`GOMEMLIMIT` 1500MiB); the 678 runs of the record take the rest of its 8 minutes (each run twice, the interpreter's and the
program's). The programs' cache, 1.7 GB for the whole set (about 6 MB a program). The first attempt (14:23:00Z to 14:29:42Z, mean
build 1.12 s) found the five microbenchmark runs, which print their wall time, different between the levels: the step clock
(above) came from it; a second, cut short, preceded the kernel bodies' exec (§9, 3.), which the controls m2g-mutate-kernel-mulf
and m2g-mutate-kernel-binary-overlap prove.

### 9.2 The controls

`test/mlir/controls-eval-aot.edn` (each must come out :ok), with eval's own (`test/mlir/controls-eval.edn`) run again at the AOT level
(`eval:ID`: the `:positive` and `:swap-check` ones on the AOT runs, the `:break`, `:driver-flags`, `:no-rv`, `:rv-mutate`, `:no-yaml`
and `:yaml-mutate` ones by the AOT program with the driver's flags; the print and table ones are the interpreter's alone):

- `:m2g-swap`, a program built with an op running another op's case (m2g `--swap OP=OTHER`): `arith.addi` running `arith.subi`'s
  (test-wide-int-emulation-addi-i16.mlir), `arm_sve.masked.subi` running `arm_sve.masked.addi`'s (ArmSVE's sve.mlir);
- `:m2g-mutate`, a program built with an op's generated case changed (m2g `--mutate OP FROM TO`): arith.mulf's product made a sum
  and scf.for's step doubled (transfer-read-3d.mlir), complex.div's operands exchanged (complex.mlir), vector.vscale doubled
  (pack-scalable-inner-tile.mlir), sparse_tensor.convert's result type made its operand's (sparse_conversion.mlir since
  mlir-sparse-control-1224: its conversions between three level orders, printed; in sparse_out_mult_elt.mlir, its subject
  before, the kernel gives the same values from dense inputs since 7f6a5a99cb, genInsertionStore's rule), async.await
  made a no-op (mlir-runner/async.mlir), and in kernel bodies, which only `spEval` runs (§9, 3.), arith.mulf's product made a
  sum (sparse_out_mult_elt.mlir's one mulf, in its linalg.generic) and arith.addf's sum a difference (sparse_binary.mlir);
- `:m2g-flags`, the written control flow broken (m2g `--flip-branches`: each written cond_br jumps to its other successor;
  `--sequential-moves`: a branch's moves one after another, which breaks the exchanges), on branches.mlir;

each of which must fail its subject's CHECK lines with the op compiled; `:m2g-uncompiled`, the subject run by the interpreter and
judged as an AOT run, which must fail (no compiled region ran); `:m2g-differ`, the subject's AOT stdout changed where its CHECK
lines do not look (print-memref.mlir's `rank = `), which must fail as differing from eval's.

## 10. N7: vector.mask, ArmSME's tile print, track S's two bugs, the YAML ops at AOT, op counts

**vector.mask** (DECISION 633-N7 (a)). VectorOps.td's MaskOp predicates the one maskable op of its region (MaskableOpInterface);
"the vector.mask operation does not prescribe how a maskable operation should be masked", so mliri follows each op's lowering at
the pin: the maskable op is marked when its function is prepared (`Op.masking`, the vector.mask around it; an empty vector.mask
yields its values) and reads the mask itself:
- `transfer_read` and `transfer_write` take the mask as their own (LowerVectorMask.cpp's MaskedTransferReadOpPattern and
  MaskedTransferWriteOpPattern): the padding in the masked-off lanes, nothing written there;
- `gather` takes the mask and the vector.mask's passthru as its own, or zeros (MaskedGatherOpPattern);
- `reduction` folds the active lanes into its accumulator, or into the kind's neutral value without one (ConvertVectorToLLVM.cpp's
  MaskedReductionOpConversion: vp.reduce's start, add/or/xor 0, mul 1, and all ones, the integer extremes, minnumf and maxnumf a
  quiet NaN); `maximumf` and `minimumf` as lowerMaskedReductionWithRegular: the masked-off lanes made the mask's neutral value (the
  smallest denormal negated, the largest finite value), then the plain reduction, so a masked maximumf over negative lanes gives
  -1.4013e-45 as the compiled code does;
- `multi_reduction` and `contract`: a masked-off lane of the source, a masked-off point of the iteration space adds nothing
  (LowerVectorMultiReduction.cpp's and LowerVectorContract.cpp's selects of the accumulator);
- `outerproduct`: a masked-off lane is the accumulator's (OuterProductOpLowering, selectPassthru), without an accumulator the
  product (createContractArithOp's plain mul ignores the mask), and under -test-lower-to-arm-sme 0 (VectorToArmSME's outer product
  on a tile made by arm_sme.zero: the masked tests of ArmSME's outerproduct-f32 and -f64 expect zeros);
- the passthru, MaskOp's "the masked-off lanes in the result vector are taken from the corresponding lanes of the pass-thru",
  applied after the region when the mask has the result's lanes (of the lowerings only gather's takes one; transfer_read's refuses
  it, contract's mask is the iteration space's).
Rejected: one rule for every op (select the result by the mask): wrong for reductions, contract and the outer product without an
accumulator, whose lowerings differ; an error for the ops whose lowering refuses a passthru (the program's own level runs what
the op's definition says).

**-test-lower-to-arm-sme** (DECISION 633-N7 (b)). The pass's semantics a run at the program's own level lacks: a vector.print of
an SME tile (ArmSME's isValidSMETileVectorType: two scalable dimensions of 128 bits' elements) prints it row by row
(VectorToArmSME.cpp's VectorPrintToArmSMELowering: a loop of 1-D prints with the op's punctuation), and the masked outer product
above; the driver's `--arm-sme`, from the RUN line's passes (`arbace.mlir.mliri/pipeline-passes`). A runner whose input is `%t`
takes the passes of the RUN line before it that wrote `%t` with `mlir-opt ... -o %t` (outerproduct-f32's and -f64's
`%{compile}` on a line of its own); no other run's options changed (18 files have such a line). Rejected: printing every
2-D scalable vector row by row (only the pass does: without it the generic lowering prints the nested vector).

**Enum attributes** (DECISION 633-N7 (c); track S's two `:mliri-bug` rows, ML8's synthetic corpus). `enumKeyword` gave the text
inside a dialect attribute's angle brackets; the index dialect's own form, `#index<cmp_predicate eq>` (the attribute's mnemonic,
then its keyword), gave `cmp_predicate eq`, which matched none of index.cmp's predicates: every comparison was false. The
keyword is now the word after the mnemonic in that form. The complex ops' fastmath flags were found by a test of the attribute's
text for "fast", which `#arith.fastmath<none>` (the generic print's default) passed: every complex op ran with contract, nnan
and ninf (complex.mul's parts as fmas: (3 - 4i)(M + Mi), M the largest f32, gave an imaginary part of -inf where the
definition's is a NaN; csqrt's, crsqrt's and ctanh's special cases skipped). The flags are now the attribute's keyword list
(`none`, `fast` all seven, or flags joined by commas). `test/mlir/mliri-own/enums.mlir` holds both (CHECK lines by hand); no
Integration run changed (eval's rows, and the AOT digests of the complex programs: §10.1).

**The YAML ops at AOT** (DECISION 633-N7 (d)). Linalg's YAML ops ran their own exec in an AOT program (N6's record: the
largest part of the 541 static ops running their own exec, conv_2d 63, conv_2d_nhwc_hwcf 58, conv_3d 22, conv_2d_nchw_fchw 16 and
the rest). Their cases are now generated into the same table, `M2GCases`, by `mliridriver m2g-cases DIR OUT --linalg-yaml TABLE`: TABLE the driver's format (`linalg.NAME\tMAPS\tINDEX-ATTRS`) made by `arbace.mlir.mliri/yaml-tables` from
`mlir/linalg-named-maps.edn` (E1e's table, repr/mlir's forms of the pin's maps, printed back by `arbace.repr.mlir.affine`): one
case an op, `m.structuredYAML(fr, o, BUILD)`, BUILD a function literal returning the op's maps (Go literals of `AffineMap` and
`Expr`) and index attributes (their symbols and defaults), made once an op into its cache; the entry's `YAML` the op's line as
the driver prints it back (`LinalgYAMLLine`). The runtime's guard runs the case only when the run's table (`--linalg-yaml`,
prepare's, from the pin's YAML by E2's port) holds the same line and the op's exec is the table's structured op (not broken):
eval's controls `no-yaml-conv-2d-nhwc-hwcf`, `yaml-mutate-depthwise` and `break-conv-2d-nhwc-hwcf` still fail at AOT. `eval m2g
check` first requires the edn's table and the pin's YAML's equal as the driver reads them (two sources: E1e's reader forms, E2's
YAML port), then compares the YAML cases with the rest, entry by entry (their `YAML` too): 57 YAML ops, 457 cases. Rejected:
the run's own table compiled per program (a program's cases would be the run's input, not the table's); the maps' text in the
case, parsed at run time (not compiled).

**Op counts at both levels** (DECISION 633-N7 (e)). Each op counts its runs (`Op.runs`, at the step both levels take: runBlock's
and m2g's `step`), and `MLIRI_AOT_STATS` gets `steps N` and a `count NAME N` line an op name, from the interpreter's run too.
judge-aot fails a run whose counts differ from eval's run's, after the verdict and the stdout (`m2g: op counts differ from eval:
NAME E at eval, A at AOT`), and the row records them: `[ID RESULT REASON DIGEST OPS COUNTS]`, OPS the run's steps, COUNTS the first
16 hex digits of the SHA-256 of its count lines. The ops `spEval` runs one by one in a sparsifier kernel take no step at either
level and are not counted. The control: `m2g-skip-dealloc`, mask.mlir's program written without memref.dealloc (m2g `--skip OP`:
neither the op's step nor its case), whose CHECK lines and stdout are eval's and which must fail on the counts alone. Rejected: the
total alone (an op skipped and another run twice would cancel); every op's count in the row (the record would hold thousands of
numbers: the digest is compared, the stats file keeps them).

The comparison of the two tables has its control too, `edn-conv-dilation` (`test/mlir/controls-m2g.tsv`, kind `edn-mutate`: the
edn's table with conv_2d_nhwc_hwcf's dilation symbol changed must no longer read as the pin's YAML's).

**R2's two gaps** (track R2's mlir-runner check, `bin/repr-mlir runner check`, which runs `test/mlir-runner`'s programs on mliri
through eval's harness: mlir-runner/memref-reshape.mlir#1, `:mliri-op`, and mlir-runner/utils.mlir#4, `:mliri-runtime-function`).
`memref.reshape` (MemRefOps.td's ReshapeOp) views the source's buffer in the shape its shape operand holds, with row-major
strides; MemRefToLLVM.cpp's MemRefReshapeOpLowering gives a ranked result its type's static sizes and its type's offset (0: the
result's layout is the identity) and an unranked result the shape operand's length as its rank and the source's offset, as
mliri now does. The runtime function `printMemrefVector4x4xf32` (RunnerUtils.cpp, a StridedMemRefType of `Vector2D<4, 4,
float>`: the prefix "Memref ") prints each element by RunnerUtils.h's VectorDataPrinter: "(" the first row, ", ", the middle
rows each after twice as many spaces as dimensions follow and before ", ", the last after as many spaces, ")"; a newline after
each but the last when more than one dimension follows. Both runs pass with the driver of this section (the runner check's
record is R's: `bin/repr-mlir runner check --record` moves the two rows once N7 is merged). `test/mlir/mliri-own/reshape.mlir`
holds both, its CHECK lines by hand under `--strict-whitespace` (the reshapes of a 3x4 memref to 2x6, to 12 through unranked
types, to 2x2x3, a store through a reshaped view seen in the source, and a 1x2 memref of vector<4x4xf32>), checked also with
LLVM's FileCheck on mliri's output. Its controls: `break-memref-reshape` (a `:break` of an op whose result is a memref moves the
result's view one element further, the buffer as it was: perturb's memref case, new) and `vector-print-format` (the driver's
`--vector-print-format`: the vector elements in vector.print's format, as a printer that reused it would).

**mask.mlir** (`test/mlir/mliri-own/mask.mlir`): each maskable op under vector.mask, with and without accumulator and passthru,
the neutral values of a masked reduction over no lane, and an empty vector.mask; its CHECK lines computed by hand from the rules
above.

### 10.1 Results

2026-12-08, N7, each command one guarded process. First on 0aec18b55 (mlir2-N-mliri, N7's 69ff4e77c with mlir2-1208 546ba85e5
merged): `bin/repr-mlir eval --record` 15:50:41Z to 15:53:23Z: 292 files, 292 read, 622 runs, 600 pass, 22 fail; the rows that
changed: ArmSME's outerproduct-f32.mlir and outerproduct-f64.mlir #11, #14 (the tile's print), #17, #20 (vector.mask and the
print) and tile-fill.mlir#1 (the print), fail to pass; mask.mlir#25 and enums.mlir#14 new, passing. No other row moved: the
complex programs (Complex/CPU/correctness.mlir, complex.mlir, SparseTensor's complex ones) print what they printed, at both
levels (their AOT digests are N6's). `bin/repr-mlir eval --aot --record` 15:53:40Z to 16:07:31Z: 622 runs, 600 pass, equal to
eval; the rows that changed against N6's record the nine runs above and the two new files; 195 programs built (with the 96 of an
`--essential` run before it, 291), 586.3 s in all, mean 3.01 s, at most 4.81 s, peak RSS 339 MiB, the host's load 15 to 18 (other
tracks' runs). Then mlir2-1208 89a108b3f merged (b52c53a39, S's corpus among it): `bin/repr-mlir synth eval --record` 16:51:49Z
to 16:53:41Z, **459 of 459 pass**, the 3 `:mliri-bug` rows (index/cmp.mlir, complex/mul-f32.mlir, mul-f64.mlir) passing, no
other row moved, its 17 controls ok; eval (16:53:48Z to 16:55:23Z) and eval --aot (16:55:26Z to 16:58:19Z) exit 0 as recorded.

The final state, with R2's two gaps (reshape.mlir) on that merge: `bin/repr-mlir eval --record` 17:04:34Z to 17:05:36Z: 293 files,
293 read, **623 runs, 601 pass**, 22 fail; beside 293 of 293; floats 41 of 41; every non-pass in a class (`:target-intrinsics`
32 rows: 19 runs, ArmSME's 17 and LLVMIR/CPU/X86's 2, and 13 files without a run; `:pipeline-representation`,
`:undefined-contents`, `:transform-not-preserving` 1 run each); 76 controls ok; the one row that changed, reshape.mlir#15, new
and passing. `bin/repr-mlir eval --aot --record` 17:05:39Z to 17:16:46Z (every program built again: mliri changed): **623 runs
at AOT, 601 pass, equal to eval**: every run's verdict, stdout digest and op counts eval's (the rows `[ID RESULT REASON DIGEST OPS
COUNTS]`: no run without counts); the 22 failing runs eval's, `"as eval: ..."`, in eval's classes; 83 controls ok (67 of eval's
that run at AOT, 16 of m2g's); the one row that changed, reshape.mlir#15. In the programs, 26,397 ops in compiled regions over the
runs, 26,085 running their case compiled, 312 their own exec: no Linalg YAML op among them (N6's 541 included them, conv_2d's 63
the first, and the unsupported vector.mask's 24), the ops `spEval` interprets (sparse_tensor.binary 59, reduce 45, unary 43,
select 8), the runtime verification's wrapped ops (memref.cast 30, tensor.cast 21, tensor.dim 19, memref.subview 10,
tensor.extract_slice 10, linalg.generic 9, memref.load 6) and ArmSME's `arm_sme.streaming_vl` 15 (unsupported, its runs
`:target-intrinsics` at both levels). Plain again 17:16:57Z to 17:18:17Z, exit 0, every row as recorded. `--essential` (82 files, 156
runs: the list made again by its rule, the ArmSME files whose runs now pass in it, and reshape.mlir) 17:18:41Z to 17:19:22Z, exit
0, 151 pass, 5 as eval, every one of the 83 controls run. `bin/repr-mlir
eval m2g check` exit 0: the YAML ops' table 57 ops, the edn's equal to the pin's YAML's; 458 cases (401 registrations, 57 YAML
ops), 0 refused; its 8 controls ok.

**Cost.** The final record built 292 programs (modules and controls), 523.0 s in all, mean 1.79 s, at most 3.85 s, peak RSS
349 MiB (N6: 395.0 s, mean 1.12 s, at most 2.78 s, for 287); the programs' cache 1.7 GB. The host's load over it about 11 to 14
(`uptime` at 17:18:17Z: 7.94, 11.16, 13.76); the earlier record's mean of 3.01 s was at a load of 15 to 18.

## 11. N8: ArmSME's streaming vector length, the sparse ops at AOT, programs of one module, the synthetic corpus's cache, S2's bugs, no host path in a record

**SME's streaming mode** (DECISION 633-N8 (a)). A function runs in streaming mode when it carries `arm_streaming` or
`arm_locally_streaming` (the func dialect's attributes; `llvm.`-prefixed after EnableArmStreaming.cpp, which sets
`llvm.arm_locally_streaming` on a func.func), or, under `-test-lower-to-arm-sme` (the driver's `--arm-sme`, N7), when
TestLowerToArmSME.cpp's EnableArmStreaming (StreamingLocally, NewZA, `ifRequiredByOps`) would mark it: it holds an
ArmSMETileOpInterface op after VectorLegalization and VectorToArmSME, an op on a tile's type or on a multiple of one
(ArmSME/IR/Utils.cpp's isValidSMETileVectorType and isMultipleOfSMETileVectorType: two scalable dimensions, multiples of 128
bits' count of the element; `smeTiles`); `arm_streaming_compatible` runs in its caller's mode. In streaming mode vscale is SVL /
128, else SVE's VL / 128 (the Arm ARM: streaming SVE's vector length is the SVL): `curVScale` is the running function's, set
by `Machine.call` on entering a function of the other mode (SMSTART or SMSTOP around the call, the SME ABI's) and the caller's
again after (`ops_sme.go`). `setArmSVLBits` is ArmRunnerUtils.cpp's (`prctl(PR_SME_SET_VL)`: a power of two from 128 to 2048
bits, else its message and abort, as `setArmVLBits`, N3); `arm_sme.streaming_vl <byte|half|word|double>` the SVL in that unit
(ArmSMEToLLVM.cpp's StreamingVLOpConversion: `cntsd` times 8 / the size, valid outside streaming mode: test-setArmSVLBits.mlir's
`checkSVL` is not streaming and prints it); `arm_sme.tile_load`, which use-too-many-tiles.mlir and load-vertical.mlir write
themselves, the tile's rows (or columns, `layout<vertical>`) read from a rank-2 memref at the indices, a masked-off element the
padding (TileLoadOp). mliri's own `test/mlir/mliri-own/sme.mlir` sets VL 128 and SVL 256, then 512, then VL 256, and prints
vscale and a `vector<[2]xindex>` step in a non-streaming, a locally streaming and a streaming-compatible function, the calls
between them, and the four units of `streaming_vl` (its CHECK lines computed by hand). Controls: `break-streaming-vl`,
`no-streaming` (the driver's `--no-streaming`: every function SVE's), `break-tile-load-vertical` (load-vertical.mlir#8), and at
AOT `m2g-mutate-streaming-vl-word` (the case's `n /= 4` made `n /= 2`).
Rejected: one vscale for both modes (N7's state: a streaming function would size its vectors by VL; wrong whenever VL != SVL,
as the own test shows); every function streaming under `--arm-sme` (a non-streaming caller's vscale is VL's:
load-store-128-bit-tile.mlir's `test_load_store_zaq0` sizes its tiles by it).

**The SVL a run takes** (DECISION 633-N8 (b)). The RUN lines give none: `%mcr_aarch64_cmd` is `mlir-runner` unless the build
names an emulator (configure_aarch64_mcr_cmd, `ARM_EMULATOR_EXECUTABLE`, whose `ARM_EMULATOR_OPTIONS` are the build's, not the
pin's; lit.site.cfg.py.in), and mlir-runner has no vector-length option. Six runs set it themselves, every one to 128 bits
(`setArmSVLBits(128)`: outerproduct-f16f16f32.mlir #12 and #18, outerproduct-i8i8i32.mlir#8, multi-tile-transpose.mlir#1,
Linalg's multi-tile-matmul.mlir#1 and multi-tile-matmul-mixed-types.mlir#1); test-setArmSVLBits.mlir#11 sets 128, 256 and 512
and prints `streaming_vl` alone. Every other run takes the emulator's default, and mliri's is **256 bits** (`--svl-bits N`
another): vector-load-store.mlir#11 (`load_store_two_za_s_tiles`) passes only at an SVL of 256 or more (its print loop closes
the first tile after the row `i == %svl_s`, one row late: `%tileSizeMinusStep` is computed and unused, so at 128 bits three rows
of the second tile follow its `TILE BEGIN` where its CHECK-NEXT lines want four), and the pin runs ArmSME's tests post-commit
on the clang-aarch64-sve-vla buildbot (docs/Dialects/ArmSME.md), whose emulator therefore ran it at 256 or more. The emulator the
tests name is QEMU (pack-scalable-inner-tile.mlir: `qemu-aarch64 -cpu max,sve-max-vq=...`), whose user mode takes its default
SME vector length from `sme-default-vector-length`, which mimics Linux's `/proc/sys/abi/sme_default_vector_length`: 32 bytes,
256 bits (Linux's fpsimd.c picks the largest supported length up to 32 bytes). That last fact is known, not read at a pin here
(no QEMU or kernel source on this host, no network): QEMU's `docs/system/arm/cpu-features.rst` and Linux's
`arch/arm64/kernel/fpsimd.c` at pinned releases would record it. Every other ArmSME run passes at 128 and at 256 alike (their
CHECK lines are written for "the smallest SVL", 128 bits, and match a larger one); at 256 the tiles of outerproduct-f32.mlir,
outerproduct-f64.mlir and tile-fill.mlir print 8 x 8 (their AOT digests changed, their verdicts not) and ssve.mlir's copy loop
runs half the steps (its op counts changed). The control `svl-bits-128` (vector-load-store.mlir#11 with `--svl-bits 128`)
must fail. SVE's VL stays N3's 128 (633-N3 (a), §7).
Rejected: 128 bits, SME's minimum as N3's VL is SVE's: vector-load-store.mlir#11 fails at it, a run the pin's buildbot passes.

**What stays** (DECISION 633-N8 (c)). load-store-128-bit-tile.mlir#8 stays in `:target-intrinsics`: its `memref.view`
reinterprets an i8 buffer as `memref<?x?xi128>` (mliri's buffers hold one slot an element and no vector an integer above 64
bits), and its caller `test_load_store_zaq0`, not streaming (no tile op), sizes the 128-bit tiles by vector.vscale, VL's, before
`vector_copy_i128` (streaming) loads a tile of SVL's size from them: at VL 128 and SVL 256 a 2 x 2 tile from a 1 x 1 view, out of
bounds. On Linux's defaults (VL 512, SVL 256: `sve_default_vector_length` 64 bytes) it reads inside. Left: an emulation of
memory's bytes, and VL's default (N3's 128 against the emulator's 512, a decision of its own: 633-N9 (b), §12, the default
unsettled by the pin, and at VL 512 the run still fails on memref.view's bytes).

**The sparse ops at AOT** (DECISION 633-N8 (d)). The four ops a sparsifier kernel's body runs by their regions,
`sparse_tensor.unary`, `binary`, `reduce` and `select` (Merger's kUnary, kBinary, kReduce, kSelect), were spEval's own rules
(N5), with no registration: at AOT they ran their own exec (N7: 155 of the 312). Now they are registered (`sparse_kernel.go`'s
init), their rules moved into their execs unchanged: spEval sets the presence state and the reduction's identity flag on the
machine for the op it runs (`Machine.spState`, `spIdReduce`) and calls its exec, which takes them (`spTake`, once: the op's own
regions run without them) and sets its results' presence; outside a kernel's body every operand is present. m2g's table holds
their cases (464, N7's 458 and these four with arm_sme's two), a kernel body's ops get their compiled case as exec (N6), and a
`--break` of one is its exec's wrapper, as every op's (spEval's special perturbation removed). In the AOT programs the ops that
run their own exec are the runtime verification's wrappers alone (memref.cast 30, tensor.cast 21, tensor.dim 19, memref.subview
10, tensor.extract_slice 10, linalg.generic 9, memref.load 6, tensor.extract 6, memref.expand_shape 6, memref.assume_alignment 4,
memref.dim, memref.store, memref.copy, memref.atomic_rmw, linalg.fill 2 each, linalg.matmul 1: composed at run time, §9, so
they stay wrapped) and two ops mliri does not support, in runs that fail at both levels (`:target-intrinsics`): `llvm.inline_asm`
4 (LLVMIR/CPU/X86's x86 assembly) and `memref.view` 2 (load-store-128-bit-tile.mlir, above). Controls: eval's
`break-sparse-unary`, `-binary`, `-reduce`, `-select` (N5's, now through the wrappers) and at AOT `m2g-mutate-sparse-binary-left`
(the case's `o.Regions[1]` made `o.Regions[2]`: a left-only point runs the right region).
Rejected: a case of m2g's own for spEval's rules beside the registrations (a second path, outside the guard and the controls
that work by registration).

**A program a module** (DECISION 633-N8 (e)). No run needs a program of more than one module: every run of the set is
mlir-runner's on one input (the RUN line's pipe from one `mlir-opt %s`), its `-shared-libs` the runtime's C libraries, whose
functions mliri has natively (the runtime verification's `%tlir_runner_utils` is a typo at the pin, `%t` and
`lir_runner_utils`: no module either); no file links modules (no `mlir-link`, `llvm-link` or object file in a RUN line). One
program for several modules would cost more: a program is cached by its module's text and mliri's key (623 runs on 292
programs, a warm run builds none), and one for several would be built again when any of its modules changed, its Go file the
sum of theirs: a compile's memory grows with the file (S2's incident, 2026-12-08T15:53:37Z: one region of 1,553 ops took 7.47 GB
in go's compile, past the 3 GiB rule), where a module's program stays under 350 MiB. The cold cost is one build a module once
per mliri change (N7: 523.0 s for 292).
Rejected: programs by shape (w2g's sharing of wasm modules): MLIR modules here share no shape to merge, and the cache already
pays the cost once.

**The synthetic corpus at AOT** (DECISION 633-N8 (f)). S2's `bin/repr-mlir synth eval --aot` (S's synth.bash) sources
eval.bash and aot.bash with `aot_library` set (N7's line) and calls their functions: `mliri_build`, `mliri_key`, `m2g_check`,
`aot_prog`, `aot_run`, `aot_unbuilt`, with its own `aot_dir` (`.tmp/mliri/aot-synth`: its module copy and its work apart, a synth
run never removes eval's work). It shares the judge: its judge calls `arbace.mlir.mliri/aot-verdict` (verdict, digest and, with
N7's shape, the op counts). Since N8 it shares the program cache too: `aot_progs` (`.tmp/mliri/aot/progs`, set when aot.bash is
sourced) is the one cache `aot_prog` builds into and finds by its key (mliri's key, the module's text, the options), whatever
the entry point; each program holds its key and its owner (the `aot_dir`'s name: `aot`, `aot-synth`), and `aot_prune`, run after
a whole run, removes a program it did not use that another mliri made (another key) or that its own entry point owns, never the
other's at this key nor one being built. S2's side: synth.bash's prune loop (over its own `aot_dir/progs`) replaced by
`aot_prune`. (Since N10, §13, the cache is the worktrees' shared one, no owner kept, `aot_prune` only in the clean run's own.)
Rejected: a cache an entry point (S2's first shape): the same key and build in two places, and a whole run of one could not
see the other's programs; one prune for both by "used by this run" (a whole eval run would remove every synthetic program).

**S2's three bugs** (DECISION 633-N8 (g); the coordinator's, from S2's 2026-12-08T17:24:31Z report, rows of
test/mlir/divergences-synth.edn's `:mliri-bug`). `vector.to_elements` (VectorOps.td's ToElementsOp: the source's elements, one
result each, in row-major order, a 0-d vector's one) was missing: registered, with its m2g case. A rank-0 memref's
`memref.expand_shape` had strides 0 (no reassociation group to carry the source's stride): ExpandStridedMetadata.cpp:521-525's
special case gives every size and stride 1 (the pass -test-lower-to-llvm runs, TestLowerToLLVM.cpp:68-69), and so does mliri.
mliri's own `test/mlir/mliri-own/elements.mlir` holds both (CHECK lines by hand); controls `break-to-elements`,
`break-expand-shape`, and at AOT `m2g-mutate-to-elements`. The third, f8E8M0FNU's NaN printed `inf` (truncf, mulf, divf and
addf-f8E8M0FNU), is the pin's own print, not mliri's: printApFloat prints `APFloat(sem, bits).convertToDouble()` with `%lg`
(APFloatWrappers.cpp:83-90); convertToDouble converts to IEEEdouble (APFloat.cpp:5979-5990); initFromIEEEAPInt gives a type
without trailing significand bits the significand 1, its integer bit, its NaN (0xff) too; IEEEFloat::convert shifts it left by
53 - 1 = 52 (APFloat.cpp:2522-2524) and keeps the category NaN, unquieted (`is_signaling` false: NanOnly); and
convertIEEEFloatToAPInt (APFloat.cpp:3443 on) clears the integer bit, leaving the exponent all ones over a zero fraction: +inf's
bits, which printf prints `inf` (read in the pin's llvm/lib/Support/APFloat.cpp). The op's definition makes a NaN and the pin's
runtime prints inf: mliri's print unchanged (its toF64Bits says so since N2), the four rows out of S's `:mliri-bug` into a class of
their own in test/mlir/divergences-synth.edn, `:pin-print` (kind `:by-design`, the evidence above, S2's report kept as
`:reported`; next: S's generator expects the pin's `inf` in those lanes, or leaves them out as 633-S5 (a) does), so `:mliri-bug`
holds no row (the coordinator gave track N S's files for that edit; proposed on the board 18:11:28Z and 18:44Z). Rejected: printing
`nan` (S2's expectation from the definition): not what the pin's runner prints; the class `:pin-contradiction` (its rows are
cases the generator does not write, none recorded). synth's AOT entry point (`bin/lib/repr-mlir/synth.bash`, S2's) prunes the
shared cache with `aot_prune` (owner `aot-synth`) in place of its loop over its own `progs/`, which the shared cache left empty.

**No host path in a record** (DECISION 633-N8 (h); the coordinator's landing blocker, D's find on the row, 2026-12-08T18:19:20Z).
The AOT record's DIGEST hashed the run's stdout, and the runtime verification's programs print each failing op's location,
`Location: loc("PATH":L:C)`, PATH the file as lit's `%s` gives it: the pinned sources' absolute path on the host
(`$REPR_MLIR_SRC/llvm-project-23.1.5.src/mlir/test/...`, mliri's `rv-table` the same). 27 rows of `eval-aot-results.edn` (the
runtime-verification files' runs) held the host's path through their digests: with another `REPR_MLIR_SRC` (a private extraction,
another checkout, the clean run's `.tmp/gate-clean/SHA`) they differed. Now the digest is of the stdout with the sources'
directory (as given, and canonical) written `@MLIR_TEST@` (`arbace.mlir.mliri/host-text`); the run itself keeps lit's path (its
CHECK lines match `loc({{.*}})`). A check guards it: no run's output as digested, no row of eval's records (results and beside)
and no row of the AOT record holds a host path (`host-leak`: the sources' directory as given or canonical, the checkout's), else
the verb fails; its control `path-leak-subview` (test/mlir/controls-eval-aot.edn, kind `:path-leak`) requires the subject's
stdout as run to hold the path and as digested not to. The other records whose text or digest comes from a run hold no host
path: eval's results and beside (FileCheck's messages name the test relative to mlir/test), and, scanned for one, the runner's,
translate's, import's, diag's and synth's records (synth's programs are named under the checkout, relative); one record does,
directly, which is not mliri's: test/mlir/filecheck-results.edn's lit-self/missing-input-file.txt row (lit's exception names
`.../worktrees/mlir-fc/.tmp/lit-filecheck/...`), reported. Rejected: running mliri on paths relative to the sources (lit's `%s` is
absolute: the output would not be the runner's); a token in the record for each host (still the host's path in the run's file).

### 11.1 Results

2026-12-08, N8, each command one guarded process. The driver first in the dev module: the ArmSME files with SVL 128 as the
default, 27 of 29 runs passing (vector-load-store.mlir#11 failing at its second tile, load-store-128-bit-tile.mlir#8 at
memref.view), then at 256, 28 of 29 (633-N8 (b)). Then cold, before the merge (mliri changed, every program built again):
`bin/repr-mlir eval --aot` 17:39:50Z to 17:49:07Z, 293 programs built, 445.9 s in all, mean 1.52 s, at most 2.83 s, peak RSS 347
MiB, 0 failed; the programs' cache 1.8 GB. On 2cfd60c6a (mlir2-1208 92848aa8b merged; N8's work c008e3681):
`bin/repr-mlir eval --record` 17:52:57Z to 17:53:58Z: 294 files, 294 read, **624 runs, 618 pass**, 6 fail; beside 294 of 294;
floats 41 of 41; every non-pass in a class (`:target-intrinsics` 16 rows: 3 runs, load-store-128-bit-tile.mlir#8 and
LLVMIR/CPU/X86's 2, and 13 files without a run; `:pipeline-representation`, `:undefined-contents`, `:transform-not-preserving`
1 run each); 80 controls ok (N7's 76 and the four of §11). The rows that changed: the 16 ArmSME runs, fail to pass, and
sme.mlir#9, new and passing. `bin/repr-mlir eval --aot --record` 17:54:06Z to 17:55:31Z (700 programs cached, none built):
**624 runs at AOT, 618 pass, equal to eval**, every run's verdict, stdout digest and op counts eval's; 89 controls ok (71 of
eval's that run at AOT, 18 of m2g's); the rows that changed: the 16 runs and sme.mlir#9, and ten passing rows whose digest or
counts follow the SVL of 256 bits (outerproduct-f32.mlir and outerproduct-f64.mlir #11, #14, #17, #20 and tile-fill.mlir#1
print 8 x 8 tiles, ssve.mlir#10 copies in half the steps). In the programs 26,444 ops in compiled regions over the runs, 26,306
running their case compiled, 138 their own exec, all of them the runtime verification's wrappers but `llvm.inline_asm` 4 and
`memref.view` 2 in failing runs (§11, 633-N8 (d)); N7's 312 held the sparse ops' 155 and `arm_sme.streaming_vl`'s 15. Plain
again: eval 17:55:41Z to 17:56:40Z and eval --aot 17:56:40Z to 17:58:03Z, exit 0, every row as recorded. `--essential` (the
list made again by its rule: 85 files, 160 runs, load-vertical.mlir, vector-load-store.mlir and sme.mlir added as control
subjects) 17:58:15Z to 17:58:57Z, exit 0, 157 pass, 3 as eval, every one of the 89 controls run. `bin/repr-mlir eval m2g check`
17:59:02Z to 17:59:08Z, exit 0: 464 cases, 0 refused, its 8 controls ok. `bin/repr-mlir synth eval` 17:59:08Z to 18:00:15Z,
exit 0: 459 of 459 pass, as recorded, its 17 controls ok.

The landing blocker (633-N8 (h)) and S2's two bugs, on f77014a2c with N8's 5edc18ef0: `bin/repr-mlir eval --record` 18:15:11Z
to 18:16:06Z, 295 files, **625 runs, 619 pass** (elements.mlir#11 new and passing), 82 controls ok; `bin/repr-mlir eval --aot
--record` 18:16:09Z to 18:25:44Z, cold (mliri changed): 295 programs built, 456.5 s in all, mean 1.55 s, at most 3.08 s, peak
RSS 347 MiB; **625 runs at AOT, 619 pass, equal to eval**, 93 controls ok (`path-leak-subview` among them); the rows that
changed: the 27 runtime-verification runs' digests (now of the host-free text) and elements.mlir#11, new. `bin/repr-mlir eval m2g
check` exit 0, 465 cases. The proof that no record depends on the sources' place: eval --record (18:26:09Z to 18:26:58Z) on the
shared tree (`.tmp/mlir/src`), its three records kept; a private extraction, `REPR_MLIR_SRC=.tmp/n/src bin/repr-mlir corpus src`
in this worktree (the pin's SHA-256 and SHA-512 checked, 59 paths, 106 MB); eval --record (18:27:08Z to 18:27:57Z) and eval
--aot --record (18:27:57Z to 18:29:16Z) on it: `eval-results.edn`, `eval-beside.edn` and `eval-aot-results.edn` byte for byte
the shared tree's (`cmp`), the control's subject printing the private path and digesting none. Then on the shared tree
`--essential` (86 files, 161 runs: elements.mlir added as a control's subject) 18:29:35Z to 18:30:19Z, exit 0, 158 pass, 3 as
eval, 93 controls; plain eval --aot 18:30:19Z to 18:31:32Z, exit 0.

S2's synthetic corpus on mlir2-1208 d59b4c229 merged (8c610acd1): `bin/repr-mlir synth eval` 18:45:32Z to 18:47:11Z, 566
programs, **562 pass** (S2's record 560: vector-shape/elements.mlir and memref-views/collapse-expand.mlir now pass), the 4 others
f8E8M0FNU's NaN lanes; `synth eval --record` 18:47:49Z to 18:49:11Z with them in `:pin-print`, `:mliri-bug` empty, 25 controls
ok; `synth eval --aot --record` 18:49:16Z to 19:07:22Z, cold (mliri changed since S2's record): 570 programs built into the shared
cache (owner `aot-synth`), 959.9 s in all, mean 1.68 s, at most 9.80 s, peak RSS 1,049 MiB; 562 of 566 pass, the 4 others
`as-eval/pin-print`, ops in compiled regions 54,595, **none running its own exec** (vector.to_elements' 5 compiled), 18 controls
ok; the rows that changed: elements.mlir and collapse-expand.mlir, both levels. Neither synth record holds a host path. The shared
cache after both entry points' whole runs: 867 programs (297 eval's, 570 synth's), 5.2 GB.

## 12. N9: f8E8M0FNU's NaN as the pin prints it, and VL's default

**The synthetic corpus's f8E8M0FNU NaN lanes** (DECISION 633-N9 (a); the coordinator's, 2026-12-08, accepting 633-N8 (g)'s
reading: the pin prints `inf`, mliri is right, and the generator's expectation is what was wrong). S's generator
(`arbace.mlir.synth.e8m0`, S2's, given to track N for this) prints a NaN result of f8E8M0FNU as the pin's runtime prints it,
`inf` (`print-e8`), and each of its four programs (truncf-f32-, mulf-, divf- and addf-f8E8M0FNU) states the evidence in a rule
line (`print-rule-nan`: APFloatWrappers.cpp:83-90; APFloat.cpp:3720-3830, 2450-2560, 4392-4402, 3443-3500). `synth gen` rewrote
those four files alone (their CHECK lines' NaN lanes, `nan` and the overflows' `{{-?}}nan`, now `inf`; a rule line more); the
class `:pin-print` N8 made for them is gone, `:mliri-bug` stays empty; doc/mlir/SYNTH.md records it (its numbers, "The
classes", the decision). Rejected: keeping `nan` with the rows classed by design (N8's interim): the generator's CHECK lines
would hold a value the pin never prints; leaving the lanes out: they are settled at the pin.

**VL's default** (DECISION 633-N9 (b)). The pin does not fix the SVE vector length a run starts with: `%mcr_aarch64_cmd` is
`mlir-runner` or the build's emulator with the build's options (mlir/test/Integration/lit.local.cfg's configure_aarch64_mcr_cmd;
`ARM_EMULATOR_EXECUTABLE`, `ARM_EMULATOR_OPTIONS`, lit.site.cfg.py.in:66-75; docs/Dialects/ArmSME.md names only the first), and
its tests are written for any length: Linalg/CPU/ArmSVE/fill-1d.mlir:23-28 ("There are at least 4 f32 elements in every SVE
vector. For implementations with wider vectors, you should see more elements being printed", four CHECK lines),
pack-scalable-inner-tile.mlir:8-11 and 43-46 (`qemu-aarch64 -cpu max,sve-max-vq=[1-16]` named as one way to choose it; the test
sets 256 bits itself), contraction.mlir:76 and 112 (a sum divided by vscale). The readings: (1) SVE's architectural minimum,
128 bits (N3's, 633-N3 (a)): the length every test is written to pass at; (2) the emulator's default: QEMU's user mode with
`-cpu max` starts at its `sve-default-vector-length`, which mimics Linux's `/proc/sys/abi/sve_default_vector_length`, 64 bytes
(512 bits); that is known, not read at a pin here (no QEMU or kernel source on this host, no network), and the buildbot's
options are not at the pin. Measured, so that the choice is seen not to matter: `bin/repr-mlir eval` with the driver started at
VL 256 and at VL 512 (`.tmp/n/vlwrap.sh`, `mliridriver run --vscale 2|4`, 19:22:04Z to 19:23:58Z, and with the outputs kept
19:24:39Z to 19:26:44Z): 625 runs, 619 pass, every row the record's (the six failures the same: load-store-128-bit-tile.mlir#8
still on memref.view's bytes at VL 512 and SVL 256), the beside and floats checks and the controls as at 128. Six runs print
differently at 256 and 512 and pass at each: fill-1d.mlir#1, pack-unpack-mmt4d.mlir#8, arrays-of-scalable-vectors.mlir#1,
contraction.mlir #11 and #14, scalable-interleave.mlir#1 (the Async microbenchmarks' five print their timings, which differ run
to run). Decided: the default stays 128 bits, reading (1), and the question is recorded unsettled by the pin with both
readings; `--vscale N` runs another. An AOT record's digests would change with it (the six runs' stdout), its verdicts not.
Rejected: 512 bits as the emulator's default: a build option, not the pin's, and known only from outside it.

N9's results, on `mlir2-1208` bd207af75 merged (dae8f9a28; the coordinator's local head, 9b3c69451 posted after, its additions
lit's and FileCheck's records, none of eval's or synth's inputs): `synth gen --check` 19:40:48Z to 19:40:57Z, byte for byte, 566
programs; `synth eval --record` 19:40:57Z to 19:42:23Z, **566 of 566**, 25 controls ok; `synth eval --aot --record` 19:42:27Z to
19:44:12Z, **566 of 566**, every module cached (the four programs' module text unchanged: only their CHECK lines changed, their
AOT digests the same), no op on its own exec, 18 controls ok; the rows that changed: the four f8E8M0FNU programs, both levels.
`bin/repr-mlir eval` 19:44:19Z to 19:45:13Z, `eval --aot` 19:45:13Z to 19:46:28Z and `eval --aot --essential` 19:46:28Z to
19:47:36Z, each exit 0 on the records (625 runs, 619 pass, at both levels; 161 essential, 158 pass, 3 as eval).
On `mlir2-1208` 9b3c69451 merged (c3bedce7c, 2026-12-09), each exit 0 on the records: `eval` 07:26:13Z to 07:27:06Z, `eval --aot`
07:27:06Z to 07:28:20Z (625 runs, 619 pass at both levels), `synth eval` 07:28:20Z to 07:30:05Z and `synth eval --aot` 07:30:05Z
to 07:32:13Z (566 of 566 at both).

**633-N9 (b) settled** (the user, 2026-12-09, as the coordinator relayed it: "633-N9 (b) settled: VL's default is 512 bits
(QEMU's and Linux's default). This replaces 128."). mliri's VL at a run's start is 512 bits since N12 (§15): reading (2) above,
the emulator's default, which mimics Linux's; `--vscale 1` runs at 128.

## 13. N10: the AOT programs' cache shared by the worktrees

**DECISION 633-N10 (a): one cache of AOT programs for every worktree, `MAIN/.tmp/mliri-aot/KEY/PK/`** (the coordinator's,
2026-12-09, on N9's proposal). Before, each worktree kept its own `.tmp/mliri/aot/progs` (5.2 GB in this one and in mlir2, 2.6 GB in
m2-row), the same programs built again in each. Now `bin/lib/repr-mlir/aot.bash` keeps them at the main checkout's
`.tmp/mliri-aot` (found as `bin/lib/ci/musl`'s `shared_dir` finds the main checkout: the root less `/.tmp/worktrees/...`;
`MLIRI_AOT_SHARED` another), not under `.tmp/shared` (whose row's `[:age 30]` removes files one by one: an entry cut in half,
queue 485's failure); the clean run's clone keeps its own, `.tmp/mliri/aot/progs`. Every entry point that sources aot.bash uses it:
`eval --aot` and `synth eval --aot` (whose module copy and work stay its own, `.tmp/mliri/aot-synth`).

- **The key.** KEY is `aot_key_full`: mliri's key (its Go forms, libm's, the driver's, Go's VERSION), `aot_prog`'s recipe (its
  text as `declare -f` prints it: the m2g and go build lines, comments left out) and `go env GOARCH`; PK, under it, as before (the
  module's text, m2g's options). `go build` takes `-buildvcs=false` beside `-trimpath`: before, every build ran `git status` over
  the building worktree and stamped the program (`vcs.revision`, `vcs.modified`), so two worktrees' programs of one key differed in
  their bytes; now a key's program is the same bytes wherever it is built (proved below). The recipe's change made every program
  new once: the one cold rebuild, accepted.
- **Publishing.** A program is built under its entry's lock (`KEY/PK.lock`, flock: a second builder waits, then finds it) into a
  directory of the builder's (`PK.new.PID`) and published by one rename (`mv -T`); should the rename find a published entry (a
  builder outside the lock), the loser drops its copy and takes the winner's. A run never removes a published program. An entry
  without its program (a cut entry: a hand's or a prune's; a killed build leaves only its `PK.new.PID`) is a miss: built again and
  put in its place under the lock. A failed build stays the worktree's (`work/failed/PK`). A hit touches the entry: its mtime is the
  prune's clock.
- **The prune.** A run holds the cache's `.lock` shared from its start (`aot_begin`) to its end; `aot_prune` no longer touches the
  shared cache (it removed another worktree's programs: those of another key, and those of runs this one did not have, every
  worktree's eval being owner `aot`); test/gate/caches.edn's row prunes it, `[:size 8 :lru] :entries 2 :lock ".lock" :free-gib 25
  :min-gib 6`: KEY/PK whole, the least recently used first, never while a run holds the lock (the prune's exclusive `flock -n`
  fails and it leaves the cache alone). `.tmp/mliri` itself (the driver, its print, the module copies and work directories) has a
  row of its own, `:keep` (remade by key).
- **What would break without it**, had two worktrees shared the old directory: the same `PK.new` for both builders (one's `rm -rf`
  deleting the other's build in progress: a spurious "not built"); `rm -rf "$p"; mv "$p.new" "$p"` removing a program the other
  had published and was about to run (its row "m2g: no AOT run"), or, if it reappeared in between, `mv` nesting one inside the
  other; `aot_prune` deleting the other's programs mid-run; each binary stamped with its builder's commit.

Proofs (test/mlir/aot-cache-test.bash, on a private cache under TMPDIR, never the main checkout's; each case an `eval --aot
--only` run judged against the record's rows): 1 a cold run builds and passes; 2 a warm run builds nothing; 3 **the control**: an
entry whose `prog` is removed is a miss, built again, and the run passes; 4 a leftover `PK.new.PID` and an entry holding only its
key are no failure; 5 **the negative control**: a cached program replaced by a wrong one makes the run fail (the judge sees what the
cache gives); 6 a run holds `.lock` shared (an exclusive `flock -n` fails while it runs, succeeds after): 07:39:53Z to 07:41:57Z,
all ok. With a second worktree of the same commit (`.tmp/n/wt2`, `git worktree add --detach`): `--same`, each building the list's
programs into a cache of its own: the same KEY, every program the same bytes (`cmp`, 3 of 3), 07:42:22Z to 07:43:00Z; `--race`,
both at once on one empty cache, 07:43:00Z to 07:43:18Z, and `--race --all`, eval's whole list in both at once, 07:43:33Z to
07:45:48Z: both runs pass against the record, no build fails, each of the 297 programs built once (166 by one, 131 by the other: the
other waited on the entry's lock and found it), no builder's directory left.

Then on the shared cache itself (`/root/arbace-mac/.tmp/mliri-aot`, created by the first run; HEAD ed20be58a, the key
`b5f6af00...`): `eval --aot` cold 07:45:55Z to 07:47:45Z, 297 programs built, none failed, 625 runs, 619 pass, 6 fail, as recorded
(the record compared, exit 0); `synth eval --aot` cold 07:47:45Z to 07:52:38Z, 570 programs built, 566 of 566 pass; warm, `eval
--aot` 07:52:38Z to 07:54:11Z and `synth eval --aot` 07:54:11Z to 07:56:07Z, 0 built (704 and 570 cached), the same verdicts. The
cold builds were quick (0.11 s and 0.31 s mean) because Go's build cache was warm from the race's identical builds; the cold
build from an empty Go cache stays §9.1's and §11.1's. The cache then held 867 entries, 5.2 GiB, no `PK.new.PID` and no cut
entry left. test/gate/caches-test.bash: the plain test all ok (18); `--coverage` now covers `.tmp/mliri` and `.tmp/mliri-aot`,
and still fails on the other names it lists, none of them this file's (the MLIR rows D adds, and rv64i's `guest-goroot`, `rv64i`,
`rv64i-torture`).

## 14. N11: the X86 runs, x86's AVX-512 ops, memref.view's bytes

N4 put 38 rows in `:target-intrinsics` (§4, "The target families"); N7 and N8 took ArmSME's out but one. N11 (the coordinator's,
2026-12-09) takes the rest: what each X86 run needs, ported where bounded, and load-store-128-bit-tile.mlir#8. The pin's sources
cited are llvm-project 23.1.5's (`mlir/`, `llvm/tools/lli/`, `clang/lib/Headers/`, `clang/lib/AST/ExprConstant.cpp`).

**DECISION 633-N11 (a): the lli runs are mliri's.** Vector/CPU/X86's runs are `mlir-opt ... | mlir-translate --mlir-to-llvmir |
%lli --entry-function=F ...` (`%lli` lli, or Intel SDE's `sde -tgl -- lli` and `sde -spr -- lli`: the directory's and AMX's
lit.local.cfg). Prepare takes the lli stage as a runner when the stage before it is `mlir-translate --mlir-to-llvmir`
(`arbace/mlir/mliri.ae`: `runner-tools` holds `lli`, `%lli` a substitution, `entry-function` and `dlopen` value options); mliri
runs the module mlir-opt gives, at the program's own level as every eval run (MLS11 (a)): translate and lli are the pin's way of
running that program on the CPU. The entry is `-entry-function`'s (lli.cpp:184-187, `main` by default) and its result is not
printed but the exit status: lli's default JIT is ORC (lli.cpp:109-111), which runs the entry as `int main(int, char **)` by
`orc::runAsMain` and returns its result (:1171-1184); the driver's `--entry-point-result lli` (a void entry's status 0). Rejected:
the run on llvmi over Arbace's translation (ML9's `runner`): the same program a level lower, which N11 does not need.

**DECISION 633-N11 (b): x86's AVX and AVX-512 ops, each the semantics of the intrinsic the pin lowers it to**
(`go/arbace/mliri/ops_x86.ae`):
- `x86.avx.intr.dot` (X86.td's DotOp, :447-484): `llvm.x86.avx.dp.ps.256` with mask 0xff (X86Dialect.cpp's
  `DotOp::getIntrinsicOperands`, :84-95), VDPPS: in each 128-bit half the four products, the first two and the last two summed,
  then the two sums added, each step rounded to f32 (avxintrin.h's `_mm256_dp_ps`, :1420-1460), the result in every lane of the
  half.
- `x86.avx512.mask.compress` (MaskCompressOp, :47-96): the active elements of `a` in order, then the pass-through's elements at
  the positions left: `src`, else `constant_src`, else zeros (X86Dialect.cpp :63-82; clang's constant evaluator of the compress
  builtins, ExprConstant.cpp :13319-13357).
- `x86.avx512.vp2intersect` (Vp2IntersectOp, :207-258): k1's bit i set when a's element i equals one of b's, k2's bit j when b's
  element j equals one of a's (avx512vp2intersectintrin.h :34-48).
dot.mlir, mask-compress.mlir, vp2intersect-i32.mlir and sparse-dot-product.mlir pass at both levels.

**DECISION 633-N11 (c): memref.view's bytes.** `memref.view` (MemRefOps.td's ViewOp, :2445-2520) as MemRefToLLVM.cpp's
ViewOpLowering (:1809-1919) lowers it: the source's aligned pointer moved by the byte shift, offset 0, row-major strides over
the sizes given. A 1-byte element type is a plain view of the source's slots; a wider one (2, 4, 8 or 16 bytes) a `ByteView`
over the source buffer (`value.go`): an element's bytes read and written little-endian (x86-64's and AArch64's), by
`memref.load`, `memref.store`, `vector.load` and `vector.store`; an i128 element two words of the vector, low first (mliri's
integers are at most 64 bits: i128 lives only in such a copy). An op that takes one slot an element over a byte view fails
(`checkedAt`), as does a view of a view or of another element kind. mliri's own test `test/mlir/mliri-own/view.mlir` (i32,
i16 with a dynamic size, i8, f32 stored, i64, i128 copied; its CHECK lines by hand, little-endian).

**DECISION 633-N11 (d): `:pin-rejects`** (by design): Vector/CPU/X86/AMX's seven tests write their tiles as vectors
(`x86.amx.tile_load %arg0[%0, %0] : memref<2x4xbf16> into vector<2x4xbf16>`), where the pin's X86.td takes `!x86.amx.tile`:
`AnyAMXTile` and the rest are `AMXTileOf`, a `ShapedContainerType` over `IsAMXTilePred` (`isa<AMXTileType>`, :739-758), and
tile_load's format parses `qualified(type($res))` as an AMXTileType (:881-882). mlir-opt rejects each file before anything runs;
the pin's own dialect tests write `!x86.amx.tile<16x64xi8>` (test/Dialect/X86/AMX/). lit runs them only with
`MLIR_RUN_X86_AMX_TESTS`. Porting AMX's semantics would make mliri pass seven tests the pin rejects. Rejected: `:target-intrinsics`
(deferred), the class N4 gave them before their runs were planned: nothing is deferred, the pin decides.

**Ruled: 633-N11 (d) n/a** (the user, 2026-12-09, as the coordinator relayed it: "633-N11 (d) → n/a. The seven X86/AMX files
the pin rejects leave the denominator, as 633-D19 (a) did for the cases mlir-opt rejects: the eval level cannot apply to a test
the pin itself rejects."). `:pin-rejects` is `:kind :na` since N12 (§15).

**DECISION 633-N11 (e): `:vl-below-svl`** (by design), load-store-128-bit-tile.mlir#8; it supersedes 633-N8 (c). With
memref.view's bytes the run's only obstacle is the vector lengths: `test_load_store_zaq0` is not streaming
(TestLowerToArmSME.cpp:75-77, `StreamingLocally` with `ifRequiredByOps`), sizes two 128-bit tiles by vector.vscale (VL / 128) and
views their bytes as `memref<?x?xi128>`; `vector_copy_i128`, streaming, copies a `vector<[1]x[1]xi128>` tile, SVL / 128 on a side.
At mliri's defaults, VL 128 (633-N9 (b)) and SVL 256 (633-N8 (b)), a 2 x 2 tile from 1 x 1 views: out of bounds, undefined
behaviour at the pin, where mliri stops. By hand (2026-12-09, 08:33:08Z to 08:33:09Z, the driver of the committed forms, its
output judged by FileCheck 23.1.5 against the test): VL 128 fails, VL 256, 512 and 1024 (`--vscale 2`, `4`, `8`) pass; and with
`--svl-bits`, VL 256 at SVL 512 and VL 512 at SVL 1024 fail, VL 512 at SVL 512 passes: inside its buffers exactly when VL >= SVL.
The defaults stay (633-N9 (b)); the row is classed by its cause.

**Then 633-N9 (b) settled** (the user, 2026-12-09: VL's default 512 bits, §12): at VL 512 and SVL 256 #8 passes; since N12
(§15) `:vl-below-svl` holds no row, and the control `vscale-128-tile` (#8 with the driver's `--vscale 1`) must fail.

**DECISION 633-N11 (f): what `:target-intrinsics` keeps, and what each needs** (deferred, 4 runs):
- rsqrt.mlir#1: `x86.avx.rsqrt`, `llvm.x86.avx.rsqrt.ps.256` (X86.td:427-441), VRSQRTPS, whose result is the CPU's
  approximation (xmmintrin.h:308-325, "approximate"); the test's comment says Intel's and AMD's differ and its CHECK takes both,
  each value just below the true one (1.99... for 0.25): the correctly rounded 1/sqrt fails it, and no pinned source gives either
  CPU's values. Needs: a CPU's table from a source that can be pinned.
- test-inline-asm.mlir#1 (`xor` in AT&T syntax), test-inline-asm-vector.mlir#1 (`vaddps`, `vblendps`, Intel syntax) and
  inline-asm-vector-avx512.mlir#1 (`vmovdqu32`): `llvm.inline_asm`'s x86 assembly, which needs an assembler and an x86 CPU with
  AVX and AVX-512. x86i (`go/arbace/x86i`, the asm crop's) runs the scalar `xor` but no VEX or EVEX form; repr/asm's assembler is on
  the Arbace side (a side table at prepare, as the runtime verification's). The first is bounded by that bridge alone; the other
  two need AVX and AVX-512 in x86i, the asm crop's work. inline-asm-vector-avx512 also needs `llvm.mlir.global`'s array form
  (`global_type`, `value`), which mliri's globals (memref.global's `type`) do not read yet.

**The controls** (each must come out ok). eval's, `:break` (the op made to fail its run): `break-x86-dot` (dot.mlir#1),
`break-x86-mask-compress` (mask-compress.mlir#1), `break-x86-vp2intersect` (vp2intersect-i32.mlir#1), `break-memref-view`
(view.mlir#12); run again at AOT. m2g's, `:m2g-mutate` (the op's case mutated, compiled, must fail): `m2g-mutate-x86-dot-halves`
(`h += 4` made `h += 8`: the second half not summed), `m2g-mutate-x86-compress-pass` (`pass[i]` made `pass[0]`),
`m2g-mutate-x86-vp2intersect-k2` (k2 never set), `m2g-mutate-view-wide` (vector.store's i128 words swapped). A swap-check control
whose other run is not in an `--only` list is now left, not an error (it stopped the judge on N11's targeted list).

### 14.1 Results

On `mlir2-N-mliri` 8f40fccb2 (base `mlir2-1208` 60981d63b), 2026-12-09. Targeted first (`--only` the 20 files of X86, the
128-bit tile and the own view test, 21 runs): eval 08:27:14Z to 08:27:34Z, every non-pass in a class, eval's 4 new controls ok;
`eval --aot` 08:29:23Z to 08:29:48Z, the 4 m2g controls ok (the compress one first written `pass[i]` made `0`, which left `pass`
unused: no program built, the control wrong for that reason; made `pass[0]`). Then the whole list on the records of N10:
`eval` 08:30:54Z to 08:32:16Z and `eval --aot` 08:32:48Z to 08:44:47Z (290 programs built cold for mliri's new key, 0 failed):
at both levels **296 files, 639 runs, 624 pass**, 15 fail, every non-pass in a class (`:pin-rejects` 7, `:target-intrinsics` 4,
`:vl-below-svl` 1, `:pipeline-representation`, `:undefined-contents`, `:transform-not-preserving` 1 each), beside 296 of 296,
floats 41 of 41, every control ok; 28 rows differ from the records, all N11's: 13 X86 runs new (4 pass, 9 fail in a class), their
13 `:no-runs` file rows gone, view.mlir#12 new (pass), load-store-128-bit-tile.mlir#8's reason (memref.view supported, now its
out-of-bounds access); no row lost. Recorded: `eval --record` 08:45:06Z to 08:46:03Z, `eval --aot --record` 08:46:07Z to
08:47:29Z. Then each exit 0 on the records: `eval` 08:47:34Z to 08:48:30Z (86 controls ok), `eval --aot` 08:48:30Z to 08:49:48Z
(726 cached, 101 controls ok; ops in compiled regions 27,011, 26,818 running their case compiled, 193 their own exec: AMX's ops
and llvm.inline_asm in failing runs among them), `eval --aot --essential` 08:49:48Z to 08:50:36Z (161 runs, 158 pass). The
synthetic corpus, for the load and store paths changed: `synth eval` 08:50:52Z to 08:52:13Z, **566 of 566**, 25 controls ok;
`synth eval --aot` 08:52:13Z to 09:06:05Z, 570 programs built cold into the shared cache (0 failed), **566 of 566**, no op on its
own exec, 18 controls ok. `bin/repr-mlir eval m2g gen` 469 cases, 0 refused; `eval m2g check` ok with its controls.

Of the 16 rows `:target-intrinsics` held before N11 (load-store-128-bit-tile.mlir#8, LLVMIR/CPU/X86's two runs and 13 X86 files
without a run): 4 pass (dot, mask-compress, vp2intersect-i32, sparse-dot-product), 7 are `:pin-rejects` and 1 `:vl-below-svl` (by
design), 4 stay deferred (rsqrt and the three inline-asm runs, 633-N11 (f)).

## 15. N12: the user's two rulings of 2026-12-09

The user ruled two things on 2026-12-09 (relayed by the coordinator, verbatim):
- "633-N11 (d) → n/a. The seven X86/AMX files the pin rejects leave the denominator, as 633-D19 (a) did for the cases mlir-opt
  rejects: the eval level cannot apply to a test the pin itself rejects."
- "633-N9 (b) settled: VL's default is 512 bits (QEMU's and Linux's default). This replaces 128."

Made so (N12, on `mlir2-1208` 392fa9a8a, then 063184d1c merged: next 60510e7a9, MLIR's row landed):
- `:pin-rejects` is `:kind :na` (`test/mlir/divergences-eval.edn`, its `:decided` "queue 633, N11; 633-N11 (d) n/a, the user,
  2026-12-09 (extending 633-D19 (a))"): the seven AMX runs out of the REAP cells' denominators. The header names `:na`.
- mliri's SVE vector length at a run's start is 512 bits, vscale 4 (`interp.go`'s Run; `--vscale 1` the driver's way to 128).
  SVL stays 256 (633-N8 (b)), so a non-streaming function's VL is at least SVL, and load-store-128-bit-tile.mlir#8 passes:
  `:vl-below-svl` holds no row, kept (as the synthetic corpus's emptied classes are) with a note. The control
  `vscale-128-tile` (#8 with the driver's `--vscale 1`) must fail: it holds the class's cause, VL below SVL. The driver's usage
  lines name both defaults (`--svl-bits`' said 128, stale since 633-N8 (b)).
- No other check runs mliri at a VL it does not set: `bin/repr-mlir runner check`'s 21 files hold no scalable vector (none
  names vscale or a scalable dimension), so its record cannot move; synth's programs are run again below.

### 15.1 Results

On 392fa9a8a with the change, before recording (N11's records): `eval` 09:13:38Z to 09:14:41Z, 639 runs, **625 pass**, 14 fail,
one row differing, load-store-128-bit-tile.mlir#8 `:fail` → `:pass`, 87 controls ok (`vscale-128-tile` among them: #8 at
`--vscale 1` fails); `eval --aot` 09:14:48Z to 09:22:13Z (315 programs built for mliri's new key, 0 failed), 625 pass, 8 rows
differing: #8 `:fail` → `:pass`, and seven passes still passes whose AOT stdout digest or op count follows VL: fill-1d.mlir#1,
pack-unpack-mmt4d.mlir#8, arrays-of-scalable-vectors.mlir#1, contraction.mlir #11 and #14, scalable-interleave.mlir#1 (N9's six,
§12: they print more lanes at 512) and sve.mlir#1 (its digest the same, its loop 285 steps at 512 where 597 at 128); 102
controls ok. Nothing worse. Then 063184d1c merged (b6da83f6a), and recorded: `eval --record` 09:22:47Z to 09:23:48Z, `eval --aot
--record` 09:23:48Z to 09:26:49Z (727 cached). Each exit 0 on the records: `eval` 09:26:55Z to 09:28:33Z (87 controls ok), `eval
--aot` 09:28:33Z to 09:29:53Z (102 ok), `eval --aot --essential` 09:29:53Z to 09:31:07Z (161 runs, 158 pass, 93 ok), `synth eval`
09:31:07Z to 09:33:12Z (**566 of 566**, 25 ok), `synth eval --aot` 09:33:12Z to 09:50:25Z (570 programs built into the shared
cache for the new key, **566 of 566**, no op on its own exec, 18 ok; its record unchanged: no synthetic program is scalable).
`eval-beside.edn` unchanged. Every non-pass in a class: `:pin-rejects` 7 (n/a), `:target-intrinsics` 4, and the three by design.

The REAP matrix's MLIR cells (`bin/reap`, judged without recording, 09:50:35Z to 09:50:49Z), against `test/reap/matrix.edn` as
next recorded it before N11: eval **1,220 / 7 / 4 (9 n/a)**, recorded 1,214 / 7 / 16 (2 n/a); AOT **1,191 / 3 / 4 (7 n/a)**,
recorded 1,185 / 3 / 16 (0 n/a). The deferred share 16 → 4 in both: rsqrt.mlir#1 and the three inline-asm runs. The matrix and
the crops' scores are not N's to record (outside MLIR's crop paths).

## 16. N13: llvm.inline_asm on x86i, the eval and AOT cells' last deferred

The coordinator's N13 (2026-12-09): the eval and AOT cells' last 4 deferred rows (§14, 633-N11 (f)). Three are `llvm.inline_asm`
runs, done here; rsqrt.mlir#1 stays deferred in N13 (**633-N13-1 (a)**: VRSQRTPS's result is a CPU's approximation and no pinned
source gives either vendor's). The user ruled **633-D22 (a)** (2026-12-09): rsqrt.mlir#1 is recorded on the main host's CPU (AMD
EPYC 7763, Zen 3, VRSQRTPS) and ported. N13 wrote the recorder (`test/mlir/rsqrt/recorder/`, dbe142bf5: VRSQRTPS ymm over every
float32 input under a stated MXCSR, the table or model it implies, the special rows and a 2^32 sweep of the model against the CPU;
its doc comment the spec), run by main on the amd64 host; the port into x86i follows the record (§17). The scope posted first (the board, 09:55:25Z): the three runs need `xor` (AT&T), `vaddps`
and `vblendps` (Intel, VEX.256) and `vmovdqu32` (Intel, EVEX.512): EVEX's decoding in x86i and the AVX families, those
instructions with every VEX and EVEX form (the coordinator's rule for a scope above about 3 hours), not the ISA. The pin's sources
cited are llvm-project 23.1.5's.

**DECISION 633-N13-2 (a): the snippet assembled at prepare, on the tools' host, into a side table.** `arbace.mlir.mliri`'s
`inline-asm-table` walks a test's ops as the driver walks them (the runtime verification's keys, §4) and writes, for each
`llvm.inline_asm`, `gen/NAME.asm.tsv`'s line `INDEX<TAB>HEX<TAB>BINDINGS` (or `INDEX<TAB>!REASON`, the run's failure at that op):
- the text as AsmPrinter's EmitInlineAsmStr makes it (llvm/lib/CodeGen/AsmPrinter/AsmPrinterInlineAsm.cpp:140-334: Intel's
  `.intel_syntax` prefix, `$$`, `$N`, `${N:M}`, the dialect variants `$(...$|...$)` with Intel the second; a `${:...}` special
  refused), each operand printed as X86's printer prints it (`%reg` in AT&T, a memory operand `(%reg)` or `[reg]`; the modifiers
  b, w, k, q, x, t, g);
- the operands bound to registers from the constraints (`=`, `*`, `&`, `%`, the first alternative of `|`, tied digits, `{reg}`,
  r/q/R/l, a/b/c/d/S/D, x/v/Y, m/o/V/p; a clobber skipped): the fixed ones first, then each from its class's allocation order (GR64's,
  X86RegisterInfo.td:585-588; XMM0-15), all distinct, a tied input its output's. One legal allocation, not LLVM's register
  allocator's choice: a snippet whose result depends on which legal registers were chosen reads an operand LLVM's rules leave
  undefined (an output before it is written without `+` or `&`);
- the text assembled by repr/asm's amd64 assembler (`arbace.repr.asm/read-items` and `arbace.asm.amd64.obj/assemble`, the pin's X86
  tables as `arbace.tablegen` reads them), its `.text` the HEX; a snippet with relocations or data refused;
- BINDINGS `res|argK:CLASS:REG:BYTES`: CLASS `r` a general register, `x` a vector register, `m` memory read, `M` memory written
  (an indirect output; REG holds its address), BYTES the operand's (a memory operand's its `operand_attrs` `elementtype`'s).
Rejected: an assembler in Go beside x86i (a second encoder to keep equal to repr/asm's); assembling on the host's CPU (no amd64 host
here, and the pin's way is LLVM's own assembler, repr/asm's port).

**DECISION 633-N13-3 (a): the snippet run on x86i.** `go/arbace/mliri/ops_asm.go`: the driver's `--inline-asm TABLE` attaches each
entry to its op by walk index (the op's name checked); the snippet runs alone in an address space of its own: its code mapped
executable at 0x10000, a 64 KiB stack, each memory operand's bytes (its pointer's buffer elements, the elementtype long,
little-endian) mapped from 0x1000000; the inputs in their registers (a vector's lanes packed into the ZMM register, `x86i.CPU`'s
`SetVec`), every other register zero, MXCSR 0x1f80; x86i steps until RIP reaches the code's end (at most 2^24 instructions); the
outputs read back (a general register masked to its width, a vector's lanes from `Vec`), a written memory operand copied back. An
instruction x86i does not execute stops the run (SIGILL, `:unimplemented`), as the CPU without it would. x86i is the asm crop's
(`go/arbace/x86i`, with `emu` and `crt`): mliri's driver is built with them (`bin/lib/repr-mlir/eval.bash`'s `mliri_key` and
`mliri_build`), and so are m2g's programs (§9: the op's own case, compiled; `bin/repr-mlir eval m2g gen`, 471 cases). x86i's work
(doc/asm/AMD64.md §10, "Queue 633, N13"): EVEX decoded (maps 1-3), the families `avxfp` (vaddps, vblendps, blendps), `avxmov`
(vmovdqu, vmovdqu8/16/32/64) and `kmask` (kmovb/w/d/q), every VEX and EVEX form of each, with x86i's own programs
(`test/asm/x86i/avx.s`, `avx512.s`) and controls.

**DECISION 633-N13-4 (a): the pointers the AVX-512 run needs.** inline-asm-vector-avx512.mlir's memory operand is
`llvm.getelementptr %addr[%c0, %c0]` over `llvm.mlir.addressof @const16`, an `llvm.mlir.global` of `!llvm.array<16 x i32>`:
- `llvm.mlir.global`'s array form: `global_type` an `!llvm.array<N x T>` (nested arrays flattened) of a scalar, `value` dense
  elements, a string's bytes or a scalar (zero without one), a buffer of T's elements (`llvmGlobal`);
- `llvm.getelementptr` (LLVMOps.td's GEPOp): `rawConstantIndices` with INT32_MIN (GEPOp's kDynamicIndex) taking the next
  operand, the first index stepping over the element type's allocation size, the next ones into arrays and vectors (a struct not
  built), the sizes as DataLayout gives them on x86-64 and AArch64 (a scalar's bytes, a vector's rounded to its power-of-two
  alignment, an array N times its element's, `!llvm.ptr` 8); a pointer into a buffer moves by the buffer's elements (the byte
  offset divided by their size, `Buffer.Elem`), one at an address by bytes.

**The controls** (eval's, run again at AOT; each must fail): `no-asm-xor`, `no-asm-avx512` (`:no-asm`: the run without the side
table), `asm-mutate-xor` (`:asm-mutate`: the snippet's bytes 4831c0, xor rax, rax, made 4889c8, mov rax, rcx: -42 printed),
`asm-mutate-avx512-reg` (the result's binding `res0:x:0:64` made `res0:x:1:64`: zmm1 read, zeros printed). test-inline-asm-vector's
RUN line has no FileCheck (the exit status judges it at the pin, and mliri's verdict is the same); its stdout holds the five vectors
its CHECK lines name: by hand, the host's FileCheck (LLVM 23.1.7, `/usr/lib/llvm23/bin`) passes the run's stdout against the test's
CHECK lines (2026-12-09, 11:02:00Z), though the pin's RUN line does not ask it.

### 16.1 Results

On 5c6770271 with dbe142bf5 (the recorder, outside every run below), the plain runs on the committed records, one at a time
through the guard, each exit 0 (`.tmp/n/chain.tsv`, times from the clock):
- x86i's AVX programs (11:05:25Z to 11:05:38Z): `avx.s` and `avx512.s` run by x86i exit 0, each made to fail by the injections
  `avxfp:xmm` and `avxmov:xmm` (exit 1); decoded, avx 164 and avx512 128 instructions pass; the judge's `# cpu: none` row passes
  and its verdict on a wrong status fails; the two judged controls differ.
- `eval` (11:05:38Z to 11:08:26Z): 296 files, 639 runs, **628 pass**, 11 fail; beside 296 of 296; floats 41 of 41; 91 controls
  ok (`no-asm-xor`, `no-asm-avx512`, `asm-mutate-xor`, `asm-mutate-avx512-reg` among them). The fails by class: `:pin-rejects` 7
  (n/a), `:pipeline-representation` 1, `:undefined-contents` 1, `:transform-not-preserving` 1, `:target-intrinsics` 1
  (rsqrt.mlir#1).
- `eval --aot` (11:08:26Z to 11:13:33Z): 731 programs cached, 639 runs, **628 pass**, 11 fail, each as eval's; 27,011 ops in
  compiled regions, 26,824 running their case compiled, 187 their own exec; 106 controls ok.
- `eval --aot --essential` (11:13:33Z to 11:15:34Z): 161 runs, 160 pass, 1 fail (`:undefined-contents`, as eval); 95 controls ok,
  11 left (their subjects outside the subset).
- `synth eval` (11:15:34Z to 11:18:51Z): **566 of 566**, 25 controls ok.
- `synth eval --aot` (11:18:51Z to 11:38:24Z): 570 programs built for the new key (0 failed), **566 of 566**, 54,595 ops all
  running their case compiled, 18 controls ok.

`:target-intrinsics` holds rsqrt.mlir#1 alone, at both levels, until §17's port.

## 17. VRSQRTPS recorded and ported (633-D22 (a)); the runner's object file (633-D26 (a))

The user's ruling **633-D22 (a)** (2026-12-09): rsqrt.mlir#1 is recorded on the main host's CPU (AMD EPYC 7763, Zen 3, VRSQRTPS) and
ported. N13 wrote the recorder (`test/mlir/rsqrt/recorder/`, dbe142bf5); main ran it on the amd64 host and committed the record
`test/mlir/rsqrt/vrsqrtps-zen3.edn` (641620307 on `mlir2-rsqrt`, sha256 76e996c9...543d; merged here as 7a1fa009c): family 25,
model 1, stepping 1, microcode 0xa0011d1; k 12 for both exponent parities (2 x 4096 entries, inline hex); the exponent rule over
fields 1-254, 0 differing; 33 special rows and 15 under DAZ and FTZ (the same outputs); the model swept equal to the CPU over all
2^32 inputs (0 differ, 4.7 s); rsqrtrec exit 0.

**The port, the record's model exactly** (doc/asm/AMD64.md §11):
- `go/arbace/x86i/rsqrt_table.ae`: generated by `test/mlir/rsqrt/table.ae` (`go REC OUT`: the record's hex per parity, the rules as
  constants, the record's CPU and date; a record of another model refused) into Go, converted to forms by repr/go's reader;
  `table.ae check REC FORMS` holds the forms' strings and constants to the record (equal).
- `x86i.Rsqrt32` (`sem_rsqrt.ae`): a positive normal (exponent field e, mantissa m) gives T[p][m >> 11] with p = (e - 127) & 1, its
  exponent field moved by -(e - 127 - p) / 2; a NaN `x | 0x400000`; +0 and the positive denormals 7f800000, -0 and the negative
  denormals ff800000, +inf 0, -inf and every negative normal ffc00000 (the record's `:rules`, its denormals `as-zero`). The family
  `rsqrt`: RSQRTPS, RSQRTSS, VRSQRTPS (VEX.128, VEX.256) and VRSQRTSS, register and memory forms; no MXCSR flag; a rounding mode
  other than nearest (not recorded) SIGILL.
- mliri: `x86.avx.rsqrt` (X86.td's RsqrtOp, :427-441: llvm.x86.avx.rsqrt.ps.256) is `rsqrtLane` per element, `x86i.Rsqrt32`
  (`ops_x86.ae`); m2g's case is the same code (`bin/repr-mlir eval m2g gen`: 472 cases, 471 before). rsqrt.mlir#1 prints
  `( 2.82812, 1.99976, 1.41406, 0.999878, 0.707031, 0.499939, 0.353516, 0.249969 )`, which its CHECK's regex takes.
- `:target-intrinsics` (`test/mlir/divergences-eval.edn`) holds no row; kept, as the emptied classes are.

**Controls:** `rsqrt-exact` (`test/mlir/controls-eval.edn`, `:driver-flags ["--rsqrt-exact"]`: the driver's `x86.avx.rsqrt` the
correctly rounded 1/sqrt, `( 2.82843, 2, 1.41421, 1, 0.707107, 0.5, 0.353553, 0.25 )`) must fail rsqrt.mlir#1, and does, at eval
and at AOT; x86i's `inject-rsqrt-table` (a table bit flipped, `X86I_INJECT=rsqrt:table`) and `inject-rsqrt-rsqrt-xmm` must fail
`test/asm/x86i/rsqrt.s`, and do.

**The runner's object file (633-D26 (a), the user 2026-12-09):** our JIT's object file is Go's: simple.mlir#13 and #18's
`-dump-object-file` writes the run's C translated by cf2g and compiled by TamaGo's go (the package's archive), the program linked
from it run and judged too, the `ls` RUN lines judged; `:object-file` closed (doc/mlir/RUNNER.md, "The object file"; 14ca0f8b2).

### 17.1 Results

On 9c1bd9a87 (11ec6dad9 merged with mlir2-1208 074c22a0f), the records from whole runs, then the plain runs on them, one at a
time through the guard, each exit 0 (`.tmp/n/chain15.tsv`, times from the clock):
- `eval --record` (12:22:19Z to 12:25:29Z) and `eval --aot --record` (12:25:29Z to 12:30:56Z): the one row that moved in both,
  rsqrt.mlir#1, `:fail` (`:target-intrinsics`) to `:pass`; the 13 runtime-verification AOT digests already 074c22a0f's.
- `eval` (12:30:56Z to 12:35:35Z): 296 files, 639 runs, **629 pass**, 10 fail; beside 296 of 296; floats 41 of 41; 92 controls ok
  (`rsqrt-exact` among them). The fails by class: `:pin-rejects` 7 (n/a), `:pipeline-representation` 1, `:undefined-contents` 1,
  `:transform-not-preserving` 1.
- `eval --aot` (12:35:35Z to 12:40:26Z): 732 programs cached, 639 runs, **629 pass**, 10 fail, each as eval's; 27,011 ops in
  compiled regions, 26,825 running their case compiled, 186 their own exec; 107 controls ok (`eval:rsqrt-exact` at AOT among them).
- `eval --aot --essential` (12:40:26Z to 12:41:48Z): 86 files, 161 runs, 160 pass, 1 fail; 95 controls ok, 12 left (their
  subjects outside the subset).
- `synth eval` (12:41:48Z to 12:44:01Z): 566 of 566; 25 controls ok. `synth eval --aot` (12:44:01Z to 13:10:33Z): 570 programs
  built, 566 of 566; 18 controls ok.
- `runner check` (13:10:33Z to 13:12:21Z): 18 files, 35 runs, OK; 13 controls ok (`no-dump-object`, `positive-dump-object` among
  them), on the records of 14ca0f8b2, which the merge did not move.
## 18. As built: the math passes and the shared greedy driver (queue 633, D-math)

The runner's two by-design classes `:math-approximation` and `:math-expansion` held two runs whose CHECK lines print the values
of MLIR's own approximations and expansions, which mliri, computing each math op as the function itself, did not give. They are
closed by porting the passes and running them at prepare, as the RUN line names them.

The driver, `arbace.mlir.greedy` (`arbace/mlir/greedy.ae`), is built from track L's port in `canonicalize.ae` (mlir2-L-bytecode
7b83bcd66, written for the Canonicalizer, never wired or run), each part checked against the pin and fixed where it differed. It
is shared: the math passes are its first users, and L's successor builds `-canonicalize` on it. It ports
GreedyPatternRewriteDriver.cpp with applyPatternsGreedily's default config (bottom-up, `GreedySimplifyRegionLevel::Aggressive`,
maxIterations 10, folding and constant CSE on): the LIFO worklist filled in post-order, each op first erased when trivially dead
(wouldOpBeTriviallyDead), then folded (OperationFolder::tryToFold, the trait folds of Operation.cpp, insertKnownConstant's hoisting
and uniquing per isolated region), then matched by the PatternApplicator (a stable sort by benefit, any-op patterns too), the
notifications re-adding operands' defining ops and users, and simplifyRegions between iterations. Its API: `(apply-patterns-greedily!
root cfg)`, true when converged; `cfg` holds `:patterns` (`{:root :name :benefit :rewrite}`), the folder hook `:fold`, the
materializeConstant hook `:materialize`, `:region-simplification`, and the knobs `:top-down?`, `:max-iterations`, `:max-rewrites`,
`:fold?`, `:cse-constants?`; `(on-forms forms f)` runs `f` on a section's root (forms in, forms out); the rewriter's `create!`,
`replace-op!`, `erase-op!`, `modify-in-place!`, `replace-all-uses-with!`, `set-insertion-point!` and the IR accessors.

The folds, `arbace.mlir.fold`: arith's folders of the ops the passes build (ArithOps.cpp, with CommonFolders.h's constant folds
rounded exactly by repr/mlir's apfloat), vector's broadcast, shape_cast, extract and insert (VectorOps.cpp), tensor's dim and
splat, math.powf when its result is exact, and ArithDialect::materializeConstant. An op whose folder is not ported is refused by
name, never left unfolded: math's other folders (constant-only, libm's values) are refused when all their operands are constants.

The passes: `arbace.mlir.math-approx` (PolynomialApproximation.cpp, its 16 approximations, ReuseF32Expansion and
handleMultidimensionalVectors; TestPolynomialApproximation.cpp's pass with `enable-avx2`) and `arbace.mlir.math-expand`
(ExpandOps.cpp, its 17 expansions and the `ops` option); each constant as the C++ builds it (a float literal rounded as C++
rounds it, then converted to the element type). mliri's prepare (`arbace.mlir.mliri/math-passes`) runs them when they are the RUN
line's first passes, on the root or on each `func.func` of a `-pass-pipeline`'s nesting; `enable-avx2` is refused (its
`x86.avx.rsqrt` is VRSQRTPS's own approximation), so X86/math-polynomial-approx-avx2.mlir#1 keeps its pass skipped and passes as
before.

### 18.1 Results

- IR level, `bin/repr-mlir eval passes` (`test/mlir/math_passes_check.ae`, `test/mlir/math-passes.edn`): the pin's
  Dialect/Math/polynomial-approximation.mlir (CHECK and AVX2) and expand-math.mlir (CHECK, and CHECK-FILTER with `ops=tanh,tan`,
  split at `// -----`), and Arbace's own `test/mlir/math-passes/erf-f16.mlir`, run through the passes, printed by the asmprinter and
  judged by arbace.filecheck: 5 of 5 pass. Its controls, 5 of 5 failing as they must: `mute-erf` (ErfPolynomialApproximation off),
  `mute-tanh` (convertTanhOp off), `f32-expansion-last` (the driver's order: the approximations before ReuseF32Expansion, so the
  tie at benefit 1 goes the other way; the pin's f16 cases check only that no math op is left, so erf-f16.mlir holds the order),
  `driver-no-fold` and `no-broadcast-fold`. The worklist's own order (greedy's `*broken*` `:top-down` or `:lifo-off`) gives
  polynomial-approximation.mlir's output byte for byte, the constants hoisted by the next iteration either way, so no control of
  it fails on these tests.
- Runner (`bin/repr-mlir runner check`): math-polynomial-approx.mlir#1 and test-expand-math-approx.mlir#1 (and their files) fail
  → pass, nothing else moved; 35 runs, 31 pass; controls 13 of 13 (the two new `:math-off`); recorded, `runner-reap.edn`
  regenerated (`reap-rows --check`: 0 unclassified, 2 of 2 controls).
- eval: no file of `mliri-files.txt` runs a math pass, so its rows cannot move (`bin/repr-mlir eval` below).

### 18.2 Left (owed work, not by design)

The coordinator's answers of 2026-12-09: refusing by name is right, folding silently or wrongly never; what is refused is owed.
- math's folders whose values are libm's (MathOps.cpp: `constFoldUnaryOp` over `std::` functions, absf, ceil, copysign, cos, sin,
  erf, exp, exp2, expm1, floor, log, log1p, log2, log10, round, roundeven, rsqrt, sqrt, tan, tanh, trunc, atan, atan2, cbrt, fma,
  ctlz, cttz, ctpop, ipowi and the rest): refused when all their operands are constants (`arbace.mlir.fold`'s refusal names the op).
  Each needs the host libm's value as the C++ computes it (`std::exp` on double or float), as mliri's `go/arbace/libm` ports give it.
- `math.powf` beyond exact results (`std::pow`'s rounded value): refused when the result is not exact.
- Any other op with a folder that is not ported is refused by name, for L12's `-canonicalize` to extend.
- `enable-avx2` at the run: lifted once N's rsqrt port (VRSQRTPS on x86i, mlir2-N-mliri 11ec6dad9) is in `mlir2-1208` (the
  coordinator's word); X86/math-polynomial-approx-avx2.mlir#1 then runs its pass.
- The IR level runs in the nightly gate step `mlir-units` (`test/gate/crops/mlir.edn`, controls `test/mlir/math-passes.edn`).


## 19. The words it read and dropped (mlir-words-1224)

Built as main ruled, not ruled by the user. A census of the attributes, properties and options mliri read and then dropped in
silence (the page of mlir-words-1224, ranked by how often a program meets them) found six that change what a program prints. Each
is now taken as MLIR's lowering to LLVM takes it at llvmorg-23.1.5, or refused by name, in the words arbace.kernel.mlirflat
refuses it with, so that the census classes the two roads' refusals together. The code is `go/arbace/mliri/words.ae`.

- **arith's rounding modes** (`roundingmode` on addf, subf, mulf, divf, ArithOps.td:96-127; truncf's, ArithOps.td:1563-1595). They
  were dropped: every op rounded to nearest. ArithToLLVM lowers an op with a mode to `llvm.intr.experimental.constrained.*` in
  that mode (ArithToLLVM.cpp:92-110, 158-162, 193-197, 204-210; arith-to-llvm.mlir:388-440). `floatBinRounded` computes the exact
  result (math/big) and rounds it to the type in the mode, once: `downward`, `upward`, `toward_zero`, `to_nearest_away`;
  `to_nearest_even` or no mode is the IEEE operation. On a type narrower than f64 the exact value is first rounded to odd in
  float64 (the nearest double, nudged toward the exact value only when its last bit is even), then to the type in the mode: 53
  bits are at least twice the type's precision and two more, so the two steps give the exact value's one rounding (Boldo and
  Melquiond, "When double rounding is odd", 2005), as mlirflat's `fp-round` does. f9b29f6ead nudged whatever the last bit, and
  so rounded twice: `1.0 + -0x1.fffffep-54 : f32` downward gave 1.0, where it is 0x3F7FFFFF. A result that is exactly zero
  takes the mode's sign (downward gives -0). A result between -0 and the least negative subnormal goes, downward or away from
  zero, to that subnormal: `truncFloat`'s neighbour of a zero below it was +2^-149 until e165ac2110 (`(y > 0) == up` held for
  y = -0 going down), so -2^-149 * 0.5 downward gave 2^-149 and to_nearest_away -0. LangRef's constrained intrinsics take the
  mode as an assumption about the environment, where mliri sets it for the operation; no MLIR tool is among the pinned LLVM
  packages (lli and opt alone), so the rows state IEEE 754's meaning of the mode the operation names.
  `roundingMode` reads the mode by keyword or by its case number (the generic print writes `roundingmode = 2 : i32`;
  ArithBase.td:180-195's cases 0-4) and refuses another. truncf read the number as its keyword and so ignored it; it now reads it
  the same way.
- **math.log1p and math.expm1**. They were the C library's. MLIR's `-convert-math-to-llvm` (in `-convert-to-llvm` and
  `-test-lower-to-llvm`) makes them `log(1 + x)` and `exp(x) - 1`, each step rounded to the type (MathToLLVM.cpp:201-264, 266-329,
  approximate-log1p's default true, Passes.td:846; math-to-llvm.mlir:55-75, 130-160), and that is what mlir-runner prints. The C
  library's would be the better number: in f32, log1p(1e-10) is 1e-10, where the lowering gives 0. complex.log1p and complex.expm1
  (ComplexToStandard.cpp:406, 518-519, 781-782) follow the same rule. A RUN line whose pipeline has `-convert-math-to-libm` keeps
  the C library's (MathToLibm.cpp:188-199): `pipeline-passes` gives it the driver option `--math-to-libm` (Options.MathToLibm).
  test/mlir/mliri-own/complex.mlir is such a line.
- **f80 and f128**. mliri holds a value in 64 bits, as a float64, and held these two as NaN (`fget`): `1.0 + 2^-60 : f80` printed
  nan and ended 0. A module with either anywhere (an operand's, a result's, an argument's or an element's type) is now refused
  before its entry runs, `float: the float type f80`, as mlirflat refuses both (its `narrow`, class `float`; doc/core/LIMITS.md
  §13). No test of the records has either type: the three corpora have none, only words-f80.mlir and words-f128.mlir, so no
  recorded row moves and no test only carries such a value. (689043a12c refused a rounding mode on either by itself; the
  type's refusal always comes first, so that check is gone.)
- **dlti's index width** (`dlti.dl_spec` on the module, ConvertToLLVMPass.cpp:176-178, func-to-llvm-datalayout.mlir:10-17). An
  index of other than 64 bits is refused, `attr: builtin.module's attribute dlti.dl_spec, an index of N bits`. MLIR runs such a
  module with a narrower index, which mliri does not model. Before, it ran with 64 bits: 2^31 - 1 + 1 printed 2147483648 where
  MLIR prints -2147483648.
- **a layout that is not strided** (`affine_map<(d0, d1) -> (d1, d0)>` on a memref; TypeConverter.cpp:488-493,
  BuiltinAttributeInterfaces.cpp:114-117, 161-200). It is refused, `layout: a memref of the layout MAP`, as mlirflat refuses it;
  MLIR's lowering fails on it. A map that strides (identity, or one result without floordiv, ceildiv or mod) still runs. A
  layout of no kind mliri knows, before a memory space (`memref<2x2xf32, #test.memref_layout<"hello">, 1>`, the test
  dialect's), is refused alike, `layout: a memref of the layout #test.memref_layout<"hello">`: MLIR takes its strides from
  its interface, which mliri has not; it ran with the identity's strides until e165ac2110. Alone in the list, and so last, it
  is a layout all the same (the reader's attr-role), not a memory space as 7f46602985 called it (`testLayout`;
  words-layout-alone.mlir).
- **a memory space that is not an integer** (`#gpu.address_space<workgroup>`; TypeConverter.cpp:498-506). It is refused,
  `memory-space: a memref in the memory space S, not an integer`; MLIR's lowering has no address space for it.
- **a store to a constant memref.global** (MemRefOps.td:1170-1173, 1202-1204). It is undefined, and in the lowered program the
  global is an LLVM constant in read-only memory. The store now faults, `global: a store to the constant global @NAME`, with
  SIGSEGV's status 139. It used to succeed. The check is at the buffer, so a subview or cast of the global faults too:
  `Buffer.Set` and vector's store, maskedstore, transfer_write and scatter. mlirflat refuses the store where it sees it, on the
  get_global's own value.

The refusals of the module (the dlti, layout, memory-space and float checks) run once the AOT program is attached, before
the entry (`wordsChecked`). So a refused module fails alike at eval and at AOT.

### 19.1 Results

- mliri's own tests, test/mlir/mliri-own/: words.mlir has five runs. The first prints the values. The second and third store
  to a constant global, one by memref.store and one by vector.store. The fourth, #17 (entry `odd`), rounds once where twice
  differs: f32's addf and subf in four modes, bf16's, and a vector<2xf32>'s; its values, computed by hand, are gcc 15.2's
  (fesetround and -frounding-math, the same sums in f32 and __bf16: 19 rows alike; to_nearest_away, which C has not, by hand
  alone). The fifth, #18 (entry `tiny`), rounds -2^-150 next to -0: f32's, bf16's and f16's mulf and divf, arith.truncf from
  f64, their positive mirrors, and f64's overflow and ties; its values are the reading's exact rationals (stage 0), and gcc
  15.2's in C's modes (the reading's 3360 random cases, 0 different). words-layout.mlir, words-layout-other.mlir,
  words-layout-alone.mlir, words-memspace.mlir and words-dlti.mlir are refused, one each (`not mlir-runner ... 2>&1`);
  words-f80.mlir three times (entries main and trunc with a mode, plain without) and words-f128.mlir once, an f128 only a
  memref's element, carried by memref.copy and never read. The fourteen runs pass at eval and at AOT; their rows are recorded.
  At the base 24090a23af each fails. The base driver prints the values rounded to nearest (truncf too: 1065353216 for
  upward) and log1p and expm1 as 1e-10. Both stores end 0, and the three modules run (1, 1, 2147483648).
  At f9b29f6ead #17 prints 1.0 (1065353216, bf16 16256) in every lane, and words-f80.mlir's #6 and #7 end 0 printing nan.
  At 689043a12c #6 and #7 are refused by their mode (`attr:`), #8 prints nan and ends 0, and words-f128.mlir prints 2 and ends 0.
  At e165ac2110 #18 gives 1 for each negative lane downward and -0 (-2147483648, -32768) away from zero, and
  words-layout-other.mlir runs and prints 1. At 7f46602985 words-layout-alone.mlir is refused as a memory space.
- Their mutants (`MLIRI_MUTANT`, `wordsMutant`), run by hand:
  - `rounding-nearest` gives #14 the base's values;
  - `constant-writable` ends #15 and #16 with 0;
  - `words-unchecked` runs the three refused modules;
  - `rounding-twice` (f9b29f6ead's nudge) gives #17 f9b29f6ead's values;
  - `wide-float` lets f80 and f128 through: words-f80.mlir's three print nan and end 0, words-f128.mlir prints 2;
  - `zero-neighbour` (truncFloat's neighbour of a zero before the cure) gives #18 e165ac2110's values;
  - `unknown-layout` runs words-layout-other.mlir (and words-layout-alone.mlir: alone, the layout is not a memory space).

  The control `words-log1p-libm` (test/mlir/controls-eval.edn, `--math-to-libm`) fails #14 at eval and at AOT, as it must.
- The files whose rows could move were run by `bin/repr-mlir eval --only` and `--aot --only`: complex.mlir, enums.mlir,
  fma.mlir, Complex/CPU/correctness.mlir, SparseTensor/CPU/sparse_complex_ops.mlir and Standard/CPU/test_subview.mlir (a
  constant global that is never stored). All 23 runs pass, as recorded. complex.mlir passes because its pipeline has
  `-convert-math-to-libm`: before `--math-to-libm` was added, its row failed. A grep over mliri-files.txt and runner-files.txt
  finds no file that uses a rounding mode, dlti, a memory space that is not an integer, or a store to a constant global.

### 19.2 Left

- mlirflat still computes math.log1p and math.expm1 as the C library's, whatever the pipeline. Main's ruling put this row on mliri
  alone. No list runs it on both roads today.
- mlirflat refuses a store to a constant global only on the get_global's own value. A store through a subview, cast or call of it
  lowers, and at run time it writes the evaluator's copy.
- Pipeline options are not modelled: `approximate-log1p=false` and convert-to-llvm's `index-bitwidth`.
- (mlirflat's `strides-of` took a layout of no kind it knows as the identity's strides until 7f46602985; it refuses it now, in
  mliri's words: doc/core/SPEC.md §35.15.)
