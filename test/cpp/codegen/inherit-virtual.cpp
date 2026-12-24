// cpp-inherit-virtual-1224: constructors inherited through a virtual base (main's probe; g++ 15.2 and clang++ 23 print the same eight lines)
extern "C" int printf(const char *, ...);
struct A { A() { printf("A() "); } A(int x) { printf("A(%d) ", x); } };
struct B2 { int v; B2() : v(-1) { printf("B2() "); } B2(int x) : v(x) { printf("B2(%d) ", x); } B2(int x, A a) : v(x) { printf("B2(%d,A) ", x); } B2(const char *f, ...) : v(7) { printf("B2(...) "); } };
struct M { M() { printf("M() "); } };
struct V2 : virtual B2 { using B2::B2; M m; int w = 5; };            // the inherited constructor of the most derived V2 constructs B2 with the arguments
struct D : V2 { using V2::V2; };                                      // B2's constructors, through V2: D the most derived
struct E : V2 { E(int x) : V2(x) { printf("E "); } };                 // V2's inherited constructor as a base's: its arguments for B2 dropped, B2()
struct F : V2 { F(int x) : B2(x + 1), V2(x) { printf("F "); } };      // B2 by F
struct N : B2 { using B2::B2; int w = 6; };                           // no virtual base
int main() {
  V2 a(1); printf("| %d %d\n", a.v, a.w);
  D d(2); printf("| %d %d\n", d.v, d.w);
  E e(3); printf("| %d %d\n", e.v, e.w);
  F f(4); printf("| %d %d\n", f.v, f.w);
  N n(5); printf("| %d %d\n", n.v, n.w);
  V2 g(6, A(1)); printf("| %d\n", g.v);
  D h(7, A(2)); printf("| %d\n", h.v);
  V2 *p = new V2(8); printf("| %d\n", p->v); delete p;
}
