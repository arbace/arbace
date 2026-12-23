#include <setjmp.h>
static jmp_buf jb; static int g;
static void f(int *p, int c) { *p = 1; if (c) longjmp(jb, 1); }
int main(void) { if (!setjmp(jb)) f(&g, 1); return g != 1; }
