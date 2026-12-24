template <auto V> struct A { static const int k = 0; }; template <class T, T *P> struct A<P> { static const int k = 1; }; int g; int f() { return A<&g>::k; }
int main() { }
