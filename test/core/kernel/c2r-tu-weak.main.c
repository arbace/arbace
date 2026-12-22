/* The harness of c2r-tu-weak.c: the strong definition. Arbace's own, EPL-1.0. */
#include <stdio.h>
int tu_hooked(int);
int tu_kept(int);
int hook(int v) { return v * 2 + 6; }
int main(void) { printf("%d %d\n", tu_hooked(4), tu_kept(4)); return 0; }
