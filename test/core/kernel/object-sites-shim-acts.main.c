/* object-sites-shim-acts.c's harness. Arbace's own. */
#include <stdio.h>
int outer(int), inner(int);
int main(void) { printf("%d %d %d\n", outer(1), outer(20), inner(5)); return 0; }
