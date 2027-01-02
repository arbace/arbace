/* object-literal-arrow.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
int first(void), next(int), port(void), whole(void);
int main(void) { printf("%d %d %d %d %d\n", first(), next(0), next(1), port(), whole()); return 0; }	/* 12961 81200 32109 75071 879 */
