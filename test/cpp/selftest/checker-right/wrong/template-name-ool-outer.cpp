template <class T> struct B { template <class U> void g(U); }; template <class T> template <class U> void B<T>::g(U) { int T; } int main() { } // error: shadows template parameter
