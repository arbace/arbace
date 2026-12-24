template <class T> concept Bg = sizeof(T) > 2; template <class T> concept Vb = Bg<T> && sizeof(T) > 4; template <class T> struct A { int m() requires Bg<T>; int m(); int m() requires Vb<T>; }; int f() { return A<long>().m(); }
int main() { }
