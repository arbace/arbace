/* Our own writing: desk.c's other side. */
#include <stdio.h>
int trip(int, int), family(int);
int price(int n) { return 40 + 9 * n; }
int main(void) { for (int z = 1; z < 5; z++) printf("%d %d %d\n", trip(z, 9), trip(z, 40), family(z)); return 0; }
