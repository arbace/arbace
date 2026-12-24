template <class T> struct B { void f(int); }; template <> void B<int>::f(int T) { int U = T; (void)U; }
