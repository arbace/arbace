template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct S { Never<T> body() { throw 1; } }; int main() { S<int> s; s.body(); }
// error: static assertion failed
