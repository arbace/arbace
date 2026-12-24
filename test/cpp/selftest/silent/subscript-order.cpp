// cpp-eval-order-1224. g++ 15.2 and clang++ 23 at -std=c++23 -O0 and -O2 print the .out, except `*(i+p)`, unsequenced: g++ AB, clang++ BA; ours g++'s,
// as before the cure (a control). At -std=c++14 the order is unspecified (g++ the pointer first): one order for every year.
// [expr.sub]/1 (C++17): in E1[E2], E1 is sequenced before E2, whichever is the pointer, and an operand's conversion to the
// integer or the pointer is part of its own evaluation. `*(E1 + E2)` is unsequenced: a control the subscript's cure leaves as it was.
#include <stdio.h>
static char lg[64]; static int ln;
static void L(char c) { lg[ln++] = c; }
static void show(const char *t) { lg[ln] = 0; printf("%s %s\n", t, lg); ln = 0; }
int a[4] = {1, 2, 3, 4};
int *pa() { L('A'); return a; } int ix() { L('B'); return 1; }
struct I { operator int() const { L('i'); return 2; } }; I gi() { L('B'); return I(); }
struct P { operator int *() const { L('p'); return a; } }; P gp() { L('A'); return P(); }
// the constant evaluator alike: (i++)[a + i] is (a + 1)[0], 2, as [expr.sub]/1 says and clang++ 23 gives (g++ 15.2: 1 1, a + i
// before i++, in the constant and at run time; ours the standard's); a[i++] steps i once, 22 by both; a run-time copy of each beside it
constexpr int cf() { int i = 0; const int a[3] = {1, 2, 3}; return (i++)[a + i]; }
int rf(int i) { const int a[3] = {1, 2, 3}; return (i++)[a + i]; }
constexpr int cg() { int i = 1; const int a[3] = {1, 2, 3}; int r = a[i++]; return r * 10 + i; }
int rg(int i) { const int a[3] = {1, 2, 3}; int r = a[i++]; return r * 10 + i; }
constexpr int K1 = cf(), K2 = cg();
int main(int argc, char **) {
  int r = pa()[ix()]; show("p[i]");
  r += ix()[pa()]; show("i[p]");
  r += gi()[pa()]; show("I[p]");
  r += pa()[gi()]; show("p[I]");
  r += ix()[gp()]; show("i[P]");
  r += gp()[ix()]; show("P[i]");
  r += gi()[gp()]; show("I[P]");
  ix()[pa()] += 10; show("i[p]+=");
  r += *(pa() + ix()); show("*(p+i)");
  r += *(ix() + pa()); show("*(i+p)");
  printf("%d %d\n", r, a[1]);
  printf("ce (i++)[a+i] %d %d\n", K1, rf(argc - 1));
  printf("ce a[i++] %d %d\n", K2, rg(argc));
  return 0;
}
