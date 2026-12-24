template<class T> struct Z; template<class R, class... A, bool N> struct Z<R (*)(A...) noexcept(N)> { static const int v = 0; }; int main() { return Z<int (*)(int)>::v; }
