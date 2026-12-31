/* Our own writing. */
#include <stdio.h>
int there = 7; long row[4] = { 1, 2, 30, 4 }; void ring(int k) { printf("ring %d\n", k); }
int *which(int), count(void); void call(int), (*bell(int))(int); char *behind(void); long *third(int);
int main(void) { printf("%d %d %d\n", which(1) == &there, !which(0), count()); call(5); printf("%d %d %ld %d\n", bell(1) == ring, !bell(0), (long) behind(), third(3) == row + 3); return 0; }
