// cpp-late-init-1224 (acd00's reading): a class local to a function or a closure: its default member initializers and default arguments see what is
// complete where it is declared, a template's instance all; and T() of one in a constant evaluation runs its implicit constructor.
extern "C" int printf(const char *, ...); template <class T, int = sizeof(T)> constexpr int f(T *) { return 1; } constexpr int f(void *) { return 2; }
struct B; struct D;
int c1() { return [] { struct L { int k = f((B *)0); int g(int x = f((B *)0)) { return x; } int h() { return f((B *)0); } }; return L().k * 100 + L().g() * 10 + L().h(); }(); }
template <class T> int t1() { struct L { int k = f((T *)0); int g(int x = f((T *)0)) { return x; } int h() { return f((T *)0); } }; return L().k * 100 + L().g() * 10 + L().h(); }
template <class T> int t2() { return [] { struct L { int k = f((T *)0); int g(int x = f((T *)0)) { return x; } int h() { return f((T *)0); } }; return L().k * 100 + L().g() * 10 + L().h(); }(); }
struct O { int m() { struct L { int k = f((B *)0) * 10 + f((In *)0); struct M { int j = f((B *)0) * 10 + f((In *)0); }; }; return L().k * 100 + L::M().j; } struct In { int i; }; };
template <class T> struct TO { int m() { struct L { int k = f((T *)0) * 10 + f((In *)0); }; return L().k; } struct In { int i; }; };
int v = [] { struct L { int k = f((B *)0); }; return L().k; }();
int c2() { struct A; struct L { int k = f((A *)0); }; struct A { int i; }; return L().k; }
struct B { int i; }; struct D { int i; };
int za = [] { struct T1 { int t = 5; }; return T1().t; }(); int zb = [] { struct T2 { int t; int u = 6; }; return T2().t * 10 + T2().u; }(); int zc = [] { struct T3 { int t = 7; int g() { return t; } }; return T3().g(); }(); int zd = [] { struct T4 { int t = 8; }; T4 x = T4(); return x.t; }(); int ze = [] { struct T5 { int t = 9; }; return T5{}.t; }();
constexpr int zf = [] { struct T6 { int t = 5; }; return T6().t; }(); int zg = [](int k) { struct T7 { int t = 5; int *p = nullptr; }; T7 *q = new T7(); int r = q->t + k; delete q; return r; }(1); struct O2 { int m = [] { struct T8 { int t = 3; }; return T8().t; }(); };
int zh() { static int v = [] { struct T9 { int t = 5; }; return T9().t; }(); return v; } int zi = [] { struct T10 { int t; T10() : t(11) {} }; return T10().t; }(); int zj = [] { struct B { int t = 12; }; struct T11 : B { int u = 13; }; return T11().t + T11().u; }(); int zk = [] { struct T12 { int t[2] = {1, 2}; const char *s = "x"; }; return T12().t[1] + (T12().s[0] == 'x'); }();
int main() { printf("%d %d %d\n", c1(), t1<B>(), t2<D>()); printf("%d %d %d\n", O().m(), TO<D>().m(), v);  printf("%d %d %d %d %d %d %d %d\n", za, zb, zc, zd, ze, zf, zg, O2().m); printf("%d %d %d %d %d\n", 4, zh(), zi, zj, zk); }
