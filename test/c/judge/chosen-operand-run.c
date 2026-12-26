/* c-cures-1226: an operand that __builtin_choose_expr (c...) or _Generic (g...) chose is read when the operand alone is (p...): a variable after
   the call that changes it, where gcc's fold swaps the two; and either form is a place. gcc's lines, -O0 and -O2, owed: .tmp/for-main/c-cures.
   Checks itself: the g and c lines against the p one, whose rows are operand-order.c's and order-rest.c's. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
static int f(int *p) { return *p += 10; }
static unsigned uf(unsigned *p) { return *p += 10; }
static double df(double *p) { return *p += 10; }
static int g0(int i) { return _Generic(0, int: i) + f(&i); }
static int g1(int i) { return f(&i) - _Generic(0, int: i); }
static int g2(int i) { return f(&i) + _Generic(0, int: i); }
static unsigned g3(unsigned i) { return _Generic(0, int: i) + 1 + uf(&i); }
static int g4(int i) { return i - _Generic(0, int: (f(&i), 0)); }
static double g5(double i) { return _Generic(0, int: i) * df(&i); }
static int g6(int i) { int a[2] = { 0, 0 }; a[f(&i) - 11] = _Generic(0, int: i); return a[0]; }
static int c0(int i) { return __builtin_choose_expr(1, i, 0) + f(&i); }
static int c1(int i) { return f(&i) - __builtin_choose_expr(1, i, 0); }
static int c2(int i) { return f(&i) + __builtin_choose_expr(1, i, 0); }
static unsigned c3(unsigned i) { return __builtin_choose_expr(1, i, 0) + 1 + uf(&i); }
static int c4(int i) { return i - __builtin_choose_expr(0, 0, (f(&i), 0)); }
static int c6(int i) { int a[2] = { 0, 0 }; a[f(&i) - 11] = __builtin_choose_expr(1, i, 0); return a[0]; }
static int c7(int i) { int j = 1; __builtin_choose_expr(1, i, j) += 7; int *p = &__builtin_choose_expr(0, i, j); *p = 5; return i * 10 + j; }
static int p0(int i) { return i + f(&i); }
static int p1(int i) { return f(&i) - i; }
static int p2(int i) { return f(&i) + i; }
static unsigned p3(unsigned i) { return i + 1 + uf(&i); }
static int p4(int i) { return i - (f(&i), 0); }
static double p5(double i) { return i * df(&i); }
static int p6(int i) { int a[2] = { 0, 0 }; a[f(&i) - 11] = i; return a[0]; }
static int g7(int i) { int j = 1; _Generic(0, int: i, default: j) += 7; int *p = &_Generic(0L, int: i, default: j); *p = 5; return i * 10 + j; }
static int p7(int i) { int j = 1; i += 7; int *p = &j; *p = 5; return i * 10 + j; }
static double c5(double i) { return __builtin_choose_expr(1, i, 0) * df(&i); }
int main(void) {
  double g[8] = { g0(1), g1(1), g2(1), g3(1), g4(1), g5(1), g6(1), g7(1) }, c[8] = { c0(1), c1(1), c2(1), c3(1), c4(1), c5(1), c6(1), c7(1) };
  double p[8] = { p0(1), p1(1), p2(1), p3(1), p4(1), p5(1), p6(1), p7(1) };
  int bad = 0;
  for (int k = 0; k < 8; k++) { printf("%d %.1f %.1f %.1f\n", k, g[k], c[k], p[k]); if (g[k] != p[k] || c[k] != p[k]) bad = 1; }
  return bad;
}
