/* Our own writing: the caller of hosted-weak.c: it defines near, both, given, and a here of its own that wins over the weak one. */
#include <stdio.h>
int one(int), two(void), three(int), before(int), four(int), alone(int), five(int), six(void);
int near(int x) { return x * 10; } int both(int x) { return x * 100; } int here(int x) { return x + 1000; } const int given = 77;
int main(void) { printf("%d %d %d %d %d %d %d %d\n", one(1), two(), three(3), before(4), four(5), alone(6), five(7), six()); return 0; }
