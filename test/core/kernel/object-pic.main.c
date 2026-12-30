/* object-pic.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned slot(unsigned, unsigned);
int plain(int);
int deeper(void);
int through(int (*)(int), int);
extern int levels, __near_levels;
int main(void) {
  printf("%u %u %d\n", slot(17, 5), slot(512, 512), plain(4));
  deeper();
  printf("%d %d %d\n", levels, __near_levels, &levels == &__near_levels);
  printf("%d\n", through(plain, 6));
  return 0;
}
