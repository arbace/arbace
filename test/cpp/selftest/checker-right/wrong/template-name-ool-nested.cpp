template <class T> struct B { struct I { void m(); }; }; template <class U> void B<U>::I::m() { int U; } int main() { } // error: shadows template parameter
