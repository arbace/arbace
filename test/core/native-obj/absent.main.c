/* Our own writing. */
#include <stdio.h>
int run(int, int *);
int main(void) { int a = 7; printf("%d ", run(1, &a)); printf("%d\n", run(41, &a)); return 0; }
