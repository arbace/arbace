/* Our own writing: ferry.c's other side. */
#include <stdio.h>
int load(int);
int deck[5] = { 11, 22, 33, 44, 55 };
int main(void) { for (int n = 0; n < 4; n++) printf("%d\n", load(n)); return 0; }
