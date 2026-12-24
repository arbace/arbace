// long double literals at the ends of x87's range: a denormal (1e-4950L: once an exhausted memory), below the least denormal
// (zero), beyond the largest (infinity, g++'s and clang's warning), the least normal and the largest; the .out g++ 15.2's and
// clang++ 23's output (the queue's 4df61769ab), equal to our route's
#include <stdio.h>
int main() {
  long double d = 1e-4950L, z = 1e-5000L, i = 1e5000L, n = 3.36210314311209350626e-4932L, m = 1.18973149535723176502e+4932L;
  printf("%Le %Le %Le\n", d, z, i);
  printf("%d %d %d\n", d > 0, z == 0, i > m);
  printf("%.20Le %.20Le\n", n, m);
  return 0;
}
