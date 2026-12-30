/* object-sites-again.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int large;
unsigned long turned(void);
int main(void) { unsigned long r = turned(); printf("%lu %d\n", r, large); return 0; }
