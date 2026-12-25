// cpp-dep-bases-1225: a class local to a function template's explicit specialization, to a plain function, to its closure; [temp.dep.general]/3, unqualified lookup skips a dependent base
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
template <class T> void fn(T t) { struct K : B<int> {}; struct L1 : K { ALL }; P(L1); } template <> void fn<int>(int) { struct K : B<int> {}; struct L1 : K { ALL }; P(L1); using Z = K; struct L2 : Z { ALL }; P(L2); } void pl() { struct K : B<int> {}; struct L1 : K { ALL }; P(L1); using Z = K; struct L2 : Z { ALL }; P(L2); auto g = [] { struct M : K { ALL }; P(M); }; g(); }
int main() { fn(1); fn(2.0); pl(); }
