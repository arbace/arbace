template <class T> struct A { template <class U> struct M { int g(); static int s; }; template <class U> struct M<U *> { int q; int g(); int h(); static int s; M(int); }; };
template <class P> template <class Q> int A<P>::M<Q>::g() { return 1; }
template <class P> template <class Q> int A<P>::M<Q *>::g() { return q + sizeof(P) + sizeof(Q); }
template <class P> template <class Q> int A<P>::M<Q *>::s = 40;
template <class P> template <class Q> int A<P>::M<Q>::s = 50;
template <class P> template <class Q> A<P>::M<Q *>::M(int i) : q(i) {}
A<char>::M<char *> before(6);
template <class P> template <class Q> int A<P>::M<Q *>::h() { return 100; }
int main() { return before.g() + before.h() + A<int>::M<int *>(4).g() + A<int>::M<int>().g() + A<int>::M<int>::s + A<int>::M<char *>::s - (8 + 100 + 12 + 1 + 50 + 40); }
