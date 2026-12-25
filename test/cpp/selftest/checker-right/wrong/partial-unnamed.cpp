template <class T> struct A { }; template <class T, class U> struct A<T *> { }; int main() { } // error: not deducible
