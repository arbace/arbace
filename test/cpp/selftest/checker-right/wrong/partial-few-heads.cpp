template <class T> struct A { template <class U> struct B; }; template <class T> struct A<T>::B<T *> { }; int main() { } // error: too few template-parameter-lists
