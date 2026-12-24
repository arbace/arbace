// long double literals whose exponents lie far beyond x87's range (a9a3's F1): infinity and zero, g++ 15.2's and clang++ 23's
// output with their range warnings (the queue's f.txt); 1e100000L had run gen out of memory, 1e-100000L taken 1.2 s and
// -1e1000000000L overflowed the parser's BigInteger
#include <stdio.h>
int main() {
  long double a = 1e100000L, b = 1e-100000L, c = -1e1000000000L;
  printf("%Le %Le %Le\n", a, b, c);
  return 0;
}
