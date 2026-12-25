template <class T> struct A { template <class U> void T(U) { } }; int main() { A<int> a; (void)a; } // error: shadows template parameter
