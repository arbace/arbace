# MLIR's synthetic corpus (ML8)

ML8's last deliverable (doc/mlir/MLIR-SURVEY.md §7.5, "The cases"): programs written by a committed generator, one family a set of
MLIR ops, whose expected outputs are computed from each op's definition at llvmorg-23.1.5, never from a run, and judged at eval by
mliri (doc/mlir/MLIRI.md) as the Integration programs are, by their own CHECK lines. The corpus asks mliri what the Integration
tests do not: every edge value of every width, every predicate, the corner cases of the lowerings mliri ports. Track S of queue
633, built 2026-12-08 (start 14:29:49Z; the corpus generated at 15:11:16Z, the record written at 15:12:17Z, by the files' times)
on `mlir2-S-synth` from `mlir2-1208` 94eed29a9. S2 (started 15:40:50Z by the board, on `mlir2-S-synth` 489f27ad5) added the AOT
level (each program compiled by m2g, built and run, its run equal to its eval run: "The AOT level"), four families (scf,
arith-casts, vector-shape, memref-views), f8E8M0FNU (DECISION 633-S10) and index's cmp a program a predicate: 566 programs.

## The commands

| command | what it does |
| --- | --- |
| `bin/repr-mlir synth gen` (`make mlir-synth-gen`) | writes `test/mlir/synth/FAMILY/*.mlir` and `test/mlir/synth/files.txt` (the families' directories made afresh) |
| `bin/repr-mlir synth gen --check` (`make mlir-synth-check`) | writes into `.tmp/mlir-synth/gen` and compares with the committed corpus byte for byte (`diff -r`) |
| `bin/repr-mlir synth eval` (`make mlir-synth-eval`) | runs every program through mliri and judges it against `test/mlir/synth-results.edn`, the classes and the controls |
| `bin/repr-mlir synth eval --record` (`make mlir-synth-eval-record`) | the same, writing `test/mlir/synth-results.edn` |
| `bin/repr-mlir synth eval --only LIST` | the programs LIST names (paths under `test/mlir/synth`, one a line) alone, judged against their rows: a row not run is no difference, no broken-rule control runs |
| `bin/repr-mlir synth eval --aot` (`make mlir-synth-aot`) | the AOT level: every program compiled by m2g and run, judged by its CHECK lines and against its eval run, against `test/mlir/synth-aot-results.edn`, `test/mlir/divergences-synth-aot.edn` and `test/mlir/controls-synth-aot.edn` (`--only LIST` as eval's) |
| `bin/repr-mlir synth eval --aot --record` (`make mlir-synth-aot-record`) | the same, writing `test/mlir/synth-aot-results.edn` |

`eval` reuses mliri's harness: `arbace.mlir.mliri`'s `prepare` reads each program with repr/mlir and writes its generic print and
its runs (the list is `@test/mlir/synth/PATH` a line, the checkout's paths), `bin/repr-mlir eval build`'s driver
(`.tmp/mliri/mliridriver`, `MLIRI_EXE` another) runs `run -e main --entry-point-result void` on each (stdin from /dev/null,
`MLIRI_TIMEOUT`, default 60 s), and `arbace.mlir.mliri/judge-run` judges each run (exit status, FileCheck with the RUN line's
`--match-full-lines`). mliri's own judge is not used: its beside, semantics and floats rows need the Integration source. Work in
`.tmp/mlir-synth/`. No edit to `arbace/mlir/mliri.ae` or mliri's Go forms.

Files: the generator `arbace/mlir/synth.ae` (verbs `gen`, `list`, `broken`, `judge`, `aot-controls`, `judge-aot`) over
`arbace/mlir/synth/num.ae` (the values), `prog.ae` (a program's text), `arith.ae`, `math.ae`, `index.ae`, `complex.ae`, `vector.ae`,
`memref.ae`, and since S2 `scf.ae`, `casts.ae`, `vshape.ae`, `mviews.ae`, `e8m0.ae` (the families); `bin/lib/repr-mlir/synth.bash`;
`test/mlir/synth/`, `test/mlir/synth-results.edn`, `test/mlir/divergences-synth.edn`, `test/mlir/controls-synth.edn`, and the AOT
level's `test/mlir/synth-aot-results.edn`, `test/mlir/divergences-synth-aot.edn`, `test/mlir/controls-synth-aot.edn`. All under the
crop's paths (`bin/lib/version.bash`'s `arbace_crop_paths`: `arbace/mlir/*`, `bin/lib/repr-mlir/*`; `test/mlir/` outside every key).

## How the values are computed

`arbace.mlir.synth.num` holds the definitions, nothing of mliri:

- Integers as exact integers: an op's mathematical value reduced modulo 2^n to the signed representative (`s`), its unsigned one
  where the op reads its operands unsigned (`u`); the cases an op leaves undefined or poison return nil and are not generated
  (DECISION 633-S1).
- Floats as exact values: `{:k :fin :r RATIONAL}`, signed zeros, infinities and NaNs (a NaN's sign true, false or `:any`). An op's
  exact result (a rational for add, sub, mul, div, fmod, fma; sqrt by integer square root with a sticky half) is rounded once to
  the type by `arbace.repr.mlir.apfloat/round-rational` (Arbace's port of APFloat's rounding, round to nearest even, its overflow
  as APFloat's `handleOverflow`, APFloat.cpp:1490-1513: infinity, a NaN in a NaN-only type) and read back from its bits. The
  special cases follow IEEE 754 (and APFloat's `addOrSubtractSpecials`, `multiplySpecials`, `divideSpecials` for the small
  floats).
- Printing (`float-print`): C's `%g` at precision 6 written exactly (`fmt-g`: the decimal rounded half to even, as glibc and musl
  write an exact tie), `-0`, `inf`, `-inf`, `nan`, `-nan`; `{{-?}}nan` and `{{-?}}0` where the definition leaves the sign open
  (DECISION 633-S2); f8E8M0FNU's NaN `inf`, as the pin prints it (`arbace.mlir.synth.e8m0`'s `print-e8`, DECISION 633-N9 (a)).
- Literals (`float-lit`): a short exact decimal when there is one, else the bit pattern in hex
  (`Parser::parseFloatFromIntegerLiteral`), so that no literal is rounded by the reader.

A generated case is a value the definition fixes. The values were never taken from mliri's output; mliri agreed on 456 of 459
programs at S's record, its three disagreements its bugs, on 548 of 566 at S2's, its 18 disagreements six bugs, on 560 of 566
after N7 fixed two of them, and on all 566 since N8 fixed two more and N9 made the generator print f8E8M0FNU's NaN as the pin's
runtime does, the third S2 reported not a bug of mliri's (below).

## The print formats (at the pin)

- `vector.print` of a vector: VectorToSCF.cpp:704-841 (DecomposePrintOpConversion): `( ` before each dimension's elements, `, `
  between them, ` )` after, a newline at the end; a 0-d vector printed as one element, `( x )`.
- Its elements (ConvertVectorToLLVM.cpp:1664-1719): f32 `printF32`, f64 `printF64` (CRunnerUtils.cpp:54-66: `%g`, a NaN with its
  sign bit `-nan`), f16 and bf16 `printF16`, `printBF16` (Float16bits.cpp:142-150, 199-209: `std::ostream << float`, `%g`), index
  `printU64` (CRunnerUtils.cpp:53, unsigned), i1 zero-extended and other integers sign-extended to `printI64`
  (CRunnerUtils.cpp:52; VectorToSCF.cpp:727-753 extends a vector's odd widths first), the other floats `printApFloat`
  (APFloatWrappers.cpp:83-90: `%lg` of `convertToDouble`).
- `vector.print str "..."`: the string without a newline (each printed value follows its label on the same line).
- `printMemref*` (RunnerUtils.h:44-63 `printMemRefMetaData`, 143-203 `MemRefDataPrinter`, 218-240 `printMemRef`;
  RunnerUtils.cpp:88-220 the entry points): `Unranked Memref ` (or `Memref ` for the ranked `printMemref1dF32` ...), `base@ =
  0x...` (matched by `{{.*}}`), `rank = R offset = O sizes = [...] strides = [...] data =` and a newline, then `[` before each
  dimension, `, ` between elements, a newline after a row's `, ` when the dimension is above 1, R - dim + 1 spaces before each but
  the first, `]` after; a rank-0 memref `[x]`. Ported as `arbace.mlir.synth.memref/memref-lines`. A literal `[[` in a CHECK line
  is written `{{\[\[}}` (FileCheck's `[[` opens a variable).

## The families

Each program is `func.func @main()` printing labelled lines; its header comments name the rules its expectations come from
(file:line at llvmorg-23.1.5), its RUN lines are the pipeline MLIR's tools would run (mliri runs the program at its own level,
MLS11 (a)). Counts at the record: programs, CHECK lines, printed values (vector lanes and scalars).

| family | programs | CHECK lines | values | eval passes | AOT passes |
| --- | ---: | ---: | ---: | ---: | ---: |
| arith-int | 166 | 3,212 | 22,156 | 166 | 166 |
| arith-float | 71 | 654 | 12,377 | 71 | 71 |
| arith-smallfloat | 126 | 1,174 | 22,184 | 126 | 126 |
| math | 46 | 171 | 2,469 | 46 | 46 |
| index | 32 | 346 | 3,560 | 32 | 32 |
| complex | 12 | 302 | 4,000 | 12 | 12 |
| vector | 19 | 376 | 727 | 19 | 19 |
| memref-scf | 2 | 75 | 75 | 2 | 2 |
| scf | 59 | 333 | 2,346 | 59 | 59 |
| arith-casts | 18 | 611 | 13,693 | 18 | 18 |
| vector-shape | 10 | 323 | 4,284 | 10 | 10 |
| memref-views | 5 | 401 | 401 | 5 | 5 |
| total | 566 | 7,978 | 88,272 | 566 | 566 |

At S's record: 459 programs (arith-smallfloat 120, index 23, the four S2 families absent), 6,286 CHECK lines, 64,529 values, 456
passing; at S2's first record, before N7's fixes, 548 of 566 at both levels (index 22, complex 10). Values count a CHECK line's
comma-separated items when it prints a vector, else 1 (a memref's data line 1).

S's corpus after the merge of mlir2-1208 at 546ba85e5 (N6's m2g, M2, D5; 2026-12-08, the driver rebuilt at 15:25:12Z): `gen
--check` byte for byte, 456 of 459 pass, the same three `:mliri-bug` rows, the 17 controls ok, the record unchanged.

- **arith-int** (ArithOps.td:271-1020, 1197-1268, 1352-1878; LangRef.md:10639-11239, 12461-12553): addi, subi, muli, divsi, divui,
  ceildivsi, ceildivui, floordivsi, remsi, remui, andi, ori, xori, shli, shrsi, shrui, minsi, maxsi, minui, maxui at i1, i8, i16,
  i32, i64, i7 and i33 (each edge value against each, as vectors: 140 programs; every op on scalars: 7); the flags (nsw, nuw on
  addi, subi, muli, shli; exact on divsi, divui, shrsi, shrui), only the cases where the result stays defined (7); cmpi's ten
  predicates (7); extsi, extui between widths, trunci (with nsw, nuw where defined), index_cast and index_castui (index 64 bits).
  Edge values of iN: 0, 1, -1, 2, -2, min, max, min+1, max-1, 0b0101... and its complement (distinct).
- **arith-float** (ArithOps.td:1025-1337, 1425, 1564, 1701-1765, 1850, 1958; LangRef.md:4222-4245, 10592-11093, 12590-12985):
  addf, subf, mulf, divf, remf (fmod: the dividend's sign, exact), minimumf, maximumf, minnumf, maxnumf on f16, bf16, f32, f64,
  each edge value against each (36); negf (4); cmpf's sixteen predicates including the unordered ones with NaN (4); extf (f16,
  bf16 to f32, f64; f32 to f64) and truncf (f32 to f16, bf16; f64 to f32, f16, bf16: ties to even, an overflow to infinity, the
  denormals and the underflow to zero, the specials) (10); sitofp and uitofp from i8, i16, i32, i64 to the four types (rounded to
  nearest even, 65520 and up an f16 infinity) (8); fptosi and fptoui in range (rounded toward zero) (8); bitcast both ways with a
  NaN's sign and payload (1). Edge values: +0, -0, 1, -1, 1.5, 1/3 rounded, the largest, its negation, the smallest normal, the
  smallest denormal and its negation, the infinities, a quiet NaN.
- **arith-smallfloat**: f8E5M2, f8E4M3, f8E3M4, f8E4M3FN, f8E4M3FNUZ, f8E5M2FNUZ, f6E3M2FN, f6E2M3FN, f4E2M1FN and tf32 through
  `--convert-arith-to-apfloat` (ArithAndMathToAPFloat/ArithToAPFloat.cpp:520-552: APFloat's ops, `rmNearestTiesToEven`): addf,
  subf, mulf, divf, the min/max family, negf, cmpf, extf to f32, truncf from f32 (12 a type). A result a type cannot hold is not
  generated (an infinity or NaN of a FiniteOnly type: APFloat's `llvm_unreachable`, APFloat.cpp:4561); an overflow is a NaN in a
  NaN-only type and the largest finite value in a FiniteOnly one (APFloat.cpp:1490-1513, `handleOverflow`); a NaN-only type's negf
  of a NaN `{{-?}}nan`. Since S2 f8E8M0FNU too (`arbace.mlir.synth.e8m0`, DECISION 633-S10; 6 programs): extf to f32 of all 256
  bit patterns, truncf from f32 (ties up, below 2^-127 and the zeros 2^-127, the overflows and +inf a NaN), mulf, divf, addf of
  twelve values against each, cmpf's sixteen predicates; a NaN result printed `inf`, as the pin's runtime prints f8E8M0FNU's NaN
  (DECISION 633-N9 (a)).
- **math** (MathOps.td:154-1183; MathToLLVM.cpp:119-164; MathToFuncs.cpp:157-181, 384-411): absf, copysign (a NaN's sign kept,
  set), floor, ceil, trunc, round, roundeven, sqrt (correctly rounded) on f16, bf16, f32, f64 (32); fpowi on f16, f32, f64 by i32
  powers as `__mlir_math_fpowi` computes them, the cases whose every step is exact (3); ipowi on i8, i16, i32, i64 as
  `__mlir_math_ipowi` (4); absi, ctlz, cttz, ctpop on the seven widths (llvm.abs, llvm.ctlz, llvm.cttz with the flag false: abs of
  the minimum the minimum, ctlz and cttz of 0 the width) (7).
- **index** (IndexOps.td:47-527): add, sub, mul, divs, divu, ceildivs, ceildivu, floordivs, rems, remu, maxs, maxu, mins, minu,
  shl, shrs, shru, and, or, xor at 64 bits, each edge value against each, gathered by vector.from_elements (20); cmp's ten
  predicates (one program a predicate since S2, `index/cmp-PRED.mlir`, 10: the one program was 1,553 ops, above the AOT level's
  bound); casts and castu to and from i1, i8, i32, i64 (2).
- **complex** (ComplexOps.td:48-582; ComplexToStandard.cpp:31-72, 537-580, 1125-1128; DivisionConverter.cpp:280-470;
  Passes.td:370): add, sub, mul (each step rounded, no fma without the contract flag), div (Smith's range reduction, the pass's
  default 'improved' range, with its three corner cases, ported as `arbace.mlir.synth.complex/div`), each of 13 values against
  each, on complex<f32> and complex<f64> (8); eq, neq (2); create, re, im and abs where every step of `computeAbs` is exact (2).
- **vector** (VectorOps.td:48-3044): splat constants and broadcast (0-d to 3-D), extract and insert (static and dynamic
  positions), shuffle, transpose, reduction (every integer kind on i8, i16, i32, i64, i1 with and without an accumulator; the
  float kinds minimumf, maximumf, minnumf, maxnumf, and add, mul of exact values, on f16, f32, f64), fma (f32, f64: a*b+c rounded
  once), outerproduct (f32 with and without an accumulator, i32 kinds add and maxsi), contract (an i32 matmul and dot product
  modulo 2^32, an f32 matmul of exact values), maskedload and maskedstore over a memref (masked-off lanes out of bounds), gather
  and scatter, step, and print's layouts (1-D to 4-D, 0-d, i1, i8, index, f16, bf16).
- **memref-scf** (MemRefOps.td, SCFOps.td): memref.alloc, alloca, store, load, cast (to unranked, to dynamic), subview (offset,
  strides, step 2, rank-reducing), copy, dealloc, and printMemref unranked (i32, f32, f64, index) and ranked (0-d, 1-D i64, 2-D,
  3-D f32); scf.for (a stepped loop's iterations, iter_args: a sum, no iteration, fib's two values, 25! modulo 2^64, a float sum),
  scf.while (collatz, gcd, a body never run), scf.if (two yields, nested, without results), nested loops writing a table.
- **scf** (SCFOps.td:154-332, 713-1220; S2, 59 programs): scf.for over i7, i8, i16, i32, i33, i64 and index, signed and
  `unsigned` (unsignedCmp), each case LB UB Step with the trip count max(0, ceil((UB - LB) / Step)) in arbitrary precision, the
  count, sum, xor and last value carried as iter_args (a case whose LB + n*Step the type cannot hold, undefined, not generated);
  nested loops carrying values through both levels; scf.if nested with two results each; scf.if inside scf.for updating
  iter_args; scf.while as gcd, popcount (x & (x - 1)), bit length (shrui), the decimal digit sum, Collatz (scf.if in its after
  region) and in do-while form (the body in the before region); scf.index_switch; scf.parallel with scf.reduce (addi, maxsi,
  xori, minui: associative and commutative, so the same in every order).
- **arith-casts** (ArithOps.td:1352-1850; LangRef.md:12461-12880; S2, 18 programs): extsi, extui (and nneg), trunci (and nsw, nuw,
  both) across every pair of i1, i7, i8, i16, i32, i33, i64; index_cast and index_castui; sitofp and uitofp from every width to f16,
  bf16, f32, f64 at the rounding boundaries (an integer past f16's range infinity), uitofp nneg to f32 and f64; fptosi and fptoui
  from the four floats to every width at the boundaries (the values that fit: past them poison, not generated); bitcast between
  integers and floats of equal width (a NaN's sign and payload kept); the small floats' sitofp, uitofp, fptosi, fptoui (integral
  inputs only: DECISION 633-S9) and bitcast, as --convert-arith-to-apfloat lowers them (ArithToAPFloat.cpp:166-297).
- **vector-shape** (VectorOps.td:379-2854; S2, 10 programs): shape_cast between every shape of 24 elements up to rank 5 and 0-d,
  transpose by every permutation of ranks 2, 3 and 4, extract_strided_slice and insert_strided_slice at every offset and size (1-D,
  and a grid in 2-D and 3-D), broadcast of scalars, 0-d and n-D vectors (new leading dimensions, every unit dimension stretched),
  shuffle by every single position and a set of masks (the same operand twice; 0-d, 2-D and 3-D operands), interleave and
  deinterleave (0-d to 3-D) and their round trip, bitcast between element widths and between floats and integers (little-endian,
  LangRef.md:3622-3627, 12985-13023), from_elements and to_elements (0-d to 3-D, reassembled reversed), extract and insert at
  dynamic positions (a transpose and a row reversal by scf.for); one n-D model (row-major indices) computes them all.
- **memref-views** (MemRefOps.td:1495-2444; S2, 5 programs, printed by printMemrefI32): subview of a 4x6 and a 2x3x4 memref
  (offsets, sizes, steps, rank-reducing to 2-D, 1-D and 0-d, nested, copied), reinterpret_cast of a 24-element buffer (offsets,
  sizes and strides relative to the buffer: overlapping, zero, column-major, from a view with an offset, dynamic; every element in
  it), collapse_shape and expand_shape of a contiguous memref, of strided views and to rank 0 and back (a rank-0 source's
  expansion: strides 1, ExpandStridedMetadata.cpp:521-525), transpose by every permutation (metadata only).

## The classes

`test/mlir/divergences-synth.edn` (goi's format). At the record (`mlir2-N-mliri`, N8's mliri and N9's generator, on `mlir2-1208`
bd207af75 merged, the coordinator's local head at the record; the same records on 9b3c69451 merged, c3bedce7c):

- `:mliri-bug` (0 rows). The three bugs S2 reported (`:mliri-bug`'s 6 rows at S2's record, found by S2's families and f8E8M0FNU),
  each settled:
  - **vector.to_elements** (S2: `vector-shape/elements.mlir`): mliri had no vector.to_elements (VectorOps.td:778-827); the pin
    lowers it (ConvertVectorToLLVM.cpp:1994-2024, an n-D one unrolled first, ConvertVectorToLLVMPass.cpp:92-93), and
    arith-to-apfloat's scalarization makes it (ArithAndMathToAPFloat/Utils.cpp:43-52). mliri stopped at the first (`exit 1: mliri:
    unsupported operation 'vector.to_elements'`, 1 of the program's 10 lines printed). N8 registered it (`mlir2-N-mliri`
    5edc18ef0, doc/mlir/MLIRI.md §11): the row passes.
  - **memref.expand_shape of a rank-0 memref** (S2: `memref-views/collapse-expand.mlir`): mliri gave the expanded memref
    `memref<1x1x1xi32>` the strides `[0, 0, 0]`; the pin's lowering gives every size and stride 1
    (ExpandStridedMetadata.cpp:521-525, the pass -test-lower-to-llvm runs before the memref lowering, TestLowerToLLVM.cpp:68-69;
    composed by the canonicalizer with the collapse of the 1x1 memref, ReshapeOpsUtils.h:366-420, each stride is 1 too). N8 gave
    it the pin's (5edc18ef0): the row passes.
  - **vector.print of f8E8M0FNU's NaN** (S2: `arith-smallfloat/{truncf-f32,mulf,divf,addf}-f8E8M0FNU.mlir`): not mliri's bug.
    S2 expected `nan` (APFloat keeps a NaN a NaN) and mliri printed `inf`; the pin prints `inf` too: printApFloat prints
    `APFloat(sem, bits).convertToDouble()` with `%lg` (APFloatWrappers.cpp:83-90); initFromIEEEAPInt gives a format without
    trailing significand bits the significand 1, its NaN too (APFloat.cpp:3720-3830); convert to IEEEdouble shifts it left by
    53 - 1 = 52 and keeps it a NaN, unquieted (2450-2560; isSignaling false for a NaN-only type, 4392-4402); convertIEEEFloatToAPInt
    clears the integer bit, leaving the exponent all ones over a zero fraction, +inf's bits (3443-3500). N8 classed the four rows
    `:pin-print` (`:by-design`); N9 made the generator print that lane as the pin does (DECISION 633-N9 (a), below), the rows pass
    and the class is gone.
- `:pin-contradiction` (0 rows, by design; DECISION 633-S5 (a), the user's, 2026-12-08): the pin's lowering against its op's
  definition, the cases not generated, each with its evidence in `:contradictions`: remf on the small floats
  (ArithToAPFloat.cpp:528, IEEE remainder, against ArithOps.td:1337 and its folder ArithOps.cpp:1474-1483, fmod). A class that holds
  no row, as `:unread`: the record has nothing to class, the file keeps the decision's evidence beside the classes.
- `:unread` (0 rows): kept for the reader's regressions.

Fixed by N7 (`mlir2-N-mliri` 69ff4e77c), their rows passing since and out of the class (12 rows at S2's first record):

- **index.cmp** (`index/cmp-PRED.mlir`, 10 programs since S2; `index/cmp.mlir` at S's record): interp.go's `enumKeyword` took the
  text between `<` and `>` of an opaque attribute, for `#index<cmp_predicate eq>` the text `cmp_predicate eq`, which no case of
  ops_core.go's switch matched: every comparison false. Expected `cmp eq 0: ( 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 )`, mliri `cmp eq 0:
  ( 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 )`; 106 of the 110 lines differed.
- **complex.mul** (`complex/mul-f32.mlir`, `mul-f64.mlir`): ops_complex.go's `celOf` tested `strings.Contains(s, "fast")` on the
  fastmath attribute's text, and the generic print's `#arith.fastmath<none>` contains it: every complex op ran with the contract
  flag (cmul's parts as fmas) and nnan/ninf. Expected `mul (3,-4) im: ( ..., {{-?}}nan, -1.4013e-45 )` ((-4)L + 3H = -inf + inf at
  f32, L the largest f32, H = L/2), mliri `..., -inf, ...` (fma(3, H, -inf)); 4 of each program's 26 lines differed.

## The negative controls

`test/mlir/controls-synth.edn`, 25 since S2 (17 at S's record), each `:ok` at the record: a positive a family (14: the subject
passes; S2's families and f8E8M0FNU's extf among them); `:perturb` (6: a CHECK line's value changed, a determined NaN sign
dropped, a memref's strides swapped, extsi's sign extension made a zero extension, two lanes of a transpose swapped: must fail);
`:foreign` (3: addi-i8's run against addi-i7's CHECK lines, minnumf-f32's against minimumf-f32's, nested-if-i8's against
nested-if-i16's: must fail); `:broken-rule` (2: the corpus generated with divsi rounding toward negative infinity, 13 programs
differ, and with minnumf giving a NaN for a NaN operand, 14 at S2's record (minnumf on the four floats, seven small floats, and
the f16, f32, f64 reductions), so `gen --check` would fail; the subject's run against its broken CHECK lines must fail).

## The AOT level (S2)

`bin/repr-mlir synth eval --aot` runs every program as `bin/repr-mlir eval --aot` (N6, `bin/lib/repr-mlir/aot.bash`) runs the
Integration programs, through N's functions: `synth.bash` sources `bin/lib/repr-mlir/eval.bash --aot` with `aot_library=1`
(aot.bash's one line, N's, `[ -z "${aot_library:-}" ] || return 0`: its functions without its dispatch), builds the driver
(`mliri_build`), checks m2g's case table (`m2g_check`), keeps the printed module in `.tmp/mliri/aot-synth/mod` (by `mliri_key`), and
for each of mliri's prepare's runs (the program's generic print, its RUN line's options): the interpreter's run (`run --step-clock`,
its op counts in `MLIRI_AOT_STATS`), the module's AOT program (`aot_prog`: m2g's Go file built with the driver by TamaGo's go, kept
by the module's text in `.tmp/mliri/aot-synth/progs/`; since N8 eval's cache, since N10 the worktrees' shared `MAIN/.tmp/mliri-aot`, doc/mlir/MLIRI.md §13) and its run (`aot_run`). `arbace.mlir.synth/judge-aot` judges each AOT run by
the program's CHECK lines and beside the interpreter's run with mliri's `aot-verdict`: `:pass` when its CHECK lines pass, every
region ran compiled and its status, stdout and count of each op name are the interpreter's (N7); `:fail "as eval: ..."` when both
levels fail alike (classed by eval's class, `as-eval/CLASS`); `:fail "m2g: ..."` when they differ or the run is not compiled (the
classes of `test/mlir/divergences-synth-aot.edn`, none at the record). Rows `[ID RESULT REASON DIGEST OPS COUNTS]`, eval-aot's since
N7, ID the program's path under `test/mlir/synth`, DIGEST the first 16 hex digits of the stdout's SHA-256, OPS the ops the run
executed, COUNTS the first 16 hex digits of the SHA-256 of its count of each op name, in `test/mlir/synth-aot-results.edn` (until
N7's merge `[ID RESULT REASON DIGEST]`, eval-aot's shape then). m2g's YAML ops' table (N7's `m2g_yaml`, in `m2g_check`) is made in
`.tmp/mliri/aot-synth/yaml`.

Bounds (the queue's 3 GiB a process): every build and run under `ulimit -v` (`SYNTH_AOT_VMEM_GIB`, 3), and no module above
`SYNTH_AOT_MAX_OPS` ops (900: the generic print's op lines; a larger one is not built, its row `m2g`'s "not built: N ops"). Go's
compile of one region grows faster than its size: index/cmp.mlir's 1,553 ops in one function ran 6 minutes and 7.47 GB before it was
stopped (S2's first trial, 15:53Z), 867 ops (arith-int's scalar programs) up to 12.4 s and about 1 GB, 615 ops (complex) 12.2 s and
0.86 GB, 482 ops 6.8 s and 0.51 GB, the small programs 2.3 to 3.8 s and 0.2 to 0.3 GB. The generator keeps every program under the
bound (the largest 867; index's cmp split a predicate a program).

S2's first record (2026-12-08, before N7; the first whole run 16:30:08Z to 16:55:05Z): 566 programs, 548 pass, the 18 others
`as eval:` `:mliri-bug` rows, every AOT run equal to its interpreter's run byte for byte (stdout and exit status, 566 of 566).
Cost: 550 modules built (20 were kept from the trials), 1,314.9 s of Go builds, 2.39 s mean and 12.43 s the longest, 1,096 MiB the
largest build's peak RSS; the run 1,496.7 s (24.9 minutes) in all, its peak RSS 1,892,124 KiB (1.80 GiB); again with every module
kept 123.7 to 180.0 s.

With N7's mliri (`mlir2-N-mliri` 57356c759, a trial merge: 17:28:32Z to 17:47:14Z, every module built again, mliri's key changed):
566 programs, 560 pass, the 6 others `as eval:` `:mliri-bug` rows (`as-eval/mliri-bug`), none unclassed; every AOT run equal to its
interpreter's run in stdout, exit status and each op name's count (566 of 566); 54,595 ops ran in compiled regions, 54,590 by
their m2g case, 5 by their own exec (elements.mlir's vector.to_elements, which mliri lacks). Cost: 570 modules built (the 566 and
4 controls' mutated programs), 994.6 s of Go builds, 1.74 s mean and 7.94 s the longest, 1,078 MiB the largest build's peak RSS;
the run 1,121.7 s (18.7 minutes) in all, its peak RSS 1,910,312 KiB (1.82 GiB). On `mlir2-1208` 408e09002 merged (N7 81b989e46)
the same two records byte for byte (eval's, then AOT's 18:05:49Z to 18:07:54Z, every module kept, 125.1 s).

The negative controls, `test/mlir/controls-synth-aot.edn`, 18, each `:ok`: `:positive` (9: a family's subject passes at AOT);
`:foreign` (3: addi-i8's AOT output against addi-i7's CHECK lines, minnumf-f32's against minimumf-f32's, nested-if-i8's against
nested-if-i16's: must fail); m2g's, as `test/mlir/controls-eval-aot.edn`'s, the fault planted at the AOT level alone (`mliridriver
m2g --mutate`, the interpreter untouched), the subject's run with the op compiled must fail its CHECK lines: `:m2g-mutate` (4:
divsi's quotient made a remainder, minnumf made maxnumf, scf.for's step doubled, extsi's result masked to its input's width, a
zero extension: arith-casts/extsi.mlir); `:m2g-uncompiled` (1: the interpreter's run judged as an AOT run must fail); `:m2g-differ`
(1: the AOT stdout with one space added beside the interpreter's must fail).

## The host's LLVM 23.1.7, by hand (not a judge)

- The host's FileCheck (`/usr/lib/llvm23/bin/FileCheck --match-full-lines`) on mliri's 459 outputs: 456 pass, the same 3 fail, the
  verdicts of `arbace.filecheck` (the escapes `{{\[\[}}`, `{{-?}}` read alike).
- clang 23.1.7 (`-O0 -ffp-contract=off`, aarch64) computing 44 programs' values natively, its output judged by the host's
  FileCheck against the committed CHECK lines: addf, subf, mulf, divf, remf, minimumf, maximumf (by
  `__builtin_elementwise_minimum` and `maximum`, LLVM's llvm.minimum and llvm.maximum) on f16, f32, f64; sqrt, floor, ceil, trunc,
  round, roundeven on f16, f32, f64; truncf f32 to f16, f64 to f32, f64 to f16; complex.mul on f32 and f64 step by step. 44 of 44
  pass: no case where the host disagrees with the computed values (complex.mul's NaN lanes included: mliri's values are the
  outliers).

## Decisions

**DECISION 633-S1 (a): a case whose result the definition leaves undefined or poison is not generated.** Options: (a) not
generated, listed here with the rule that excludes it (recommended; as built); (b) generated with any output accepted (`{{.*}}`),
which checks nothing; (c) generated with LLVM's observed output, which is a run, not a definition. Excluded: integer division and
remainder by zero, the signed minimum divided by -1 (divsi, ceildivsi, floordivsi, remsi via LangRef.md:11040's srem; index's
divs, ceildivs, floordivs, rems); shift amounts at or above the width (ArithOps.td:935-1020, IndexOps.td:341-403; the index
divisions' undefined cases IndexOps.td:106-234); nsw, nuw, exact and trunci's nsw/nuw violated (poison); fptosi and fptoui out of
range, of a NaN or an infinity (LangRef.md:12676, 12711); ipowi of 0 to a negative power (a division by zero); a masked-on gather
or maskedload lane out of bounds, duplicate scatter indices (VectorOps.td:1928-1931, 2026-2029, 2135-2138, 2224-2230); extract and
insert positions out of range; shuffle's poison position -1; a FiniteOnly type's infinity or NaN result (APFloat's
llvm_unreachable).

**DECISION 633-S2 (a): a NaN result's sign is `{{-?}}` unless the op only moves bits.** LangRef.md:4222-4245: the sign of a NaN an
arithmetic op returns is not determined; fneg, fabs, copysign and bitcast act on the sign bit. Options: (a) `{{-?}}nan` for
arithmetic results, `nan`/`-nan` for negf, absf, copysign, bitcast and the operands passed through (recommended; as built); (b)
the sign x86 or AArch64 produce, which is a target's choice. Likewise minnumf and maxnumf of +0 and -0 (ArithOps.td:1175, 1237:
either) print `{{-?}}0`. The control `perturb-nan-sign` shows a determined sign is judged.

**DECISION 633-S3 (a): libm's functions and the lowerings whose steps are not exact are not generated.** Options: (a) only ops
whose value IEEE 754 or an integer rule fixes: math's absf, copysign, floor, ceil, trunc, round, roundeven, sqrt, the integer ops,
fpowi and complex.abs where every step of their lowering is exact (recommended; as built); (b) libm's values from a pinned libm
(musl's) ported, a later burst's; (c) tolerances, which FileCheck's exact lines cannot hold. Not generated: math's exp, exp2,
expm1, log, log2, log10, log1p, sin, cos, tan, asin, acos, atan, atan2, sinh, cosh, tanh, asinh, acosh, atanh, erf, erfc, cbrt,
powf, rsqrt, fpowi with a rounded step (MathToLLVM.cpp:98-99 lowers it to llvm.powi, whose order of multiplications is not
defined, LangRef.md:16326-16349; MathToFuncs.cpp:384-411's square and multiply fixes one: the two agree when every step is exact),
complex's exp, log, sin, cos, tan, tanh, sqrt, rsqrt, pow, powi, angle, sign.

**DECISION 633-S4 (a): complex ops are computed as -convert-complex-to-standard lowers them** (the pin's lowering, as mliri's
DECISION 633-N4 (b)): mul without fma, div by DivisionConverter.cpp's range reduction (the pass's default range, improved), abs by
`computeAbs`. Options: (a) the lowering (recommended; as built: every step IEEE, the values fixed); (b) C99 Annex G's values,
which the lowering does not give.

**DECISION 633-S5 (a): remf is not generated on the small floats.** ArithToAPFloat.cpp:528 lowers arith.remf to APFloat's
`remainder` (APFloatWrappers.cpp:79: IEEE remainder, the quotient rounded to nearest), while ArithOps.td:1337 gives remf the
dividend's sign and its folder computes `APFloat::mod` (ArithOps.cpp:1474-1483: fmod, the quotient truncated); the two differ (5
rem 3: -1 against 2). Options: (a) not generated, the discrepancy reported (recommended; as built); (b) the .td's fmod, mliri
classed if it follows the lowering; (c) the lowering's remainder. The question went to the coordinator (the pin's lowering
disagrees with its op definition). Decided (a) by the user, 2026-12-08 (through queue 633's coordinator): remf on the
small floats stays out, as built; the contradiction is the by-design class `:pin-contradiction` of
`test/mlir/divergences-synth.edn`, which holds no row (the cases are not generated) and records the evidence.

**DECISION 633-S6 (a): reductions and contractions of floats only over values whose every partial sum and product is exact.**
VectorOps.td:248-308 (ReductionOp) states no order for a float reduction (the LLVM lowering's llvm.vector.reduce.fadd is ordered,
a reassoc flag not); a contraction's sum likewise. Options: (a) exact values (recommended; as built); (b) the sequential order of
the LLVM lowering, which a later lowering (reassoc, a tree) may change.

**DECISION 633-S7 (a): the small floats are those mliri's APFloat table lists and that hold a zero and a sign.** Generated:
f8E5M2, f8E4M3, f8E3M4, f8E4M3FN, f8E4M3FNUZ, f8E5M2FNUZ, f6E3M2FN, f6E2M3FN, f4E2M1FN, tf32. Not: f8E8M0FNU (no zero, no sign:
its edge values and its ops' special cases are another set; deferred), f8E4M3B11FNUZ (not in mliri's table,
go/arbace/mliri/apfloat.ae). Options: (a) as built (recommended); (b) every builtin float type, the two classed as mliri's gaps.
(S2: f8E8M0FNU generated since, where APFloat settles it: DECISION 633-S10.)

**DECISION 633-S8 (a): index is 64 bits, vector.splat is broadcast.** The data layout's default index width (64; printed unsigned
by printU64); VectorOps.td at the pin holds no splat op (a scalar's broadcast and a splat constant are its forms).

**DECISION 633-S9 (a): the small floats' fptosi and fptoui only from integral values.** ArithOps.td:1751, 1765 (LangRef.md:12676,
12711) convert toward zero; the pin's lowering of the small floats (ArithToAPFloat.cpp:166-297) calls
`_mlir_apfloat_convert_to_int`, which converts with `NearestTiesToEven` (APFloatWrappers.cpp:107-122, "TODO: Custom rounding modes
are not supported yet"): 1.5 gives 2 by the lowering and 1 by the definition (2.5 gives 2 by both). Options: (a) only integral
inputs, which both convert alike; (b) the definition's toward zero, mliri classed when it follows the lowering; (c) the lowering's
nearest even, which contradicts the op's definition. Decided: (a), the user's ruling, 2026-12-08 (relayed by the main session);
as built. The same shape as 633-S5 (a): the pin's lowering disagrees with its op definition, and the cases where they differ are
not generated. sitofp and uitofp agree (both round to nearest even).

**DECISION 633-S10 (a): f8E8M0FNU is generated where APFloat settles it: non-negative values, no subtraction.** S7 deferred it. At
the pin it is APFloat's semFloat8E8M0FNU (APFloat.cpp:88-97: precision 1, exponents -127 to 127, 8 bits, NaN-only, the NaN the
all-ones pattern, no zero, no sign), and --convert-arith-to-apfloat takes it as the other small floats (ArithAndMathToAPFloat/
Utils.cpp:70-85: every float of at most 64 bits). Settled, and generated (6 programs): extf to f32 of all 256 patterns (exact);
truncf from f32 rounded to nearest (precision 1: a tie between 2^k and 2^(k+1) rounds up, the one significand bit odd), below
2^-127 the smallest value (APFloat.cpp:1620-1630, 1678-1688), a zero of either sign the smallest value too (2579-2580: the type
holds no zero, the normalized result its smallest), +inf and an overflow a NaN (2561-2565, 1490-1513), a NaN a NaN; mulf, divf
and addf of positive values and the NaN (their exact results positive, rounded as truncf's); cmpf's sixteen predicates. Not
settled, not generated: a negative value (APFloat keeps a sign in the value, drops it in bitcastToAPInt, 3451, and reaches
llvm_unreachable for a negative largest or smallest value, 863, 3969, 4001, 4015), so no negative input, no negf, no subf (whose
result may be negative or zero). Left for a later burst: the integer conversions (arith-casts' `-small` programs take 633-S7's
types; for f8E8M0FNU their non-negative integral cases are settled, an integer zero's conversion not read here). Options: (a) as
built (recommended); (b) deferred, as S7; (c) every op, negatives with a run's behaviour, which is not a definition.

**DECISION 633-N9 (a): f8E8M0FNU's NaN is expected as the pin prints it, `inf`.** S2 expected `nan` from the definitions (a NaN
result of truncf, mulf, divf, addf: +inf and an overflow a NaN in a NaN-only type, 2561-2565, 1490-1513) and found mliri printing
`inf` in those lanes. The value is the definitions' NaN, but vector.print reaches it through printApFloat, and the pin's
convertToDouble of f8E8M0FNU's NaN is +inf's bits (APFloat.cpp:3720-3830, 2450-2560, 4392-4402, 3443-3500; APFloatWrappers.cpp:83-90:
the reading under "The classes"), so the pin's runner prints `inf`, as mliri does. Read in the pin's sources (llvm/lib/Support/APFloat.cpp,
mlir/lib/ExecutionEngine/APFloatWrappers.cpp at llvmorg-23.1.5), not taken from a run. Options: (a) the generator prints a NaN
result of f8E8M0FNU `inf` (`arbace.mlir.synth.e8m0`'s `print-e8`, the evidence a rule line of each program, `print-rule-nan`; as
built, the coordinator's, 2026-12-08, track N, N9); (b) `nan` kept and the rows classed `:pin-print` (`:by-design`; N8's interim);
(c) the NaN lanes left out, as 633-S5 (a) leaves a contradiction out (the lanes are settled at the pin: nothing to leave out).

## What is left

- f8E8M0FNU's integer conversions (633-S10); libm's functions from a pinned libm (633-S3 (b)).
