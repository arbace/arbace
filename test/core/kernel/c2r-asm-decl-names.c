/* K3-S6's harder shims, item 354 (doc/core/SPEC.md §15.18 item 15; item 350's finding): the C shim prints every
   file-scope declaration of the unit but a function's definition and an object's (a typedef, a tag, a prototype) whatever
   it holds, and an object it owns or declares as its declarations write it, so their types name objects no held
   function's text names: T's typeof names gt, struct S's member's array size gk, the enumerator NM's value gm, proto's
   prototype's parameter gp, the owned gw's own type gu, D's typeof the declared gd, R's typeof a call of calc (the Rust's,
   its prototype the shim's). At 84d998efa the shim declared none of them (ci's checker refuses that shim: run=refused;
   gcc's "'gt' undeclared here (not in a function)", main's answer to item 350's f2). Now the names those types write,
   as the checker resolved them, are the shim's as item 350's are: an internal object owned with its alias, at its own
   declaration's place (before any use, as the C's), a declared one declared extern; a function needs a declaration
   the shim prints (its prototype, or its definition the shim holds). ci prints `17 6 6 9`.
   c2r-run: equal
   c2r-shim: static int gt = 5;
   c2r-shim: static long gk[3];
   c2r-shim: static int gm = 2;
   c2r-shim: static short gu = 7;
   c2r-shim: extern long gd;
   c2r-shim: typedef __typeof__(gt) T;
   c2r-shim: static __typeof__(gu) gw = 3;
   c2r-shim: return held(v);
   c2r-shim: __attribute__((alias("gt")));
   c2r-shim: __attribute__((alias("gu")));
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int gt = 5;
static long gk[3];
static int gm = 2;
static int gp[4] = {6};
static short gu = 7;
extern long gd;
static int calc(int v);
typedef __typeof__(gt) T;
struct S { int n[sizeof gk / sizeof gk[0]]; };
enum { NM = sizeof gm };
static int proto(int a[sizeof gp]);
typedef __typeof__(gd) D;
typedef __typeof__(calc(1)) R;
static __typeof__(gu) gw = 3;

static int held(int v) {
  T a = v;
  struct S s = {{0}};
  D d = 4;
  R r = 1;
  asm goto("jmp %l[y]" : : "r"(a) : : y);
  return 0;
y:
  return a + gw + (int)(sizeof s.n / sizeof s.n[0]) + NM + r + (int)d;
}

static int calc(int v) { return v + 1; }
static int proto(int a[sizeof gp]) { return a[0]; }

int main(void) {
  printf("%d %d %d %ld\n", held(2), proto(gp), calc(gt), gk[0] + gm + gu);
  return 0;
}
