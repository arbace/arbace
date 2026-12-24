template <class T, template <class T> class C> struct A { }; template <class> struct X { }; int main() { A<int, X> a; (void)a; } // error: shadows template parameter
