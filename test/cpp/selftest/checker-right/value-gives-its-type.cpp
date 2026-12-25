template <auto V> struct A { }; template <class T, T V> int dd(A<V>) { return sizeof(T); } int main() { return dd(A<5>()) + dd(A<'c'>()) * 10; }
