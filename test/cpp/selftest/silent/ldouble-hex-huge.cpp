// floating literals whose places lie past every type's range, by hexadecimal exponent and by decimal exponents beyond int's range
// (a9a3's F1 follow-up): infinity and zero; a zero mantissa zero whatever its exponent; a mantissa of 300 zero digits bringing a
// huge exponent back into range. Before, 0x1p1000000000L built 2^1000000000 exactly, 0x1p4294967297L's exponent overflowed
// an int (a throw), and 1e3000000000L threw in BigDecimal's reading; g++ 15.2's and clang++ 23's output (the
// queue's 7c2dd30ed1), with g++'s -Woverflow "floating constant exceeds range" and "truncated to zero" and clang's -Wliteral-range
// "magnitude of floating-point constant too large" and "too small" warnings
#include <stdio.h>
int main() {
  long double a = 0x1p100000L, b = 0x1p1000000000L, c = 0x1p-1000000000L, d = 0x1p4294967297L, e = 0x0p99999999999L;
  long double f = 1e3000000000L, g = -1e-3000000000L, h = 0x0.0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001p17000L;
  printf("%Le %Le %Le %Le %Le\n", a, b, c, d, e);
  printf("%Le %Le %Le\n", f, g, h);
  double i = 0x1p4294967297, j = 0x1p-4294967297;
  printf("%e %e\n", i, j);
  return 0;
}
