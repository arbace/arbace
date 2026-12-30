/* The harness of object-weakref-refused.c, which defines none of its names. Arbace's own, EPL-1.0. */
#include <stdio.h>
int tells(int), other(int), fine(void);
void ends(int);
int main(void) { ends(1); printf("%d %d %d\n", tells(2), other(3), fine()); return 0; }
