template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
Never<int>::type t; int main() {}
// error: static assertion failed
