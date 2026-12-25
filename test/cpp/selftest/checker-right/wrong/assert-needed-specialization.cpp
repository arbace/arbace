template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <> struct Never<int> { static_assert(sizeof(int) == 5); }; int main() {}
// error: static assertion failed
