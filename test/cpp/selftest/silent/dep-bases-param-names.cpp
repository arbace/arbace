// cpp-dep-bases-1225: a member class defined outside with other parameter names than the template's
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
template <class T, int N> struct O { struct C; struct K : B<int> {}; int q = N; }; template <class X, int Y> struct O<X, Y>::C : K { ALL X x = Y; struct I { X i; int m() { return Y + sizeof(X); } } z{7}; X n(X p) { return p + Y; } static X s; O *o; }; template <class R, int S> R O<R, S>::C::s = S + 100; int main() { using Q = O<int, 1>; P(Q::C); Q::C c; printf("%d %d %d %d %d\n", c.x, c.z.i, c.z.m(), c.n(3), c.s); }
