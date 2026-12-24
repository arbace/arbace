/* Arbace's <smmintrin.h> (c/README.md): Intel's SSE4.1 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_SMMINTRIN_H
#define __ARBACE_SMMINTRIN_H
#include <tmmintrin.h>
static __inline__ __attribute__((__always_inline__)) __m128i _mm_mullo_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4su)__a * (__v4su)__b); }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_blend_pd(__m128d __a, __m128d __b, int __n) { return __extension__ (__m128d){__n & 1 ? __b[0] : __a[0], __n & 2 ? __b[1] : __a[1]}; }
/* roundpd: to nearest even (0), down, up, towards 0, or as the rounding mode says (4); 8 asks for no exception
   (musl has no roundeven) */
static __inline__ __attribute__((__always_inline__)) double __arbace_roundeven(double __x) { double __t = __builtin_trunc(__x), __d = __builtin_fabs(__x - __t); return __d > 0.5 || (__d == 0.5 && __builtin_trunc(__t * 0.5) != __t * 0.5) ? __t + __builtin_copysign(1.0, __x) : __t; }
static __inline__ __attribute__((__always_inline__)) double __arbace_round(double __x, int __n) { return __n & 4 ? __builtin_nearbyint(__x) : (__n & 3) == 1 ? __builtin_floor(__x) : (__n & 3) == 2 ? __builtin_ceil(__x) : (__n & 3) == 3 ? __builtin_trunc(__x) : __arbace_roundeven(__x); }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_round_pd(__m128d __a, int __n) { return __extension__ (__m128d){__arbace_round(__a[0], __n), __arbace_round(__a[1], __n)}; }
static __inline__ __attribute__((__always_inline__)) int _mm_extract_epi32(__m128i __a, int __n) { return ((__v4si)__a)[__n & 3]; }
#endif
