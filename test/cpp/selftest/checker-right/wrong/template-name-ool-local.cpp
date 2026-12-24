template <class T> struct B { void f(int); }; template <class U> void B<U>::f(int) { int U; } int main() { } // error: shadows template parameter
