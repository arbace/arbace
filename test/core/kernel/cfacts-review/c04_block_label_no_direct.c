#include <stdlib.h>
int m(int *p) { return *p; }
int main(void) { int *h = malloc(4); *h = 1; { extern int mm(int *) __asm__("m"); mm(h); } int x = 1; return m(&x) - 1; }
