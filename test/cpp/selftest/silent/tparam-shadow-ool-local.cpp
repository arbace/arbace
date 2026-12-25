template <class T> struct A { void f(); }; template <class U> void A<U>::f() { int U = 0; (void)U; } int main() { A<int>().f(); }
