/* oi's C API (queue 547): the part of SSE2's <emmintrin.h> the stubs of the opam set use, Arbace's own, clean-room from the
   instructions' definitions in Intel's manual. ocaml_intrinsics_kernel's float_stubs.c: _mm_set_sd, _mm_min_sd, _mm_max_sd,
   _mm_cvtsd_f64 (minsd and maxsd give the second operand when the first is not less (greater), so when either is a NaN or both
   are zeros). b0's vendored xxhash.h (fmt's test_fmt, b0_stubs_hash.c; GG5's third clean run): XXH3's SSE2 path, which the
   target's __SSE2__ (c/target) selects: __m128i and the eleven intrinsics it calls (_MM_SHUFFLE, the loads, xor, add_epi64,
   mul_epu32, shuffle_epi32, the 64-bit shifts, set1_epi32, set_epi64x). This header is on the stubs' include path only, before
   Arbace's own c/include/emmintrin.h, whose GNU vector types ci refuses; a vector is a struct of its two 64-bit lanes, a 32-bit
   element j the low (j even) or high half of lane j/2. */
#ifndef ARBACE_OI_EMMINTRIN_H
#define ARBACE_OI_EMMINTRIN_H
typedef struct { double lane[2]; } __m128d;
static inline __m128d _mm_set_sd(double x) { __m128d r; r.lane[0] = x; r.lane[1] = 0.0; return r; }
static inline double _mm_cvtsd_f64(__m128d a) { return a.lane[0]; }
static inline __m128d _mm_min_sd(__m128d a, __m128d b) { __m128d r = a; r.lane[0] = a.lane[0] < b.lane[0] ? a.lane[0] : b.lane[0]; return r; }
static inline __m128d _mm_max_sd(__m128d a, __m128d b) { __m128d r = a; r.lane[0] = a.lane[0] > b.lane[0] ? a.lane[0] : b.lane[0]; return r; }
typedef struct { long long lane[2]; } __m128i;
#define _MM_SHUFFLE(z, y, x, w) (((z) << 6) | ((y) << 4) | ((x) << 2) | (w))
static inline unsigned long long __arbace_oi_e32(__m128i a, int j) { return ((unsigned long long)a.lane[j >> 1] >> ((j & 1) * 32)) & 0xffffffffULL; }
static inline __m128i _mm_load_si128(__m128i const *p) { return *p; }
static inline __m128i _mm_loadu_si128(__m128i const *p) { __m128i r; const unsigned char *s = (const unsigned char *)p; unsigned char *d = (unsigned char *)&r; int i; for (i = 0; i < 16; i++) d[i] = s[i]; return r; }
static inline __m128i _mm_xor_si128(__m128i a, __m128i b) { __m128i r; r.lane[0] = a.lane[0] ^ b.lane[0]; r.lane[1] = a.lane[1] ^ b.lane[1]; return r; }
static inline __m128i _mm_add_epi64(__m128i a, __m128i b) { __m128i r; int i; for (i = 0; i < 2; i++) r.lane[i] = (long long)((unsigned long long)a.lane[i] + (unsigned long long)b.lane[i]); return r; }
static inline __m128i _mm_mul_epu32(__m128i a, __m128i b) { __m128i r; int i; for (i = 0; i < 2; i++) r.lane[i] = (long long)(__arbace_oi_e32(a, 2 * i) * __arbace_oi_e32(b, 2 * i)); return r; }
static inline __m128i _mm_shuffle_epi32(__m128i a, int imm) { __m128i r; int i; for (i = 0; i < 2; i++) r.lane[i] = (long long)(__arbace_oi_e32(a, (imm >> (4 * i)) & 3) | (__arbace_oi_e32(a, (imm >> (4 * i + 2)) & 3) << 32)); return r; }
static inline __m128i _mm_slli_epi64(__m128i a, int n) { __m128i r; int i; for (i = 0; i < 2; i++) r.lane[i] = n > 63 ? 0 : (long long)((unsigned long long)a.lane[i] << n); return r; }
static inline __m128i _mm_srli_epi64(__m128i a, int n) { __m128i r; int i; for (i = 0; i < 2; i++) r.lane[i] = n > 63 ? 0 : (long long)((unsigned long long)a.lane[i] >> n); return r; }
static inline __m128i _mm_set1_epi32(int x) { __m128i r; unsigned long long e = (unsigned int)x; r.lane[0] = r.lane[1] = (long long)(e | (e << 32)); return r; }
static inline __m128i _mm_set_epi64x(long long e1, long long e0) { __m128i r; r.lane[0] = e0; r.lane[1] = e1; return r; }
#endif
