// An operator asked for again, of a class only declared: its declaration names what stands after the concept that asks, and is found as it was at first.
extern "C" int printf(const char *, ...);
template <class T> concept eq = requires(const T &a) { a == a; };
template <class T> concept lt = requires(const T &a) { a < a; };
template <class T> concept eq2 = requires(const T &a, const T &b) { a == b; b == a; a != b; }; template <class T> concept lt2 = requires(const T &a, const T &b) { a < b; b < a; };
template <class T> concept both = eq<T> && lt<T>;
namespace n {
template <class T, class C> struct it { T p; };
struct S { constexpr bool operator()(int *a, int *b) const { return a == b; } }; inline constexpr S s{};
template <class T> using r = decltype(s(T(), T()));
template <class T, class C> constexpr r<T> operator==(const it<T, C> &a, const it<T, C> &b) { return s(a.p, b.p); }
template <class T, class C> constexpr auto operator<(const it<T, C> &a, const it<T, C> &b) noexcept(noexcept(s(a.p, b.p))) -> decltype(s(a.p, b.p)) { return a.p < b.p; }
}
struct C; struct D {};
int main() { using N = n::it<int *, C>; using M = n::it<int *, D>;
  printf("%d%d%d%d ", eq<N>, eq2<N>, lt<N>, lt2<N>); printf("%d%d %d%d %d", eq<N>, lt<N>, eq<M>, lt<M>, both<N>); int a[2]; N x{a}, y{a + 1}; printf(" %d%d", x == y, x < y); printf(" %d%d%d\n", requires(N k) { k == k; }, requires(N k) { k < k; }, both<n::it<int *, struct E>>); }
