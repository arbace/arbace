template <class T> struct Z { }; template <class R, class... A, bool N, bool M> struct Z<R (*)(A...) noexcept(N)> { }; int main() { } // error: not deducible
