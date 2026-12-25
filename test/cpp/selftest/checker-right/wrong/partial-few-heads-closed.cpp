namespace n { template <class T> struct A { template <class U> struct B; }; template <class U> struct A<int>::B<U *> { }; } int main() { } // error: too few template-parameter-lists
