/* Our own writing: choir.c's other side. */
#include <stdio.h>
int evening(int), matinee(int), tour(int, int), encore(int, int);
int knock(int n) { printf("knock %d\n", n); return n & 1; }
int main(void) { for (int v = 0; v < 6; v++) { int e = evening(v), t = tour(v, 2), c = encore(v, 5 - v); printf("%d %d %d %d\n", e, matinee(v), t, c); } return 0; }
