/* Our own writing: the caller of either.c. */
#include <stdio.h>
int tall;
int halls(int, int), halls_wide(int, int); int steps(int), doors(int), again(int), one_way(int), rounds(int), told(int);
void paint(int *n) { *n += 5; }
int main(void) { for (tall = 0; tall < 2; tall++) for (int k = 0; k < 9; k++) printf("%d %d %d %d %d %d %d %d\n", halls(tall, k), halls_wide(k % 3, k), steps(k), doors(k), again(k), one_way(k), rounds(k), told(k)); return 0; }
