// <ranges>'s transform_view in small: a constrained class, a guide through `views::all_t<R>` with an auto result and `if constexpr`; false in
// the concept until cpp-guides-1225, so that `a | views::transform(f)` found no operator.
extern "C" int printf(const char *, ...); template <class T> T &&dv(); template <class T> struct rr { using t = T; }; template <class T> struct rr<T &> { using t = T; }; template <class T> struct rr<T &&> { using t = T; };
template <class A, class B> concept same = __is_same(A, B); template <class T> concept view = !__is_array(typename rr<T>::t) && __is_class(typename rr<T>::t); template <class T> concept rng = __is_reference(T) || view<T>;
template <class R> class ref_view { R *r; static void S(R &); static void S(R &&) = delete; public: template <class T> requires (!same<typename rr<T>::t, ref_view>) && requires { S(dv<T>()); } constexpr ref_view(T &&t) : r(&static_cast<R &>(t)) { } };
template <class R> ref_view(R &) -> ref_view<R>;
namespace views { template <class R> concept can_ref = requires { ref_view{dv<R>()}; };
struct All { template <rng R> constexpr auto operator()(R &&r) const { if constexpr (view<R>) return static_cast<R &&>(r); else if constexpr (can_ref<R>) return ref_view{static_cast<R &&>(r)}; else return 0; } }; inline constexpr All all; template <rng R> using all_t = decltype(all(dv<R>())); }
template <class V, class F> requires view<V> && __is_object(F) class tv { V v; F f; public: tv() requires (sizeof(V) == 1) = default; constexpr tv(V a, F b) : v(a), f(b) { } }; template <class R, class F> tv(R &&, F) -> tv<views::all_t<R>, F>;
template <class R, class F> concept can = requires { tv(dv<R>(), dv<F>()); };
int main() { auto f = [](int v) { return v; }; using F = decltype(f); printf("%d%d%d\n", can<int (&)[3], F>, can<int (&)[3], F &>, can<int (&)[3], const F &>); }
