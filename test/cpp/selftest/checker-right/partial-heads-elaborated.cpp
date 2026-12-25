template <class T> struct A { template <class U> struct B { }; }; template <class T> struct A<T>::template B<T *> f(T) { return { }; } int main() { }
