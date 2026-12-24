// Patterns with expansions and brackets inside; explicit arguments of a pack that other parameters follow; a local constexpr auto as an argument.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace ra1 {
template <int... N> constexpr int f(il<N...>) { return il<(N + il<(N > 4)...>::s)...>::s; } void run() { P(f(il<3, 5, 7>())); printf("\n"); }
}
namespace rb1 {
template <int... N> constexpr int f(il<N...>) { return il<(N + il<(N > 4)...>::s)...>::s * 100 + il<(N + il<(N >> 1)..., N..., (N < 4 ? N : 0)...>::s)...>::s; } void run() { P(f(il<3, 5, 7>())); printf("\n"); }
}
namespace ra9 {
struct K { int c() const { return 1; } int m() { return 2; } int d; }; template <auto M> struct C5 { static constexpr int k = 0; }; template <class R, class C, R (C::*M)() const> struct C5<M> { static constexpr int k = 1; }; template <class R, class C, R (C::*M)()> struct C5<M> { static constexpr int k = 2; }; void run() { P(C5<&K::c>::k); P(C5<&K::m>::k); printf("\n"); }
}
namespace vf1 {
template <class T> constexpr bool lr = false; template <class T> constexpr bool lr<T &> = true; template <class... T> struct V;
template <class... Ts, class T> decltype(auto) vc(T &&r) { if constexpr (lr<T>) return static_cast<V<Ts...> &>(r); else return static_cast<V<Ts...> &&>(r); }
template <class... Ts, class T> int cnt(T &&r) { return sizeof...(Ts) * 10 + lr<T>; }
template <class... T> struct St { int i = 5; int g() { return cnt<T...>(*this); } int h() { return vc<T...>(*this).i; } int k(); };
template <class... T> struct V : St<T...> { }; template <class... T> int St<T...>::k() { return vc<T...>(*this).i + 1; }
template <class R, class F, class... Vs> decltype(auto) vis(F &&f, Vs &&...v) { return f(v.i...); }
template <class... T> struct W : V<T...> { int m() { int r = 0; vis<void>([&r](auto &&x) mutable { r = x + sizeof(x); }, vc<T...>(*this)); return r; } };
void run() { V<int, char> v; P(v.g()); P(v.h()); P(v.k()); P(cnt<int>(3)); P(cnt<>(v)); P(cnt(v)); W<int, long> w; P(w.m()); printf("\n"); }
}
namespace vf2 {
template <class... Ts, class T> int cnt(T &&r) { return sizeof...(Ts) * 10 + sizeof(T); }
void run() { P(cnt<int>(3)); P(cnt<>(3)); P(cnt('a')); P(cnt<int, char, long>('b')); printf("\n"); }
}
namespace ve1 {
using size_t = decltype(sizeof 0); template <class U> inline constexpr size_t acc = sizeof(U) > 4;
template <class... T> struct X { template <size_t N> int em(long) { return 10 + N; } template <class U> int em(long) { return 20; } template <class U> static constexpr size_t ac = acc<U>;
  template <class U> int set(U u) { constexpr auto ix = ac<U>; if constexpr (sizeof(U) > 100) return 0; else return this->em<ix>(u); }
  template <class U> int se2(U u) { constexpr size_t ix = ac<U>; return this->template em<ix>(u) + em<ix + 1>(u); } 
  template <class U> int se3(U u) { const auto ix = sizeof(U); return this->em<ix>(u); } };
template <class T> int f(T t) { constexpr auto n = sizeof(T); X<T> x; int a[n]; return x.template em<n>(1) + sizeof(a); }
void run() { X<int, char> x; P(x.set(1)); P(x.set(1L)); P(x.se2(1L)); P(x.se3('a')); P(f(1)); printf("\n"); }
}
namespace na4 {
template <class... A> int g1(A... a) { return ([&](auto... b) { return (0 + ... + b) * 10 + (0 + ... + a); }(a...)); } void run() { P(g1(1, 2, 3)); P(g1()); printf("\n"); }
}
namespace na7 {
template <class... A> int g4(A... a) { const char *s[] = {(a ? "x...y" : "z")...}; return sizeof(s) / 8 + s[0][1]; } void run() { P(g4(1, 2)); printf("\n"); }
}
int main() { ra1::run(); rb1::run(); ra9::run(); vf1::run(); vf2::run(); ve1::run(); na4::run(); na7::run(); }
