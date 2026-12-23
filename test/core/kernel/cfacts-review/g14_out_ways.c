#include <stdlib.h>
#include <unistd.h>
#include <setjmp.h>
static int g, one = 1; static jmp_buf jb;
static void fin(void) { _exit(g - 1); }
static void leave(void) { exit(3); }
static void (*const lv)(void) = leave;
static inline void deep(int n) { if (n) deep(n - 1); else leave(); }
static void f1(int *p) { *p = 1; deep(3); }
static void f2(int *p) { *p = 1; int v[(one ? leave(), 1 : 1)]; }
static void f3(int *p) { *p = 1; if (one) lv(); }
static void f4(int *p) { *p = 1; (void)sizeof(int[(exit(3), 1)]); }
int main(int c, char **v) { atexit(fin); if (c == 2) f1(&g); if (c == 3) f2(&g); if (c == 4) f3(&g); f4(&g); }
