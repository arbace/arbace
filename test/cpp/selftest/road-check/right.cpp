// The right neighbours of the wrong programs beside this file: each line is one step from a diagnosis of the road's list.
extern "C" int printf(const char *, ...);
class P { int x = 1; ~P() {} friend int peek(P &p); friend struct Own; }; int peek(P &p) { return p.x; }
struct Own { static int run() { P *p = new P; int r = peek(*p); delete p; return r; } };
struct Q { protected: int x = 2; }; struct R : Q { int get() { return x; } int of(R &r) { return r.x; } };
struct E { int v; explicit E(int x) : v(x) {} E(const E &) = default; };
struct F0 { virtual F0 *me() { return this; } virtual int f() const { return 1; } virtual ~F0() {} };
struct F1 final : F0 { F1 *me() override { return this; } int f() const override { return 2; } };
struct C { const int x = 3; const int &r; const int y; C(const int &q) : r(q), y(q) {} };
int g(int x, int y = 5); int g(int x, int y); int g(int x, int y) { return x * 10 + y; }
int h(int x) { return x; } int h(const int x); long h(long x) { return x + 1; }
template <class T> struct S { static_assert(sizeof(T) == 8, "eight"); T v; }; template <class T> int never() { static_assert(sizeof(T) == 0); return 0; }
int main() {
  int seven = 7; R r; E e(6), e2 = e; F1 f; F0 *b = &f; C c(seven); S<long> s{8};
  printf("%d %d %d %d %d %d\n", Own::run(), r.get(), r.of(r), e2.v, b->f(), b->me() == b);
  printf("%d %d %d %d %d %d\n", c.x, c.r, c.y, g(4), h(1), (int)h(1L)); printf("%d\n", (int)s.v);
}
