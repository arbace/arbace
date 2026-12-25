struct Fr; class A { friend struct Fr; typedef int X; };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<A>::v == 1, ""); // error: static assertion failed
