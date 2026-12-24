// cpp-implicit-copies-1224: a constant evaluation's implicit copy, move and assignment call the bases' and the members' own constructors
// and assignments: the object's value had been taken as it was. (A plain class's assignment had been refused in a constant.)
#include <stdio.h>
template <class T> constexpr T &&mv(T &x) { return static_cast<T &&>(x); }
template <int N> struct I { enum { v = N }; };
struct A {
  int x = 0;
  constexpr A() {}
  constexpr A(int i) : x(i) {}
  constexpr A(const A &o) : x(o.x + 1) {}
  constexpr A(A &&o) : x(o.x + 10) {}
  constexpr A &operator=(const A &o) { x = o.x + 1; return *this; }
  constexpr A &operator=(A &&o) { x = o.x + 10; return *this; }
};
struct B { A a; int k = 2; A b[2]; A c[2][2]; int z[2] = {1, 2}; };
struct C : A { B b; constexpr C() {} };
struct P { int a, b; };
constexpr int copy() { B a; a.a.x = 5; a.k = 9; a.b[1].x = 3; a.c[1][0].x = 2; B b = a; return b.a.x * 1000 + b.k * 100 + b.b[1].x * 10 + b.c[1][0].x; }
constexpr int move() { B a; a.a.x = 5; a.c[1][0].x = 2; B b = mv(a); return b.a.x * 100 + b.c[1][0].x + b.z[1]; }
constexpr int assign() { B a, b; a.a.x = 5; a.k = 9; a.b[1].x = 3; a.z[1] = 7; b = a; return b.a.x * 1000 + b.k * 100 + b.b[1].x * 10 + b.z[1]; }
constexpr int massign() { B a, b; a.a.x = 5; b = mv(a); return b.a.x; }
constexpr int base() { C a, b; a.x = 1; a.b.a.x = 2; b = a; C c = mv(b); return c.x * 100 + c.b.a.x; }
constexpr int byval(B b) { return b.a.x; }
constexpr int plain() { P a{1, 2}, b{3, 4}; b = a; return b.b; }
constexpr B gb{A(7)};
constexpr B gc = gb;
int main() {
  printf("%d %d %d %d %d %d\n", I<copy()>::v, I<move()>::v, I<assign()>::v, I<massign()>::v, I<base()>::v, I<plain()>::v);
  int n[gc.a.x];
  constexpr int k = byval(gb);
  printf("%d %d %d\n", gc.a.x, (int)(sizeof n / sizeof n[0]), k);
  static_assert(gc.a.x == gb.a.x + 1);
  printf("%d %d %d %d %d\n", copy(), move(), assign(), massign(), base());
}
