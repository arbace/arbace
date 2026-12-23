// Statement scopes ([stmt.pre], [stmt.switch]/7): what an init-statement, a condition, a loop, a handler or a capture declares, beside an outer
// name. `switch (int s = 2; s)` read and wrote the outer s (fault-classes-1223).
extern "C" int printf(const char *, ...);
int s = 1, k = 100;
int sw() { switch (int s = 2; s) { case 1: return 1; case 2: return 2 * 10 + s; } return -1; }
int sw2(int s) { { switch (int s = 3; s + 1) { case 4: return s; default: return -s; } } }
int sw3() { int s = 1; switch (int s = 5; s + 0) { case 5: { int s = 6; k = s; } return s; case 1: return -1; } return s; }
int sw4() { switch (int s = 7; ++s) { case 8: s++; return s; } return 0; }
int if1() { if (int s = 0) return 1; else if (int k = s + 5) return k * 10 + s; else return -1; }
int if2() { if (int s = 4; s > 3) { int t = s; { int s = 9; t += s; } return t; } else return s; }
int if3() { if (int s = 0; int k = s) return 1; else { return s * 10 + k; } }
int wh() { int n = 0, i = 3; while (i) { int k = i--; n = n * 10 + k; if (k == 2) continue; int i = 50; n += i - 50; } return n * 10 + (k == 100); }
int fr() { int n = 0, i = 9; for (int i = 0; i < 3; i++) { int k = 3 - i; n = n * 10 + k; } return n * 10 + i; }
int fr2() { int n = 0; int a[3] = {1, 2, 3}; int x = 5; for (int x : a) { n += x; { int x = 100; n += x; } } for (int &x : a) x *= 2; return n * 10 + x + a[2] * 1000000; }
int tr() { int e = 1; try { throw 5; } catch (int e) { { int e = 7; k = e; } return e; } return e; }
int lb() { int i = 0; { again: int s = i + 1; if (++i < 3) goto again; k = s; } return k * 10 + s; }
int lm() { int s = 3; auto f = [&](int k) { int r = s; int s = 8; return r * 100 + s * 10 + k; }; return f(1) + s * 1000; }
int lm2() { int s = 3; auto f = [s = s + 1] { auto g = [s = s * 2] { return s; }; return g() * 10 + s; }; return f() * 10 + s; }
struct Q { int s = 40; int t() { switch (int s = 1; s) { case 1: return this->s + s; case 40: return -1; } return 0; } int u() { if (int k = s; k) return k; return 0; } };
int en() { enum { s = 77 }; { int k = s; int s = k + 1; return s; } }
int main() {
  int r[] = {sw(), sw2(1), sw3(), sw4(), if1(), if2(), if3(), wh(), fr(), fr2(), tr(), lb(), lm(), lm2(), Q().t(), Q().u(), en(), k, s};
  for (int x : r) printf("%d ", x);
  printf("\n");
}
