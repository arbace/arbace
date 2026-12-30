/* object-wide-pointer.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int through(long double (*half)(int), int n);
static long double half(int n) { return n / 2.0L; }
int main(void) { printf("%d\n", through(half, 14)); return 0; }
