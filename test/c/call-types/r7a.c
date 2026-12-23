/* R2 at gnu17: an argument through an unprototyped declaration. */
#include <stdio.h>
int sign();
int main(void) { printf("%d\n", sign(4294967295u)); return 0; }
