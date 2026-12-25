// A deduction guide whose decltype or member type fails with the arguments bound is no candidate, [temp.deduct.general]/8; its type had stayed
// unresolved, "conversion from int to" it (cpp-guides-1225).
extern "C" int printf(const char *, ...); template <class T> T &&dv(); struct No {}; struct Z { template <class T> Z(const T &) { } }; template <class T> struct Own { T *p = 0; Own() { } Own(T &t) : p(&t) { } }; template <class V> concept cls = __is_class(V); template <class V> concept big = sizeof(V) > 4; template <class V> concept bigi = big<V> && __is_same(V, long); template <class A, class B> concept same = __is_same(A, B);
template <class A> struct T1 { T1(A x) { } T1(Z) { } }; template <class R> T1(R &&) -> T1<decltype(*dv<R>().p)>; template <class R> T1(R *) -> T1<typename R::type>; struct HT { using type = long; };
template <class A> struct T2 { T2(A x) { } T2(Z) { } }; template <class R> T2(R &&, int = 0) -> T2<typename R::none>;
template <class T> T *lv(T &); template <class A> struct T3 { T3(A x) { } T3(Z) { } }; template <class R> T3(R &&) -> T3<decltype(lv(dv<R>()))>;
int main() { int k = 1; T1 a(5); T1 c((HT *)0); T1 d(&k); T2 e(3L); T3 f(5); T3 g(k); printf("%d %d %d %d %d %d\n", same<decltype(a), T1<int>>, same<decltype(c), T1<long>>, same<decltype(d), T1<int *>>, same<decltype(e), T2<long>>, same<decltype(f), T3<int>>, same<decltype(g), T3<int *>>); }
