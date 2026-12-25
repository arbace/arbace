namespace N { template <class T> struct B { void f(); }; int U; } template <class U> void N::B<U>::f() { U u{}; (void)u; } int main() { N::B<int>().f(); }
