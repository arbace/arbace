/* ci-run verdict: exit 0. A decimal NaN is unordered: ci's evaluator took it for greater than every value (cf2g's program and the core
   did not). Every comparison, both ways round, as a value, a condition and its negation, for the three formats, beside double's
   and _Float128's. gcc 15.2.0, -O0 and -O2: 0. */
#define R(T, N) do { volatile T n = N, z = 0, o = 1; int k = 0; \
  k |= (n > z) | (n < z) | (n >= z) | (n <= z) | (n == z) | (z > n) | (z < n) | (n == n) | (n > 0) | (n <= o); \
  k |= !(n != z) | !(n != n) | (!(n > z) == 0) | (!(n < o) == 0); if (n > z) k = 1; if (n >= 0 || z > o) k = 1; while (n >= z) { k = 1; break; } \
  k |= n > z ? 1 : 0; k |= !(o > z) | (o < z); if (k) return __LINE__; } while (0)
int main(void) {
  R(_Decimal64, __builtin_nand64(""));
  R(_Decimal32, __builtin_nand32(""));
  R(_Decimal128, __builtin_nand128(""));
  R(_Decimal64, -__builtin_nand64(""));
  R(double, __builtin_nan(""));
  R(long double, __builtin_nanl(""));
  R(_Float128, __builtin_nanf128(""));
  _Decimal64 n = __builtin_nand64("");
  if (n > 0 || n < 0 || __builtin_nand64("") > 0.DD || __builtin_nand64("") >= __builtin_infd64()) return __LINE__;
  return 0;
}
