// cpp-owed-2-1225: a member template of a member class of a class template, defined outside both
extern "C" int printf(const char *, ...);
template <class T, int N> struct A { struct In { template <class V> static int g(V); template <class V> In(V *); In() : k(1) {} int k; template <class V> int h(V, T) const; struct Un { template <class V> V m(V); }; template <class V> operator V *(); }; struct J; };
template <class T, int N> template <class V> int A<T, N>::In::g(V U) { return N + U; }
template <class T, int N> template <class V> A<T, N>::In::In(V *p) : k(*p + N) {}
template <class X, int M> template <class V> int A<X, M>::In::h(V v, X x) const { return v * M + sizeof(x) + k; }
template <class T, int N> template <class V> V A<T, N>::In::Un::m(V v) { return v + sizeof(T); }
template <class T, int N> template <class V> A<T, N>::In::operator V *() { return nullptr; }
template <class T, int N> struct A<T, N>::J { template <class V> int q(V); }; template <class T, int N> template <class V> int A<T, N>::J::q(V v) { return v - N; }
template <class T> struct A<T *, 2> { struct In { template <class V> static int g(V); }; }; template <class T> template <class V> int A<T *, 2>::In::g(V v) { return v * 2; }
template <> struct A<int, 0> { struct In { template <class V> static int g(V); }; }; template <class V> int A<int, 0>::In::g(V v) { return -v; }
int main() { int z = 3; A<char, 5>::In a(&z); int *p = a; printf("%d %d %d %d %d %d %d %d %d\n", A<char, 5>::In::g(1L), a.k, a.h(2, 'c'), A<long, 1>::In::Un().m(4), p == nullptr, A<char, 5>::J().q(7), A<int *, 2>::In::g(8), A<int, 0>::In::g(9), A<int, 1>::In().k); }
