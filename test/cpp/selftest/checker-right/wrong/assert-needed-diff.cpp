template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
long f(Never<int> *a, Never<int> *b) { return a - b; } int main() {}
// error: static assertion failed
