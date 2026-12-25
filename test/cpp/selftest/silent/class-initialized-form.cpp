// cpp-variant-visit-1224: `int j(e)` and `int j{e}` are direct-initializations, in which an explicit conversion function takes part ([over.match.conv]/1);
// `int j = e` and `int j = {e}` are not. Read as a constant, the first two had been read as the third.
extern "C" int printf(const char *, ...); template <long long N> struct K { static constexpr long long v = N; };
struct E { constexpr explicit operator int() const { return 1; } constexpr operator char() const { return 2; } }; constexpr E e;
struct B { constexpr explicit operator bool() const { return true; } constexpr operator int() const { return 0; } }; constexpr B b;
constexpr int c1 = e, c2(e), c3{e}, c4 = {e}; const int k1 = e, k2(e), k3{e}, k4 = {e}; constexpr bool b1 = b, b2(b), b3{b};
template <class T> struct Tm { static constexpr int s = T(), t{T()}, u = {T()}; }; template <class T> constexpr int vt = T(); template <class T> constexpr int vl{T()};
struct M { int i; }; struct F { constexpr explicit operator M() const { return {5}; } constexpr operator long() const { return 6; } };
template <class T> struct Z { static const T z{}; static constexpr T y{}; }; template <int N> int targ() { return N; }
int main() {
  constexpr int l1 = e, l2(e), l3{e}, l4 = {e}; const int m1 = e, m2(e), m3{e}, m4 = {e}; static const int s2(e); static constexpr int s3{e}; constexpr M o(F{});
  printf("%d %d %d %d, %d %d %d %d, %d %d %d\n", c1, c2, c3, c4, k1, k2, k3, k4, b1, b2, b3);
  printf("%d %d %d %d, %d %d %d %d\n", targ<c1>(), targ<c2>(), targ<c3>(), targ<c4>(), targ<k1>(), targ<k2>(), targ<k3>(), targ<k4>());
  printf("%d %d %d %d, %d %d %d %d, %d %d\n", (int)K<l1>::v, (int)K<l2>::v, (int)K<l3>::v, (int)K<l4>::v, (int)K<m1>::v, (int)K<m2>::v, (int)K<m3>::v, (int)K<m4>::v, targ<s2>(), targ<s3>());
  printf("%d %d %d %d, %d %d %d %d\n", [] { return l1; }(), [] { return l2; }(), [] { return l3; }(), [] { return l4; }(), [] { return m1; }(), [] { return m2; }(), [] { return m3; }(), [] { return m4; }());
  printf("%d %d %d %d, %d %d %d\n", [=] { return l1; }(), [=] { return l2; }(), [=] { return m3; }(), [=] { return m4; }(), [&] { return m2; }(), [] { return s2 + s3; }(), (int)sizeof([=] { return l2 + m2; }));
  printf("%d %d %d, %d %d, %d\n", targ<Tm<E>::s>(), targ<Tm<E>::t>(), targ<Tm<E>::u>(), targ<vt<E>>(), targ<vl<E>>(), [=] { return o.i; }());
  printf("%d %d %d\n", Z<int>::z, Z<char>::y, targ<Z<long>::z + 1>());
  int a[l2 + 2], a2[c2 + 5]; switch (1) { case c2: printf("%d %d\n", (int)sizeof a, (int)sizeof a2); }
}
