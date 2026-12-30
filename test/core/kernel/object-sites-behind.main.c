#include <stdio.h>
int outer(int); int inner(void);
int ask(int n) { return 2 * n; }
int main(void) { printf("%d\n", outer(1)); printf("%d\n", inner()); printf("%d\n", outer(7)); return 0; }
