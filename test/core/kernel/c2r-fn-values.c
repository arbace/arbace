/* A function's name as a value of a function pointer's type, at each place where C converts it and Rust asks
   for a coercion: a conditional's arms, initializers (scalar, array, struct, union, static, compound literal), a comma, an
   assignment and its value, comparisons, casts to a pointer, an integer and another function's type, a statement expression,
   a return, arguments (fixed, variadic, through a pointer), && || ! and if on one, a switch and a loop. Alone, `Some(inc)` is of
   the function's own type, which rustc refuses beside another (E0308), and which through `...` has no size: garbage at va_arg,
   nothing refused. doc/core/SPEC.md §15.28 (c2r-left-2-1223); control fn-bare. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
typedef int F(int);
typedef int (*P)(int);
static int inc(int x) { return x + 1; }
static int dbl(int x) { return 2 * x; }
static int neg(int x) { return -x; }
static void hit(int *p) { *p += 1; }
static void miss(int *p) { *p += 100; }
struct ops { const char *name; P f; P g[2]; void (*v)(int *); };
union u { P f; void *p; };
static P tab[] = {inc, &dbl, 0, neg};
static struct ops so = {"static", dbl, {inc, neg}, hit};
static P pick(int c) { return c ? inc : dbl; }
static P pick3(int c) { return c == 0 ? inc : c == 1 ? &dbl : c == 2 ? neg : 0; }
static P last(void) { return neg; }
static P comma(int *n) { return (*n)++, dbl; }
static int apply(P f, int x) { return f ? f(x) : -999; }
static int applyf(F f, int x) { return f(x); }
static int via(int n, ...) {
  va_list ap; int s = 0; va_start(ap, n);
  while (n--) s = s * 10 + ((P)va_arg(ap, void *))(3);
  va_end(ap); return s;
}
static P swp(P *f, P g) { P o = *f; *f = g; return o; }
static P loop(int n) { P f = inc; for (int i = 0; i < n; i++) f = f == inc ? dbl : f == dbl ? neg : inc; return f; }
static P sw(int k) { switch (k) { case 0: return inc; case 1: return &dbl; default: break; } return neg; }
int main(int argc, char **argv) {
  int c = argc > 0, z = argc > 9, n = 0;
  P f = c ? inc : dbl, g = z ? inc : dbl, h;
  printf("cond %d %d %d\n", f(5), g(5), (c ? inc : dbl)(7));
  printf("cond2 %d %d\n", (z ? &inc : &dbl)(7), (*(c ? neg : dbl))(7));
  h = z ? inc : dbl; printf("assign %d\n", h(9));
  h = c ? f : dbl; printf("mixed %d", h(9)); h = z ? inc : g; printf(" %d\n", h(9));
  h = c ? inc : 0; printf("null %d", h ? h(1) : -1); h = z ? inc : 0; printf(" %d", h ? h(1) : -1); h = c ? (P)0 : neg; printf(" %d\n", h == 0);
  printf("pick %d %d %d %d %d %d\n", pick(1)(4), pick(0)(4), pick3(0)(4), pick3(1)(4), pick3(2)(4), pick3(3) == 0);
  printf("ret %d %d %d\n", last()(4), comma(&n)(4), n);
  printf("args %d %d %d\n", apply(inc, 3), apply(c ? inc : dbl, 3), apply(z ? inc : dbl, 3));
  printf("argf %d %d %d\n", applyf(inc, 3), applyf(c ? inc : dbl, 3), applyf(*dbl, 3));
  printf("vararg %d %d\n", via(3, inc, &dbl, c ? inc : dbl), via(2, (P)dbl, (n++, inc)));
  P a[3] = {inc, c ? dbl : neg, [2] = neg};
  P aa[2][2] = {{inc, dbl}, {neg}};
  printf("array %d %d %d %d %d\n", a[0](6), a[1](6), a[2](6), aa[1][0](6), aa[1][1] == 0);
  struct ops o = {"auto", c ? inc : dbl, {dbl, z ? inc : neg}, z ? hit : miss}, *po = &o;
  o.v(&n); po->v = c ? hit : miss; po->v(&n); (*po->v)(&n);
  printf("struct %d %d %d %d %d\n", o.f(8), o.g[0](8), o.g[1](8), n, so.g[1](8) + so.f(1));
  struct ops cl = (struct ops){.f = c ? neg : inc, .g[1] = inc}; union u u = {c ? dbl : inc};
  printf("literal %d %d %d %d\n", cl.f(8), cl.g[0] == 0, ((P[]){inc, neg})[c](8), u.f(8));
  for (int i = 0; i < 4; i++) printf("tab%d %d\n", i, tab[i] ? tab[i](10) : -1);
  h = (n++, inc); printf("comma %d %d\n", h(1), (n++, c ? dbl : inc)(5));
  h = ({ int t = n; t > 1000 ? inc : dbl; }); printf("stmt %d %d %d\n", h(11), ({ neg; })(2), ({ P t = inc; t; })(2));
  printf("chain %d %d\n", (h = f = c ? neg : dbl)(3), f(3) + h(3));
  printf("cmp %d %d %d %d %d\n", inc == dbl, inc != dbl, inc == (c ? inc : dbl), (z ? inc : dbl) == f, &inc == inc);
  printf("truth %d %d %d %d\n", !inc, (c ? inc : dbl) && 1, !(z ? 0 : inc), (z ? inc : 0) || 0);
  if (c ? inc : dbl) puts("if"); if (inc) puts("if fn"); while (!(c ? inc : dbl)) puts("while");
  void *p = c ? inc : dbl, *q = (void *)(z ? inc : dbl); uintptr_t i = (uintptr_t)(c ? inc : dbl), j = (uintptr_t)dbl;
  printf("casts %d %d %d %d %d\n", p == (void *)inc, q == (void *)dbl, i == (uintptr_t)inc, j == (uintptr_t)q, ((P)i)(1) + ((P)p)(1));
  long (*lf)(long) = (long (*)(long))(c ? inc : dbl); printf("cast fn %d %d\n", (P)lf == inc, ((P)lf)(41));
  h = inc; P old = swp(&h, c ? dbl : neg); printf("swap %d %d\n", old(20), h(20));
  printf("loop %d %d %d %d\n", loop(0)(5), loop(1)(5), loop(2)(5), loop(3)(5));
  printf("switch %d %d %d\n", sw(0)(5), sw(1)(5), sw(2)(5));
  h = inc ?: dbl; P k = h ?: dbl; P m = (z ? inc : 0) ?: neg; printf("elvis %d %d %d\n", h(5), k(5), m(5));
  P volatile vf = c ? inc : dbl; const P cf = z ? inc : dbl; static P sf = neg; vf = z ? inc : dbl; printf("quals %d %d %d\n", vf(5), cf(5), sf(5));
  typeof(c ? inc : dbl) tf = inc; F *ff = z ? *inc : **dbl; printf("typeof %d %d\n", tf(5), ff(5));
  int (*ps)(const char *) = c ? puts : puts; ps("puts");
  return 0;
}
