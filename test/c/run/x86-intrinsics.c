/* ci-run verdict: exit 0. The bodies of Arbace's x86 intrinsics headers (c/include/, c-mm-1224; declared only before, and a
   call stopped the run): each function over the values where lanes go wrong (the integers' ends, saturation, shifts at and past the
   width, zeros' signs, infinities, a NaN on either side), its answers' hash beside the one that gcc 15.2's own headers give on a
   processor with AVX (-O2 -msse4.2 -mavx). Checks itself: 1 and the names that differ, else 0. */
#include <immintrin.h>
#include <stdio.h>
#include <string.h>

static unsigned long long h;
static void add(const void *p, unsigned long n) {
  const unsigned char *b = p;
  while (n--) h = (h ^ *b++) * 0x100000001b3ull;
}
#define AD(x) do { __typeof__(x) t_ = (x); add(&t_, sizeof t_); } while (0)
static const long long L[] = {0, -1, 1, 0x7fffffffffffffff, -0x7fffffffffffffff - 1, 0x80, 0x7f807f80ff00ff00, 0x0123456789abcdef, 0x8000000180000001, 0x7fff80007fff8000, 0x00ff010000fe0101, 0x0f0e8d0c0b8a0908};
static const double D[] = {0.0, -0.0, 1.0, -1.5, 0.5, 2.5, -2.5, 3.5, 1e300, -1e-300, 0x1p-1074, 0x1p53, 0x1.fffffep127, 0x1.ffffffp127, 1e-46, __builtin_inf(), -__builtin_inf(), __builtin_nan("")};
static const float F[] = {0.0f, -0.0f, 1.0f, -1.5f, 0.5f, 3.25f, 1e38f, -1e-38f, 0x1p-149f, 16777216.0f, 0.1f, __builtin_inff(), -__builtin_inff(), __builtin_nanf("")};
#define N(x) ((int)(sizeof(x) / sizeof *(x)))
#define I2 for (int i = 0; i < N(L); i++) for (int j = 0; j < N(L); j++)
#define A _mm_set_epi64x(L[(i + 5) % N(L)], L[i])
#define B _mm_set_epi64x(L[(j + 3) % N(L)], L[j])
#define D2 for (int i = 0; i < N(D); i++) for (int j = 0; j < N(D); j++)
#define DA _mm_set_pd(D[(i + 7) % N(D)], D[i])
#define DB _mm_setr_pd(D[j], D[(j + 4) % N(D)])
#define QA _mm256_set_pd(D[(i + 3) % N(D)], D[(i + 9) % N(D)], D[(i + 7) % N(D)], D[i])
#define QB _mm256_setr_pd(D[j], D[(j + 4) % N(D)], D[(j + 5) % N(D)], D[(j + 11) % N(D)])
#define F2 for (int i = 0; i < N(F); i++) for (int j = 0; j < N(F); j++)
#define FA _mm_set_ps(F[(i + 3) % N(F)], F[(i + 9) % N(F)], F[(i + 7) % N(F)], F[i])
#define FB _mm_setr_ps(F[j], F[(j + 4) % N(F)], F[(j + 5) % N(F)], F[(j + 11) % N(F)])
/* a NaN's sign and payload are not the answers' (doc/c/SPEC.md §12.2): made one before they are hashed */
static __m128d nd(__m128d a) { double d[2]; memcpy(d, &a, 16); for (int k = 0; k < 2; k++) if (d[k] != d[k]) d[k] = __builtin_nan(""); memcpy(&a, d, 16); return a; }
static __m256d nq(__m256d a) { double d[4]; memcpy(d, &a, 32); for (int k = 0; k < 4; k++) if (d[k] != d[k]) d[k] = __builtin_nan(""); memcpy(&a, d, 32); return a; }
static __m128 nf(__m128 a) { float d[4]; memcpy(d, &a, 16); for (int k = 0; k < 4; k++) if (d[k] != d[k]) d[k] = __builtin_nanf(""); memcpy(&a, d, 16); return a; }

static int bad;
static void is(const char *n, unsigned long long want) {
  if (h != want) { printf("%s %016llx\n", n, h); bad = 1; }
  h = 0xcbf29ce484222325ull;
}

static void ints(void) {
  I2 AD(_mm_add_epi8(A, B));
  is("add_epi8", 0x682f77cb718e6875ull);
  I2 AD(_mm_add_epi16(A, B));
  is("add_epi16", 0x86aa6f209090d1f5ull);
  I2 AD(_mm_add_epi32(A, B));
  is("add_epi32", 0x4a3e1d5c0fdf331dull);
  I2 AD(_mm_add_epi64(A, B));
  is("add_epi64", 0x25da3964d9ef776dull);
  I2 AD(_mm_sub_epi8(A, B));
  is("sub_epi8", 0xd3620f0a5fbe227dull);
  I2 AD(_mm_sub_epi16(A, B));
  is("sub_epi16", 0x88e2e44ad6bee785ull);
  I2 AD(_mm_sub_epi32(A, B));
  is("sub_epi32", 0x7bdece4b4b181209ull);
  I2 AD(_mm_sub_epi64(A, B));
  is("sub_epi64", 0xc0d015905eb3849dull);
  I2 AD(_mm_subs_epu8(A, B));
  is("subs_epu8", 0x4787314659525ce1ull);
  I2 AD(_mm_min_epu8(A, B));
  is("min_epu8", 0x019a72c9cf1ec915ull);
  I2 AD(_mm_max_epu8(A, B));
  is("max_epu8", 0xf7d0a9ba889bea89ull);
  I2 AD(_mm_mul_epu32(A, B));
  is("mul_epu32", 0x37ab45618279798dull);
  I2 AD(_mm_and_si128(A, B));
  is("and_si128", 0x29cc822e7db94bbdull);
  I2 AD(_mm_or_si128(A, B));
  is("or_si128", 0xb6fe22ab605b0865ull);
  I2 AD(_mm_xor_si128(A, B));
  is("xor_si128", 0x0bb92b3aa2add905ull);
  I2 AD(_mm_andnot_si128(A, B));
  is("andnot_si128", 0xc891db17d7312c85ull);
  I2 AD(_mm_unpackhi_epi64(A, B));
  is("unpackhi_epi64", 0x1d951c398f5dfd7dull);
  I2 AD(_mm_unpacklo_epi64(A, B));
  is("unpacklo_epi64", 0xa829fe5a5904455dull);
  I2 AD(_mm_unpacklo_epi8(A, B));
  is("unpacklo_epi8", 0x5eac8407699a0319ull);
  I2 AD(_mm_unpackhi_epi8(A, B));
  is("unpackhi_epi8", 0x7cffef52f1a7da55ull);
  I2 AD(_mm_packus_epi16(A, B));
  is("packus_epi16", 0x218f5c7a2e83cb0dull);
  I2 AD(_mm_cmpeq_epi8(A, B));
  is("cmpeq_epi8", 0x6bff98d418dee0f1ull);
  I2 AD(_mm_cmpeq_epi16(A, B));
  is("cmpeq_epi16", 0xec203a99ba1c3075ull);
  I2 AD(_mm_cmpeq_epi32(A, B));
  is("cmpeq_epi32", 0x4bf797e056177e95ull);
  I2 AD(_mm_cmpgt_epi8(A, B));
  is("cmpgt_epi8", 0xdf024566feaa1ce5ull);
  I2 AD(_mm_cmpgt_epi16(A, B));
  is("cmpgt_epi16", 0xe26105ba2972c9fdull);
  I2 AD(_mm_cmpgt_epi32(A, B));
  is("cmpgt_epi32", 0xe9bb1e74f57255edull);
  I2 AD(_mm_shuffle_epi8(A, B));
  is("shuffle_epi8", 0xec63834b9f9862d5ull);
  I2 AD(_mm_mullo_epi32(A, B));
  is("mullo_epi32", 0x00e96fc8e4e8d4a1ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 19; n++) AD(_mm_slli_epi16(A, n));
  is("slli_epi16", 0x5a7da92f0d545921ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 19; n++) AD(_mm_srli_epi16(A, n));
  is("srli_epi16", 0x6c613430fb2c5809ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 19; n++) AD(_mm_srai_epi16(A, n));
  is("srai_epi16", 0x92e334a4985962b1ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 35; n++) AD(_mm_slli_epi32(A, n));
  is("slli_epi32", 0xe09d1db5c19426d5ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 35; n++) AD(_mm_srli_epi32(A, n));
  is("srli_epi32", 0xc1c53ab3f238fd25ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 35; n++) AD(_mm_srai_epi32(A, n));
  is("srai_epi32", 0xb4b758543511c271ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 67; n++) AD(_mm_slli_epi64(A, n));
  is("slli_epi64", 0xaa89f9dc95163c59ull);
  for (int i = 0; i < N(L); i++) for (int n = -1; n < 67; n++) AD(_mm_srli_epi64(A, n));
  is("srli_epi64", 0xa28aa158921be64dull);
  for (int i = 0; i < N(L); i++) { AD(_mm_slli_si128(A, 0)); AD(_mm_slli_si128(A, 1)); AD(_mm_slli_si128(A, 7)); AD(_mm_slli_si128(A, 8)); AD(_mm_slli_si128(A, 15)); AD(_mm_slli_si128(A, 16)); AD(_mm_slli_si128(A, 200)); }
  is("slli_si128", 0x442d855ed2121295ull);
  for (int i = 0; i < N(L); i++) { AD(_mm_srli_si128(A, 0)); AD(_mm_srli_si128(A, 1)); AD(_mm_srli_si128(A, 7)); AD(_mm_srli_si128(A, 8)); AD(_mm_srli_si128(A, 15)); AD(_mm_srli_si128(A, 16)); AD(_mm_srli_si128(A, 200)); }
  is("srli_si128", 0x51cd0e24deffe679ull);
  for (int i = 0; i < N(L); i++) { AD(_mm_shuffle_epi32(A, 0)); AD(_mm_shuffle_epi32(A, 27)); AD(_mm_shuffle_epi32(A, 228)); AD(_mm_shuffle_epi32(A, 177)); AD(_mm_shuffle_epi32(A, 255)); }
  is("shuffle_epi32", 0xfe65922962bb5745ull);
  I2 { AD(_mm_alignr_epi8(A, B, 0)); AD(_mm_alignr_epi8(A, B, 1)); AD(_mm_alignr_epi8(A, B, 15)); AD(_mm_alignr_epi8(A, B, 16)); AD(_mm_alignr_epi8(A, B, 17)); AD(_mm_alignr_epi8(A, B, 31)); AD(_mm_alignr_epi8(A, B, 32)); AD(_mm_alignr_epi8(A, B, 255)); }
  is("alignr_epi8", 0xeeb173c61b4bb065ull);
  for (int i = 0; i < N(L); i++) { AD(_mm_extract_epi32(A, 0)); AD(_mm_extract_epi32(A, 1)); AD(_mm_extract_epi32(A, 2)); AD(_mm_extract_epi32(A, 3)); }
  is("extract_epi32", 0x8a95a8bfbe7ca225ull);
  for (int i = 0; i < N(L); i++) AD(_mm_movemask_epi8(A));
  is("movemask_epi8", 0x8f6dd5e82974d6e9ull);
  for (int i = 0; i < N(L); i++) AD(_mm_cvtsi128_si32(A));
  is("cvtsi128_si32", 0x26b422fcc0293bb7ull);
  for (int i = 0; i < N(L); i++) AD(_mm_cvtsi128_si64(A));
  is("cvtsi128_si64", 0x16eed0486e183694ull);
  for (int i = 0; i < N(L); i++) AD(_mm_abs_epi32(A));
  is("abs_epi32", 0xabac66b834a38739ull);
  for (int i = 0; i < N(L); i++) AD(_mm_castsi128_pd(A));
  is("castsi128_pd", 0x8a95a8bfbe7ca225ull);
  for (int i = 0; i < N(L); i++) { AD(_mm_set1_epi8((char)L[i])); AD(_mm_set1_epi16((short)L[i])); AD(_mm_set1_epi32((int)L[i])); AD(_mm_set1_epi64x(L[i])); AD(_mm_cvtsi32_si128((int)L[i])); }
  is("set1", 0x3e01c0ec02159e4full);
  AD(_mm_set_epi32(1, -2, 3, -4)); AD(_mm_setr_epi32(1, -2, 3, -4)); AD(_mm_setzero_si128());
  is("set", 0x841d0aef2209a8d5ull);
  I2 AD(_mm_crc32_u8((unsigned)L[i], (unsigned char)(L[j] >> 5)));
  is("crc32_u8", 0x271c3585d2427ab5ull);
  I2 AD(_mm_crc32_u16((unsigned)L[i], (unsigned short)(L[j] >> 9)));
  is("crc32_u16", 0x59af0efddfbafed5ull);
  I2 AD(_mm_crc32_u32((unsigned)L[i], (unsigned)(L[j] >> 13)));
  is("crc32_u32", 0x503aaeb274dcea8dull);
  I2 AD(_mm_crc32_u64((unsigned long long)L[i], (unsigned long long)L[j]));
  is("crc32_u64", 0x912b5ba410eb714dull);
}

static void doubles(void) {
  D2 AD(nd(_mm_add_pd(DA, DB)));
  is("add_pd", 0x01f5a4b57e8166fdull);
  D2 AD(nd(_mm_sub_pd(DA, DB)));
  is("sub_pd", 0x25223994212dafb1ull);
  D2 AD(nd(_mm_mul_pd(DA, DB)));
  is("mul_pd", 0x5c012616fb308b45ull);
  D2 AD(nd(_mm_div_pd(DA, DB)));
  is("div_pd", 0xf72ea324a1e6ea55ull);
  D2 AD(nd(_mm_min_pd(DA, DB)));
  is("min_pd", 0xa211536c3bf44961ull);
  D2 AD(nd(_mm_max_pd(DA, DB)));
  is("max_pd", 0x2b623ea0db8aa3edull);
  D2 AD(nd(_mm_min_sd(DA, DB)));
  is("min_sd", 0xd6c224b4dfa25541ull);
  D2 AD(nd(_mm_max_sd(DA, DB)));
  is("max_sd", 0xcdca766cfeb07111ull);
  D2 AD(nd(_mm_unpackhi_pd(DA, DB)));
  is("unpackhi_pd", 0x7977cdc19efc123dull);
  D2 AD(nd(_mm_unpacklo_pd(DA, DB)));
  is("unpacklo_pd", 0x679cf90eaca0f76dull);
  D2 AD(nd(_mm_hadd_pd(DA, DB)));
  is("hadd_pd", 0x0d00af81c9dd2d15ull);
  D2 { AD(nd(_mm_blend_pd(DA, DB, 0))); AD(nd(_mm_blend_pd(DA, DB, 1))); AD(nd(_mm_blend_pd(DA, DB, 2))); AD(nd(_mm_blend_pd(DA, DB, 3))); }
  is("blend_pd", 0x3e777d18d9d642ddull);
  for (int i = 0; i < N(D); i++) AD(nd(_mm_sqrt_pd(DA)));
  is("sqrt_pd", 0xce7842690d1f3d6dull);
  for (int i = 0; i < N(D); i++) { AD(nd(_mm_round_pd(DA, 0))); AD(nd(_mm_round_pd(DA, 1))); AD(nd(_mm_round_pd(DA, 2))); AD(nd(_mm_round_pd(DA, 3))); AD(nd(_mm_round_pd(DA, 4))); AD(nd(_mm_round_pd(DA, 8))); AD(nd(_mm_round_pd(DA, 9))); AD(nd(_mm_round_pd(DA, 10))); AD(nd(_mm_round_pd(DA, 11))); AD(nd(_mm_round_pd(DA, 12))); }
  is("round_pd", 0x19ec292d36755e11ull);
  for (int i = 0; i < N(D); i++) AD(nd(_mm_movedup_pd(DA)));
  is("movedup_pd", 0xffb36287be1f06ddull);
  for (int i = 0; i < N(D); i++) AD(nf(_mm_cvtpd_ps(DA)));
  is("cvtpd_ps", 0xa012c1fa9e2e0db5ull);
  for (int i = 0; i < N(D); i++) { AD(nd(_mm_set_sd(D[i]))); AD(nd(_mm_set1_pd(D[i]))); AD(nd(_mm_set1_pd(_mm_cvtsd_f64(DA)))); AD(_mm_castpd_si128(nd(DA))); }
  AD(_mm_setzero_pd());
  is("sd", 0xb9d7f79e46903eaeull);
  D2 AD(nq(_mm256_add_pd(QA, QB)));
  is("256_add_pd", 0xecf90d32e40b1211ull);
  D2 AD(nq(_mm256_sub_pd(QA, QB)));
  is("256_sub_pd", 0xdc123dc4a9211bd9ull);
  D2 AD(nq(_mm256_mul_pd(QA, QB)));
  is("256_mul_pd", 0x4a3f9c6c54f948ddull);
  D2 AD(nq(_mm256_div_pd(QA, QB)));
  is("256_div_pd", 0x4861fa395501a825ull);
  D2 AD(nq(_mm256_hadd_pd(QA, QB)));
  is("256_hadd_pd", 0x968e2ea875832545ull);
  D2 AD(nq(_mm256_unpackhi_pd(QA, QB)));
  is("256_unpackhi_pd", 0x861a2b9bab360c69ull);
  D2 AD(nq(_mm256_unpacklo_pd(QA, QB)));
  is("256_unpacklo_pd", 0x1ab506138ea9eaf5ull);
  D2 { AD(nq(_mm256_blend_pd(QA, QB, 0))); AD(nq(_mm256_blend_pd(QA, QB, 1))); AD(nq(_mm256_blend_pd(QA, QB, 6))); AD(nq(_mm256_blend_pd(QA, QB, 9))); AD(nq(_mm256_blend_pd(QA, QB, 15))); }
  is("256_blend_pd", 0xb691a94f2729a1ddull);
  D2 { AD(nq(_mm256_permute2f128_pd(QA, QB, 0))); AD(nq(_mm256_permute2f128_pd(QA, QB, 1))); AD(nq(_mm256_permute2f128_pd(QA, QB, 2))); AD(nq(_mm256_permute2f128_pd(QA, QB, 3))); AD(nq(_mm256_permute2f128_pd(QA, QB, 32))); AD(nq(_mm256_permute2f128_pd(QA, QB, 49))); AD(nq(_mm256_permute2f128_pd(QA, QB, 19))); AD(nq(_mm256_permute2f128_pd(QA, QB, 8))); AD(nq(_mm256_permute2f128_pd(QA, QB, 131))); AD(nq(_mm256_permute2f128_pd(QA, QB, 33))); }
  is("256_permute2f128_pd", 0x4b8e6ed0ce6e88e9ull);
  for (int i = 0; i < N(D); i++) { AD(nq(_mm256_permute_pd(QA, 0))); AD(nq(_mm256_permute_pd(QA, 1))); AD(nq(_mm256_permute_pd(QA, 5))); AD(nq(_mm256_permute_pd(QA, 6))); AD(nq(_mm256_permute_pd(QA, 10))); AD(nq(_mm256_permute_pd(QA, 15))); }
  is("256_permute_pd", 0x87a93f2edecfcc91ull);
  for (int i = 0; i < N(D); i++) AD(nq(_mm256_sqrt_pd(QA)));
  is("256_sqrt_pd", 0x8cc26422e19737a9ull);
  for (int i = 0; i < N(D); i++) { AD(nd(_mm256_extractf128_pd(QA, 0))); AD(nd(_mm256_extractf128_pd(QA, 1))); AD(nd(_mm256_castpd256_pd128(QA))); AD(nd(_mm256_castpd256_pd128(_mm256_castpd128_pd256(DA)))); AD(nf(_mm256_cvtpd_ps(QA))); AD(nq(_mm256_set1_pd(D[i]))); }
  AD(_mm256_setzero_pd());
  is("256_halves", 0x4ad71fc04bf5dd85ull);
  for (int i = 0; i < N(L); i++) AD(_mm256_cvtepi32_pd(A));
  is("256_cvtepi32_pd", 0x733b49e8d4549ae9ull);
}

static void floats(void) {
  F2 AD(nf(_mm_add_ps(FA, FB)));
  is("add_ps", 0xe3c6966cdc63c181ull);
  F2 AD(nf(_mm_sub_ps(FA, FB)));
  is("sub_ps", 0xfc0ed75834e18e59ull);
  F2 AD(nf(_mm_mul_ps(FA, FB)));
  is("mul_ps", 0xfced857e440939f9ull);
  F2 AD(nf(_mm_div_ps(FA, FB)));
  is("div_ps", 0xae3d083268d13579ull);
  F2 AD(nf(_mm_min_ps(FA, FB)));
  is("min_ps", 0x16d8045be0bd8a2dull);
  F2 AD(nf(_mm_max_ps(FA, FB)));
  is("max_ps", 0x7307a9f8ebcc36d5ull);
  F2 AD(nf(_mm_hadd_ps(FA, FB)));
  is("hadd_ps", 0x9936f15366f6d84dull);
  for (int i = 0; i < N(F); i++) AD(nf(_mm_sqrt_ps(FA)));
  is("sqrt_ps", 0xe006e1edbfb53d19ull);
  for (int i = 0; i < N(F); i++) { AD(nd(_mm_cvtps_pd(FA))); AD(nq(_mm256_cvtps_pd(FA))); }
  is("cvtps_pd", 0xf43bb0b9c8b9cdc9ull);
  for (int i = 0; i < N(F); i++) AD(nf(_mm_set1_ps(_mm_cvtss_f32(FA))));
  AD(_mm_setzero_ps());
  is("ss", 0x0cea3c90ce9974a5ull);
  { __m256 x = _mm256_mul_ps(_mm256_set1_ps(0.1f), _mm256_add_ps(_mm256_set1_ps(3.25f), _mm256_set1_ps(1e-9f))); AD(x); }
  is("256_ps", 0x843fa6185a4457c5ull);
}

static void places(void) {
  _Alignas(32) unsigned char b[64], c[64];
  for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  AD(_mm_load_si128((__m128i *)(b + 16))); AD(_mm_loadu_si128((__m128i_u *)(b + 5))); AD(_mm_loadl_epi64((__m128i_u *)(b + 3))); AD(_mm_load_pd((double *)(b + 16))); AD(_mm_loadu_pd((double *)(b + 8))); AD(_mm_load_ps((float *)b)); AD(_mm_loadu_ps((float *)(b + 4))); AD(_mm256_load_pd((double *)b)); AD(_mm256_loadu_pd((double *)(b + 8))); AD(_mm_loadh_pd(_mm_set_pd(1.0, 2.0), (double *)(b + 8))); AD(_mm_loadl_pd(_mm_set_pd(1.0, 2.0), (double *)(b + 8)));
  is("load", 0xf1a93113ca1aa940ull);
  for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm_store_si128((__m128i *)(c + 16), _mm_load_si128((__m128i *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm_storeu_si128((__m128i_u *)(c + 5), _mm_load_si128((__m128i *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm_storel_epi64((__m128i_u *)(c + 3), _mm_load_si128((__m128i *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm_store_pd((double *)c, _mm_load_pd((double *)b)); _mm_storeu_pd((double *)(c + 24), _mm_load_pd((double *)b)); _mm_storeh_pd((double *)(c + 48), _mm_load_pd((double *)b)); _mm_storel_pd((double *)(c + 56), _mm_load_pd((double *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm_store_ps((float *)c, _mm_load_ps((float *)b)); _mm_storeu_ps((float *)(c + 20), _mm_load_ps((float *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm256_store_pd((double *)c, _mm256_load_pd((double *)b)); add(c, 64); for (int k = 0; k < 64; k++) b[k] = (unsigned char)(k * 37 + 11), c[k] = 0;
  _mm256_storeu_pd((double *)(c + 8), _mm256_load_pd((double *)b)); add(c, 64);
  is("store", 0x3bafa8d88d46f34dull);
}

int main(void) {
  h = 0xcbf29ce484222325ull;
  ints(); doubles(); floats(); places();
  _mm_empty(); _mm_pause(); _mm256_zeroupper(); _mm_prefetch((char const *)L, _MM_HINT_T0);
  return bad;
}
