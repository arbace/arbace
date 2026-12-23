/* crossing 1: a result. The caller declares unsigned what the definition returns as int (-1). */
#include <stdio.h>
unsigned get(int);
unsigned short get16(int);
int main(void) {
  unsigned r = get(1);
  unsigned short s = get16(1);
  printf("%d %d %u %u\n", r == 4294967295u, s == 65535, r, s);
  return 0;
}
