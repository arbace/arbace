/* Arbace's <pmmintrin.h> (c/README.md): Intel's SSE3 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_PMMINTRIN_H
#define __ARBACE_PMMINTRIN_H
#include <emmintrin.h>
static __inline__ __attribute__((__always_inline__)) __m128d _mm_hadd_pd(__m128d __a, __m128d __b) { return __extension__ (__m128d){__a[0] + __a[1], __b[0] + __b[1]}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_hadd_ps(__m128 __a, __m128 __b) { return __extension__ (__m128){__a[0] + __a[1], __a[2] + __a[3], __b[0] + __b[1], __b[2] + __b[3]}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_movedup_pd(__m128d __a) { return __extension__ (__m128d){__a[0], __a[0]}; }
#endif
