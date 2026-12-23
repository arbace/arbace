#include <setjmp.h>
static jmp_buf jb;
static void f(int *p) { *p = 1; longjmp(jb, 1); }
static void h(int *p) { if (!setjmp(jb)) f(p); }
int main(void) { int x = 0; h(&x); return x != 1; }
