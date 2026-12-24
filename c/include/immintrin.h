/* Arbace's <immintrin.h> (c/README.md): Intel's SSE to AVX intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. _mm256_rsqrt_ps is declared
   only, as _mm_rsqrt_ps is */
#ifndef __ARBACE_IMMINTRIN_H
#define __ARBACE_IMMINTRIN_H
#include <nmmintrin.h>
typedef float __m256 __attribute__((__vector_size__(32), __may_alias__));
typedef double __m256d __attribute__((__vector_size__(32), __may_alias__));
typedef long long __m256i __attribute__((__vector_size__(32), __may_alias__));
typedef double __m256d_u __attribute__((__vector_size__(32), __may_alias__, __aligned__(1)));
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_setzero_pd(void) { return __extension__ (__m256d){0.0, 0.0, 0.0, 0.0}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_set1_pd(double __a) { return __extension__ (__m256d){__a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_set_pd(double __d, double __c, double __b, double __a) { return __extension__ (__m256d){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_setr_pd(double __a, double __b, double __c, double __d) { return __extension__ (__m256d){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_load_pd(double const *__p) { return *(__m256d const *)__p; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_loadu_pd(double const *__p) { return *(__m256d_u const *)__p; }
static __inline__ __attribute__((__always_inline__)) void _mm256_store_pd(double *__p, __m256d __a) { *(__m256d *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm256_storeu_pd(double *__p, __m256d __a) { *(__m256d_u *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_add_pd(__m256d __a, __m256d __b) { return __a + __b; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_sub_pd(__m256d __a, __m256d __b) { return __a - __b; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_mul_pd(__m256d __a, __m256d __b) { return __a * __b; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_div_pd(__m256d __a, __m256d __b) { return __a / __b; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_sqrt_pd(__m256d __a) { int __i; for (__i = 0; __i < 4; __i++) __a[__i] = __builtin_sqrt(__a[__i]); return __a; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_hadd_pd(__m256d __a, __m256d __b) { return __extension__ (__m256d){__a[0] + __a[1], __b[0] + __b[1], __a[2] + __a[3], __b[2] + __b[3]}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_blend_pd(__m256d __a, __m256d __b, int __n) { int __i; for (__i = 0; __i < 4; __i++) if (__n >> __i & 1) __a[__i] = __b[__i]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_permute_pd(__m256d __a, int __n) { return __extension__ (__m256d){__a[__n & 1], __a[__n >> 1 & 1], __a[2 + (__n >> 2 & 1)], __a[2 + (__n >> 3 & 1)]}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_permute2f128_pd(__m256d __a, __m256d __b, int __n) { __m256d __r = {0.0}; int __i, __k; for (__i = 0; __i < 4; __i++) { __k = __n >> (__i & 2) * 2; __r[__i] = __k & 8 ? 0.0 : __k & 2 ? __b[(__k & 1) * 2 + (__i & 1)] : __a[(__k & 1) * 2 + (__i & 1)]; } return __r; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_unpackhi_pd(__m256d __a, __m256d __b) { return __extension__ (__m256d){__a[1], __b[1], __a[3], __b[3]}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_unpacklo_pd(__m256d __a, __m256d __b) { return __extension__ (__m256d){__a[0], __b[0], __a[2], __b[2]}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm256_extractf128_pd(__m256d __a, int __n) { return __n & 1 ? __extension__ (__m128d){__a[2], __a[3]} : __extension__ (__m128d){__a[0], __a[1]}; }
/* the upper half is undefined by the Guide: 0 here */
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_castpd128_pd256(__m128d __a) { return __extension__ (__m256d){__a[0], __a[1], 0.0, 0.0}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm256_castpd256_pd128(__m256d __a) { return __extension__ (__m128d){__a[0], __a[1]}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm256_cvtpd_ps(__m256d __a) { return __extension__ (__m128){(float)__a[0], (float)__a[1], (float)__a[2], (float)__a[3]}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_cvtps_pd(__m128 __a) { return __extension__ (__m256d){(double)__a[0], (double)__a[1], (double)__a[2], (double)__a[3]}; }
static __inline__ __attribute__((__always_inline__)) __m256d _mm256_cvtepi32_pd(__m128i __a) { __v4si __x = (__v4si)__a; return __extension__ (__m256d){(double)__x[0], (double)__x[1], (double)__x[2], (double)__x[3]}; }
static __inline__ __attribute__((__always_inline__)) __m256 _mm256_set1_ps(float __a) { return __extension__ (__m256){__a, __a, __a, __a, __a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m256 _mm256_add_ps(__m256 __a, __m256 __b) { return __a + __b; }
static __inline__ __attribute__((__always_inline__)) __m256 _mm256_mul_ps(__m256 __a, __m256 __b) { return __a * __b; }
extern __m256 _mm256_rsqrt_ps(__m256);
static __inline__ __attribute__((__always_inline__)) void _mm256_zeroupper(void) {  }
#endif
