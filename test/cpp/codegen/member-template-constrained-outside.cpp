// A member class template of a constrained class template defined outside it, a requires-clause between its template-heads (<ranges>'s
// zip_view<_Vs...>::_Iterator), and the member functions of it: "no partial specialization declared before" until cpp-slow-1225.
extern "C" int printf(const char *, ...); struct T { char c[40]; };
template <class X> concept Any = sizeof(X) > 0; template <class X> concept Big = sizeof(X) > 4; template <class X, int N> concept Upto = sizeof(X) <= N;
template <Any... Vs> requires (Any<Vs> && ...) && (sizeof...(Vs) > 0) struct Z { template <bool C> struct It; int n = 3; };
template <Any... Vs> requires (Any<Vs> && ...) && (sizeof...(Vs) > 0) template <bool C> struct Z<Vs...>::It { static constexpr int v = C ? sizeof...(Vs) : -1; int f() const; };
template <Any... Vs> requires (Any<Vs> && ...) && (sizeof...(Vs) > 0) template <bool C> int Z<Vs...>::It<C>::f() const { return v * 10; }
template <class A, int N> requires Big<A> && (N > 0) struct W { template <class U> requires Any<U> struct M; };
template <class B, int K> requires Big<B> && (K > 0) template <class V> requires Any<V> struct W<B, K>::M { int f() { return sizeof(B) * 100 + sizeof(V) + K; } int g() { return sizeof(T); } };
template <class A> requires Upto<A, (1 > 0 ? 8 : 0)> || Upto<A, 2> struct Y { template <class U> struct M; };
template <class A> requires Upto<A, (1 > 0 ? 8 : 0)> || Upto<A, 2> template <class U> struct Y<A>::M { A a; U u; };
int main() {
  printf("%d %d %d\n", Z<int, char>::It<true>().f(), Z<int>::It<true>::v, Z<int>::It<false>::v);
  W<long, 5>::M<short> m; printf("%d %d %d\n", m.f(), m.g(), (int)sizeof(Y<char>::M<double>));
}
