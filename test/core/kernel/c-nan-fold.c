/* A constant operation that makes a NaN, folded as x86-64 computes it and not as the machine that raises the program does
   (op-corners-1223, doc/core/SPEC.md §12.4): at run time the default NaN is negative, in a static initializer gcc's folding
   gives a positive one, and a NaN operand keeps its sign. rustc folds 0.0 / 0.0 to a positive NaN by itself, so the raiser
   may not leave it. Every line is gcc 15.2's, at -O0 and -O2.
   c2r-run: equal */
#include <stdio.h>
#include <string.h>
#define INF __builtin_inf()
static double a = 0.0 / 0.0, b = -(0.0 / 0.0), c = INF - INF, d = 0.0 * INF, e = 0.0 / 0.0 + 1.0, f = (0.0 / 0.0) * -1.0, g[2] = {1.0, -(INF - INF)};
static float h = 0.0f / 0.0f, i = (float)(0.0 / 0.0), j = -(0.0f / 0.0f);
static double k = -__builtin_nan(""), l = 1.0 + -__builtin_nan("");
static void p(const char *n, double d) { unsigned long u; memcpy(&u, &d, 8); printf("%s %016lx\n", n, u); }
static void pf(const char *n, float d) { unsigned u; memcpy(&u, &d, 4); printf("%s %08x\n", n, u); }
int main(void) {
  static double m = 0.0 / 0.0, n = -(0.0 / 0.0);
  p("a", a); p("b", b); p("c", c); p("d", d); p("e", e); p("f", f); p("g", g[1]); pf("h", h); pf("i", i); pf("j", j); p("k", k); p("l", l); p("m", m); p("n", n);
  p("div", 0.0 / 0.0); p("sub", INF - INF); p("mul", 0.0 * INF); p("neg", -(0.0 / 0.0)); pf("divf", 0.0f / 0.0f); p("cast", (double)(0.0f / 0.0f));
  p("two", -__builtin_nan("") + 0.0 / 0.0); p("ld", (double)(0.0L / 0.0L));
  double q = 1.0 + -__builtin_nan(""), r = -(0.0 / 0.0) - (0.0 / 0.0); p("q", q); p("r", r); p("s", 2.0 * (INF - INF));
  return 0;
}
