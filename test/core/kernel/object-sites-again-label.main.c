/* object-sites-again-label.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int large;
unsigned long jumped(unsigned long);
int main(void) { unsigned long r = jumped(3); printf("%lu %d\n", r, large); return 0; }
