template <class T> T &&dv() noexcept; template <class...> using V = void;
template <class A, class = void> struct star { enum { v = 0 }; }; template <class A> struct star<A, V<decltype(*dv<A>())>> { enum { v = 1 }; };
static_assert(star<int>::v == 1, ""); // error: static assertion failed
