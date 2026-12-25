// a member's definition that the code generator refuses, more than one class template deep, beside one that is taken
template <class T> struct A {
  template <class U> struct M { template <class W> struct K { int g(); int h() { return sizeof(W); } }; };
};
template <class T> template <class U> template <class W> int A<T>::M<U>::K<W>::g() { return 1; }
