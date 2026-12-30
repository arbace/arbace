/* object-sites-reach-sizeof.c's harness: gcc says no size at -O0, so the sizes are told as they are at -O2 alone. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long put(char *at, unsigned long room) { return at[0] + room; }
unsigned long moved(int), stays(int);
int main(void) { for (int n = 1; n < 4; n++) printf("%lu %lu\n", moved(n), stays(n)); return 0; }
