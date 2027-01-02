/* The builtins that tell whether a sum, a difference or a product fits: every mix of 32- and 64-bit operands, with and without a sign, into results of 8 to 64 bits, and the
   answers alone (_p). Two of 64 bits need no wider arithmetic than the machine's own multiply. Our own writing. */
/* nobj-regs: body */
/* nobj-mutant: overflow-signed */
/* nobj-bytes: product_ul 250 */
/* nobj-bytes: sum_ul 130 */
/* nobj-bytes: product_ui 150 */
/* nobj-bytes: dozen 90 */
typedef unsigned int ui; typedef unsigned long ul; typedef unsigned char uc; typedef unsigned short us;
#ifdef __clang__ /* the arm64 judge's other compiler has no _p */
#define ASKED(op, a, b, R) ({ R r_; __builtin_##op##_overflow(a, b, &r_); })
#else
#define ASKED(op, a, b, R) __builtin_##op##_overflow_p(a, b, (R) 0)
#endif
#define EACH(N, A, B, R) \
  int sum_##N(A a, B b, R *r) { return __builtin_add_overflow(a, b, r); } \
  int less_##N(A a, B b, R *r) { return __builtin_sub_overflow(a, b, r); } \
  int product_##N(A a, B b, R *r) { return __builtin_mul_overflow(a, b, r); } \
  int asked_##N(A a, B b) { return ASKED(add, a, b, R) | ASKED(sub, a, b, R) << 1 | ASKED(mul, a, b, R) << 2; }
#include "overflow.h"
int twice(ul *n, ul **at) { return __builtin_mul_overflow((*n)++, 3ul, (*at)++); }
_Bool byte_off(volatile uc *v, int a) { return __builtin_add_overflow(a, 250, v); }
int dozen(ul n, ul *r) { return __builtin_mul_overflow(n, 12ul, r); }
int dozens(ul n, ul *r) { return __builtin_mul_overflow(0x5555555555555555ul, n, r) << 1 | __builtin_mul_overflow(n, 0ul, r); }
/* nobj-no-steps: its program takes minutes a step at a time */
/* nobj-no-widths: its program takes minutes a step at a time */
