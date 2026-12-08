# mliri: MLIR's programs run at their own level

mliri is ML8's interpreter (doc/mlir/MLIR-SURVEY.md §7, §14's ML8 row, MLS11 (a)): an MLIR module runs at the level its author
wrote it, with no lowering pipeline. This page is the as-built record of its foundation (queue 633, track N, 2026-12-08).

## 1. The shape

- **repr/mlir hands the module over as its generic print.** `arbace.mlir.mliri` (`arbace/mlir/mliri.ae`, on the tools' host)
  reads a test file with `arbace.repr.mlir/read-section` and prints its forms with `arbace.repr.mlir.print/section-text`; that text
  is all the driver sees. A file repr/mlir does not read is not run (its row is `:unread`, the reader's stop its reason).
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
  (`asm/normalize`) and the text is the same bytes (`test/mlir/eval-beside.edn`).
- **The runs.** For each RUN line of the file with an `mlir-runner` stage (lit's reader, `arbace.mlir.corpus.runs`: the script,
  the substitutions, the shell's commands), the runner's `-e` (default `main`) and `-entry-point-result` (default `f32`,
  JitRunner.cpp's) name the entry and how its result prints; the `mlir-opt` stage before it is skipped (MLS11 (a)), but for the
  passes whose semantics the program does not carry by itself (below); the FileCheck stage after it judges the run's stdout (and
  its stderr after it when the runner's stage merges `2>&1`) with the line's own arguments, `%s` the test file, by
  `arbace.filecheck`; the exit status as lit's pipefail and `not` want it. A row is `FILE#LINE`, LINE the RUN line's first.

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
  with `reduce`, `forall` with `in_parallel`), affine (`for`, `if`, `apply`, `min`, `max`, `load`, `store`), index (its
  arithmetic, comparisons and casts);
- arith: every integer op at every width up to 64 with two's-complement wrap (`*_extended`, the division family with their faults,
  shifts past the width as the mathematical value: poison in MLIR), the float ops with IEEE semantics (each result rounded to its
  type: f16 and bf16 through float64 and round-to-nearest-even with subnormals; `minimumf`, `maximumf`, `minnumf`, `maxnumf` with
  their NaN and signed-zero rules; `truncf`'s rounding modes), the casts, `select`, `cmpi`, `cmpf` (all 16 predicates), dense
  constants (splat, nested, hex blobs, complex, sparse), all elementwise over vectors and tensors;
- math through `go/arbace/libm` (musl's and ARM's optimized routines, as the host's C library computes the lowering's calls); the
  f32 functions libm has no f32 port of (exp2, log2, log10, erf, erfc, cbrt) computed in f64 and rounded once;
- complex (values as `*Cplx`; `pow` ported from ComplexToStandard's `powOpConversionImpl`, the rest through Go's `math/cmplx`);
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
  the named ops that print none (fill, matvec, vecmat, dot, batch_matmul, transpose, broadcast, reduce, the elementwise ones) from
  their definitions, `linalg.index`;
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
| `-generate-runtime-verification` | not yet: the class `:runtime-verification` |
| `-test-arith-emulate-wide-int` | nothing to do (the emulation keeps the values), but a CHECK prefix that checks the emulated representation is `:pipeline-representation` (by design) |

## 5. Results (2026-12-08, this branch's base 7d6e45986)

`bin/repr-mlir eval` (`make mlir-eval`; 14 s, 1.15 GiB peak, one guarded process; the driver's light build 1.4 s warm): the 118
files of `test/mlir/mliri-files.txt` (the top level of Integration/Dialect's Arith/CPU, Complex/CPU, ControlFlow, LLVMIR/CPU,
Linalg/CPU, Math/CPU, MemRef, Standard/CPU, Tensor, Tosa/CPU and Vector/CPU), 98 read by repr/mlir, 134 runs, **100 pass**, 34
fail, every non-pass in a class; the :beside check 98 of 98. By family (runs passing / runs; files unread):

| family | runs | unread files |
|---|---|---|
| Arith/CPU | 26 / 31 | 0 |
| Complex/CPU | 1 / 1 | 0 |
| ControlFlow | 1 / 1 | 0 |
| LLVMIR/CPU | 3 / 3 | 0 |
| Linalg/CPU | 9 / 10 | 13 |
| Math/CPU | 3 / 5 | 0 |
| MemRef | 2 / 20 | 0 |
| Standard/CPU | 3 / 3 | 0 |
| Tensor | 0 / 8 | 0 |
| Tosa/CPU | 0 / 0 | 1 |
| Vector/CPU | 52 / 52 | 6 |

Every Vector/CPU run read passes. MemRef's and Tensor's non-passes are all the runtime verification's tests.

The non-passes by class (`test/mlir/divergences-eval.edn`):

| class | kind | rows |
|---|---|---|
| `:runtime-verification` | deferred | 27 runs |
| `:unread-custom` | deferred | 18 files |
| `:apfloat` | deferred | 6 runs |
| `:unread-error` | deferred | 2 files |
| `:pipeline-representation` | by design | 1 run |

## 6. The negative controls

`test/mlir/controls-eval.edn`, run with every eval: `:positive` (a passing run must pass), `:swap-check` (a run's output judged by
another test's CHECK lines must fail), `:break` (the run again with one op's semantics broken by `--break OP`: its first result made
wrong, or for an op without results its first operand; arith.addi, arith.mulf, vector.contract, vector.print, vector.reduction,
vector.transfer_read, scf.for: each must fail its program), `:beside-mutate` (the driver's print with one token changed must read
to other forms). 14 controls, all as they must be. A first choice of swap pair, reductions-i32 against reductions-i64's CHECK
lines, passed: the two tests print the same values; the control now uses reductions-f32's.

## 7. Divergences kept by design

- Out-of-range shifts, `fptosi`/`fptoui` out of range and the like are poison in MLIR; mliri gives a fixed value (the
  mathematical shift; saturation; NaN to 0). A program whose output depends on poison has no defined output.
- `vector.contract` and `vector.fma`-free contractions multiply then add, each rounded (no fused multiply-add: the JIT may fuse
  `llvm.fmuladd` on a host with FMA).
- The f32 math functions without an f32 port in libm are computed in f64 and rounded once.
- `base@` addresses are mliri's own.

## 8. Next

The next burst starts from: the integration head's merge (more files read: E1b's transform ops, the outerproduct alias fix); the
runtime verification (`-generate-runtime-verification`'s inserted checks as a driver option, their messages in the ops' generic
print); the minifloats and the APFloat runtime; ComplexToStandard's formulas for the other complex ops; the Integration
subdirectories (Vector/CPU/ArmSVE, AMX, X86: scalable vectors and target intrinsics), SparseTensor, Async, GPU's CPU paths; then
§7.3's later rows.
