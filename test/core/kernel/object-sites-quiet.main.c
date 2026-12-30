/* The harness of object-sites-quiet.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long read_one(int k) { printf("read %d\n", k); return k * 9ul; }
unsigned long small(int), pairs(int), placed(int);
int main(void) {
  printf("%lu\n", small(2)); printf("%lu\n", small(5));
  printf("%lu\n", pairs(1)); printf("%lu\n", pairs(7));
  printf("%lu\n", placed(3)); printf("%lu\n", placed(4));
  return 0;
}
