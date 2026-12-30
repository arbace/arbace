/* Our own writing: ways.c's other side. */
#include <stdio.h>
struct pantry { long milk; int washed; short jugs; signed char spilt; };
long breakfast(struct pantry *, long); const char *names(int); int bread(int);
int main(void)
{
  struct pantry p = { 9000, 0, 12, 0 }; long drunk = breakfast(&p, 5);
  printf("%ld: milk %ld, washed %d, jugs %d, spilt %d\n", drunk, p.milk, p.washed, p.jugs, p.spilt);
  for (int i = 0; i < 4; i++) printf("%s ", names(i));
  printf("%d %d\n", bread(1000), bread(700)); return 0;
}
