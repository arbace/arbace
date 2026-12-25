template <class T> struct A { template <class U> struct B { }; }; template <> struct A<int>::B<int> { }; int main() { } // error: too few template-parameter-lists
