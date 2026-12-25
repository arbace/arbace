template <class T> T &&dv(); template <class T> constexpr auto ret(int) -> decltype((void)dv<T &>().m, 1) { return 1; } template <class T> constexpr int ret(...) { return 0; }
struct P { int v; constexpr P(int v) : v(v) {} constexpr int operator()() const { return v; } }; enum class En { a, b };
struct A { int m; static constexpr int d = ret<A>(0); static constexpr P p{ret<A>(0)}; static constexpr double u = ret<A>(0); static constexpr auto au = ret<A>(0); static constexpr auto ad = 0.5 + ret<A>(0); static constexpr auto ap = P(ret<A>(0)); static constexpr int ar[2] = {ret<A>(0), 3}; static constexpr En e = En(ret<A>(0)); static const int ci = ret<A>(0); };
struct L; constexpr double pd = ret<L>(0) + 2.0; constexpr int pi = ret<L>(0); const int pc = ret<L>(0); constexpr P pp{ret<L>(0)}; constexpr auto pa = ret<L>(0) * 1.5; constexpr int px[] = {ret<L>(0) + 1}; namespace ns { constexpr En pe = En(ret<L>(0)); inline constexpr bool pb = ret<L>(0); } struct L { int m; };
constexpr double qd = ret<L>(0) + 2.0; const int qc = ret<L>(0); constexpr P qp{ret<L>(0)};
template <class T> struct S { T m; static constexpr auto y = ret<S>(0); static constexpr auto d = 0.5 + ret<S>(0); static constexpr double e = ret<S>(0); static constexpr auto p = P(ret<S>(0)); static constexpr const auto z = ret<S>(0) + y; };
#define T1(...) static_assert(__VA_ARGS__);
static_assert(S<int>::d == 1.5);
int main() { }
// error: static assertion failed
