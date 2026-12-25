template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct W { int g() { return Never<T>::v; } }; W<int> w; int main() { return w.g() - 1; }
// error: static assertion failed
