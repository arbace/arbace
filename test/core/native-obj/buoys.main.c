/* Our own writing (c-random-1231): buoys.c's other side */
#include <stdio.h>
long blink (int), ask (int, int);
int main (void) { for (int i = 0; i < 5; i++) { for (int j = 0; j < 6; j++) printf ("%ld ", ask (i, j)); printf ("%ld\n", blink (i)); } return 0; }
