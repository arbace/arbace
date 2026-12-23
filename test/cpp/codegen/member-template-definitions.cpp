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
extern int e[];
int main() {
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
