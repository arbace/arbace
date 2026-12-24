template <class T, class U> struct V { }; template <class T, T M> struct V<T, T[M]> { }; template <class T, T M> struct V<T, T[M]> { }; int main() { } // error: redefinition of
