template <class T> struct A { template <class U> struct B; }; template <> struct A<int> { template <class U> struct B; }; typedef int I; template <class U> struct A<I>::B<U *> { }; int main() { }
