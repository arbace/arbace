/* Our own writing. */
#include <stdio.h>
int seen; int next(int x) { static int k; printf(" %d", x); return x + ++k % 5; }
int written(int), carried(int), paths(int), jumps(int); long asked(long), through(long *, long);
int main(void) { long v[4] = { 1, 20, 300, 4000 }; for (int i = 0; i < 8; i++) printf("| %d %d %d %d %ld %d\n", written(i), carried(i), paths(i), jumps(i), asked(i), seen); printf("%ld %ld\n", through(v, 9), v[0] + v[1] + v[2] + v[3]); return 0; }
