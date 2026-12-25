// cpp-variant-visit-1224: a constant of scalar type initialized by a class's conversion function had been refused, or the evaluator's crash
extern "C" int printf(const char *, ...);
struct Lit { int v; constexpr Lit(int n) : v(n) {} constexpr operator int() const { return v; } }; struct Two { constexpr operator long() const { return 1L << 33 | 5; } }; enum class E { a, b }; struct En { constexpr operator E() const { return E::b; } };
struct Ex { constexpr explicit operator bool() const { return true; } constexpr operator short() const { return 7; } }; struct D { constexpr operator double() const { return 2.5; } };
template <int N> struct K { static const int n = Lit(N); static constexpr unsigned char c = Two(); static constexpr bool b = Ex(); static constexpr double d = D(); };
template <int N> int f() { constexpr int k = Lit(N); const unsigned char c = Lit(300); constexpr E e = En(); constexpr unsigned u = Lit(-1); constexpr bool b = Lit(4); constexpr double d = D(); constexpr int q = D(); int a[k]; static_assert(d == 2.5 && q == 2); if constexpr (e == E::b && b) return sizeof a + c + (u == 4294967295u); else return -1; }
int one() { const int n = Lit(3); int a[n]; const int lo = Two(); int z[lo]; switch (3) { case n: printf("%d %d %d %d %d %d %d %g\n", (int)sizeof a, lo, (int)sizeof z, f<2>(), K<9>::n, K<9>::c, K<9>::b, K<1>::d); } return 0; }
template <int N> struct Con { constexpr operator int() const { return N; } };
template <class T> int f2(T t) { constexpr int k = t; int a[k]; constexpr T u{}; constexpr int m = u; const int q = t + 1; int b[q]; static_assert(k == m); return sizeof a + sizeof b; }
int two() { auto g = [](auto... i) { constexpr int s[] = {i...}; constexpr int t = s[0] + s[1]; char c[t]; return (int)sizeof c; }; printf("%d %d\n", f2(Con<3>()), g(Con<4>(), Con<5>())); return 0; }
struct Vis { template <class F, class I> static auto call(F &&f, I i) -> decltype(f(i)) { return f(i); } };
int main() { one(); two(); int n = 0; Vis::call([&n](auto i) mutable { constexpr unsigned long j = i; if constexpr (j == 0) n = 4; else n = 5; }, Con<0>()); printf("%d\n", n); }
