/* Arbace's <emmintrin.h> (c/README.md): Intel's SSE2 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_EMMINTRIN_H
#define __ARBACE_EMMINTRIN_H
#include <xmmintrin.h>
typedef double __m128d __attribute__((__vector_size__(16), __may_alias__));
typedef long long __m128i __attribute__((__vector_size__(16), __may_alias__));
typedef double __m128d_u __attribute__((__vector_size__(16), __may_alias__, __aligned__(1)));
typedef long long __m128i_u __attribute__((__vector_size__(16), __may_alias__, __aligned__(1)));
typedef double __v2df __attribute__((__vector_size__(16)));
typedef long long __v2di __attribute__((__vector_size__(16)));
typedef unsigned long long __v2du __attribute__((__vector_size__(16)));
typedef int __v4si __attribute__((__vector_size__(16)));
typedef unsigned int __v4su __attribute__((__vector_size__(16)));
typedef short __v8hi __attribute__((__vector_size__(16)));
typedef unsigned short __v8hu __attribute__((__vector_size__(16)));
typedef char __v16qi __attribute__((__vector_size__(16)));
typedef signed char __v16qs __attribute__((__vector_size__(16)));
typedef unsigned char __v16qu __attribute__((__vector_size__(16)));
static __inline__ __attribute__((__always_inline__)) __m128d _mm_setzero_pd(void) { return __extension__ (__m128d){0.0, 0.0}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_set1_pd(double __a) { return __extension__ (__m128d){__a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_set_pd(double __b, double __a) { return __extension__ (__m128d){__a, __b}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_setr_pd(double __a, double __b) { return __extension__ (__m128d){__a, __b}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_set_sd(double __a) { return __extension__ (__m128d){__a, 0.0}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_load_pd(double const *__p) { return *(__m128d const *)__p; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_loadu_pd(double const *__p) { return *(__m128d_u const *)__p; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_loadh_pd(__m128d __a, double const *__p) { __builtin_memcpy((char *)&__a + 8, __p, 8); return __a; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_loadl_pd(__m128d __a, double const *__p) { __builtin_memcpy(&__a, __p, 8); return __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_store_pd(double *__p, __m128d __a) { *(__m128d *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_storeu_pd(double *__p, __m128d __a) { *(__m128d_u *)__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_storeh_pd(double *__p, __m128d __a) { __builtin_memcpy(__p, (char *)&__a + 8, 8); }
static __inline__ __attribute__((__always_inline__)) void _mm_storel_pd(double *__p, __m128d __a) { __builtin_memcpy(__p, &__a, 8); }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_add_pd(__m128d __a, __m128d __b) { return __a + __b; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_sub_pd(__m128d __a, __m128d __b) { return __a - __b; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_mul_pd(__m128d __a, __m128d __b) { return __a * __b; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_div_pd(__m128d __a, __m128d __b) { return __a / __b; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_sqrt_pd(__m128d __a) { __a[0] = __builtin_sqrt(__a[0]); __a[1] = __builtin_sqrt(__a[1]); return __a; }
/* minpd and maxpd, minsd and maxsd: as minps (<xmmintrin.h>) */
static __inline__ __attribute__((__always_inline__)) __m128d _mm_min_pd(__m128d __a, __m128d __b) { __a[0] = __a[0] < __b[0] ? __a[0] : __b[0]; __a[1] = __a[1] < __b[1] ? __a[1] : __b[1]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_min_sd(__m128d __a, __m128d __b) { __a[0] = __a[0] < __b[0] ? __a[0] : __b[0]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_max_pd(__m128d __a, __m128d __b) { __a[0] = __a[0] > __b[0] ? __a[0] : __b[0]; __a[1] = __a[1] > __b[1] ? __a[1] : __b[1]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_max_sd(__m128d __a, __m128d __b) { __a[0] = __a[0] > __b[0] ? __a[0] : __b[0]; return __a; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_unpackhi_pd(__m128d __a, __m128d __b) { return __extension__ (__m128d){__a[1], __b[1]}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_unpacklo_pd(__m128d __a, __m128d __b) { return __extension__ (__m128d){__a[0], __b[0]}; }
static __inline__ __attribute__((__always_inline__)) double _mm_cvtsd_f64(__m128d __a) { return __a[0]; }
static __inline__ __attribute__((__always_inline__)) __m128 _mm_cvtpd_ps(__m128d __a) { return __extension__ (__m128){(float)__a[0], (float)__a[1], 0.0f, 0.0f}; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_cvtps_pd(__m128 __a) { return __extension__ (__m128d){(double)__a[0], (double)__a[1]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_setzero_si128(void) { return __extension__ (__m128i){0, 0}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set1_epi8(char __a) { return __extension__ (__m128i)(__v16qi){__a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set1_epi16(short __a) { return __extension__ (__m128i)(__v8hi){__a, __a, __a, __a, __a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set1_epi32(int __a) { return __extension__ (__m128i)(__v4si){__a, __a, __a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set1_epi64x(long long __a) { return __extension__ (__m128i){__a, __a}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set_epi64x(long long __b, long long __a) { return __extension__ (__m128i){__a, __b}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_set_epi32(int __d, int __c, int __b, int __a) { return __extension__ (__m128i)(__v4si){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_setr_epi32(int __a, int __b, int __c, int __d) { return __extension__ (__m128i)(__v4si){__a, __b, __c, __d}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_load_si128(__m128i const *__p) { return *__p; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_loadu_si128(__m128i_u const *__p) { return *__p; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_loadl_epi64(__m128i_u const *__p) { __m128i __r = {0, 0}; __builtin_memcpy(&__r, __p, 8); return __r; }
static __inline__ __attribute__((__always_inline__)) void _mm_store_si128(__m128i *__p, __m128i __a) { *__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_storeu_si128(__m128i_u *__p, __m128i __a) { *__p = __a; }
static __inline__ __attribute__((__always_inline__)) void _mm_storel_epi64(__m128i_u *__p, __m128i __a) { __builtin_memcpy(__p, &__a, 8); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_add_epi8(__m128i __a, __m128i __b) { return (__m128i)((__v16qu)__a + (__v16qu)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_add_epi16(__m128i __a, __m128i __b) { return (__m128i)((__v8hu)__a + (__v8hu)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_add_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4su)__a + (__v4su)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_add_epi64(__m128i __a, __m128i __b) { return (__m128i)((__v2du)__a + (__v2du)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_sub_epi8(__m128i __a, __m128i __b) { return (__m128i)((__v16qu)__a - (__v16qu)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_sub_epi16(__m128i __a, __m128i __b) { return (__m128i)((__v8hu)__a - (__v8hu)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_sub_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4su)__a - (__v4su)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_sub_epi64(__m128i __a, __m128i __b) { return (__m128i)((__v2du)__a - (__v2du)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_subs_epu8(__m128i __a, __m128i __b) { __v16qu __x = (__v16qu)__a, __y = (__v16qu)__b; int __i; for (__i = 0; __i < 16; __i++) __x[__i] = __x[__i] > __y[__i] ? __x[__i] - __y[__i] : 0; return (__m128i)__x; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_min_epu8(__m128i __a, __m128i __b) { __v16qu __x = (__v16qu)__a, __y = (__v16qu)__b; int __i; for (__i = 0; __i < 16; __i++) __x[__i] = __x[__i] < __y[__i] ? __x[__i] : __y[__i]; return (__m128i)__x; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_max_epu8(__m128i __a, __m128i __b) { __v16qu __x = (__v16qu)__a, __y = (__v16qu)__b; int __i; for (__i = 0; __i < 16; __i++) __x[__i] = __x[__i] > __y[__i] ? __x[__i] : __y[__i]; return (__m128i)__x; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_mul_epu32(__m128i __a, __m128i __b) { return (__m128i)(((__v2du)__a & 0xffffffffULL) * ((__v2du)__b & 0xffffffffULL)); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_and_si128(__m128i __a, __m128i __b) { return __a & __b; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_or_si128(__m128i __a, __m128i __b) { return __a | __b; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_xor_si128(__m128i __a, __m128i __b) { return __a ^ __b; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_andnot_si128(__m128i __a, __m128i __b) { return ~__a & __b; }
/* a shift past the width gives 0 (an arithmetic one the sign) */
static __inline__ __attribute__((__always_inline__)) __m128i _mm_slli_epi16(__m128i __a, int __n) { return (unsigned int)__n > 15 ? __extension__ (__m128i){0, 0} : (__m128i)((__v8hu)__a << __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srli_epi16(__m128i __a, int __n) { return (unsigned int)__n > 15 ? __extension__ (__m128i){0, 0} : (__m128i)((__v8hu)__a >> __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_slli_epi32(__m128i __a, int __n) { return (unsigned int)__n > 31 ? __extension__ (__m128i){0, 0} : (__m128i)((__v4su)__a << __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srli_epi32(__m128i __a, int __n) { return (unsigned int)__n > 31 ? __extension__ (__m128i){0, 0} : (__m128i)((__v4su)__a >> __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_slli_epi64(__m128i __a, int __n) { return (unsigned int)__n > 63 ? __extension__ (__m128i){0, 0} : (__m128i)((__v2du)__a << __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srli_epi64(__m128i __a, int __n) { return (unsigned int)__n > 63 ? __extension__ (__m128i){0, 0} : (__m128i)((__v2du)__a >> __n); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srai_epi16(__m128i __a, int __n) { return (__m128i)((__v8hi)__a >> ((unsigned int)__n > 15 ? 15 : __n)); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srai_epi32(__m128i __a, int __n) { return (__m128i)((__v4si)__a >> ((unsigned int)__n > 31 ? 31 : __n)); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_slli_si128(__m128i __a, int __n) { __v16qu __x = (__v16qu)__a, __r = {0}; int __i; __n &= 255; for (__i = 0; __i < 16; __i++) __r[__i] = __i >= __n ? __x[__i - __n] : 0; return (__m128i)__r; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_srli_si128(__m128i __a, int __n) { __v16qu __x = (__v16qu)__a, __r = {0}; int __i; __n &= 255; for (__i = 0; __i < 16; __i++) __r[__i] = __i + __n < 16 ? __x[__i + __n] : 0; return (__m128i)__r; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_shuffle_epi32(__m128i __a, int __n) { __v4si __x = (__v4si)__a; return __extension__ (__m128i)(__v4si){__x[__n & 3], __x[__n >> 2 & 3], __x[__n >> 4 & 3], __x[__n >> 6 & 3]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_unpackhi_epi64(__m128i __a, __m128i __b) { return __extension__ (__m128i){__a[1], __b[1]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_unpacklo_epi64(__m128i __a, __m128i __b) { return __extension__ (__m128i){__a[0], __b[0]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_unpacklo_epi8(__m128i __a, __m128i __b) { __v16qi __x = (__v16qi)__a, __y = (__v16qi)__b; return __extension__ (__m128i)(__v16qi){__x[0], __y[0], __x[1], __y[1], __x[2], __y[2], __x[3], __y[3], __x[4], __y[4], __x[5], __y[5], __x[6], __y[6], __x[7], __y[7]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_unpackhi_epi8(__m128i __a, __m128i __b) { __v16qi __x = (__v16qi)__a, __y = (__v16qi)__b; return __extension__ (__m128i)(__v16qi){__x[8], __y[8], __x[9], __y[9], __x[10], __y[10], __x[11], __y[11], __x[12], __y[12], __x[13], __y[13], __x[14], __y[14], __x[15], __y[15]}; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_packus_epi16(__m128i __a, __m128i __b) { __v8hi __x = (__v8hi)__a, __y = (__v8hi)__b; __v16qu __r = {0}; int __i; for (__i = 0; __i < 8; __i++) { __r[__i] = __x[__i] < 0 ? 0 : __x[__i] > 255 ? 255 : __x[__i]; __r[__i + 8] = __y[__i] < 0 ? 0 : __y[__i] > 255 ? 255 : __y[__i]; } return (__m128i)__r; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpeq_epi8(__m128i __a, __m128i __b) { return (__m128i)((__v16qs)__a == (__v16qs)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpeq_epi16(__m128i __a, __m128i __b) { return (__m128i)((__v8hi)__a == (__v8hi)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpeq_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4si)__a == (__v4si)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpgt_epi8(__m128i __a, __m128i __b) { return (__m128i)((__v16qs)__a > (__v16qs)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpgt_epi16(__m128i __a, __m128i __b) { return (__m128i)((__v8hi)__a > (__v8hi)__b); }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cmpgt_epi32(__m128i __a, __m128i __b) { return (__m128i)((__v4si)__a > (__v4si)__b); }
static __inline__ __attribute__((__always_inline__)) int _mm_movemask_epi8(__m128i __a) { __v16qu __x = (__v16qu)__a; int __i, __r = 0; for (__i = 0; __i < 16; __i++) __r |= (__x[__i] >> 7) << __i; return __r; }
static __inline__ __attribute__((__always_inline__)) int _mm_cvtsi128_si32(__m128i __a) { return ((__v4si)__a)[0]; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_cvtsi32_si128(int __a) { return __extension__ (__m128i)(__v4si){__a, 0, 0, 0}; }
static __inline__ __attribute__((__always_inline__)) long long _mm_cvtsi128_si64(__m128i __a) { return __a[0]; }
static __inline__ __attribute__((__always_inline__)) __m128d _mm_castsi128_pd(__m128i __a) { return (__m128d)__a; }
static __inline__ __attribute__((__always_inline__)) __m128i _mm_castpd_si128(__m128d __a) { return (__m128i)__a; }
#endif
