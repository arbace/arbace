// cpp-shared-ptr-1223: a member template defined outside its class is the declaration of its own signature, however the definition spells
// it (a namespace written or not, a member type by its class), among overloads of as many template parameters. Where no declaration had the
// very text, the first one had taken the definition, its parameters' names and its body with it: <memory>'s shared_ptr (Y *), given
// backward/auto_ptr.h's shared_ptr (std::auto_ptr<Y> &&), deduced nothing, and is_constructible<shared_ptr<int>, int *> was false.
// With it: the arguments of `::n::bag<V>` are looked up where it is written, not in the global scope; `>=` in a template argument is one
// operator; and `T[N]` is no match for an array of unknown bound (is_constructible<shared_ptr<int[]>, int *>).
extern "C" int printf(const char *, ...);
namespace n {
template <class T> struct box { T *p; box(T *q) : p(q) {} }; template <class T> struct bag { T v; };
template <bool B, class T = void> struct en {}; template <class T> struct en<true, T> { using type = T; };
template <class T> struct sp {
  using elt = T; int how; long val;
  template <class Y> using Safe = typename en<sizeof(Y) >= sizeof(T)>::type;
  template <class Y, class = Safe<Y>> explicit sp(Y *q);
  template <class Y, class = Safe<Y>> sp(box<Y> &&b);
  template <class Y, class = Safe<Y>> sp(const bag<Y> &b, elt e);
  template <class U> int get(U *) const; template <class U> int get(bag<U> &) const; template <class U> int get(bag<U> &); template <class U> int get(elt, U);
  template <class U> static int st(box<U>); template <class U> static int st(bag<U>, int = 5);
  template <class U> sp &operator=(const bag<U> &); template <class U> sp &operator=(box<U> &&);
};
template <class T> template <class A, class> sp<T>::sp(n::box<A> &&b) : how(2), val(*b.p) {}
template <class T> template <class A, class> sp<T>::sp(A *q) : how(1), val(*q) {}
template <class T> template <class B, class> sp<T>::sp(const n::bag<B> &b, typename sp<T>::elt e) : how(3), val(b.v + e) {}
template <class T> template <class V> int sp<T>::get(typename sp<T>::elt e, V v) { return 400 + (int)(e + v); }
template <class T> template <class V> int sp<T>::get(n::bag<V> &b) { return 300 + (int)b.v; }
template <class T> template <class V> int sp<T>::get(n::bag<V> &b) const { return 200 + (int)b.v; }
template <class T> template <class V> int sp<T>::get(V *p) const { return 100 + (int)*p; }
template <class T> template <class V> int sp<T>::st(::n::bag<V> b, int k) { return (int)b.v * k; }
template <class T> template <class V> int sp<T>::st(n::box<V> b) { return (int)*b.p; }
template <class T> template <class V> sp<T> &sp<T>::operator=(::n::box<V> &&b) { how = 5; val = *b.p; return *this; }
template <class T> template <class V> sp<T> &sp<T>::operator=(const ::n::bag<V> &b) { how = 6; val = b.v; return *this; }
struct plain { template <class U> int f(U *); template <class U> int f(bag<U>); template <class U> plain(U *, int); template <class U> plain(bag<U>, int); int k; };
template <class W> plain::plain(n::bag<W> b, int i) : k((int)b.v + i) {} template <class W> plain::plain(W *p, int i) : k((int)*p * i) {}
template <class W> int plain::f(n::bag<W> b) { return 10 + (int)b.v; } template <class W> int plain::f(W *p) { return 20 + (int)*p; }
}
template <class T> struct arr1 { static constexpr int v = 0; }; template <class T, unsigned long N> struct arr1<T[N]> { static constexpr int v = 1 + (int)N; };
template <class T> struct arr2 : arr1<T> {}; template <class T> struct arr2<T[]> { static constexpr int v = 9; }; template <class T, unsigned long N> struct arr2<T[N]> { static constexpr int v = 20 + (int)N; };
template <class T, unsigned long N> int bound(T (*)[N]) { return (int)N; } template <class T> int bound(T (*)[]) { return 77; }
template <class V> int whole(const ::n::bag<V> &b) { return (int)b.v; } template <class V> ::n::bag<V> make(V v) { return ::n::bag<V>{v}; }
// which of several declarations: by the parameter types where the last names are equal (n1::X, n2::X; A::it through an alias), by the constraints,
// the kind and type of the template parameters and the return type; two members of one signature are two functions, a member that is no template a third.
namespace n1 { struct X { int v = 1; }; } namespace n2 { struct X { int v = 2; }; } typedef n1::X A1; struct A { struct it { int v = 3; }; }; struct B { struct it { int v = 4; }; }; using It = A::it;
template <class T> concept Big = sizeof(T) > 4;
template <class V> struct which {
  template <class T> int f(T, A1); template <class T> int f(T, n2::X); template <class T> int g(T, A1); template <class T> int g(T, n2::X x) { return 20 + x.v; }
  template <class T> int h(T, It); template <class T> int h(T, B::it); template <Big T> int c(T); template <class T> int c(T);
  template <class T> requires Big<T> int d(T); template <class T> requires(!Big<T>) int d(T); template <class T> int e(T) requires Big<T>; template <class T> int e(T) requires(!Big<T>);
  template <class T, typename n::en<(sizeof(T) > 4), bool>::type = true> int k(T); template <class T, typename n::en<(sizeof(T) <= 4), bool>::type = false> int k(T);
  template <class T> typename n::en<(sizeof(T) > 4), int>::type r(n::bag<T>); template <class T> typename n::en<(sizeof(T) <= 4), int>::type r(n::bag<T>);
  template <class T> int q(T) &; template <class T> int q(T) &&; template <class T> int q(T) const &; template <class T> operator T *() const; template <class T> operator n::bag<T>() const;
};
template <class V> template <class T> int which<V>::f(T, n1::X x) { return 10 + x.v; } template <class V> template <class T> int which<V>::f(T, n2::X x) { return 20 + x.v; }
template <class V> template <class T> int which<V>::g(T, n1::X x) { return 10 + x.v; }
template <class V> template <class T> int which<V>::h(T, A::it x) { return 30 + x.v; } template <class V> template <class T> int which<V>::h(T, B::it x) { return 40 + x.v; }
template <class V> template <Big Q> int which<V>::c(Q) { return 1; } template <class V> template <class Q> int which<V>::c(Q) { return 2; }
template <class V> template <class Q> requires Big<Q> int which<V>::d(Q) { return 3; } template <class V> template <class Q> requires(!Big<Q>) int which<V>::d(Q) { return 4; }
template <class V> template <class Q> int which<V>::e(Q) requires Big<Q> { return 5; } template <class V> template <class Q> int which<V>::e(Q) requires(!Big<Q>) { return 6; }
template <class V> template <class T, typename n::en<(sizeof(T) > 4), bool>::type> int which<V>::k(T) { return 1; } template <class V> template <class T, typename n::en<(sizeof(T) <= 4), bool>::type> int which<V>::k(T) { return 2; }
template <class V> template <class Q> typename n::en<(sizeof(Q) > 4), int>::type which<V>::r(::n::bag<Q>) { return 3; } template <class V> template <class Q> typename n::en<(sizeof(Q) <= 4), int>::type which<V>::r(::n::bag<Q>) { return 4; }
template <class V> template <class T> int which<V>::q(T) & { return 5; } template <class V> template <class T> int which<V>::q(T) && { return 6; } template <class V> template <class T> int which<V>::q(T) const & { return 7; }
template <class V> template <class Q> which<V>::operator Q *() const { return (Q *)0; } template <class V> template <class Q> which<V>::operator n::bag<Q>() const { return n::bag<Q>{Q(9)}; }
struct two { template <Big T> int h(T); template <class T> int h(T); int k(long); template <class T> int k(T); template <class T> int m(T); int m(long); };
template <class T> int two::h(T) { return 2; } template <Big T> int two::h(T) { return 1; } int two::k(long) { return 3; } template <class T> int two::k(T) { return 4; } template <class T> int two::m(T) { return 5; } int two::m(long) { return 6; }
void more() {
  which<int> w; const which<int> cw{}; two t;
  printf("%d %d %d %d %d %d\n", w.f(0, n1::X{}), w.f(0, n2::X{}), w.g(0, n1::X{}), w.g(0, n2::X{}), w.h(0, A::it{}), w.h(0, B::it{}));
  printf("%d%d%d%d%d%d %d%d%d%d\n", w.c(1L), w.c(1), w.d(1L), w.d(1), w.e(1L), w.e(1), w.k(1L), w.k(1), w.r(n::bag<long>{}), w.r(n::bag<int>{}));
  printf("%d%d%d %d %d\n", w.q(1), which<int>().q(1), cw.q(1), (char *)w == 0, (int)n::bag<long>(w).v);
  printf("%d%d %d%d%d %d%d%d\n", t.h(1L), t.h(1), t.k(1L), t.k<long>(1L), t.k(1), t.m(1L), t.m<long>(1L), t.m(1));
}
extern int e[];
int main() {
  more();
  int i = 7; long l = 8; n::bag<int> b{4}; n::bag<long> bl{5};
  n::sp<int> p(&i), q{n::box<long>(&l)}, r(b, 3); const n::sp<int> k(&l);
  printf("%d %ld %d %ld %d %ld %d %ld\n", p.how, p.val, q.how, q.val, r.how, r.val, k.how, k.val);
  printf("%d %d %d %d\n", p.get(&i), p.get(b), k.get(b), p.get(1, 2L)); printf("%d %d %d\n", n::sp<int>::st(n::box<int>(&i)), n::sp<int>::st(b), n::sp<int>::st(bl, 2));
  p = bl; printf("%d %ld ", p.how, p.val); p = n::box<int>(&i); printf("%d %ld\n", p.how, p.val);
  n::plain x(&i, 3), y(b, 3); printf("%d %d %d %d\n", x.k, y.k, x.f(&i), x.f(b));
  printf("%d%d%d%d\n", (int)__is_constructible(n::sp<int>, int *), (int)__is_constructible(n::sp<int>, char *), (int)__is_constructible(n::sp<int>, n::box<long>), (int)__is_constructible(n::sp<int>, n::bag<int> &, int));
  int a[3]; printf("%d %d %d %d %d %d %d\n", arr1<int[]>::v, arr1<int[4]>::v, arr2<int[]>::v, arr2<int[4]>::v, arr2<int[][2]>::v, bound(&a), bound(&e)); printf("%d %ld\n", whole(b), make(6L).v);
}
int e[2];
