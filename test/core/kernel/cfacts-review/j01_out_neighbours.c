#include <stdlib.h>
#include <unistd.h>
static int g, zero;
static void fin(void) { _exit(g - 1); }
static int rec(int n) { return n ? rec(n - 1) : 0; }
static _Noreturn void spin(void) { exit(2); }
static void f1(int *p) { *p = 1; rec(3); }
static void f2(int *p) { *p = 1; if (zero == 0) { while (1) { spin(); } } }
static void f3(int *p) { int a = (*p = 1, 2); if (a == 2) spin(); }
static void f4(int *p) { *p = 1; __builtin_trap; __builtin_unreachable; if (zero) __builtin_trap(); }
static void f5(int *p) { *p = 1; __builtin_puts("x"); }
static void f6(int *p, int n) { *p = 1; int v[n]; v[0] = 1; }
static void f7(int *p, void (*c)(void)) { *p = 1; c(); }
struct st { int a; int b; };
static void f8(struct st *p) { *p = (struct st){1, 2}; p->b += 1; }
static struct st f9(struct st *p) { struct st o = {3, 4}; return *p = o; }
int main(int c, char **v) { atexit(fin); int x, y; f1(&x); f4(&y); f5(&x); f6(&x, 2); struct st s, t; f8(&s); t = f9(&t); if (x != 1 || s.b != 3 || t.a != 3) _exit(5); if (c == 2) f2(&g); if (c == 3) f7(&g, spin); f3(&g); }
