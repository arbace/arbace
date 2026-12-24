template <class T> struct B { void f(); typedef char U; }; template <class U> void B<U>::f() { int U = 0; (void)U; }
