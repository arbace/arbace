/* object-numbers-last.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n; }
int fill(void *tray, unsigned long n) { return tray ? n : 0; }
int last(void);
int main(void) { return printf("%d\n", last()) < 0; }
