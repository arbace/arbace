template <class T, auto V> struct A { }; template <class T, auto V> struct A<T, V> { }; int main() { } // error: does not specialize
