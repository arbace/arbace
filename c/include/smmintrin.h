/* Arbace's <smmintrin.h> (c/README.md): Intel's SSE4.1 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_SMMINTRIN_H
#define __ARBACE_SMMINTRIN_H
#include <tmmintrin.h>
static __inline__ __attribute__((__always_inline__)) __m128i _mm_mullo_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4su)__a * (__v4su)__b); }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_blend_pd(__m128d __a, __m128d __b, int __n) { return __extension__ (__m128d){__n & 1 ? __b[0] : __a[0], __n & 2 ? __b[1] : __a[1]}; }
/* roundpd: to nearest even (0), down, up, towards 0, or as the rounding mode says (4), its exceptions with it: inexact but with 8 (rint has it,
   nearbyint not), invalid for a signalling NaN alone, which comes back quiet. __y is one of x's two integer neighbours; every other step is exact */
static __inline__ __attribute__((__always_inline__)) double __arbace_round(double __x, int __n) {
  double __y, __d;
  if (!__builtin_isless(__builtin_fabs(__x), 0x1p52)) return __x + 0.0;
  __y = __n & 8 ? __builtin_nearbyint(__x) : __builtin_rint(__x);
  if (__n & 4) return __y;
  if ((__n & 3) == 1 || ((__n & 3) != 2 && __x > 0)) { if (__y > __x) __y -= 1; } else if (__y < __x) __y += 1;
  if ((__n & 3) == 0) { /* from towards 0: __d of 0 to 1 */
    __d = __builtin_fabs(__x - __y);
    if (__d > 0.5 || (__d == 0.5 && ((long long)__y & 1))) __y += __builtin_copysign(1.0, __x);
  }
  return __builtin_copysign(__y, __x);
}
static __inline__ __attribute__((__always_inline__)) __m128d _mm_round_pd(__m128d __a, int __n) { return __extension__ (__m128d){__arbace_round(__a[0], __n), __arbace_round(__a[1], __n)}; }
static __inline__ __attribute__((__always_inline__)) int _mm_extract_epi32(__m128i __a, int __n) { return ((__v4si)__a)[__n & 3]; }
#endif
