/* object-sites-dead.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int left(char *), cleared(char *);
int main(void) { char row[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 }; int a = left(row), b = cleared(row); printf("%d %d %d %d\n", a, b, row[7], row[8]); return 0; }
