#include <setjmp.h>
static jmp_buf jb; static int g;
static void again(int v) { if (v < 3) longjmp(jb, v + 1); }
static int f(int *p) { int v = setjmp(jb); *p = v; again(v); return *p; }
static void o(int *p) { *p = 7; if (setjmp(jb)) return; longjmp(jb, 1); }
static int i(const int *p, int n) { int s = 0; volatile int k; for (int j = 0; j < n; j++) { if (setjmp(jb)) { s += p[k]; return s; } } k = -1; longjmp(jb, 1); }
static int w(int *p) { *p = 1; if (!setjmp(jb)) { g = 5; longjmp(jb, 1); } return *p; }
int main(void) { int a[3] = {1,2,3}, x, y; int r = f(&x) == 3 && x == 3; o(&y); return !(r && y == 7 && i(a + 1, 1) == 1 && w(&g) == 5); }
