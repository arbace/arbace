// A partial specialization whose arguments name an inaccessible member, directly or through a base: no match, access checking part of the
// substitution ([temp.spec.partial.match]/2 with [temp.deduct.general]/8), the primary chosen; an accessible one matches (main's g++ and clang++).
// So does a function template's signature naming a private static member function through its own class: the other overload chosen.
template <class...> using V = void;
struct A { private: using X = int; static constexpr int s() { return 0; } };
struct D : A {}; struct P { using X = int; static constexpr int s() { return 0; } };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
template <class T, class = void> struct calls { static constexpr int v = 0; };
template <class T> struct calls<T, V<decltype(T::s())>> { static constexpr int v = 1; };
template <class T> constexpr auto pick(T, int) -> decltype(T::s(), 1) { return 1; } template <class T> constexpr int pick(T, long) { return 0; }
static_assert(has<A>::v == 0 && has<D>::v == 0 && has<P>::v == 1 && calls<A>::v == 0 && calls<D>::v == 0 && calls<P>::v == 1 && pick(A{}, 0) == 0 && pick(P{}, 0) == 1, "");
int main() { return has<A>::v; }
