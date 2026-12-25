// cpp-dep-bases-1225: classes local to a templated function and to a generic closure; [temp.dep.general]/3, unqualified lookup skips a dependent base
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
template <class T> struct O { struct K : B<int> {}; void m() { struct L1 : B<T> { ALL }; struct L2 : B<int> { ALL }; struct L3 : K { ALL }; P(L1); P(L2); P(L3); } template <class U> void n() { struct L1 : B<U> { ALL }; struct L2 : B<int> { ALL }; P(L1); P(L2); struct L4 : L2 { ALL }; P(L4); } };
template <class T> void fn() { struct K : B<int> {}; struct L1 : K { ALL }; P(L1); using Z = B<T>; struct L2 : Z { ALL }; P(L2); using Y = B<int>; struct L3 : Y { ALL }; P(L3); }
int main() { O<int> o; o.m(); o.n<char>(); fn<int>(); [](auto x) { struct L : B<decltype(x)> { ALL }; P(L); struct M : B<int> { ALL }; P(M); }(1); }
