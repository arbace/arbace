template <class T> struct B { struct I; }; template <class U> struct B<U>::I { int U; }; int main() { } // error: shadows template parameter
