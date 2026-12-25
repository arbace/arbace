// A constraint that deduces a class template through a guide whose type names a namespace-scope variable in a decltype, `views::all_t<R>`: <ranges>'s
// transform_view. The type held the whole record of the variable, scope included, and a print of the type did not end until cpp-slow-1225.
extern "C" int printf(const char *, ...); template <class T> T &&dv();
template <class T> struct Own { T *p; constexpr Own(T &t) : p(&t) { } };
namespace views { struct All { template <class T> constexpr Own<T> operator()(T &t) const { return Own<T>(t); } }; inline constexpr All all{}; template <class R> using all_t = decltype(all(dv<R>())); }
template <class V, class F> struct Tr { V v; F f; constexpr Tr(V a, F b) : v(a), f(b) { } int go() { return f(*v.p); } };
template <class R, class F> Tr(R &&, F) -> Tr<views::all_t<R>, F>;
template <class R, class F> concept Can = requires(R &r, F f) { Tr(r, f); };
int main() { auto f = [](int x) { return x + 1; }; printf("%d\n", Can<int, decltype(f)>); }
