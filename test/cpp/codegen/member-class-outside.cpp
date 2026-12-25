// A member class defined outside its class template under other parameter names, and swapped ones.
extern "C" int printf(const char *, ...);
template <class T, class U = short> struct V {
  typedef char W;
  T a;
  struct In;
  struct Sw;
  struct Hid;
  template <int N> struct Out;
  In *mk();
};
template <class A, class B> struct V<A, B>::In {
  A q;
  B r;
  struct Deep { A x; B y; int s() const { return sizeof(A) * 10 + sizeof(B); } };
  int k() { return sizeof(A) * 10 + sizeof(B); }
  int l();
  template <class C> int m(C) { return sizeof(A) * 100 + sizeof(C); }
};
template <class U, class T> struct V<U, T>::Sw { U q[2]; T r; int k(); };
template <class W, class X> struct V<W, X>::Hid { W w[3]; X x; };
template <class A, class B> int V<A, B>::In::l() { return (int)q + (int)r; }
template <class P, class Q> int V<P, Q>::Sw::k() { return sizeof(q) * 100 + sizeof(r) * 10 + sizeof(P); }
template <class T, class U> struct V<T *, U> { struct In; };
template <class A, class B> struct V<A *, B>::In { A q; B r[3]; };
int main() {
  V<char>::In i{3, 4};
  printf("%d %d %d %d\n", i.q, i.k(), i.l(), i.m(1.0));
  V<char>::In::Deep d{1, 2};
  printf("%d\n", d.s());
  printf("%d %d\n", V<long, char>::Sw().k(), (int)sizeof(V<long, char>::Sw));
  printf("%d\n", (int)sizeof(V<long, short>::Hid));
  printf("%d\n", (int)sizeof(V<char *, long>::In));
}
