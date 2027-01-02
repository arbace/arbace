/* Our own writing: placards.c's other side. */
#include <stdio.h>
int named(int); unsigned wide(int);
void lent(const void *p, int n) { const unsigned char *b = p; for (int i = 0; i < n; i++) printf("%d ", b[i]); printf("\n"); }
int main(void) { for (int n = 0; n < 3; n++) printf("%d %u\n", named(n), wide(n)); return 0; }
