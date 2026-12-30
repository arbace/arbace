/* object-sites-behind-deep.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int outer(int), inner(int);
int ask(int n) { return 2 * n; }
int main(void) { printf("%d %d\n", outer(1), inner(2)); printf("%d %d\n", outer(7), inner(8)); return 0; }
