/* Our own writing (common-type-1231): object-spares.c's other side */
#include <stdio.h>
long measured (void), stored (int), numbered (void), same (long); int compared (long), picked (long), asked (void); unsigned filled (unsigned); unsigned long summed (unsigned long), run (int);
int main (void) {
  long at[] = { -6, -5, 0, 10, 20, 4294967290, 4294967291 };
  printf ("%ld %d %ld\n", measured (), asked (), numbered ());
  for (int i = 0; i < 7; i++) printf ("%lx %d %d %u %lx %ld %lx\n", stored (i), compared (at[i]), picked (at[i]), filled ((unsigned) at[i]), summed (at[i]), same (at[i]), run ((int) at[i]));
  return 0;
}
