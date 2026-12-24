template <auto V> struct A { }; template <class T, class U, T V> struct A<V> { }; int main() { } // error: not deducible
