// cpp-checker-own-1224: members of partial specializations defined outside them, of a member template's too
extern "C" int printf(const char *, ...);
template <class T> struct A { template <class U> struct M { int g(); static int s; }; template <class U> struct M<U *> { int q; int g(); int h(); static int s; M(int); }; };
template <class P> template <class Q> int A<P>::M<Q>::g() { return 1; }
template <class P> template <class Q> int A<P>::M<Q *>::g() { return q + 10 * sizeof(P) + 100 * sizeof(Q); }
template <class P> template <class Q> int A<P>::M<Q *>::s = 40;
template <class P> template <class Q> int A<P>::M<Q>::s = 50;
template <class P> template <class Q> A<P>::M<Q *>::M(int i) : q(i) {}
A<char>::M<char *> before(6);
template <class P> template <class Q> int A<P>::M<Q *>::h() { return 100; }
template <class T, class U> struct Q { static int v; };
template <class T> struct Q<T, T> { static int v; };
template <class A, class B> struct Q<A *, B> { static int v; };
template <class T, class U> int Q<T, U>::v = 1;
template <class T> int Q<T, T>::v = 2;
template <class X, class Y> int Q<X *, Y>::v = 3;
template <auto V> int f() { return 0; }
template <> int f<1>() { return 1; }
template <> int f<1u>() { return 2; }
template <> int f<true>() { return 3; }
int main() {
  printf("%d %d %d %d\n", before.g(), before.h(), A<int>::M<int *>(4).g(), A<int>::M<int>().g());
  printf("%d %d\n", A<int>::M<int>::s, A<int>::M<char *>::s);
  printf("%d %d %d\n", Q<int, char>::v, Q<int, int>::v, Q<int *, char>::v);
  printf("%d %d %d %d\n", f<1>(), f<1u>(), f<true>(), f<2>());
}
