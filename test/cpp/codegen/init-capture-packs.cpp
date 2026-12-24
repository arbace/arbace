// cpp-loud-1224: init-capture packs, `[...u = t]` and `[&...u = t]` ([expr.prim.lambda.capture]/17): copied, moved, by reference, empty, nested, in generic lambdas
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace ic1 {
template <class... T> int f(T... t) { auto g = [...u = t] { return (0 + ... + u); }; return g(); } template <class... T> int h(T... t) { auto g = [&...u = t] { ((u *= 2), ...); }; g(); return (0 + ... + t); } template <class... T> int k(T... t) { return [...u = t + 1](auto x) { return (x + ... + u) + (int)sizeof...(u); }(10); } void run() { P(f(1, 2, 3), f(), h(4, 5), k(1, 2)); }
}
namespace id1 {
struct M { int v; static inline int cp, mv; M(int v) : v(v) {} M(const M &o) : v(o.v) { cp++; } M(M &&o) : v(o.v) { o.v = 0; mv++; } }; template <class T> T &&mov(T &t) { return static_cast<T &&>(t); } template <class... T> int f(T... t) { return [...u = mov(t)] { return (0 + ... + u.v); }(); } template <class... T> int g(T &&...t) { return [...u = static_cast<T &&>(t), k = 4](auto... y) { return ((u.v * y) + ... + k); }(1, 2); } void run() { M a(3), b(4); int r = f(a, b); P(r, M::cp, M::mv, a.v); r = g(a, M(6)); P(r, M::cp, M::mv, a.v); }
}
namespace id5 {
template <class... T> int f(T... t) { return [...u = t]() mutable { ((u += 1), ...); return [=](int k) { return (k + ... + u) + (int)sizeof...(u); }(100); }(); } template <class... T> int g(T... t) { return [...u = t] { return [&...w = u] { return (0 + ... + w); }(); }(); } template <class... T> int h(T... t) { return [...u = t] { return [u...] { return (1 * ... * u); }(); }(); } template <class... T> int k(T... t) { return [...u = t](auto x) { return [&](auto y) { return ((x * y) + ... + u); }(2); }(3); } void run() { P(f(1, 2), g(3, 4, 5), h(2, 3, 7), k(1, 2)); }
}
int main() { ic1::run(); id1::run(); id5::run(); }
