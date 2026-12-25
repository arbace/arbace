struct Fr; class A { friend struct Fr; typedef int X; };
template <class T> constexpr int pick(T, typename T::X *) { return 1; }
template <class T> constexpr int pick(T, ...) { return 0; }
static_assert(pick(A(), nullptr) == 1, ""); // error: static assertion failed
