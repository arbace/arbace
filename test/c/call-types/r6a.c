/* R2 at gnu89: an argument through an unprototyped declaration and through an implicit one. */
#include <stdio.h>
int sign();
int main(void) { printf("%d %d\n", sign(4294967295u), sign2(4294967295u)); return 0; }
