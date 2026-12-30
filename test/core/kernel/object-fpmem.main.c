/* object-fpmem.c's harness, itself with SSE */
#include <stdio.h>
double shared = 0.5;
unsigned total(void);
unsigned long written(int), bits(int);
void *where(void);
int main(void) {
  int i;
  printf("total %x\n", total());
  printf("written %lx", written(3)); printf(" %lx", written(-7)); printf(" shared %g\n", shared);
  for (i = 0; i < 7; i++) printf("bits %d %lx\n", i, bits(i));
  printf("where %d\n", where() == (void *)&shared);
  return 0;
}
