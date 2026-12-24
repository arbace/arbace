template <class T> struct B { struct U { void f(); }; }; template <class U> void B<U>::U::f() { } int main() { B<int>::U().f(); }
