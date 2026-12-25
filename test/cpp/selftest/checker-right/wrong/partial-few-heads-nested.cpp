template <class T> struct A { struct C { template <class V> struct D; }; }; template <class T> struct A<T>::C::D<T *> { }; int main() { } // error: too few template-parameter-lists
