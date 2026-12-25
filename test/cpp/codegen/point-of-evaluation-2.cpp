// cpp-late-init-1224: more places, and where a class must stay visible: its own declarators, members, friends and nested classes.
extern "C" int printf(const char *, ...);
template <class T, int = sizeof(T)> constexpr int f(T *) { return 1; } constexpr int f(void *) { return 2; } template <class T> T *dv();
template <class T> concept Comp = requires { sizeof(T); }; template <class T, class = void> struct W { static constexpr int v = 0; }; template <class T> struct W<T, decltype(void(sizeof(T)))> { static constexpr int v = 1; };
struct K; template <class> struct TT; using TI = TT<int>; struct L1; struct L2; struct L3; struct L4;
// visible at once: the class's own declarators, nested classes, friends, members defined outside, local classes, unions, members before use
struct D { int i; } d1 = {3}, d2 = d1, *dp = &d2; int dd = f(&d1) * 10 + dp->i;
struct O { struct In; int g(In *); struct In { int k = 4; struct Dp { int z = 5; }; }; int h(In *p) { return f(p) * 100 + p->k * 10 + In::Dp().z; } friend int fr(O *o) { return f(o) * 10 + In().k; } static int st; struct Lt; int lt(int q = f((Lt *)0)) { return q; } struct Lt { int e; }; };
int O::g(In *p) { return f(p) + p->k; } int O::st = f((In *)0) + In().k; union Un { int i; char c; int s() { return f(this) * 10 + (int)sizeof(Un); } };
int local() { struct Lo { int a; int m() { return f(this) * 10 + (int)sizeof(Lo); } struct Q { Lo *l; int n() { return f(l); } }; }; Lo l; Lo::Q q{&l}; return l.m() * 10 + q.n() + f(&l); }
// not yet: a class template defined later, an alias, a lambda and a constexpr variable at namespace scope, noexcept, a static_assert, a concept
constexpr int kc = f((K *)0); static_assert(f((K *)0) == 2); static_assert(!Comp<L1>); int w1 = W<L2>::v; auto lam = [](int q) { return q * 10 + f((K *)0); }; int tt = f((TI *)0); int viap() { return f((K *)0) + (Comp<L3> ? 10 : 20); }
template <class T> struct Tm { int a() { return 1; } int b(T *t) { return f(t); } static int c; }; template <class T> int Tm<T>::c = f((T *)0); auto gen = [](auto *p) { return f(p); };
int early() { return gen((K *)0) * 100 + Tm<K>().b(0) * 10 + 1; } int arr[2];
struct K { int z; }; template <class T> struct TT { T t; }; struct L1 { int i; }; struct L2 { int i; }; struct L3 { int i; }; int tt2 = f((TI *)0), k2 = f((K *)0);
int main() { O o; O::In in; Un u; printf("%d | %d %d %d %d %d | %d %d | ", dd, o.g(&in), o.h(&in), fr(&o), O::st, o.lt(), u.s(), local());
  printf("%d %d %d %d %d | %d %d | %d %d\n", kc, w1, lam(2), tt, viap(), Tm<int>().a(), (int)sizeof(arr), tt2, k2); printf("%d\n", early()); }
