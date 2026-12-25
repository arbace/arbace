template <class T> struct Z { static const int v = 9; }; template <class R, class... A, bool N> struct Z<R (*)(A...) noexcept(N)> { static const int v = N; }; int f() { return Z<int (*)(int)>::v; }
int main() { }
