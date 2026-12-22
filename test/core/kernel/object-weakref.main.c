/* The harness of object-weakref.c, which defines no absent_fn. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int);
int main(void) { printf("%d\n", ask(4)); return 0; }
