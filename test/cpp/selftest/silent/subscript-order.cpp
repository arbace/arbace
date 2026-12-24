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
int main() {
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
  return 0;
}
