/* object-sites-acts-size.c's harness: V on both sides of `bounded`'s bound. Arbace's own, EPL-1.0. */
#include <stdio.h>
int outer(int), inner(int);
int main(void) { int a = outer(1), b = outer(50), c = inner(2), d = inner(60); printf("%d %d\n%d %d\n", a, b, c, d); return 0; }
