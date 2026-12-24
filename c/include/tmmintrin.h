/* Arbace's <tmmintrin.h> (c/README.md): Intel's SSSE3 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_TMMINTRIN_H
#define __ARBACE_TMMINTRIN_H
#include <pmmintrin.h>
static __inline__ __attribute__((__always_inline__)) __m128i _mm_shuffle_epi8(__m128i __a, __m128i __b) { __v16qu __x = (__v16qu)__a, __y = (__v16qu)__b; int __i; for (__i = 0; __i < 16; __i++) __y[__i] = __y[__i] & 128 ? 0 : __x[__y[__i] & 15]; return (__m128i)__y; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_alignr_epi8(__m128i __a, __m128i __b, int __n) { __v16qu __x = (__v16qu)__a, __y = (__v16qu)__b, __r = {0}; int __i, __k; __n &= 255; for (__i = 0; __i < 16; __i++) { __k = __i + __n; __r[__i] = __k < 16 ? __y[__k] : __k < 32 ? __x[__k - 16] : 0; } return (__m128i)__r; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_abs_epi32(__m128i __a) { __v4su __x = (__v4su)__a; int __i; for (__i = 0; __i < 4; __i++) if (__x[__i] >> 31) __x[__i] = 0u - __x[__i]; return (__m128i)__x; }
#endif
