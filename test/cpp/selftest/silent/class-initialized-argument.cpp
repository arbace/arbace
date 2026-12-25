extern "C" int printf(const char *, ...); template <int N> struct Con { constexpr operator int() const { return N; } };
namespace ns { template <unsigned long N, class T> constexpr decltype(auto) got(T &&t) noexcept { return (t.u += N); } template <int N> struct Ar { int a[N]; }; template <int N> constexpr int vt = Con<N + 1>(); }
template <class I> int f(I i) { constexpr int j = i; return sizeof(ns::Ar<j>) + ns::vt<j>; }
struct V { int u = 1; template <class F, class I> static auto call(F &&g, I i) -> decltype(g(i)) { return g(i); } void go() { call([this](auto i) mutable { constexpr unsigned long j = i; if constexpr (j != -1) ns::got<j>(*this); }, Con<3>()); } };
int main() { V v; v.go(); const int k = Con<8>(); auto h = [] { return k + sizeof(ns::Ar<k>); }; printf("%d %d %d %d\n", f(Con<3>()), v.u, (int)h(), (int)sizeof(ns::Ar<ns::vt<4>>)); }
