/* object-sites-shim.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int outer(int), more(int), inner(int), open(void);
int ask(int n) { return 2 * n; }
int main(void) { for (int v = 1; v < 8; v += 3) printf("%d %d %d\n", outer(v), more(v), inner(v)); printf("%d\n", open()); return 0; }
