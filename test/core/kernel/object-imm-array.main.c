/* object-imm-array.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int first(int), single(int), hits(void);
int main(void) {
  printf("%d", first(3)); printf(" %d", single(4)); printf(" %d\n", hits());
  printf("%d", first(2)); printf(" %d", single(-1)); printf(" %d\n", hits());
  return 0;
}
