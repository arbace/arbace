// cpp-loud-1224: default arguments spread over the declarations of one scope are one set ([dcl.fct.default]/4), a block's declaration's its own; a namespace's
// declaration makes a hidden friend visible ([namespace.memdef]/3)
extern "C" int printf(const char *, ...);
struct S { friend int g(int x, int y) { return x * 10 + y; } friend int k(int x, int y = 3) { return x * 10 + y + S().v; } int v = 1; operator int() const { return v; } }; int g(int, int);
int m; int p(int *, int = 1); int b() { static int z = 4; enum { E = 6 }; int p(int *, int = E); return p(&z) * 10 + ::p(&z); } int p(int *a, int c) { return *a * 10 + c; }
int two2(int, int = 4); template <class T> int u2(T t) { int two2(int, int = 6); return two2(t) * 100 + ::two2(t); } int two2(int a, int b) { return a * 10 + b; }
int q() { int fwd(int, int = 2); return fwd(1); } int fwd(int, int = 9); int fwd(int a, int b) { return a * 10 + b; }
int w() { int two(int, int, int = 3); int two(int, int = 2, int); return two(1); } int two(int a, int b, int c) { return a * 100 + b * 10 + c; }
struct D { virtual int f(int, int); }; int D::f(int a, int b = 5) { return a * 10 + b; } struct F : D { int f(int a, int b = 7) override { return a * 1000 + b; } };
int b2() { int two(int, int = 7, int = 8); int r = two(1); { int two(int, int, int = 9); r = r * 1000 + two(1, 1); } return r + two(2) + ::two(1, 1, 1); }
int c2() { return u2(1); }
int main() { F f; D &d = f; printf("%d %d %d %d %d %d %d %d %d %d %d\n", b2(), c2(), g(1, 2), k(S(), 2), b(), q(), fwd(1), w(), d.f(1), f.f(1), D().f(1)); }
