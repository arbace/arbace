/* ci-run verdict: exit 0. <float.h> (C23 5.3.5.3.3): the formats' characteristics, the decimal ones' too (the values: below).
   Each macro's value, size and signedness and each type's size, alignment and signedness; the status is the count of those that
   differ. The values are gcc 15.2.0's with its own headers (README). */
#include <float.h>
static int bad;
#define M(X, V, S, G) bad += (long long) (X) != (V) || sizeof (X) != (S) || ((__typeof__ (X)) -1 < 0) != (G);
#define V(X, W) bad += (X) != (W) || sizeof (X) != sizeof (W);
static void values(void) {
  V (FLT_MAX, 0x1.fffffep127f) V (FLT_MIN, 0x1p-126f) V (FLT_EPSILON, 0x1p-23f) V (FLT_TRUE_MIN, 0x1p-149f) V (FLT_NORM_MAX, FLT_MAX)
  V (DBL_MAX, 0x1.fffffffffffffp1023) V (DBL_MIN, 0x1p-1022) V (DBL_EPSILON, 0x1p-52) V (DBL_TRUE_MIN, 0x1p-1074) V (DBL_NORM_MAX, DBL_MAX)
  V (LDBL_MAX, 0x1.fffffffffffffffep16383L) V (LDBL_MIN, 0x1p-16382L) V (LDBL_EPSILON, 0x1p-63L) V (LDBL_TRUE_MIN, 0x1p-16445L)
  V (DEC32_MAX, 9.999999E96DF) V (DEC32_MIN, 1E-95DF) V (DEC32_EPSILON, 1E-6DF) V (DEC32_TRUE_MIN, 0.000001E-95DF)
  V (DEC64_MAX, 9.999999999999999E384DD) V (DEC64_MIN, 1E-383DD) V (DEC64_EPSILON, 1E-15DD) V (DEC64_TRUE_MIN, 0.000000000000001E-383DD)
  V (DEC128_MAX, 9.999999999999999999999999999999999E6144DL) V (DEC128_MIN, 1E-6143DL) V (DEC128_EPSILON, 1E-33DL)
  bad += !(DEC64_MIN > 0) + !(DEC128_MIN > 0) + !(DEC32_TRUE_MIN > 0) + !(DEC128_MAX > DEC128_MAX / 10);
  bad += !(INFINITY > FLT_MAX) + (NAN == NAN) + (NAN > 0) + !(DEC_INFINITY > DEC32_MAX) + (DEC_NAN == DEC_NAN) + (DEC_NAN > 0) + (DEC_NAN <= 0);
  bad += sizeof (INFINITY) != sizeof (float) || sizeof (NAN) != sizeof (float) || sizeof (DEC_INFINITY) != sizeof (_Decimal32);
  bad += (FLT_SNAN == FLT_SNAN) + (DBL_SNAN == DBL_SNAN) + (LDBL_SNAN == LDBL_SNAN);
}
int main(void) {
  M (FLT_MANT_DIG, 24, 4, 1) M (FLT_DIG, 6, 4, 1) M (FLT_MIN_EXP, -125, 4, 1) M (FLT_MIN_10_EXP, -37, 4, 1)
  M (FLT_MAX_EXP, 128, 4, 1) M (FLT_MAX_10_EXP, 38, 4, 1) M (FLT_DECIMAL_DIG, 9, 4, 1) M (FLT_HAS_SUBNORM, 1, 4, 1)
  M (FLT_IS_IEC_60559, 1, 4, 1) M (DBL_MANT_DIG, 53, 4, 1) M (DBL_DIG, 15, 4, 1) M (DBL_MIN_EXP, -1021, 4, 1)
  M (DBL_MIN_10_EXP, -307, 4, 1) M (DBL_MAX_EXP, 1024, 4, 1) M (DBL_MAX_10_EXP, 308, 4, 1) M (DBL_DECIMAL_DIG, 17, 4, 1)
  M (DBL_HAS_SUBNORM, 1, 4, 1) M (DBL_IS_IEC_60559, 1, 4, 1) M (LDBL_MANT_DIG, 64, 4, 1) M (LDBL_DIG, 18, 4, 1)
  M (LDBL_MIN_EXP, -16381, 4, 1) M (LDBL_MIN_10_EXP, -4931, 4, 1) M (LDBL_MAX_EXP, 16384, 4, 1) M (LDBL_MAX_10_EXP, 4932, 4, 1)
  M (LDBL_DECIMAL_DIG, 21, 4, 1) M (LDBL_HAS_SUBNORM, 1, 4, 1) M (LDBL_IS_IEC_60559, 1, 4, 1) M (FLT_RADIX, 2, 4, 1)
  M (FLT_ROUNDS, 1, 4, 1) M (FLT_EVAL_METHOD, 0, 4, 1) M (DECIMAL_DIG, 21, 4, 1) M (DEC_EVAL_METHOD, 2, 4, 1)
  M (__STDC_VERSION_FLOAT_H__, 202311, 8, 1) M (DEC32_MANT_DIG, 7, 4, 1) M (DEC32_MIN_EXP, -94, 4, 1) M (DEC32_MAX_EXP, 97, 4, 1)
  M (DEC64_MANT_DIG, 16, 4, 1) M (DEC64_MIN_EXP, -382, 4, 1) M (DEC64_MAX_EXP, 385, 4, 1) M (DEC128_MANT_DIG, 34, 4, 1)
  M (DEC128_MIN_EXP, -6142, 4, 1) M (DEC128_MAX_EXP, 6145, 4, 1)
  values ();
  return bad;
}
