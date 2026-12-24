template <class, class> struct has;
struct A { private: using X = int; template <class, class> friend struct has; };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<A>::v == 0, ""); // error: static assertion failed
