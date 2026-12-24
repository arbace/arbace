// A lambda in an expansion that captures the pack's element, the whole pack, or both.
extern "C" int printf(const char *, ...);
#define P(...) printf("%d ", (int)(__VA_ARGS__))
#define P4(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int... N> struct il { static constexpr int n = sizeof...(N); static constexpr int s = (0 + ... + N); };
template <class... T> struct TL { static constexpr int n = sizeof...(T); };
namespace vna5 {
template <class T, class U> constexpr bool same = false; template <class T> constexpr bool same<T, T> = true;
template <class... A> int g2(A... a) { return (0 + ... + [&](auto x) { return x * 10 + (0 + ... + a); }(a)); } void run() { P(g2(1, 2)); printf("\n"); }
}
namespace vea2 {
template <class... A> int g(A... a) { return (0 + ... + [=](auto x) { return x * 10 + a; }(1)); }template <class... A> int h(A... a) { return (0 + ... + [&](auto x) { return a * 100 + x + (0 + ... + a) + (int)sizeof...(a); }(a)); } void run() { P4(g(1, 2), h(1, 2), 0, 0); }
}
namespace vea3 {
template <class... A> int k(A... a) { return (0 + ... + [&, n = a](auto x) { return n + x + (1 * ... * a); }(2)); }  template <class... A> int l(A... a) { return (0 + ... + (int)sizeof([=](auto x) { return x + a; })); } void run() { P4(k(3, 4), l(1, 2.0), 0, 0); }
}
namespace vea7 {
struct S { int v; template <class... A> int f(A... a) { return (0 + ... + [&](auto x) { return x * v + (0 + ... + a); }(a)); } }; template <class... A> int m(A... a) { return (0 + ... + [&](int x) { return x * (1 + ... + a); }(a)); } void run() { P4(m(3, 4), S{7}.f(1, 2), 0, 0); }
}
int main() { vna5::run(); vea2::run(); vea3::run(); vea7::run(); }
