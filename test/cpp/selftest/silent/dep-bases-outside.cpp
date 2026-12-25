// cpp-dep-bases-1225: bases named outside of every template, and O<int>::K, do not depend; [temp.dep.general]/3, unqualified lookup skips a dependent base
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; } int h(int) { return 1; } enum { en = 1 }; template <class T> int tf() { return 1; } constexpr int cv = 1; int *pv = &v;
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } int h(int) { return 2; } enum { en = 2 }; template <class U> int tf() { return 2; } static constexpr int cv = 2; };
#define ALL int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return this->v; } int e() { return h(1) * 10 + en; } int f() { return cv; }
#define P(X) { X x; printf("%d %d %d %d %d %d\n", x.a(), x.b(), x.c(), x.d(), x.e(), x.f()); }
namespace n { struct K : B<int> {}; template <class T> struct X : B<T> {}; } struct K : B<int> {}; struct Bs { struct KK : B<int> {}; }; template <class T> struct O : Bs { struct C : n::K { ALL }; struct D : ::K { ALL }; struct E : KK { ALL }; struct G : Bs::KK { ALL }; struct I : n::X<int> { ALL }; struct J : n::X<T> { ALL }; template <class U, int N> struct M : B<U[N]> { ALL }; template <class U> struct Q { struct R : B<U> { ALL }; struct S : B<T> { ALL }; struct V : B<int> { ALL }; }; };
int main() { using O = O<int>; P(O::C); P(O::D); P(O::E); P(O::G); P(O::I); P(O::J); { using M = O::M<int, 2>; P(M); } P(O::Q<int>::R); P(O::Q<int>::S); P(O::Q<int>::V); }
