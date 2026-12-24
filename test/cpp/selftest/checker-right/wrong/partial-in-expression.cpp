template <class T, int N> struct A { }; template <class T, int N, int M> struct A<T *, N + M> { }; int main() { } // error: not deducible
