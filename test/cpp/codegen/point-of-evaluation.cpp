// cpp-late-init-1224: an initializer, a function's body, a closure's, a static local's and a default argument see a class defined after
// them as only declared; a template's body and a complete-class context (member initializers, members' bodies) see what is defined where
// they are instantiated or where the class ends. All of them had seen every class of the file.
extern "C" int printf(const char *, ...);
template <class T, int = sizeof(T)> int f(T *) { return 1; } inline int f(void *) { return 2; }
struct A1 { int x; }; template <class T> T *dv(); inline int up(A1 *) { return 1; } inline int up(...) { return 2; }
template <class T, class = decltype(dv<T>()->m)> int mem(T *) { return 1; } inline int mem(void *) { return 2; }
template <class T, bool = __is_base_of(A1, T)> int bas(T *) { return 1; }
struct B; template <class T> struct X { static const int v = 7; T *p; }; template <class T> int late(T *t) { return f(t) * 10 + mem(t); }
int a = f((B *)0); int b = up((B *)0); int c = mem((B *)0); static int d = f((B *)0); int e = late((B *)0);
int body() { static int s = f((B *)0); int l = f((B *)0); auto z = [] { return f((B *)0); }; return s * 1000 + l * 100 + z() * 10 + up((B *)0); }
struct S { static inline int m = f((B *)0); int n = f((B *)0); int dflt(int q = f((B *)0)) { return q * 10 + f((B *)0); } int own() { return f((S *)0) * 10 + f((B *)0); } static inline int o = f((S *)0); int k = f((S *)0); int after(int q = f((S *)0)); };
int dfn(int q = f((B *)0)) { return q; } int out();
namespace n { int a = f((B *)0); struct C; int c = f((C *)0); struct C { int i; }; int c2 = f((C *)0); }
struct B : A1 { int m; };
int S::after(int q) { return q; } int a2 = f((B *)0), b2 = up((B *)0), c2 = mem((B *)0); int out() { return f((B *)0); } template <class T> struct Y { static int v; }; template <class T> int Y<T>::v = f((T *)0);
int main() { S s; printf("%d%d%d%d %d | %d | %d %d %d %d %d %d %d | %d | %d %d %d | %d%d%d %d %d\n", a, b, c, d, e, body(), S::m, s.n, s.dflt(), s.own(), S::o, s.k, s.after(), dfn(), n::a, n::c, n::c2, a2, b2, c2, out(), Y<B>::v); }
