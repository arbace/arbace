# What gcc -O0 keeps of a unit's static functions

Queue 869 (doc/core/SPEC.md §13.12, 837-6). Two programs that differ in one word, `inline`, with gcc's answer, read by
`c.judge-test/static-functions-kept` (bin/ci judge-test) and by arbace.kernel.llvm's check-sample (bin/core-kernel llvm-sample).
Arbace's own, under the EPL-1.0 (LICENSE.md).

gcc (Alpine 15.2.0), the pin of tools/gcc/gcc-apks.sha256, `-O0 -c`, then nm, then the link, run on the main host
2026-12-20 10:58 UTC:

| program | nm | the link |
| --- | --- | --- |
| s01-static-dead.c | `T main`, `t u`, `U roundeven` | refused: ``in function `u': undefined reference to `roundeven'`` |
| s02-static-inline-dead.c | `T main` | links |

So gcc emits a static function nothing calls, unless it is `inline`, `always_inline` or nested: gcc 15.2,
gcc/cgraphunit.cc:488-501 (`finalize_function`'s `force_output`).
