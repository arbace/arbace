/* object-bytes-first.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
static char block[4096];
void *rows_of(size n, size each) { printf("%lu of %lu: ", n, each); return block; }
void *some(size n) { printf("%lu: ", n); return block; }
long week(size), turned(size), cards(unsigned), packs(unsigned char), both(size), either(size), guarded(size), below(size), shifted(size), under(size), hash(unsigned);
int marks(int);
int main(void) {
  for (int n = 0; n < 9; n++) {
    printf("%d %ld %ld %ld %ld\n", n, week(n), turned(n), cards(n), packs(n));
    printf("%ld %ld %ld %ld %ld", both(n), either(n), guarded(n), below(n), shifted(n));
    printf(" %ld %ld %d\n", under(n + 4), hash(n), marks(n));
  }
  return 0;
}
