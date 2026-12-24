// decltype(&K::f) is the pointer to member function; &K::m initializes a static object before the program runs; many null pointers to members.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace ta3 {
template <int... N> struct il { static constexpr int s = (0 + ... + N); }; constexpr int k[] = {1, 2}; struct K { int m; int f() { return 1; } int g() const { return 2; } int h(int) & { return 3; } static int s() { return 4; } };
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true; void run() { P(same<decltype(&K::f), int (K::*)()>); P(same<decltype(&K::g), int (K::*)() const>);  P(same<decltype(&K::m), int K::*>); P(same<decltype(&K::s), int (*)()>); using F = decltype(&K::f); P(same<F, int (K::*)()>); printf("\n"); }
}
namespace rcq0 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class T> constexpr int q = 0; template<class R, class C, class... X> constexpr int q<R (C::*)(X...)> = 1; struct K { int f1() { return 1; } int f2() const { return 2; } int f3() & { return 3; } int f4() && { return 4; } int f5() const & { return 5; } int f6() const && { return 6; } int f7() volatile { return 7; } int f8() noexcept { return 8; } }; void run() { P4(q<decltype(&K::f1)> * 1000 + q<decltype(&K::f2)> * 100 + q<decltype(&K::f3)> * 10 + q<decltype(&K::f4)>, q<decltype(&K::f5)> * 100 + q<decltype(&K::f6)> * 10 + q<decltype(&K::f7)>, q<decltype(&K::f8)>, 0); }
}
namespace rct0 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class T> struct q { static constexpr int v = 0; }; template<class R, class C> struct q<R (C::*)()> { static constexpr int v = 1; }; template<class R, class C, class... X> int d(R (C::*)(X...)) { return 1; } int d(...) { return 0; } struct K { int f1() { return 1; } int f2() const { return 2; } int f3() & { return 3; } int f4() && { return 4; } int f5() const & { return 5; } int f6() const && { return 6; } int f7() volatile { return 7; } int f8() noexcept { return 8; } }; void run() { P4(q<decltype(&K::f1)>::v * 1000 + q<decltype(&K::f2)>::v * 100 + q<decltype(&K::f3)>::v * 10 + q<decltype(&K::f4)>::v, q<decltype(&K::f5)>::v * 100 + q<decltype(&K::f6)>::v * 10 + q<decltype(&K::f7)>::v, d(&K::f1) * 1000 + d(&K::f2) * 100 + d(&K::f3) * 10 + d(&K::f4), d(&K::f5) * 100 + d(&K::f6) * 10 + d(&K::f7)); }
}
namespace rdy1 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
template<class T> constexpr int q = 0; template<class R, class C, class... X> constexpr int q<R (C::*)(X...)> = 1; template<class R, class C, class... X> constexpr int q<R (C::*)(X...) const> = 2; struct K { int f() { return 1; } int g(int) const { return 2; } int d; }; void run() { P4(q<decltype(&K::f)>, q<int (K::*)()>, q<decltype(&K::g)>, q<int (K::*)(int) const>); }
}
namespace td1 {
template <int... N> struct il { static constexpr int s = (0 + ... + N); }; constexpr int k[] = {1, 2}; struct K { int m; int f() { return 1; } int g() const { return 2; } int h(int) & { return 3; } static int s() { return 4; } };
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true; using I = int; struct M { auto f() const -> I { return 1; } auto g(I) { return 2; } int o(); int o(int); template <class T> int t(T); template <class F> int k(F) { return same<F, int (M::*)() const>; } }; template <class T, class = void> constexpr int has = 0; template <class T> constexpr int has<T, decltype((void)sizeof(decltype(&T::o)))> = 1; template <class T, class = void> constexpr int haf = 0; template <class T> constexpr int haf<T, decltype((void)sizeof(decltype(&T::f)))> = 1; void run() { P(same<decltype(&M::f), int (M::*)() const>); P(same<decltype(&M::g), int (M::*)(int)>); P(has<M>); P(haf<M>); P(M().k(&M::f)); decltype(&M::f) p = &M::f; P((M().*p)()); auto q = &M::g; P(same<decltype(q), int (M::*)(int)>); P(same<decltype(&M::f), decltype(p)>); printf("\n"); }
}
namespace sa1 {
struct K { int m, n; }; extern int K::*p; struct Z { int r; Z() { r = p == nullptr; } } z; int K::*p = &K::n; struct S { int a; int K::*d; } s{1, &K::n}, t{2, &K::m}, u[70]; int K::*ar[] = {&K::m, 0, &K::n};
struct L { char c; int K::*d[40]; char e; };
void run() { P(z.r); K k{3, 4}; P(k.*p); P(k.*s.d); P(k.*t.d); P(u[69].d == 0); P(ar[1] == 0); P(k.*ar[2]); L l = {}; P(l.d[39] == 0); P(l.e); L *q = new L[2](); P(q[1].d[7] == 0); printf("\n"); }
}
namespace rca1 {
template<int... N> struct il { static constexpr int s = (0 + ... + N); };
struct K { int a, b; }; typedef int K::*DP; struct S { int n; DP d; }; void run() { S a[65] = {}; int r = 0; for (S &s : a) r += s.n; P4(r, 0, 0, 0); }
}
int main() { ta3::run(); rcq0::run(); rct0::run(); rdy1::run(); td1::run(); sa1::run(); rca1::run(); }
