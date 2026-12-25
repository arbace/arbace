template <class T, auto V> struct A { static const int k = 0; }; template <class T, T V> struct A<T, V> { static const int k = 1; }; int f() { return A<int, 1>::k; }
int main() { }
