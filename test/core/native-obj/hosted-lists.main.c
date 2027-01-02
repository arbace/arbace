/* Our own writing: the program of hosted-lists.c. */
#include <stdio.h>
int asked(void);
long weighed(const int *, int);
int main(void) { int w[6] = {3, -1, 4, 1, -5, 9}; printf("%ld %ld\n", weighed(w, 6), weighed(w, 0)); printf("%d\n", asked()); return 0; }
