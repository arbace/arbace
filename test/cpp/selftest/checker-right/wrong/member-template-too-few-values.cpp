template <class... T> struct O { template <T... V> struct I; }; template <class... T> template <T... V> struct O<T...>::I { static constexpr int s = 1; }; int main() { return O<int, char>::I<3>::s; }
// error: wrong number of template arguments
