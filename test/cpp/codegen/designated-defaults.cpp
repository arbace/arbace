// cpp-diff-1223: a member a designated list passes over takes its own initializer; auto from a list
#include <initializer_list>
#include <cstdio>
namespace dg1 {
extern "C" int printf(const char *, ...);
struct K { int v; K() : v(-1) {} explicit K(int a) : v(a) {} }; struct A { int x; int y = 5; K o = K(1); int z = x * 2 + y; }; struct B { int a = 3; int b; A c{.x = 4, .z = 1}; };
int run() { A a{.x = 2, .z = 1}; A b{.x = 1}; A c{.y = 7}; B d{.b = 2}; printf("%d %d %d %d | %d %d %d %d | %d %d %d %d | %d %d %d %d %d\n", a.x, a.y, a.o.v, a.z, b.x, b.y, b.o.v, b.z, c.x, c.y, c.o.v, c.z, d.a, d.b, d.c.y, d.c.o.v, d.c.z); return 0; }
}
namespace in7 {
extern "C" int printf(const char *, ...);
static int t(int a) { return a; }
int run() { auto v = {t(1), 2, 5}; printf("%d %d\n", (int)v.size(), v.begin()[1]); return 0; }
}
int main() {
  try { printf("dg1\n"); dg1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("in7\n"); in7::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
