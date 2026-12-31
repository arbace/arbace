/* object-shown-passed.c's harness: who goes aboard. Arbace's own, EPL-1.0. */
#include <stdio.h>
int morning(int);
int board(int n) { return n > 20 ? 20 : n; }
int main(void) { for (int n = 5; n < 40; n += 10) printf("%d ", morning(n)); printf("\n"); return 0; }
