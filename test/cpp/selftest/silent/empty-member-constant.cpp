extern "C" int printf(const char *, ...);
// cpp-small-loud-1225: a constant object with an empty member or base copied from a parameter is constant-initialized: a class's static constexpr member had been refused, a namespace's filled at the program's start
struct E { constexpr int g() const { return 1; } }; struct F {}; struct W { E p; int r; constexpr W(int a, E b) : p(b), r(a) {} constexpr int n() const { return p.g() + r; } }; struct B : E { int r; F f[2]; constexpr B(int a, E b) : E(b), r(a), f{} {} };
template <class R, class P> struct FV { R r; [[no_unique_address]] P p; constexpr FV(R a, P b) : r(a), p(b) {} constexpr int n() const { return p(r); } }; struct T { static constexpr W w{2, E{}}; static constexpr B b{3, {}}; static constexpr auto fv = FV(4, [](int x) { return x * x; }); static constexpr E e{}; static inline const W z[2] = {{5, {}}, {6, {}}}; };
extern const W later; int early = later.r + later.n(); constexpr W later{7, {}};
int main() { printf("%d %d %d %d %d %d\n", T::w.n(), T::b.r + T::b.g(), T::fv.n(), T::e.g(), T::z[1].n(), (int)sizeof(T::fv)); printf("%d\n", early); }
