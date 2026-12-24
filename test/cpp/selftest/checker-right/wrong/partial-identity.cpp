template <class T, int V> struct A { }; template <class T, int V> struct A<T, V> { }; int main() { } // error: does not specialize
