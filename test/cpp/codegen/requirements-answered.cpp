// cpp-requires-1224: requirements that had answered wrongly in silence, each beside its neighbours that must keep their answer (the census of
// 12-24: private members and friends, too many initializers, casts of a prvalue, ?: and conversions to pointers, new's bound and auto,
// a string literal for char *, decltype((f)), who asks in a local class), and alignof in a signature.
extern "C" int printf(const char *, ...);
class A1 { int m; friend void z(); }; template <class T> int z(T t) { return requires { t.m; }; }
class A2 { int m; template <class T> friend int z2(T); }; template <class T> int z2(T t) { return requires { t.m; }; }
class A3 { int m; friend int z3(A3); }; template <class T> int z3(T t) { return requires { t.m; }; } int z3(A3 a) { return a.m = 1; }
template <class T> concept N3 = requires { new T[2]{1, 2, 3}; }; template <class T> concept N2 = requires { new T[2]{1, 2}; }; template <class T> concept N0 = requires { new T[]{1, 2, 3}; };
struct B0 {}; struct B1 : B0 {}; struct B2 : B0 {}; struct DD : B1, B2 {}; struct D1 : B1 {};
template <class D, class B> concept RC = requires { (D &)1; }; template <class D> concept RL = requires(long l) { (D &)l; };
struct CP { operator int *(); }; struct CI { operator int(); }; struct CB { operator int *(); operator long *(); }; template <class T> concept TZ = requires(T t, bool b) { b ? t : 0; }; template <class T> concept TN = requires(T t, bool b) { b ? nullptr : t; }; template <class T> concept TP = requires(T t, bool b, int *p) { b ? t : p; };
struct OI { operator int(); }; struct OD { operator double(); }; struct O2 { operator int(); operator long(); }; struct OE { explicit operator int(); }; template <class T> concept NA = requires(T c) { new int[c]; };
struct EX { explicit operator int *(); }; struct EV { explicit operator int(); }; template <class T> concept SC = requires(T x) { static_cast<const int *>(x); }; template <class T> concept SI = requires(T x) { static_cast<long>(x); }; template <class T> concept SV = requires(T x) { static_cast<void *>(x); };
template <class T> concept NT = requires(T x) { new auto(x); };
void f0(); int f1(int) noexcept; template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int> int g0() { return same<decltype((f0)), void (&)()> + 2 * same<decltype(f0), void()> + 4 * same<decltype((f1)), int (&)(int) noexcept> + 8 * same<decltype((*f0)), void (&)()>; }
void h(char *); void hc(const char *); template <class T> concept HS = requires { h("x"); }; template <class T> concept HD = requires(void (*k)(T *)) { k("x"); }; template <class T> concept HA = requires(T *p) { p = "x"; };
class P { int m; friend struct Fr; }; struct Fr { template <class T> static int k() { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); } };
template <class T> int d() { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); }
template <class T> int d2() { struct L { int k() { struct N { int j() { return requires(T t) { t.m; }; } }; return N().j(); } }; return L().k(); }
class Own { int m; public: template <class T> int k() { struct L { static int k() { return requires(T t) { t.m; }; } }; return L::k(); } };
inline void run() { printf("%d%d%d ", z(A1()), z2(A2()), z3<A3>(A3())); printf("%d%d%d ", N3<int>, N2<int>, N0<int>); printf("%d%d%d%d ", RC<DD, B0>, RC<D1, B0>, RL<DD>, RL<int>);
  printf("%d%d%d%d %d%d %d%d ", TZ<CP>, TZ<CI>, TZ<CB>, TZ<int *>, TN<CP>, TN<CI>, TP<CP>, TP<CB>); printf("%d%d%d%d%d ", NA<OI>, NA<OD>, 0, NA<OE>, NA<CP>); printf("%d%d%d %d%d%d ", SC<EX>, SC<EV>, SC<CP>, SI<EV>, SI<EX>, SV<EX>);
  printf("%d%d %d %d%d%d ", NT<int>, 0, g0<0>(), HS<int>, HD<char>, HA<char>); printf("%d%d%d%d\n", d<P>(), d2<P>(), Fr::k<P>(), Own().k<Own>()); }
namespace sizes {
struct B; template <int> struct I {}; template <class T> char d(T *, I<alignof(T)> * = 0) { return 1; } template <class T> long d(const volatile T *);
template <class T, class = void> struct W { static constexpr int v = 0; }; template <class T> struct W<T, decltype(void(sizeof(T)))> { static constexpr int v = 1; };
template <class T, class = void> struct X { static constexpr int v = 0; }; template <class T> struct X<T, decltype(void(alignof(T)))> { static constexpr int v = 1; };
template <class T> concept K = requires { sizeof(T); }; template <class T> concept J = requires(T *p) { sizeof(*p); }; template <class T> concept L = requires { alignof(T); };
template <class T> int al2(I<sizeof(T) + alignof(T)> *) { return alignof(T); }
inline void run() { B *p = 0; int *i = 0; double *q = 0; printf("%d%d%d ", (int)sizeof(d(p)), (int)sizeof(d(i)), (int)sizeof(d(q))); printf("%d%d%d%d ", W<void()>::v, W<int>::v, W<void>::v, W<int[]>::v);
  printf("%d%d%d ", X<void()>::v, X<int>::v, X<void>::v); printf("%d%d%d %d%d%d %d%d%d ", K<void>, K<void()>, K<int[3]>, J<void()>, J<int>, J<char[2]>, L<void>, L<void()>, L<int[]>); d(i); printf("%d %d\n", al2<int>(0), 1); }
}
namespace explicit_args {
struct S {}; template <class T> int f(T) { return 1; } int f(S) { return 2; } template <class T> int g(T) { return 1; } int g(int) { return 2; }
struct M { template <class T> int k(T) { return 1; } int k(int) { return 2; } };
struct A { friend int h(A); }; template <class T> int h(T) { return 1; } int h(A) { return 2; }
inline void run() { M m; printf("%d%d %d%d %d%d %d%d %d\n", f<S>(S()), f(S()), g<int>(1), g(1), m.k<int>(1), m.k(1), h<A>(A()), h(A()), f<>(S())); }
}
int main() { run(); sizes::run(); explicit_args::run(); }
