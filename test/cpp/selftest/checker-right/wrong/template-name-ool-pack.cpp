template <class... T> struct B { void f(); }; template <class... U> void B<U...>::f() { int U; } int main() { } // error: shadows template parameter
