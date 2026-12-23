/* C names that are Go's words or the package's, and the names their escapes are, side by side as functions, objects, members,
   tags, parameters, locals and labels: func func_, chan chan_, var var_, len len__ (doc/core/SPEC.md §15.24's rule, cgo's go-name).
   Two functions of the unit were both func_, and Go refused the package. c2r's text of it runs too. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int func(int a) { return a + 1; }
static int func_(int a) { return a + 2; }
static int chan = 1, chan_ = 2, len__ = 9;
static int var(void) { return 5; } static int var_ = 6;
struct S { int type, type_; }; union U { int map; char map_; };
struct range { int a; }; struct range_ { char b; };
static int g(int func, int func_) { func_ += func; return func * 10 + func_; }
static int lab(int n) { int r = 0; go: r++; if (n-- > 0) goto go; go_: r += 10; if (r < 30) goto go_; return r; }
static int h(int len, int len_) { len += chan; len_ += len__; { int len__ = len; len__++; len_ += len__; } return len * 100 + len_; }
int main(void)
{
  struct S s = {1, 2}; s.type += s.type_; union U u; u.map = 0x42; struct range r = {3}; struct range_ q = {4};
  chan += chan_; chan_++; int t0 = 1, t1 = 2, sp = 3, sp_ = 4, base = 5, base_ = 6; t0 += t1++ + sp; base_ += base; sp_ += sp;
  printf("%d %d %d %d %d %d\n", func(1), func_(1), chan, chan_, var(), var_);
  printf("%d %d %d %d %d %zu\n", s.type, s.type_, u.map_, r.a, q.b, sizeof q);
  printf("%d %d %d\n", g(1, 2), lab(2), h(1, 2));
  printf("%d %d %d %d %d %d\n", t0, t1, sp, sp_, base, base_);
  return 0;
}
