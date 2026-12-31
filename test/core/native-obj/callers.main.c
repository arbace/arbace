/* callers.c's hosted harness. Arbace's own. */
#include <stdio.h>
extern int start(int), later(int), enter(int), leave(int);
int main(void) { int e = enter(7); printf("%d %d %d %d\n", start(4), later(6), e, leave(8)); return 0; }
