// cpp-owed-3-1225: an object made by a constexpr function that holds an address, a table pointer or a literal, read by an earlier initializer
extern "C" int printf(const char *, ...);
struct S { const int *p; int n; }; constexpr S mk(const int *q, int n) { return S{q, n}; }
struct V { int i; constexpr V(int i) : i(i) { } virtual int f() const { return i; } }; constexpr V mv(int i) { return V(i); }
struct W : V { constexpr W(int i) : V(i + 1) { } int f() const override { return 10 * i; } };
typedef int (*F)(int); int inc(int i) { return i + 1; } struct Fs { F f; }; constexpr Fs mf(F f) { return {f}; }
struct Sv { const char *s; int n; }; constexpr Sv sv(const char *s) { int n = 0; while (s[n]) ++n; return {s, n}; }
struct Ar { S s[2]; }; constexpr Ar ma(const int *q) { return {{mk(q + 1, 1), mk(q, 2)}}; } constexpr const int *pick(const int *a, int i) { return a + i; }
constexpr const int &ref(const int *a) { return a[2]; } struct Rf { const int &r; }; constexpr Rf mr(const int *a) { return {a[1]}; }
extern const S s1; extern const V v1; extern const W w1; extern const Fs f1; extern const Sv c1; extern const Ar a1; extern const int *const p1; extern S s2; extern const int &r1; extern const Rf r2; struct K { static const S ks; static const Sv kc; };
extern int g[4];
int early() { const V *v = &v1; const V *w = &w1; printf("%d %d %d %d %d\n", s1.p == g ? s1.p[0] : -1, s1.n, w->i, f1.f ? f1.f(3) : -1, c1.s ? c1.s[1] : -1);
 printf("%d %d %d %d\n", a1.s[0].p ? a1.s[0].p[0] : -1, p1 ? *p1 : -1, s2.p ? s2.p[3] : -1, &r1 ? r1 : -1); printf("%d %d %d\n", &r2.r ? r2.r : -1, K::ks.p ? K::ks.p[1] : -1, K::kc.s ? K::kc.s[0] : -1);
 printf("%d %d\n", **(void *const *const *)v ? v->f() : -1, w->f()); return 1; }
int e = early();
int g[4] = {5, 6, 7, 8};
const S s1 = mk(g, 3); const V v1 = mv(4); const W w1(6); const Fs f1 = mf(inc); const Sv c1 = sv("abc"); const Ar a1 = ma(g); const int *const p1 = pick(g, 2); S s2 = mk(g, 1); const int &r1 = ref(g); const Rf r2 = mr(g); const S K::ks = mk(g + 1, 4); const Sv K::kc = sv("xyz");
int main() { return e - 1; }
