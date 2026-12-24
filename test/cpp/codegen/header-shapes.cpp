// cpp-headers-8-1224: what <unordered_map> asked for, without a header. A qualified name of three parts in a constant (`A::B::v` was split at
// its first ::), an operator/ kept whole; members of a partial specialization defined outside it, their parameters naming the class's own
// types, of two specializations and of a member template; a friend class template named with its namespace; `auto r{f()}`, the element's type
// ([dcl.type.auto.deduct]); a condition that is a type and a braced list, a functional cast ([stmt.pre], no declarator is empty)
extern "C" int printf(const char *, ...);
namespace o { namespace d { template <class T> struct Tr { static constexpr bool c = sizeof(T) > 2; using f = char; }; struct Dv { int v; constexpr Dv operator/(int k) const { return {v / k}; } }; } }
template <bool B, class T> struct Pick { static const int v = B ? 10 : 20; }; template <class T> struct Us : Pick<o::d::Tr<T>::c, T> { char a[o::d::Tr<T>::c ? 3 : 5]; static constexpr int q = (o::d::Dv{40} / 4).v; };
template <class K, class V, bool U> struct Mb { using key_type = char; int at(const key_type &) const; };
template <class K, class V> struct Mb<K, V *, true> { using key_type = K; struct In { int z; }; V v; Mb(const key_type &); int at(const key_type &) const; In in(key_type) const; template <class W> int t(W, key_type); static int s(key_type); operator key_type() const; static key_type d; };
template <class K, class V> struct Mb<K, V &, true> { using key_type = long; int at(const key_type &) const; };
template <class A, class B> int Mb<A, B *, true>::at(const key_type &k) const { return v + (int)sizeof(k); }
template <class Q, class R> int Mb<Q, R &, true>::at(const key_type &k) const { return (int)sizeof(k); }
template <class K, class V, bool U> int Mb<K, V, U>::at(const key_type &k) const { return (int)sizeof(k); }
template <class K, class V> auto Mb<K, V *, true>::in(key_type k) const -> In { return {k + 1}; }
template <class K, class V> template <class W> int Mb<K, V *, true>::t(W u, key_type k) { return (int)u + k; }
template <class K, class V> int Mb<K, V *, true>::s(key_type k) { return k * 2; }
template <class K, class V> Mb<K, V *, true>::Mb(const key_type &k) : v(k) {}
template <class K, class V> Mb<K, V *, true>::operator key_type() const { return v + 100; }
template <class K, class V> typename Mb<K, V *, true>::key_type Mb<K, V *, true>::d = key_type(9);
namespace n { template <class K, bool U> struct Fr; }
template <class K, bool U> class Ht : public n::Fr<K, U> { template <class Ka, bool Ua> friend struct n::Fr; struct Sn { int z; Sn(Ht *, int k) : z(k + 40) {} }; int p = 3; };
namespace n { template <class K, bool U> struct Fr {}; template <class K> struct Fr<K, true> { using ht = Ht<K, true>; int &operator[](const K &); int v; };
template <class K> auto Fr<K, true>::operator[](const K &k) -> int & { ht *h = static_cast<ht *>(this); typename ht::Sn s{h, k}; v = s.z + h->p; return v; } }
struct R { int k; R(int k) : k(k) { printf("c"); } R(const R &o) : k(o.k) { printf("C"); } R(R &&o) : k(o.k) { printf("M"); } ~R() { printf("d"); } }; R mk() { return R(1); }
struct Yes { constexpr operator bool() const { return true; } }; struct No { constexpr operator bool() const { return false; } }; struct A { using eq = Yes; using ne = No; using I = int; };
template <class T> int cond() { int r = 0; if constexpr (typename T::ne{}) r = 1; else if (typename T::eq{}) r = 2; if (typename T::ne()) r += 10; if (typename T::I x = 5) r += 100 * x; if (typename T::I y{3}; y > 2) r += 1000 * y; if (typename T::I z{4}) r += 10000 * z; if (typename T::I{1} + 1) r += 100000; return r; }
int main() {
  printf("%d %d %d %d %d\n", Us<int>::v, Us<char>::v, (int)sizeof(Us<int>), (int)sizeof(Us<char>), Us<int>::q);
  Mb<short, int *, true> m(5); Mb<int, int &, true> r{}; Mb<int, int, false> p{}; printf("%d %d %d %d %d %d %d %d\n", m.at(1), r.at(1), p.at(1), m.in(4).z, m.t(2.5, 3), m.s(4), (int)(short)m, (int)m.d);
  Ht<int, true> h; printf("%d\n", h[2]); { auto a{mk()}; auto i{3}; const auto &c{a}; printf(" %d %d %d ", a.k, i, c.k); } printf("\n"); printf("%d\n", cond<A>());
}
