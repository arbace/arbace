// cpp-shared-ptr-1223: a template's definition apart from its declaration, in a class that is no template or in a namespace: the parameters named
// otherwise, the function's too (`g(T t) -> decltype(t.t)` defined as `g(Q q) -> decltype(q.t)`, a second template before), a requires-clause in
// the definition's names, a non-type parameter's type with the declaration's default, and template parameters of other kinds.
extern "C" int printf(const char *, ...);
template <class T> concept Big = sizeof(T) > 4; template <class T> concept Int = __is_same(T, int) || __is_same(T, long); template <class T> struct W { T t; };
template <bool B, class T = void> struct en {}; template <class T> struct en<true, T> { typedef T type; }; template <bool B, class T = void> using en_t = typename en<B, T>::type;
struct S {
  template <class T> auto g(T t) -> decltype(t.t); template <class T> auto g(T t) -> decltype(t + 0); template <class T> requires Big<T> int d(T); template <class T> requires(!Big<T>) int d(T);
  template <class T, en_t<sizeof(T) == 1, int> = 0> int e(T); template <class T, en_t<sizeof(T) != 1, int> = 0> int e(T); template <class T, en_t<sizeof(T) == 1, int> = 0> int one(T);
  template <int N> int z(); template <class T> int z(); template <template <class> class X> int t(X<int>); template <class X> int t(X *); template <Big T> requires Int<T> int h(T); template <Big T> int h(T);
};
template <class Q> auto S::g(Q q) -> decltype(q.t) { return q.t; } template <class Q> auto S::g(Q q) -> decltype(q + 0) { return q + 100; }
template <class Q> requires Big<Q> int S::d(Q) { return 3; } template <class Q> requires(!Big<Q>) int S::d(Q) { return 4; }
template <class Q, en_t<sizeof(Q) == 1, int>> int S::e(Q) { return 5; } template <class Q, en_t<sizeof(Q) != 1, int>> int S::e(Q) { return 6; } template <class Q, en_t<sizeof(Q) == 1, int>> int S::one(Q) { return 7; }
template <class M> int S::z() { return sizeof(M); } template <int M> int S::z() { return M; } template <template <class> class Y> int S::t(Y<int>) { return 1; } template <class Y> int S::t(Y *) { return 2; }
template <Big Q> int S::h(Q) { return 8; } template <Big Q> requires Int<Q> int S::h(Q) { return 9; }
template <class T> auto g(T t) -> decltype(t.v); template <class T> auto g(T t) -> decltype(t + 0); template <class T> int h(T t) requires(sizeof(t) > 4); template <class T> int h(T t) requires(sizeof(t) <= 4);
template <class Q> auto g(Q q) -> decltype(q.v) { return q.v; } template <class Q> auto g(Q q) -> decltype(q + 0) { return q + 100; } template <class Q> int h(Q q) requires(sizeof(q) > 4) { return 1; } template <class Q> int h(Q q) requires(sizeof(q) <= 4) { return 2; }
namespace n1 { template <class T> concept C = sizeof(T) == 4; } namespace n2 { template <class T> concept C = sizeof(T) == 8; }
template <class T> requires n1::C<T> int k(T); template <class Q> requires n2::C<Q> int k(Q) { return 4; } template <class T> requires n1::C<T> int k(T) { return 3; }
struct V { int v; };
void names() { printf("%d %d %d%d %d%d\n", g(V{9}), g(1), h(1L), h(1), k(1), k(1L)); }
int main() {
  S s; int i; printf("%d %d %d%d %d%d%d\n", s.g(W<int>{9}), s.g(1), s.d(1L), s.d(1), s.e('c'), s.e(1), s.one('c')); printf("%d%d %d%d %d%d\n", s.z<3>(), s.z<int>(), s.t(W<int>{}), s.t(&i), s.h(1L), s.h(1.0)); names();
}
