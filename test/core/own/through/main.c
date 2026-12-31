#include <stdio.h>
extern int twice(int n);
int main(void) { printf("%d\n", twice(4)); printf("%d\n", twice(-1)); return 0; }
