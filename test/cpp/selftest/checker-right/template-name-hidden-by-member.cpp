template <class T> struct B { void f(); typedef char U; }; template <class U> void B<U>::f() { U u = 1; (void)u; } int main() { B<int>().f(); }
