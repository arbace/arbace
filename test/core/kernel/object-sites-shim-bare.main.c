/* object-sites-shim-bare.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int outer(int), inner(int);
int main(void) { printf("%d %d\n", outer(1), inner(5)); return 0; }
