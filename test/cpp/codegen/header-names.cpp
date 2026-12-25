// A definition outside its class template under other parameter names: the program's names, not the template's; a member hides a parameter ([temp.local]/7).
extern "C" int printf(const char *, ...);
struct T { char c[40]; }; typedef char U; constexpr int N = 9;
template <class T, class U, int N> struct V {
  int f(); static int s; static int g(T, U); template <class X> int m(X); V(); int k; ~V(); operator int() const;
  typedef char Mem; int h(); template <class X> int mh(X);
  struct In { int i(); static int q; };
};
int d;
template <class A, class B, int C> int V<A, B, C>::f() { return sizeof(T) * 100 + sizeof(U) * 10 + N; }
template <class A, class B, int C> int V<A, B, C>::s = sizeof(T) * 100 + sizeof(U) * 10 + N;
template <class A, class B, int C> int V<A, B, C>::g(A, B) { return sizeof(T) * 100 + sizeof(U) * 10 + N; }
template <class A, class B, int C> template <class X> int V<A, B, C>::m(X) { return sizeof(T) * 100 + sizeof(U) * 10 + N; }
template <class A, class B, int C> V<A, B, C>::V() : k(sizeof(T) * 100 + N) {}
template <class A, class B, int C> V<A, B, C>::~V() { d = sizeof(T) * 100 + N; }
template <class A, class B, int C> V<A, B, C>::operator int() const { return sizeof(T) * 100 + N; }
template <class Mem, class B, int k> int V<Mem, B, k>::h() { this->k = 6; return sizeof(Mem) * 10 + k; }
template <class Mem, class B, int k> template <class X> int V<Mem, B, k>::mh(X) { return sizeof(Mem) * 10 + sizeof(X); }
template <class A, class B, int C> int V<A, B, C>::In::i() { return sizeof(T) * 100 + sizeof(U) * 10 + N; }
template <class A, class B, int C> int V<A, B, C>::In::q = sizeof(T) * 100 + N;
template <class T, class U, int N> struct P { int f(); };
template <class T, int N> struct P<T *, T, N> { int f(); static int s; };
template <class A, int B> int P<A *, A, B>::f() { return sizeof(T) * 100 + N; }
template <class A, int B> int P<A *, A, B>::s = sizeof(T) * 100 + N;
int main() {
  { V<long, long, 2> v; printf("%d %d %d %d %d %d\n", v.f(), v.s, v.g(1, 2), v.m(1), v.k, (int)v); printf("%d %d\n", v.h(), v.mh(1)); }
  printf("%d\n", d); V<long, long, 2>::In i; printf("%d %d\n", i.i(), i.q); P<long *, long, 3> p; printf("%d %d\n", p.f(), p.s);
}
