// The same question asked in a class's member templates and across namespaces: a friend class grants its member templates.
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
namespace n { template <class, class> struct tx; struct ts; class C { template <class, class> friend struct tx; friend struct ts; M }; class C1 { template <class, class> friend struct ::tx; template <class, class> friend struct ::td; M }; namespace m { class C2 { template <class, class> friend struct tv; M }; } }
struct Ou { template <class T, class = void> struct in { static constexpr int v = 0; }; template <class T> struct in<T, decltype(void(typename T::X()))> { static constexpr int v = 1; }; template <class T> static constexpr auto g(T) -> decltype(T::s(), 1) { return 1; } static constexpr int g(...) { return 0; } template <class T> static constexpr auto h(T t) -> decltype(t.d, 1) { return 1; } static constexpr int h(...) { return 0; } class Mi { M }; };
class D { friend struct Ou; M }; class D1 { template <class, class> friend struct Ou::in; M }; class D2 { M }; class D3 { friend struct Ot; M };
static_assert(tx<n::C>::v == 0); static_assert(gx(n::C()) == 0); static_assert(ts<n::C>::v == 0); static_assert(gs(n::C()) == 0);
static_assert(td<n::C>::v == 0); static_assert(gd(n::C()) == 0); static_assert(tf<n::C>::v == 0); static_assert(gf(n::C()) == 0);
static_assert(tv<n::C>::v == 0); static_assert(tx<n::C1>::v == 1); static_assert(gx(n::C1()) == 0); static_assert(ts<n::C1>::v == 0);
static_assert(gs(n::C1()) == 0); static_assert(td<n::C1>::v == 1); static_assert(gd(n::C1()) == 0); static_assert(tf<n::C1>::v == 0);
static_assert(gf(n::C1()) == 0); static_assert(tv<n::C1>::v == 0); static_assert(tx<n::m::C2>::v == 0); static_assert(gx(n::m::C2()) == 0);
static_assert(ts<n::m::C2>::v == 0); static_assert(gs(n::m::C2()) == 0); static_assert(td<n::m::C2>::v == 0); static_assert(gd(n::m::C2()) == 0);
static_assert(tf<n::m::C2>::v == 0); static_assert(gf(n::m::C2()) == 0); static_assert(tv<n::m::C2>::v == 0); static_assert(Ou::in<D>::v == 1);
static_assert(Ou::g(D()) == 1); static_assert(Ou::h(D()) == 1); static_assert(Ou::in<D1>::v == 1); static_assert(Ou::g(D1()) == 0);
static_assert(Ou::h(D1()) == 0); static_assert(Ou::in<D2>::v == 0); static_assert(Ou::g(D2()) == 0); static_assert(Ou::h(D2()) == 0);
static_assert(Ou::in<D3>::v == 0); static_assert(Ou::g(D3()) == 0); static_assert(Ou::h(D3()) == 0); static_assert(Ou::in<Ou::Mi>::v == 0);
static_assert(Ou::g(Ou::Mi()) == 0); static_assert(Ou::h(Ou::Mi()) == 0);
int main() {}
