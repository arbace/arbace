/* object-numbers-query.c's harness: what each gives, and what it told. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int told;
void tell(int n) { told += n; }
unsigned long width(int), wide(int), near(int), still(void);
int main(void) { for (int n = 2; n < 12; n += 3) { told = 0; unsigned long w = width(n); printf("%d: %lu, told %d\n", n, w, told); told = 0; w = wide(n); printf("%lu, told %d\n", w, told); told = 0; w = near(n); printf("%lu, told %d\n", w, told); } told = 0; unsigned long s = still(); printf("%lu, told %d\n", s, told); return 0; }
