/* a64-dump.c's harness, plain C (doc/core/SPEC.md §15.69). What it prints is the statements' alone, whatever compiler laid them;
   a64-dump.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
/* what a slot holds before: another in each, so that no register the compiler left a blank in looks like one not stored */
#define BLANK(i) (0x7171717171717171ul * ((i) + 1))
struct photo { unsigned long faces[31], end; };
unsigned long photograph(struct photo *); void cupboard(unsigned long *);
int main(void)
{
  union { struct photo of; unsigned long words[32]; } p; unsigned long drawers[32], sum; int blank = 0, empty = 0;
  for (int i = 0; i < 32; i++) p.words[i] = drawers[i] = BLANK(i);
  sum = photograph(&p.of);
  cupboard(drawers);
  for (int i = 0; i < 31; i++) { blank += p.of.faces[i] == BLANK(i); empty += drawers[i] == BLANK(i); }
  printf("x24 %lu and x7 %lu, %d faces missing\n", p.of.faces[30 - 24], p.of.faces[30 - 7], blank);
  printf("their sum %lu\n", sum);
  printf("nothing after them %d\n", p.of.end == BLANK(31));
  printf("the cupboard is x11's %d, %d drawers empty, none too many %d\n", drawers[11] == (unsigned long) drawers, empty, drawers[31] == BLANK(31));
  return 0;
}
