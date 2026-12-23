/* ci-run verdict: exit 0. <stdint.h> (C23 7.22): the types, their limits and widths, the constants. Each macro's value, size and
   signedness and each type's size, alignment and signedness; the status is the count of those that differ. The values are gcc
   15.2.0's with its own headers (README). */
#include <stdint.h>
static int bad;
#define M(X, V, S, G) bad += (long long) (X) != (V) || sizeof (X) != (S) || ((__typeof__ (X)) -1 < 0) != (G);
#define T(N, S, A, G) bad += sizeof (N) != (S) || _Alignof (N) != (A) || ((__typeof__ ((N) 0)) -1 < 0) != (G);
int main(void) {
  M (INT8_MAX, 127, 4, 1) M (INT8_WIDTH, 8, 4, 1) M (INT8_MIN, -128, 4, 1) M (UINT8_MAX, 255, 4, 1) M (UINT8_WIDTH, 8, 4, 1)
  M (INT16_MAX, 32767, 4, 1) M (INT16_WIDTH, 16, 4, 1) M (INT16_MIN, -32768, 4, 1) M (UINT16_MAX, 65535, 4, 1)
  M (UINT16_WIDTH, 16, 4, 1) M (INT32_MAX, 2147483647, 4, 1) M (INT32_WIDTH, 32, 4, 1) M (INT32_MIN, -2147483648LL, 4, 1)
  M (UINT32_MAX, 4294967295LL, 4, 0) M (UINT32_WIDTH, 32, 4, 1) M (INT64_MAX, 9223372036854775807LL, 8, 1)
  M (INT64_WIDTH, 64, 4, 1) M (INT64_MIN, (-9223372036854775807LL - 1), 8, 1) M (UINT64_MAX, -1, 8, 0) M (UINT64_WIDTH, 64, 4, 1)
  M (INT_LEAST8_MAX, 127, 4, 1) M (INT_LEAST8_WIDTH, 8, 4, 1) M (INT_LEAST8_MIN, -128, 4, 1) M (UINT_LEAST8_MAX, 255, 4, 1)
  M (UINT_LEAST8_WIDTH, 8, 4, 1) M (INT_LEAST16_MAX, 32767, 4, 1) M (INT_LEAST16_WIDTH, 16, 4, 1)
  M (INT_LEAST16_MIN, -32768, 4, 1) M (UINT_LEAST16_MAX, 65535, 4, 1) M (UINT_LEAST16_WIDTH, 16, 4, 1)
  M (INT_LEAST32_MAX, 2147483647, 4, 1) M (INT_LEAST32_WIDTH, 32, 4, 1) M (INT_LEAST32_MIN, -2147483648LL, 4, 1)
  M (UINT_LEAST32_MAX, 4294967295LL, 4, 0) M (UINT_LEAST32_WIDTH, 32, 4, 1) M (INT_LEAST64_MAX, 9223372036854775807LL, 8, 1)
  M (INT_LEAST64_WIDTH, 64, 4, 1) M (INT_LEAST64_MIN, (-9223372036854775807LL - 1), 8, 1) M (UINT_LEAST64_MAX, -1, 8, 0)
  M (UINT_LEAST64_WIDTH, 64, 4, 1) M (INT_FAST8_MAX, 127, 4, 1) M (INT_FAST8_WIDTH, 8, 4, 1) M (INT_FAST8_MIN, -128, 4, 1)
  M (UINT_FAST8_MAX, 255, 4, 1) M (UINT_FAST8_WIDTH, 8, 4, 1) M (INT_FAST16_MAX, 2147483647, 4, 1) M (INT_FAST16_WIDTH, 32, 4, 1)
  M (INT_FAST16_MIN, -2147483648LL, 4, 1) M (UINT_FAST16_MAX, 4294967295LL, 4, 0) M (UINT_FAST16_WIDTH, 32, 4, 1)
  M (INT_FAST32_MAX, 2147483647, 4, 1) M (INT_FAST32_WIDTH, 32, 4, 1) M (INT_FAST32_MIN, -2147483648LL, 4, 1)
  M (UINT_FAST32_MAX, 4294967295LL, 4, 0) M (UINT_FAST32_WIDTH, 32, 4, 1) M (INT_FAST64_MAX, 9223372036854775807LL, 8, 1)
  M (INT_FAST64_WIDTH, 64, 4, 1) M (INT_FAST64_MIN, (-9223372036854775807LL - 1), 8, 1) M (UINT_FAST64_MAX, -1, 8, 0)
  M (UINT_FAST64_WIDTH, 64, 4, 1) M (INTPTR_MAX, 9223372036854775807LL, 8, 1) M (INTPTR_MIN, (-9223372036854775807LL - 1), 8, 1)
  M (INTPTR_WIDTH, 64, 4, 1) M (UINTPTR_MAX, -1, 8, 0) M (UINTPTR_WIDTH, 64, 4, 1) M (INTMAX_MAX, 9223372036854775807LL, 8, 1)
  M (INTMAX_MIN, (-9223372036854775807LL - 1), 8, 1) M (INTMAX_WIDTH, 64, 4, 1) M (UINTMAX_MAX, -1, 8, 0)
  M (UINTMAX_WIDTH, 64, 4, 1) M (PTRDIFF_MAX, 9223372036854775807LL, 8, 1) M (PTRDIFF_MIN, (-9223372036854775807LL - 1), 8, 1)
  M (PTRDIFF_WIDTH, 64, 4, 1) M (SIZE_MAX, -1, 8, 0) M (SIZE_WIDTH, 64, 4, 1) M (SIG_ATOMIC_MAX, 2147483647, 4, 1)
  M (SIG_ATOMIC_MIN, -2147483648LL, 4, 1) M (SIG_ATOMIC_WIDTH, 32, 4, 1) M (WCHAR_MAX, 2147483647, 4, 1)
  M (WCHAR_MIN, -2147483648LL, 4, 1) M (WCHAR_WIDTH, 32, 4, 1) M (WINT_MAX, 4294967295LL, 4, 0) M (WINT_MIN, 0, 4, 0)
  M (WINT_WIDTH, 32, 4, 1) M (__STDC_VERSION_STDINT_H__, 202311, 8, 1) M (INT8_C(1), 1, 4, 1) M (INT16_C(1), 1, 4, 1)
  M (INT32_C(1), 1, 4, 1) M (INT64_C(1), 1, 8, 1) M (UINT8_C(1), 1, 4, 1) M (UINT16_C(1), 1, 4, 1) M (UINT32_C(1), 1, 4, 0)
  M (UINT64_C(1), 1, 8, 0) M (INTMAX_C(1), 1, 8, 1) M (UINTMAX_C(1), 1, 8, 0) T (int8_t, 1, 1, 1) T (uint8_t, 1, 1, 0)
  T (int16_t, 2, 2, 1) T (uint16_t, 2, 2, 0) T (int32_t, 4, 4, 1) T (uint32_t, 4, 4, 0) T (int64_t, 8, 8, 1)
  T (uint64_t, 8, 8, 0) T (int_least8_t, 1, 1, 1) T (uint_least8_t, 1, 1, 0) T (int_least16_t, 2, 2, 1)
  T (uint_least16_t, 2, 2, 0) T (int_least32_t, 4, 4, 1) T (uint_least32_t, 4, 4, 0) T (int_least64_t, 8, 8, 1)
  T (uint_least64_t, 8, 8, 0) T (int_fast8_t, 1, 1, 1) T (uint_fast8_t, 1, 1, 0) T (int_fast16_t, 4, 4, 1)
  T (uint_fast16_t, 4, 4, 0) T (int_fast32_t, 4, 4, 1) T (uint_fast32_t, 4, 4, 0) T (int_fast64_t, 8, 8, 1)
  T (uint_fast64_t, 8, 8, 0) T (intptr_t, 8, 8, 1) T (uintptr_t, 8, 8, 0) T (intmax_t, 8, 8, 1) T (uintmax_t, 8, 8, 0)
  return bad;
}
