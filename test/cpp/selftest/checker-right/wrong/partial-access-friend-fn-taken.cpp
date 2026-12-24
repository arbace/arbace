struct B { private: using X = int; friend int has(int); };
template <class T, class = void> struct has { static constexpr int v = 0; };
template <class T> struct has<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
static_assert(has<B>::v == 1, ""); // error: static assertion failed
