// a32a3ed's review of 9679b7ae7f (e2/n4): long double literals below the normal range rounded as APFloat rounds them, the least bit
// 2^-16445, ties to even: 0x1.8p-16445L and 0x3p-16446L (1.5 of the least) are 2 of it, 0x7p-16446L 4, 0x1.fffffffffffffffep-16383L
// the least normal; the decimal text of the 64-bit value had rounded the four the other way. 0x2.8p-16445L (2) and
// 0x1.0000001p-16446L (1) the controls. Each printed as its exponent field and significand.
#include <stdio.h>
#include <string.h>
static void show(long double x) {
  unsigned long long m; unsigned short e;
  memcpy(&m, &x, 8); memcpy(&e, (char *)&x + 8, 2);
  printf("%04x %016llx\n", e, m);
}
int main() {
  show(0x1.8p-16445L);
  show(0x3p-16446L);
  show(0x7p-16446L);
  show(0x1.fffffffffffffffep-16383L);
  show(0x2.8p-16445L);
  show(0x1.0000001p-16446L);
  return 0;
}
