/* Arbace's <xmmintrin.h> (c/README.md): Intel's SSE intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. _mm_rcp_ps and _mm_rsqrt_ps
   are declared only and stop at the call: their answers are a processor's own table */
#ifndef __ARBACE_XMMINTRIN_H
#define __ARBACE_XMMINTRIN_H
#include <mmintrin.h>
typedef float __m128 __attribute__((__vector_size__(16), __may_alias__));
typedef float __m128_u __attribute__((__vector_size__(16), __may_alias__, __aligned__(1)));
typedef float __v4sf __attribute__((__vector_size__(16)));
static __inline__ __attribute__((__always_inline__)) __m128 _mm_setzero_ps(void) { return __extension__ (__m128){0.0f, 0.0f, 0.0f, 0.0f}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_set1_ps(float __a) { return __extension__ (__m128){__a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_set_ps(float __d, float __c, float __b, float __a) { return __extension__ (__m128){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_setr_ps(float __a, float __b, float __c, float __d) { return __extension__ (__m128){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_load_ps(float const *__p) { return *(__m128 const *)__p; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_loadu_ps(float const *__p) { return *(__m128_u const *)__p; }
static __inline__ __attribute__((__always_inline__)) void _mm_store_ps(float *__p, __m128 __a) { *(__m128 *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_storeu_ps(float *__p, __m128 __a) { *(__m128_u *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_add_ps(__m128 __a, __m128 __b) { return __a + __b; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_sub_ps(__m128 __a, __m128 __b) { return __a - __b; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_mul_ps(__m128 __a, __m128 __b) { return __a * __b; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_div_ps(__m128 __a, __m128 __b) { return __a / __b; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_sqrt_ps(__m128 __a) { int __i; for (__i = 0; __i < 4; __i++) __a[__i] = __builtin_sqrtf(__a[__i]); return __a; }
extern __m128 _mm_rcp_ps(__m128);
extern __m128 _mm_rsqrt_ps(__m128);
/* minps and maxps: the second operand when the first is not less (greater): when either is a NaN, or both are zeros */
static __inline__ __attribute__((__always_inline__)) __m128 _mm_min_ps(__m128 __a, __m128 __b) { int __i; for (__i = 0; __i < 4; __i++) __a[__i] = __a[__i] < __b[__i] ? __a[__i] : __b[__i]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_max_ps(__m128 __a, __m128 __b) { int __i; for (__i = 0; __i < 4; __i++) __a[__i] = __a[__i] > __b[__i] ? __a[__i] : __b[__i]; return __a; }
static __inline__ __attribute__((__always_inline__)) float _mm_cvtss_f32(__m128 __a) { return __a[0]; }
static __inline__ __attribute__((__always_inline__)) void _mm_prefetch(void const *__p, int __hint) { (void)__p; (void)__hint; }
static __inline__ __attribute__((__always_inline__)) void _mm_pause(void) {  }
#define _MM_HINT_T0 3
#define _MM_HINT_T1 2
#define _MM_HINT_T2 1
#define _MM_HINT_NTA 0
#define _MM_SHUFFLE(z, y, x, w) (((z) << 6) | ((y) << 4) | ((x) << 2) | (w))
#include <mm_malloc.h>
#endif
