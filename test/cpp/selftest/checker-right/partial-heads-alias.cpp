template <class T> struct A { template <class U> struct B; }; template <class T> using W = A<T>; template <class T> template <class U> struct W<T>::B { }; int main() { }
