// cpp-loud-1224: a constant that a lambda with a capture-default names for its value alone is not captured ([basic.def.odr]/5, [expr.prim.lambda.capture]/7)
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
#define Z(...) (int)sizeof(__VA_ARGS__)
namespace ke5 {
void run() { const int k = 3; int z = 4; auto a = [=] { return k + z; }; auto b = [=] { return k; }; auto c = [z](auto q) { return k + q + z; }; auto d = [=](auto q) { return k + q; }; auto e = [=](auto q) { const int *p = &k; return *p + q; }; P((int)sizeof a, (int)sizeof b, (int)sizeof c, (int)sizeof d); P((int)sizeof e, e(1), d(1), c(1) + a() + b()); }
}
namespace kf5 {
enum E { A = 4 }; struct C { int v; constexpr C(int x) : v(x) {} }; struct T { int v; T(int x) : v(x) {} T(const T &o) : v(o.v + 1) {} int g() const { return v; } };
static int f(const int &r) { return r + 1; } static int g(int r) { return r; }
void run() {
  const int k = 3; constexpr double d = 2.5; const double nd = 1.5; const E e = A; const long n = 9; const int rt = g(3); constexpr C c(7); constexpr int *np = nullptr;
  P(Z([=] { return g(k); }), Z([=] { return f(k); }), Z([=] { return d; }), Z([=] { return nd; }));
  P(Z([=] { return e; }), Z([=] { return n + k; }), Z([=] { return rt; }), Z([=] { return c.v; }));
  P(Z([&] { return k; }), Z([&] { return f(k); }), Z([&] { return d + n; }), Z([&, k] { return k; }));
  P(Z([=] { return (k); }), Z([=] { return rt ? k : 5; }), Z([=] { return &k; }), Z([=] { int a[k]; return a[0]; }));
  P(Z([=] { return np == nullptr; }), Z([=] { if (k) return 1; return 2; }), Z([=] { auto &x = k; return x; }), Z([=] { return -k; }));
  int z = 4; T s(10); const int m = 6; const unsigned char uc = 300;
  auto a = [=] { return k * 100 + s.g() + z + (int)d; };
  auto b = [=](int c) mutable { z += c + k; return z * 10 + s.g() + (c ? k : m) + (np ? 1 : 0) + uc; };
  auto h = [&] { z++; return k + n + s.g() + z; };
  auto i = [=, w = k * 2] { int arr[k] = {1, 2, w}; return arr[k - 1] + f(k) + s.g() + (int)(d * 4); };
  auto j = [=] { return [=](auto q) { return k + q + s.g() + n; }(1); };
  int r1 = b(0), r2 = b(2), r3 = h();
  P(a(), r1, r2, r3); P(i(), (int)j(), Z(a), Z(b));
}
}
namespace kj1 {
template <class... T> void vp(T...) { printf("vp%d\n", (int)sizeof...(T)); }
void run() {
  const int k = 65; const long n = 7; constexpr char c = 'a';
  auto f = [] { return [&](auto x) { return k + x; }(1); };
  auto g = [] { return [=](auto x) { auto in = [&](auto y) { return k * y + (int)n; }; return in(x) + (int)c; }; }();
  auto h = [](int p) { auto r = [&, q = k](auto &&x) { return x + p + k + q; }; return r(2) + (int)sizeof(r) * 1000; };
  auto i = [&n](int p) mutable { auto r = [&](auto x) { return x + (int)n + k + p; }; auto s = [=](auto x) { return x + (int)n + k + p; }; return r(1) * 1000 + s(2); };
  P(f(), g(2), h(3), i(4));
}
}
int main() { ke5::run(); kf5::run(); kj1::run(); }
