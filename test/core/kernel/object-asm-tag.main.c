/* object-asm-tag.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern struct slot { unsigned long v; } first;
unsigned int turned(unsigned int), low(void), held(void);
int less(int);
unsigned long added(struct slot *, unsigned long);
int main(void) {
  printf("turned %u", turned(4)); printf(" %u\n", turned(4));
  printf("less %d\n", less(9));
  printf("low %u\n", low());
  printf("held %u\n", held());
  printf("added %lu", added(&first, 2)); printf(" %lu\n", first.v);
  return 0;
}
