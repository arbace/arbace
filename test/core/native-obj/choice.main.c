/* Our own writing (khost-1226) */
#include <stdio.h>
int below(int), above_it(int), equal(int), twice(int), shifted(int), outer(int), picks(int), asks(int, int *), divides(int), apart(int, int *), halves(int);
int main(void) { int n = 1; for (int k = 3; k < 9000; k = k * 7 + 1) printf("%d %d %d %d %d %d, %d %d %d %d %d %d\n", below(k), above_it(k), equal(k), twice(k), shifted(k), outer(k), picks(k), asks(k, &n), divides(k), apart(k, &n), n, halves(k)); return 0; }
