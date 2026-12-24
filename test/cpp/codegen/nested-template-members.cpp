// Members of a member class template of a class template, defined outside both ([temp.mem]/1): functions, a static member, a conversion
// function, a member template, a member class's member; of the primary template and of a partial specialization; a pack in the outer one.
extern "C" int printf(const char *, ...);

template <class T> struct A {
  template <class U> struct M { int g(); static int s; operator U(); template <class V> V k(V); struct I { int h(); }; };
  template <class U> struct D;
};
template <class T> struct A<T *> { template <class U> struct M { int g(); template <class V> V k(V); }; };
template <class P> template <class Q> int A<P>::M<Q>::g() { return sizeof(P) * 10 + sizeof(Q); }
template <class P> template <class Q> int A<P>::M<Q>::s = sizeof(P) * 100 + sizeof(Q);
template <class P> template <class Q> A<P>::M<Q>::operator Q() { return Q(s + sizeof(P)); }
template <class P> template <class Q> template <class R> R A<P>::M<Q>::k(R r) { return r + sizeof(P) + s; }
template <class P> template <class Q> int A<P>::M<Q>::I::h() { return 5 + sizeof(P) + sizeof(Q); }
template <class P> template <class Q> int A<P *>::M<Q>::g() { return -1; }
template <class P> template <class Q> template <class R> R A<P *>::M<Q>::k(R r) { return r - sizeof(P); }
template <class P> template <class Q> struct A<P>::D { Q q; P p; int g() { return sizeof(Q) * 10 + sizeof(P); } };

namespace n {
template <class T> struct M { int g(); };
template <class... X> struct B { template <class U> struct M { int g(U, X...); }; };
}
template <class T> int n::M<T>::g() { return 8; }
template <class... Y> template <class V> int n::B<Y...>::M<V>::g(V v, Y... y) { return v * 100 + (y + ... + 0) * 10 + sizeof...(Y); }

int main() {
  A<short>::M<int> m;
  printf("%d %d %d %d %ld\n", m.g(), m.s, (int)m, m.k(1), m.k(1L));
  A<short>::M<int>::I i;
  A<char *>::M<int> p;
  printf("%d %d %d\n", i.h(), p.g(), p.k(9));
  printf("%d %d\n", A<char>::D<long>().g(), (int)sizeof(A<char>::D<long>));
  printf("%d %d\n", n::B<int, long>::M<int>().g(1, 2, 3), n::M<int>().g());
}
