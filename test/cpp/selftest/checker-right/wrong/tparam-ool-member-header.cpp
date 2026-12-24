template <class T> struct A { template <class U> void f(); }; template <class T> template <class T> void A<T>::f() { } int main() { A<int>().f<int>(); } // error: shadows template parameter
