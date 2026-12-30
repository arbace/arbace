/* object-sites-lost.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct note { int on; };
int ask(void) { return 3; }
int one(int), two(unsigned long), twice(int, int), held(int), put(int), kept(struct note *, int), aimed(int), right(int);
int main(void) { struct note n = { 2 }; printf("%d %d %d %d %d %d %d %d\n", one(0), two(9), twice(0, 1), held(0), put(1), kept(&n, 1), aimed(1), right(9)); return 0; }
