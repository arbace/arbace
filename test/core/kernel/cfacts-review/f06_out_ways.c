// an out store and the ways past it: a goto, a goto back, an update, a null, a member, a call that comes back, one that may not
#include <stdlib.h>
static int past(int *p, int c) { if (c) goto end; *p = 3; end: return c; }
static int upd(int *p) { return *p += 1; }
static int maybe(int *p) { if (p) return 1; return 0; }
static void nix(int *p, int c) { if (!c) return; *p = 1; }
static void nul(int *p) { *p = 1; }
static int back(int x) { return x + 1; }
static int again(int x) { return x ? again(x - 1) : 0; }
static void fine(int *p) { *p = 1; *p = back(*p) + again(3); }
static int gone(int x) { if (x > 9) exit(1); return x; }
static void ends(int *p) { *p = 1; *p = gone(*p); }
static void before(int *p, int c) { gone(c); *p = 1; }
int main(void) { int a = 7, b = 1, c = 0, d, e, f, g; past(&a, 1); upd(&b); nix(0, 0); nix(&c, 1); if (a == 0) nul(0); nul(&g); fine(&d); ends(&e); before(&f, 1);
  return !(a == 7 && b == 2 && c == 1 && d == 2 && e == 1 && f == 1 && g == 1 && maybe(0) == 0); }
