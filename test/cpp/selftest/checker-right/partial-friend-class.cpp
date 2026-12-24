// Private and protected members named by a partial specialization's arguments and by a function template's signature, asked of a class with a
// friend: a friend class grants its own members alone, not every template; a friend class template, a friend function template, a derived class's.
template <class T> T &&dv() noexcept; template <class T, class = void> struct tx { static constexpr int v = 0; };
template <class T> struct tx<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
template <class T, class = void> struct ts { static constexpr int v = 0; };
template <class T> struct ts<T, decltype(void(T::s()))> { static constexpr int v = 1; };
template <class T, class = void> struct td { static constexpr int v = 0; };
template <class T> struct td<T, decltype(void(dv<T &>().d))> { static constexpr int v = 1; };
template <class T, class = void> struct tf { static constexpr int v = 0; };
template <class T> struct tf<T, decltype(void(dv<T &>().f()))> { static constexpr int v = 1; };
template <class T, class = void> struct tv { static constexpr int v = 0; };
template <class T> struct tv<T, decltype(void(T::k))> { static constexpr int v = 1; };
template <class T> constexpr auto gx(T) -> decltype(typename T::X(), 1) { return 1; } constexpr int gx(...) { return 0; }
template <class T> constexpr auto gs(T) -> decltype(T::s(), 1) { return 1; } constexpr int gs(...) { return 0; }
template <class T> constexpr auto gd(T t) -> decltype(t.d, 1) { return 1; } constexpr int gd(...) { return 0; }
template <class T> constexpr auto gf(T t) -> decltype(t.f(), 1) { return 1; } constexpr int gf(...) { return 0; }
template <class T> constexpr auto gv(T) -> decltype(T::k, 1) { return 1; } constexpr int gv(...) { return 0; }
#define M int d = 0; int f() { return 1; } static int s() { return 1; } typedef int X; static constexpr int k = 1;
struct Fr; class A { friend struct Fr; M }; class A1 { friend Fr; M }; class A2 { template <class> friend struct tx2; M };
class A3 { friend class tx4; M }; class A4 { struct Me { friend class A4; }; M }; class A6 { friend void Fq(); M }; class A7 { M };
class A8 { protected: friend struct Fr; M }; struct A9 : A8 { friend struct Fr; }; struct Aa : A7 { friend struct Fr; };
struct Ab : private A8 {}; struct Ac { friend struct Fr; M };
class B { template <class, class> friend struct tx; template <class, class> friend struct ts; template <class, class> friend struct td; template <class, class> friend struct tf; template <class, class> friend struct tv; M };
class B3 { template <class T> friend constexpr auto gx(T) -> decltype(typename T::X(), 1); template <class T> friend constexpr auto gs(T) -> decltype(T::s(), 1); template <class T> friend constexpr auto gd(T t) -> decltype(t.d, 1); template <class T> friend constexpr auto gf(T t) -> decltype(t.f(), 1); template <class T> friend constexpr auto gv(T) -> decltype(T::k, 1); M };
class B4 { protected: template <class, class> friend struct tx; template <class, class> friend struct ts; M }; struct B5 : B4 { };
struct B6 : B4 { template <class, class> friend struct td; };

static_assert(tx<A>::v == 0); static_assert(gx(A()) == 0); static_assert(ts<A>::v == 0); static_assert(gs(A()) == 0); static_assert(td<A>::v == 0);
static_assert(gd(A()) == 0); static_assert(tf<A>::v == 0); static_assert(gf(A()) == 0); static_assert(tv<A>::v == 0); static_assert(tx<A1>::v == 0);
static_assert(gx(A1()) == 0); static_assert(ts<A1>::v == 0); static_assert(gs(A1()) == 0); static_assert(td<A1>::v == 0);
static_assert(gd(A1()) == 0);
static_assert(tf<A1>::v == 0); static_assert(gf(A1()) == 0); static_assert(tv<A1>::v == 0); static_assert(tx<A2>::v == 0);
static_assert(gx(A2()) == 0); static_assert(ts<A2>::v == 0); static_assert(gs(A2()) == 0); static_assert(td<A2>::v == 0);
static_assert(gd(A2()) == 0);
static_assert(tf<A2>::v == 0); static_assert(gf(A2()) == 0); static_assert(tv<A2>::v == 0); static_assert(tx<A3>::v == 0);
static_assert(gx(A3()) == 0); static_assert(ts<A3>::v == 0); static_assert(gs(A3()) == 0); static_assert(td<A3>::v == 0);
static_assert(gd(A3()) == 0);
static_assert(tf<A3>::v == 0); static_assert(gf(A3()) == 0); static_assert(tv<A3>::v == 0); static_assert(tx<A4>::v == 0);
static_assert(gx(A4()) == 0); static_assert(ts<A4>::v == 0); static_assert(gs(A4()) == 0); static_assert(td<A4>::v == 0);
static_assert(gd(A4()) == 0);
static_assert(tf<A4>::v == 0); static_assert(gf(A4()) == 0); static_assert(tv<A4>::v == 0); static_assert(tx<A6>::v == 0);
static_assert(gx(A6()) == 0); static_assert(ts<A6>::v == 0); static_assert(gs(A6()) == 0); static_assert(td<A6>::v == 0);
static_assert(gd(A6()) == 0);
static_assert(tf<A6>::v == 0); static_assert(gf(A6()) == 0); static_assert(tv<A6>::v == 0); static_assert(tx<A7>::v == 0);
static_assert(gx(A7()) == 0); static_assert(ts<A7>::v == 0); static_assert(gs(A7()) == 0); static_assert(td<A7>::v == 0);
static_assert(gd(A7()) == 0);
static_assert(tf<A7>::v == 0); static_assert(gf(A7()) == 0); static_assert(tv<A7>::v == 0); static_assert(tx<A8>::v == 0);
static_assert(gx(A8()) == 0); static_assert(ts<A8>::v == 0); static_assert(gs(A8()) == 0); static_assert(td<A8>::v == 0);
static_assert(gd(A8()) == 0);
static_assert(tf<A8>::v == 0); static_assert(gf(A8()) == 0); static_assert(tv<A8>::v == 0); static_assert(tx<A9>::v == 0);
static_assert(gx(A9()) == 0); static_assert(ts<A9>::v == 0); static_assert(gs(A9()) == 0); static_assert(td<A9>::v == 0);
static_assert(gd(A9()) == 0);
static_assert(tf<A9>::v == 0); static_assert(gf(A9()) == 0); static_assert(tv<A9>::v == 0); static_assert(tx<Aa>::v == 0);
static_assert(gx(Aa()) == 0); static_assert(ts<Aa>::v == 0); static_assert(gs(Aa()) == 0); static_assert(td<Aa>::v == 0);
static_assert(gd(Aa()) == 0);
static_assert(tf<Aa>::v == 0); static_assert(gf(Aa()) == 0); static_assert(tv<Aa>::v == 0); static_assert(tx<Ab>::v == 0);
static_assert(gx(Ab()) == 0); static_assert(ts<Ab>::v == 0); static_assert(gs(Ab()) == 0); static_assert(td<Ab>::v == 0);
static_assert(gd(Ab()) == 0);
static_assert(tf<Ab>::v == 0); static_assert(gf(Ab()) == 0); static_assert(tv<Ab>::v == 0); static_assert(tx<Ac>::v == 1);
static_assert(gx(Ac()) == 1); static_assert(ts<Ac>::v == 1); static_assert(gs(Ac()) == 1); static_assert(td<Ac>::v == 1);
static_assert(gd(Ac()) == 1);
static_assert(tf<Ac>::v == 1); static_assert(gf(Ac()) == 1); static_assert(tv<Ac>::v == 1); static_assert(tx<B>::v == 1); static_assert(gx(B()) == 0);
static_assert(ts<B>::v == 1); static_assert(gs(B()) == 0); static_assert(td<B>::v == 1); static_assert(gd(B()) == 0); static_assert(tf<B>::v == 1);
static_assert(gf(B()) == 0); static_assert(tv<B>::v == 1); static_assert(tx<B3>::v == 0); static_assert(gx(B3()) == 1); static_assert(ts<B3>::v == 0);
static_assert(gs(B3()) == 1); static_assert(td<B3>::v == 0); static_assert(gd(B3()) == 1); static_assert(tf<B3>::v == 0);
static_assert(gf(B3()) == 1);
static_assert(tv<B3>::v == 0); static_assert(tx<B4>::v == 1); static_assert(gx(B4()) == 0); static_assert(ts<B4>::v == 1);
static_assert(gs(B4()) == 0); static_assert(td<B4>::v == 0); static_assert(gd(B4()) == 0); static_assert(tf<B4>::v == 0);
static_assert(gf(B4()) == 0);
static_assert(tv<B4>::v == 0); static_assert(tx<B5>::v == 1); static_assert(gx(B5()) == 0); static_assert(ts<B5>::v == 1);
static_assert(gs(B5()) == 0); static_assert(td<B5>::v == 0); static_assert(gd(B5()) == 0); static_assert(tf<B5>::v == 0);
static_assert(gf(B5()) == 0);
static_assert(tv<B5>::v == 0); static_assert(tx<B6>::v == 1); static_assert(gx(B6()) == 0); static_assert(ts<B6>::v == 1);
static_assert(gs(B6()) == 0); static_assert(td<B6>::v == 1); static_assert(gd(B6()) == 0); static_assert(tf<B6>::v == 0);
static_assert(gf(B6()) == 0);
static_assert(tv<B6>::v == 0);
int main() {}
