template <class T> constexpr int sq(T t) { return t * t; }
template <class T> struct A { static int s[sq(2)]; }; template <class T> int A<T>::s[sq(2)];
static_assert(sizeof(A<int>::s) == 4, ""); // error: static assertion failed
