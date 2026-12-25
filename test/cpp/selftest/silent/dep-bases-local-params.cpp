// cpp-dep-bases-1225: decltype of a templated function's parameters, block aliases; [temp.dep.general]/3, unqualified lookup skips a dependent base
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
template <class T> void fn(T *t, int i, const T &r) { struct L1 : B<decltype(t)> { ALL }; P(L1); struct L2 : B<decltype(i)> { ALL }; P(L2); struct L3 : B<decltype(r)> { ALL }; P(L3); { using Q = T; struct L4 : B<Q> { ALL }; P(L4); using R = int; struct L5 : B<R> { ALL }; P(L5); } }
int main() { int i = 1; fn(&i, 1, i); [](auto x, int y) { struct L6 : B<decltype(y)> { ALL }; P(L6); using D = decltype(x); struct L7 : B<D> { ALL }; P(L7); }(1, 2); []<class T>(T x) { struct L8 : B<T> { ALL }; P(L8); struct L9 : B<int> { ALL }; P(L9); }(1); }
