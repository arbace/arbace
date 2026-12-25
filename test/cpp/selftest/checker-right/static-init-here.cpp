// cpp-check-static-init-1225: a static_assert reads a static member, of any type, and a constant of a namespace, as evaluated where it stands
template <class T> T &&dv(); template <class T> constexpr auto ret(int) -> decltype((void)dv<T &>().m, 1) { return 1; } template <class T> constexpr int ret(...) { return 0; }
struct P { int v; constexpr P(int v) : v(v) {} constexpr int operator()() const { return v; } }; enum class En { a, b };
struct A { int m; static constexpr int d = ret<A>(0); static constexpr P p{ret<A>(0)}; static constexpr double u = ret<A>(0); static constexpr auto au = ret<A>(0); static constexpr auto ad = 0.5 + ret<A>(0); static constexpr auto ap = P(ret<A>(0)); static constexpr int ar[2] = {ret<A>(0), 3}; static constexpr En e = En(ret<A>(0)); static const int ci = ret<A>(0); };
struct L; constexpr double pd = ret<L>(0) + 2.0; constexpr int pi = ret<L>(0); const int pc = ret<L>(0); constexpr P pp{ret<L>(0)}; constexpr auto pa = ret<L>(0) * 1.5; constexpr int px[] = {ret<L>(0) + 1}; namespace ns { constexpr En pe = En(ret<L>(0)); inline constexpr bool pb = ret<L>(0); } struct L { int m; };
constexpr double qd = ret<L>(0) + 2.0; const int qc = ret<L>(0); constexpr P qp{ret<L>(0)};
template <class T> struct S { T m; static constexpr auto y = ret<S>(0); static constexpr auto d = 0.5 + ret<S>(0); static constexpr double e = ret<S>(0); static constexpr const auto z = ret<S>(0) + y; };
#define T1(...) static_assert(__VA_ARGS__);
T1(A::d == 0 && A::p.v == 0 && A::p() == 0) T1(A::u == 0) T1(A::au == 0 && A::ad == 0.5) T1(A::ap.v == 0) T1(A::ar[0] == 0) T1(A::e == En::a && A::ci == 0) T1(pd == 2) T1(pi == 0 && pc == 0) T1(pp.v == 0 && pp() == 0) T1(pa == 0) T1(px[0] == 1) T1(ns::pe == En::a && !ns::pb) T1(qd == 3 && qc == 1 && qp.v == 1) T1(S<int>::y == 0 && S<int>::z == 0) T1(S<int>::d == 0.5) T1(S<int>::e == 1)
int main() { }
