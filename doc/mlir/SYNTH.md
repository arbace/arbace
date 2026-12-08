# MLIR's synthetic corpus (ML8)

ML8's last deliverable (doc/mlir/MLIR-SURVEY.md §7.5, "The cases"): programs written by a committed generator, one family a set of
MLIR ops, whose expected outputs are computed from each op's definition at llvmorg-23.1.5, never from a run, and judged at eval by
mliri (doc/mlir/MLIRI.md) as the Integration programs are, by their own CHECK lines. The corpus asks mliri what the Integration
tests do not: every edge value of every width, every predicate, the corner cases of the lowerings mliri ports. Track S of queue
633, built 2026-12-08 (start 14:29:49Z; the corpus generated at 15:11:16Z, the record written at 15:12:17Z, by the files' times)
on `mlir2-S-synth` from `mlir2-1208` 94eed29a9. AOT (m2g, track N) will run the same programs against the same CHECK lines.

## The commands

| command | what it does |
| --- | --- |
| `bin/repr-mlir synth gen` (`make mlir-synth-gen`) | writes `test/mlir/synth/FAMILY/*.mlir` and `test/mlir/synth/files.txt` (the families' directories made afresh) |
| `bin/repr-mlir synth gen --check` (`make mlir-synth-check`) | writes into `.tmp/mlir-synth/gen` and compares with the committed corpus byte for byte (`diff -r`) |
| `bin/repr-mlir synth eval` (`make mlir-synth-eval`) | runs every program through mliri and judges it against `test/mlir/synth-results.edn`, the classes and the controls |
| `bin/repr-mlir synth eval --record` (`make mlir-synth-eval-record`) | the same, writing `test/mlir/synth-results.edn` |

`eval` reuses mliri's harness: `arbace.mlir.mliri`'s `prepare` reads each program with repr/mlir and writes its generic print and
its runs (the list is `@test/mlir/synth/PATH` a line, the checkout's paths), `bin/repr-mlir eval build`'s driver
(`.tmp/mliri/mliridriver`, `MLIRI_EXE` another) runs `run -e main --entry-point-result void` on each (stdin from /dev/null,
`MLIRI_TIMEOUT`, default 60 s), and `arbace.mlir.mliri/judge-run` judges each run (exit status, FileCheck with the RUN line's
`--match-full-lines`). mliri's own judge is not used: its beside, semantics and floats rows need the Integration source. Work in
`.tmp/mlir-synth/`. No edit to `arbace/mlir/mliri.ae` or mliri's Go forms.

Files: the generator `arbace/mlir/synth.ae` (verbs `gen`, `list`, `broken`, `judge`) over `arbace/mlir/synth/num.ae` (the values),
`prog.ae` (a program's text), `arith.ae`, `math.ae`, `index.ae`, `complex.ae`, `vector.ae`, `memref.ae` (the families);
`bin/lib/repr-mlir/synth.bash`; `test/mlir/synth/`, `test/mlir/synth-results.edn`, `test/mlir/divergences-synth.edn`,
`test/mlir/controls-synth.edn`. All under the crop's paths (`bin/lib/version.bash`'s `arbace_crop_paths`: `arbace/mlir/*`,
`bin/lib/repr-mlir/*`; `test/mlir/` outside every key).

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
  (DECISION 633-S2).
- Literals (`float-lit`): a short exact decimal when there is one, else the bit pattern in hex
  (`Parser::parseFloatFromIntegerLiteral`), so that no literal is rounded by the reader.

A generated case is a value the definition fixes. The values were never taken from mliri's output; mliri agreed on 456 of 459
programs, and its three disagreements are its bugs (below).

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
  RunnerUtils.cpp:21-218 the entry points): `Unranked Memref ` (or `Memref ` for the ranked `printMemref1dF32` ...), `base@ =
  0x...` (matched by `{{.*}}`), `rank = R offset = O sizes = [...] strides = [...] data =` and a newline, then `[` before each
  dimension, `, ` between elements, a newline after a row's `, ` when the dimension is above 1, R - dim + 1 spaces before each but
  the first, `]` after; a rank-0 memref `[x]`. Ported as `arbace.mlir.synth.memref/memref-lines`. A literal `[[` in a CHECK line
  is written `{{\[\[}}` (FileCheck's `[[` opens a variable).

## The families

Each program is `func.func @main()` printing labelled lines; its header comments name the rules its expectations come from
(file:line at llvmorg-23.1.5), its RUN lines are the pipeline MLIR's tools would run (mliri runs the program at its own level,
MLS11 (a)). Counts at the record: programs, CHECK lines, printed values (vector lanes and scalars).

| family | programs | CHECK lines | values | mliri passes |
| --- | ---: | ---: | ---: | ---: |
| arith-int | 166 | 3,212 | 22,156 | 166 |
| arith-float | 71 | 654 | 12,377 | 71 |
| arith-smallfloat | 120 | 1,150 | 19,165 | 120 |
| math | 46 | 171 | 2,469 | 46 |
| index | 23 | 346 | 3,560 | 22 |
| complex | 12 | 302 | 4,000 | 10 |
| vector | 19 | 376 | 727 | 19 |
| memref-scf | 2 | 75 | 75 | 2 |
| total | 459 | 6,286 | 64,529 | 456 |

The same after the merge of mlir2-1208 at 546ba85e5 (N6's m2g, M2, D5; 2026-12-08, the driver rebuilt at 15:25:12Z): `gen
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
  of a NaN `{{-?}}nan`.
- **math** (MathOps.td:154-1183; MathToLLVM.cpp:119-164; MathToFuncs.cpp:157-181, 384-411): absf, copysign (a NaN's sign kept,
  set), floor, ceil, trunc, round, roundeven, sqrt (correctly rounded) on f16, bf16, f32, f64 (32); fpowi on f16, f32, f64 by i32
  powers as `__mlir_math_fpowi` computes them, the cases whose every step is exact (3); ipowi on i8, i16, i32, i64 as
  `__mlir_math_ipowi` (4); absi, ctlz, cttz, ctpop on the seven widths (llvm.abs, llvm.ctlz, llvm.cttz with the flag false: abs of
  the minimum the minimum, ctlz and cttz of 0 the width) (7).
- **index** (IndexOps.td:47-527): add, sub, mul, divs, divu, ceildivs, ceildivu, floordivs, rems, remu, maxs, maxu, mins, minu,
  shl, shrs, shru, and, or, xor at 64 bits, each edge value against each, gathered by vector.from_elements (20); cmp's ten
  predicates (1); casts and castu to and from i1, i8, i32, i64 (2).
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

## The classes

`test/mlir/divergences-synth.edn` (goi's format). At the record:

- `:mliri-bug` (3 rows), each with its evidence in `:bugs`:
  - **index.cmp** (`index/cmp.mlir`): interp.go's `enumKeyword` takes the text between `<` and `>` of an opaque attribute, for
    `#index<cmp_predicate eq>` the text `cmp_predicate eq`, which no case of ops_core.go's switch matches: every comparison false.
    Expected `cmp eq 0: ( 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 )`, mliri `cmp eq 0: ( 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 )`; 106 of the
    program's 110 lines differ.
  - **complex.mul** (`complex/mul-f32.mlir`, `mul-f64.mlir`): ops_complex.go's `celOf` tests `strings.Contains(s, "fast")` on the
    fastmath attribute's text, and the generic print's `#arith.fastmath<none>` contains it: every complex op runs with the
    contract flag (cmul's parts as fmas) and nnan/ninf. Expected `mul (3,-4) im: ( ..., {{-?}}nan, -1.4013e-45 )` ((-4)L + 3H =
    -inf + inf at f32, L the largest f32, H = L/2), mliri `..., -inf, ...` (fma(3, H, -inf)); 4 of each program's 26 lines differ.
    The same flag skips the special-case selects of complex sqrt, rsqrt, tan, tanh (not generated here: DECISION 633-S3).
- `:unread` (0 rows): kept for the reader's regressions.

## The negative controls

`test/mlir/controls-synth.edn`, 17, each `:ok` at the record: a positive a family (9: the subject passes); `:perturb` (4: a CHECK
line's value changed, a determined NaN sign dropped, a memref's strides swapped: must fail); `:foreign` (2: addi-i8's run against
addi-i7's CHECK lines, minnumf-f32's against minimumf-f32's: must fail); `:broken-rule` (2: the corpus generated with divsi
rounding toward negative infinity, 13 programs differ, and with minnumf giving a NaN for a NaN operand, 11 differ, so `gen
--check` would fail; the subject's run against its broken CHECK lines must fail).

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
classed if it follows the lowering; (c) the lowering's remainder. The question goes to the coordinator (the pin's lowering
disagrees with its op definition).

**DECISION 633-S6 (a): reductions and contractions of floats only over values whose every partial sum and product is exact.**
VectorOps.td:248-308 (ReductionOp) states no order for a float reduction (the LLVM lowering's llvm.vector.reduce.fadd is ordered,
a reassoc flag not); a contraction's sum likewise. Options: (a) exact values (recommended; as built); (b) the sequential order of
the LLVM lowering, which a later lowering (reassoc, a tree) may change.

**DECISION 633-S7 (a): the small floats are those mliri's APFloat table lists and that hold a zero and a sign.** Generated:
f8E5M2, f8E4M3, f8E3M4, f8E4M3FN, f8E4M3FNUZ, f8E5M2FNUZ, f6E3M2FN, f6E2M3FN, f4E2M1FN, tf32. Not: f8E8M0FNU (no zero, no sign:
its edge values and its ops' special cases are another set; deferred), f8E4M3B11FNUZ (not in mliri's table,
go/arbace/mliri/apfloat.ae). Options: (a) as built (recommended); (b) every builtin float type, the two classed as mliri's gaps.

**DECISION 633-S8 (a): index is 64 bits, vector.splat is broadcast.** The data layout's default index width (64; printed unsigned
by printU64); VectorOps.td at the pin holds no splat op (a scalar's broadcast and a splat constant are its forms).

## What is left

- AOT: the same corpus through m2g (N6, merged at 546ba85e5: `bin/repr-mlir eval --aot` compiles each module to Go and builds
  it with the driver, one build a module, cached by its text), its record beside eval's; the Integration list's harness, so a
  synth entry point is the work.
- mliri's two bugs (track N): the rows leave `:mliri-bug` when they pass (`synth eval --record`).
- DECISION 633-S5's question; f8E8M0FNU; libm's functions from a pinned libm (633-S3 (b)).
