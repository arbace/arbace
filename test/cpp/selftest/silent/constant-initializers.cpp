// cpp-static-assert-1224: right constexpr variables, by what they evaluate
extern "C" int printf(const char *, ...);
struct L { int k; constexpr L(int x) : k(x) {} constexpr int g() const { return k; } }; struct A { int a, b; double d; };
constexpr int a = 2147483646 + 1, b = -(-2147483647), c = (-2147483647 - 1) / 1, d = (int)2e9, e = (int)-2147483648.0;
constexpr unsigned u = 4294967295u + 1, w = -1u; constexpr double inf = __builtin_inf(), nan = __builtin_nan(""), z = 0.0 / 1.0; constexpr float f = (float)1e300;
constexpr L s(3); constexpr int g = s.g(); constexpr A ag{1, 2, 3.5}; constexpr int arr[4] = {1, 2, 3}; constexpr const int *p = arr + 4, *q = nullptr; constexpr const char *str = "abc";
int glob = 3; constexpr int *pg = &glob; constexpr int &rg = glob; const int ci = 9; constexpr int cc = ci; constexpr const int &rci = ci; constexpr int (*pf)(const char *, ...) = printf;
template <class T> struct Tr { static constexpr T v = T(5) / 2; static const int k = sizeof(T); }; constexpr double tv = Tr<double>::v; enum E { e1 = 1 << 30, e2 = a }; int ar2[Tr<int>::k];
constexpr long long ll = -9223372036854775807LL - 1; constexpr char ch = 'a' + 1; constexpr bool bo = a > 1; constexpr int L::*pm = &L::k; constexpr int sh = 1 << 4;
constexpr int fact(int n) { int r = 1; while (n > 1) r *= n--; return r; } constexpr int f10 = fact(10); constexpr auto lam = [](int x) { return x + 1; }; constexpr int l3 = lam(2);
struct D { constexpr D() {} constexpr ~D() {} int k = 4; }; constexpr D dd; struct Empty {}; constexpr Empty em{}; constexpr long double ld = 1.5L;
int main(int argc, char **) { constexpr int n = 4; constexpr int m = n * n; static constexpr int sa[2] = {n, m}; constexpr const int *ps = sa; static int st; constexpr int *pst = &st; constexpr const int &rs = sa[1];
 const int k = 6; constexpr int kk = k + 1; constexpr L ls(kk); constexpr int lg = ls.g(); int buf[m]; switch (argc) { case kk: return 1; case m: return 2; }
 const int run = argc; const int &rr = run; constexpr double dl = 1.0 / 3; auto fn = [](auto x) { constexpr int y = sizeof(x); return y; }; constexpr int argsz = sizeof(argc);
 printf("%d %d %d %d %d %u %u %g %g %d\n", a, b, c, d, e, u, w, inf, z, nan != nan); printf("%g %d %d %g %d %d %s %d %d\n", (double)f, g, ag.b, ag.d, (int)(p - arr), q == nullptr, str, *pg, rg);
 printf("%d %d %g %d %d %lld %d %d %d %d\n", cc, rci, tv, e1, e2, ll, ch, bo, s.*pm, sh); printf("%d %d %d %g\n", f10, l3, dd.k, (double)ld); printf("%d %d %d %d %d %d %d %d %g %d %d\n", ps[1], *pst, rs, kk, lg, (int)sizeof buf, rr, fn(2.0), dl, argsz, (int)sizeof ar2); pf("ok\n"); }
