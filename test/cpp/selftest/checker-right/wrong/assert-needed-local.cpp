template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); typedef T type; static constexpr int v = 1; };
template <class T> struct S { void loc() { Never<T> l; } }; int main() { S<int> s; s.loc(); }
// error: static assertion failed
