/* kernel-random-1226: constants of type char, by the unit's char: a cast's, a character's, through a call, a static's, a bit-field's, a wide type's */
#include <stdio.h>
static int same(int a, int b) { return a == b; }
static int kept = (char)-16;
static char held = -16;
int main(void) {
  volatile int v = -16;
  printf("%d %d %d %d %d", (char)-16, (char)200, kept, held, same((char)-2, (char)(v + 14)));
  printf(" %d %d %lld", (char)-1 < 0, '\377' + 1, (long long)(char)-3);
  switch ((char)v) { case (char)-16: printf(" case\n"); break; default: printf(" none\n"); }
  return 0;
}
