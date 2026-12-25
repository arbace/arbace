template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> int f(T) { Never<T> l; return 0; } int main() { return f(1); }
// error: static assertion failed
