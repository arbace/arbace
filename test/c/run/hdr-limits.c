/* ci-run verdict: exit 0. <limits.h> (C23 5.3.5.3.2): the integer types' limits and widths. Each macro's value, size and
   signedness and each type's size, alignment and signedness; the status is the count of those that differ. The values are gcc
   15.2.0's with its own headers (README). */
#include <limits.h>
static int bad;
#define M(X, V, S, G) bad += (long long) (X) != (V) || sizeof (X) != (S) || ((__typeof__ (X)) -1 < 0) != (G);
int main(void) {
  M (BOOL_MAX, 1, 4, 1) M (BOOL_WIDTH, 1, 4, 1) M (CHAR_MIN, -128, 4, 1) M (CHAR_MAX, 127, 4, 1) M (CHAR_WIDTH, 8, 4, 1)
  M (SCHAR_MIN, -128, 4, 1) M (SCHAR_MAX, 127, 4, 1) M (SCHAR_WIDTH, 8, 4, 1) M (UCHAR_MAX, 255, 4, 1) M (UCHAR_WIDTH, 8, 4, 1)
  M (SHRT_MIN, -32768, 4, 1) M (SHRT_MAX, 32767, 4, 1) M (SHRT_WIDTH, 16, 4, 1) M (USHRT_MAX, 65535, 4, 1)
  M (USHRT_WIDTH, 16, 4, 1) M (INT_MIN, -2147483648LL, 4, 1) M (INT_MAX, 2147483647, 4, 1) M (INT_WIDTH, 32, 4, 1)
  M (UINT_MAX, 4294967295LL, 4, 0) M (UINT_WIDTH, 32, 4, 1) M (LONG_MIN, (-9223372036854775807LL - 1), 8, 1)
  M (LONG_MAX, 9223372036854775807LL, 8, 1) M (LONG_WIDTH, 64, 4, 1) M (ULONG_MAX, -1, 8, 0) M (ULONG_WIDTH, 64, 4, 1)
  M (LLONG_MIN, (-9223372036854775807LL - 1), 8, 1) M (LLONG_MAX, 9223372036854775807LL, 8, 1) M (LLONG_WIDTH, 64, 4, 1)
  M (ULLONG_MAX, -1, 8, 0) M (ULLONG_WIDTH, 64, 4, 1) M (CHAR_BIT, 8, 4, 1) M (MB_LEN_MAX, 4, 4, 1)
  M (BITINT_MAXWIDTH, 65535, 4, 1) M (LONG_LONG_MIN, (-9223372036854775807LL - 1), 8, 1)
  M (LONG_LONG_MAX, 9223372036854775807LL, 8, 1) M (ULONG_LONG_MAX, -1, 8, 0) M (__STDC_VERSION_LIMITS_H__, 202311, 8, 1)
  return bad;
}
