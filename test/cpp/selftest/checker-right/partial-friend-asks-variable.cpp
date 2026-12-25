// A friend trait's arguments ask a variable template, a static member and a constexpr variable's initializer: each asks for itself and is no friend
template <class...> using vt = void; template <class T> T &&dv(); template <bool, class T = void> struct ei {}; template <class T> struct ei<true, T> { using type = T; };
template <class T> constexpr bool hv = requires(T t) { t.p; };
template <class T> struct hs { static constexpr bool v = requires(T t) { t.p; }; };
template <class T, class = void> struct tv { static constexpr int v = 0; };
template <class T> struct tv<T, vt<typename ei<hv<T>>::type>> { static constexpr int v = 1; };
template <class T, class = void> struct ts { static constexpr int v = 0; };
template <class T> struct ts<T, vt<typename ei<hs<T>::v>::type>> { static constexpr int v = 1; };
template <class T, class = void> struct td { static constexpr int v = 0; };
template <class T> struct td<T, vt<decltype(dv<T>().p)>> { static constexpr int v = 1; };
class A { int p; template <class, class> friend struct tv; template <class, class> friend struct ts; template <class, class> friend struct td; };
class B { int p; template <class> friend struct hs; };
struct C { int p; };
static_assert(tv<A>::v == 0 && ts<A>::v == 0 && td<A>::v == 1);
static_assert(tv<B>::v == 0 && ts<B>::v == 1 && td<B>::v == 0);
static_assert(tv<C>::v == 1 && ts<C>::v == 1 && td<C>::v == 1);
int main() {}
