// cpp-dep-bases-1225: a base that is a finished specialization, X<int>: its own dependent bases are searched; [temp.dep.general]/3, unqualified lookup skips a dependent base
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
template <class T> struct X : B<T> {}; template <class T> struct Y : X<T> {}; struct Z : Y<int> { ALL }; struct Z2 : Z { ALL }; template <class T> struct W : Z { ALL }; template <class T> struct V : Y<int> { ALL }; template <class T> struct U : Y<T> { ALL }; struct T1 : U<int> { ALL }; void lo() { struct Q : X<int> { ALL }; P(Q); }
int main() { P(Z); P(Z2); P(W<int>); P(V<int>); P(U<int>); P(T1); lo(); }
