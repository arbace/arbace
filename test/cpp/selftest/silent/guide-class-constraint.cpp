// A guide of the program is not judged by the constraints of the class template before its result is known.
extern "C" int printf(const char *, ...); template <class T> T &&declval(); template <class T> struct rr { using t = T; }; template <class T> struct rr<T &> { using t = T; };
struct vb {}; template <class T> concept view = __is_base_of(vb, T); template <class R> concept range = requires(R &r) { r[0]; };
template <range R> requires __is_object(R) struct refv : vb { R *r; constexpr refv(R &t) : r(&t) {} int operator[](int i) const { return (*r)[i]; } }; template <class R> refv(R &) -> refv<R>;
template <class R> concept canref = requires { refv{declval<R>()}; };
struct All { template <class R> requires view<__decay(R)> || canref<R> constexpr auto operator()(R &&r) const { if constexpr (view<__decay(R)>) return static_cast<R &&>(r); else return refv{static_cast<R &&>(r)}; } }; inline constexpr All all{}; template <class R> using all_t = decltype(all(declval<R>()));
template <class V, class F> requires view<V> && __is_object(F) struct fv : vb { V b; F f; fv() requires __is_constructible(V) = default; constexpr explicit fv(V v, F f) : b(v), f(f) {} int go() { int t = 0; for (int i = 0; i < 3; i++) if (f(b[i])) t += b[i]; return t; } }; template <class R, class F> fv(R &&, F) -> fv<all_t<R>, F>;
template <class R, class F> concept canfv = requires { fv(declval<R>(), declval<F>()); }; struct Fil { template <class R, class F> requires canfv<R, F> constexpr auto operator()(R &&r, F &&f) const { return fv(static_cast<R &&>(r), static_cast<F &&>(f)); } }; inline constexpr Fil fil{};
struct arr { int a[3]; const int &operator[](int i) const { return a[i]; } int &operator[](int i) { return a[i]; } }; struct T { static constexpr arr a{3, 1, 2}; };
int main() { int a[3] = {1, 2, 3}; auto l = [](int k) { return k > 1; }; using L = decltype(l); refv w{a}; printf("%d%d%d%d%d%d|", canfv<int (&)[3], L>, canfv<refv<int[3]>, L>, canfv<const arr &, L>, canfv<arr &, L>, canfv<int, L>, canref<int (&)[3]>);
  printf("%d %d %d %d\n", fv(a, l).go(), fv(w, l).go(), fil(a, l).go(), fil(T::a, l).go()); }
