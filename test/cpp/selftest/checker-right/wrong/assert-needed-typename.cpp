template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct U { using t = typename Never<T>::type; }; U<int>::t x; int main() {}
// error: static assertion failed
