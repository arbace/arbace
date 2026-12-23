/* crossing 4: a function called through a pointer the caller holds at its own declared type. */
#include <stdio.h>
unsigned get(int);
int sign(unsigned);
int main(void) { unsigned (*g)(int) = get; int (*s)(unsigned) = sign; unsigned r = g(1);
  printf("%d %d\n", r == 4294967295u, s(4294967295u)); return 0; }
