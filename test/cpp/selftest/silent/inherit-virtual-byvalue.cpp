// cpp-inherit-virtual-1224: main's by-value probe (byvalue.cpp), the lines g++ 15.2 and clang++ 23 print alike: a class parameter by value
// handed on by the inheriting constructor as the same object; E's and F's lines (g++ does not evaluate V(K(n), n)'s arguments, clang++
// evaluates and drops them) and the two-K line (an unspecified order) left out
extern "C" int printf(const char *, ...);
int live = 0;
struct K { int v; K(int x) : v(x) { ++live; printf("K(%d) ", v); } K(const K &o) : v(o.v + 100) { ++live; printf("Kc(%d) ", v); } K(K &&o) : v(o.v + 200) { ++live; printf("Km(%d) ", v); } ~K() { --live; printf("~K(%d) ", v); } };
struct B { int s; B() : s(-1) { printf("B() "); } B(K k, int n) : s(k.v + n) { printf("B(%d,%d) ", k.v, n); } B(K a, K b) : s(a.v * b.v) { printf("B(%d;%d) ", a.v, b.v); } };
struct V : virtual B { using B::B; V(char) { printf("V(c) "); } };
struct D : V { using V::V; };
struct E : V { E(int n) : V(K(n), n) { printf("E "); } };
struct F : V { F(int n) : B(K(n + 1), 2), V(K(n), n) { printf("F "); } };
struct N : B { using B::B; };
int main() {
  { V a(K(1), 2); printf("| %d %d\n", a.s, live); }
  { D d(K(3), 4); printf("| %d %d\n", d.s, live); }
  { N n(K(7), 8); printf("| %d %d\n", n.s, live); }
  { K k(9); V a(k, 1); printf("| %d %d\n", a.s, live); }
  printf("\n%d\n", live);
}
