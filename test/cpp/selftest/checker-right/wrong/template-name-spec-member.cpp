template <class T> struct B { template <class U> void g(U); }; template <> template <class U> void B<int>::g(U) { int U; } int main() { } // error: shadows template parameter
