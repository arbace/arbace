/* object-stack-down-options.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int shelf(int), shelves(int, int);
__asm__(".globl __x86_return_thunk\n__x86_return_thunk: ret");
__attribute__((noinline)) int soiled(const void *p, unsigned long n) { const char *c = p; int k = 0; for (unsigned long i = 0; i < n; i++) k += c[i] != 0; return k; }
__attribute__((noinline)) void soil(void) { volatile char mud[8192]; for (int i = 0; i < 8192; i++) mud[i] = 0x55; }
int main(void) { int a, b, c; soil(); a = shelf(3); soil(); b = shelf(300); soil(); c = shelves(9, 20); printf("%d %d %d\n", a, b, c); return 0; }
