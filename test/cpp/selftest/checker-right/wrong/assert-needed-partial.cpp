template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct Never<T *> { static_assert(sizeof(T) == 98); }; Never<int *> x; int main() {}
// error: static assertion failed
