/* cgo's own names beside C's (doc/core/SPEC.md §15.24's rule, cgo's own-name): a block's statics, f's a_b and f_a's b, both the
   package's f_a_b once, a static `x$`, printed raw, two `n` of one function, a nested function's; C's names in cgo's prefix; a
   struct's helpers (S_load) beside C's S_load; C's labels spelled as the ones cgo makes when it opens a block (done, top, brk, skip,
   case0). Go refused each. Controls static-join, static-raw and own-labels. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int f(void) { static int a_b = 0; a_b++; return a_b; }
static int f_a(void) { static int b = 9; b++; return b; }
static int g(void) { static int x$ = 0, __b_ = 5; x$++; __b_ += x$; return x$ * 100 + __b_; }
static int two(void) { int r; { static int n = 1; n++; r = n; } { static int n = 5; n += 2; r = r * 10 + n; } return r; }
static int cgo_static_f__a_b(void) { return 77; }
static int cgo_static_g__x$ = 8, cgo_x = 3, cgo_c_cgo_x = 4;
struct S { int a; char b; }; union anon1 { int i; float f; };
static int S_load(struct S *p) { return p->a * 2 + p->b; }
static int S_store = 6;
static int outer(int k) { int in(int d) { static int k_s = 1; k_s += d + k; return k_s; } return in(1) + in(2); }
static int loops(int n)
{
  int r = 0;
  if (n > 5) goto inside;
  while (n < 9) { r += n; inside: n++; if (r > 20) goto brk; if (n == 7) continue; r++; }
  goto top;
brk: r += 1000;
top: r += 100; if (n < 11) { n++; goto top; }
  switch (n) { case 0: if (r) { case 11: r += 7; goto done; } case 12: r++; }
done: r += 3; if (r < 0) goto skip; if (r < 0) goto case0; if (r < 0) goto cont;
skip: r++;
case0: r += 2;
cont: return r;
}
int main(void)
{
  struct S s = {1, 2}, t; t = s; t.a++; union anon1 u; u.i = 3; f(); g(); two();
  int p = f(), q = f_a(), v = g(), w = two();
  printf("%d %d %d %d %d %d %d %d\n", p, q, v, w, cgo_static_f__a_b(), cgo_x, cgo_c_cgo_x, cgo_static_g__x$);
  printf("%d %d %d %d\n", S_load(&t), S_store, u.i, outer(3));
  printf("%d %d %d\n", loops(0), loops(6), loops(8));
  return 0;
}
