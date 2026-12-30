/* object-sites-inside.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct note { int n, m; };
extern int level;
int v1(int), v2(struct note *), v3(struct note *), v4(struct note *);
int main(void) { struct note a = { 4, 3 }; level = 4; printf("%d %d %d %d\n", v1(1), v2(&a), v3(&a), v4(&a)); return 0; }
