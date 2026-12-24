// A friend template named by a qualified name is that template alone, not another of its last name; a class's, a namespace's, in a template (clang++ 23 leaves the friend of a dependent class, X, unread)
template <class...> using vt = void; template <class T> T &&dv();
#define HAS struct has { static constexpr int v = 0; }; template <class T> struct has<T, vt<decltype(dv<T>().p)>> { static constexpr int v = 1; }
namespace n { template <class T, class = void> HAS; }
template <class T, class = void> HAS;
struct K { template <class T, class = void> HAS; };
struct K2 { template <class T, class = void> HAS; };
class B { int p; template <class, class> friend struct n::has; };
class V { int p; template <class, class> friend struct K::has; };
template <class T> class W { int p; template <class, class> friend struct n::has; };
template <class T> class X { int p; template <class, class> friend struct T::has; };
class Y { int p; template <class, class> friend struct ::has; };
class Z { int p; template <class, class> friend struct n::has; template <class, class> friend struct has; };
static_assert(n::has<B>::v == 1 && has<B>::v == 0 && K::has<B>::v == 0);
static_assert(n::has<V>::v == 0 && has<V>::v == 0 && K::has<V>::v == 1 && K2::has<V>::v == 0);
static_assert(n::has<W<int>>::v == 1 && has<W<int>>::v == 0 && K::has<W<int>>::v == 0);
static_assert(K::has<X<K>>::v == 1 && K2::has<X<K>>::v == 0 && K2::has<X<K2>>::v == 1 && has<X<K>>::v == 0);
static_assert(n::has<Y>::v == 0 && has<Y>::v == 1 && K::has<Y>::v == 0);
static_assert(n::has<Z>::v == 1 && has<Z>::v == 1);
int main() {}
