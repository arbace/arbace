template <class T> struct A { template <class U> struct M { int g(); }; }; template <class T> struct A<T *> { template <class U> struct M { int g(); }; }; template <class P> template <class Q> int A<P>::M<Q>::g() { return 1; } template <class P> template <class Q> int A<P *>::M<Q>::g() { return -1; }
int main() { }
