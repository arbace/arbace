// cpp-goto-1224: constexpr variables that are right, the ones the evaluator does not fold among them
extern "C" int printf(const char *, ...);
constexpr int f(int x) { return x > 2 ? throw 1 : x; }
constexpr int sum(int n) { int r = 0; for (int i = 0; i < n; i++) r += i; return r; }
struct S { int x, y; constexpr S(int a) : x(a), y(a * 2) {} constexpr int s() const { return x + y; } };
template <class A> constexpr A mx(A a, A b) { return a < b ? b : a; }
template <class A> int h(A x) { constexpr A k = mx(A(3), A(4)); return k + x; }
constexpr unsigned hash(const char *s) { unsigned h = 2166136261u; for (; *s; s++) { h ^= (unsigned char)*s; h *= 16777619u; } return h; }
struct E { }; struct M { constexpr M() {} int operator()(int x) const { return x; } }; static int q;
int main() {
  const int m = 2; constexpr int k = f(2), n = f(m); constexpr S s(5); constexpr int t = s.s(); constexpr const char *p = "abc"; constexpr char c = p[1];
  printf("%d %d %d %c %d\n", k, n, t, c, h(1));
  static constexpr int z[3] = {f(1), f(2), sum(10)}; constexpr double d = mx(1.5, 2.5); constexpr unsigned u = -1, u2 = u * u, hs = hash("abc");
  constexpr long sh = 1L << 62; constexpr int neg = -8 >> 1, lo = -2147483647 - 1; constexpr unsigned long big = ~0ul << 63;
  printf("%d %g %u %u %u %ld %d %d %lu\n", z[2], d, u, u2, hs, sh, neg, lo, big);
  constexpr int *g = &q; static int sl; constexpr int *sp = &sl; *g = 3; constexpr E a, b = a; constexpr M call; constexpr auto l = [](int x) { return x * 2; }; constexpr int l4 = l(4);
  printf("%d %d %d %d %d\n", q, *sp, call(3), l4, (int)sizeof(b));
}
