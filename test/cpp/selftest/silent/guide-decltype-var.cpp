// (cpp-static-init-1225: a deduction guide whose class names a variable in a decltype, asked in a constraint: the variable's whole scope had been
// in the type, and printing it overflowed the stack; <ranges>' filter_view(R &&, P) -> filter_view<views::all_t<R>, P>)
extern "C" int printf(const char *, ...);
namespace n { template <class T> T &&dv(); template <class R> concept Vw = requires(R &r) { r.v; }; struct All { template <Vw R> constexpr auto operator()(R &&r) const { return r; } }; inline constexpr All all{}; template <Vw R> using all_t = decltype(all(dv<R>())); }
template <class R, class P> struct FV { R r; P p; constexpr FV(R a, P b) : r(a), p(b) {} }; template <class R, class P> FV(R &&, P) -> FV<n::all_t<R>, P>;
template <class R, class P> concept Made = requires(R r, P p) { FV(static_cast<R &&>(r), p); }; template <class R, class P> requires Made<R, P> int f(R r, P p) { return FV(static_cast<R &&>(r), p).r.v; }
struct V { int v; };
int main() { printf("%d %d %d\n", Made<V, int>, f(V{4}, 1), (int)sizeof(FV(V{1}, 'a'))); }
