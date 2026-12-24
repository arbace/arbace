// Effects, order, scopes, control and unwinding, one line a kind (fault-classes-1223's program over classes 7, 9, 11, 12 and 14).
extern "C" int printf(const char *, ...);
typedef __SIZE_TYPE__ size_t;
int f(const char *s, int v) { printf("%s ", s); return v; }
struct N { const char *s; N(const char *s) : s(s) { printf("+%s ", s); } N(const N &o) : s(o.s) { printf("c%s ", s); } ~N() { printf("-%s ", s); } int v() const { return 1; } operator bool() const { printf("?%s ", s); return s[0] != 'n'; } };
struct A { int a, b, c; A() : c(f("mc", 3)), b(f("mb", 2)), a(f("ma", 1)) {} };
struct B0 { B0() { f("B0", 0); } virtual ~B0() { f("~B0", 0); } virtual int who() { return 0; } int call() { return who(); } };
struct M { const char *s; M(const char *s) : s(s) { f(s, 0); } ~M() { printf("~%s ", s); } };
struct D0 : B0 { M m1, m2; int w; D0(int k) : m2("m2"), m1("m1"), w(call()) { if (k) throw k; } ~D0() { printf("w%d ", who()); } int who() override { return 1; } };
struct V { V(int k) { printf("V%d ", k); } }; struct L : virtual V { L() : V(1) {} }; struct R : virtual V { R() : V(2) {} }; struct J : R, L { J() : V(3), L(), R() {} };
int g1 = f("g1", 1); static int g2 = g1 + f("g2", 1); constexpr int g3 = 7; int g4 = g2 * g3;
template <class T> struct S { static int n; static int next() { static int k = f("k", 10); return ++k + ++n; } }; template <class T> int S<T>::n = sizeof(T);
int &cnt() { static int c = 0; return ++c, c; }
int dflt(int a, int b = cnt()) { return a * 10 + b; }
int ov(long) { return 1; } int ov(double) { return 2; } int ov(...) { return 3; } int ov2(const int &) { return 1; } int ov2(int &&) { return 2; } int ov3(char) { return 1; } int ov3(int) { return 2; } int ov4(void *) { return 1; } int ov4(bool) { return 2; }
template <class T> int tp(T) { return 1; } template <class T> int tp(T *) { return 2; } int tp(int) { return 3; } template <> int tp(char) { return 4; }
namespace n1 { struct X {}; int adl(X) { return 1; } int hid(int) { return 1; } namespace n2 { int hid(double) { return 2; } int t() { return hid(1); } } }
int shadow = 1; struct Sh { int shadow = 2; int t(int shadow) { { int shadow = 4; (void)shadow; } return shadow * 100 + this->shadow * 10 + ::shadow; } };
int ret(int k) { N a("a"); for (int i = 0; i < 3; i++) { N b("b"); if (i == k) return f("r", i); if (i == 1) continue; if (k == 9) break; N c("c"); } try { N d("d"); throw 1; } catch (int x) { N e("e"); f("h", x); } return 0; }
int nest() { try { try { throw 1; } catch (int &x) { x = 5; try { throw 'c'; } catch (char) { f("in", 0); } throw; } } catch (int x) { return x; } catch (...) { return -1; } }
int fin(int k) try { M a("ta"); if (k) throw 2.5; return 1; } catch (double d) { return (int)(d * 2); }
int dtor_throw() { struct T { bool t; T(bool t) : t(t) {} ~T() noexcept(false) { if (t) throw 3; } }; try { N a("a"); T t(true); N b("b"); } catch (int e) { return e; } return 0; }
int main() {
  printf("\n%d %d %d %d\n", g1, g2, g3, g4);
  printf("%d %d %d ", (int)sizeof(f("no", 1)), noexcept(f("no", 1)), (int)sizeof(decltype(f("no", 1)))); printf("%d %d ", true ? 65 : f("no", 1), false && f("no", 1)); (void)f("void", 1); f("c", 1), f("d", 2); int z = 0 * f("mul", 2); z += f("x", 1) & 0; printf("%d\n", z);
  if constexpr (sizeof(int) == 4) f("ic", 1); else f("no", 1); if (N x("x"); x) f("then", 0); for (N q("q"); q.s; q.s = 0) f("body", 0); switch (N s("s"); s.v()) { case 1: N t("t"); f("one", 1); } printf("\n");
  { A a; printf("%d%d%d ", a.a, a.b, a.c); } { D0 d(0); printf("%d ", d.w); } printf("\n"); try { D0 d(1); } catch (int) { f("caught", 0); } { J j; } printf("\n");
  int a1 = S<int>::next(), a2 = S<int>::next(), a3 = S<char>::next(); printf("%d %d %d %d ", a1, a2, a3, S<int>::n); printf("%d ", dflt(1)); printf("%d ", dflt(1)); printf("%d\n", dflt(1, 0));
  char c = 'a'; int i = 1; const int ci = 1; unsigned char uc = 1; float fl = 1; int *pi = &i; short sh = 1; enum E { e0 } e = e0; enum class EC { x } ec = EC::x;
  printf("%d %d %d %d %d %d ", ov(1L), ov(fl), ov(pi), ov2(i), ov2(1), ov2((int &&)i)); printf("%d %d %d %d ", ov3(uc), ov3(c), ov3(e), ov4(pi)); printf("%d %d %d %d %d %d ", tp(1), tp(pi), tp(c), tp(sh), tp(1L), tp(ci)); printf("%d %d %d\n", adl(n1::X()), n1::n2::t(), Sh().t(3)); (void)ec;
  int ks[4] = {0, 5, 8, 9}; for (int k : ks) printf("= %d\n", ret(k)); printf("%d ", nest()); printf("%d %d ", fin(0), fin(1)); printf("%d\n", dtor_throw());
  int cap = 1; auto l1 = [cap] { return cap; }; auto l2 = [&cap] { return cap; }; auto l3 = [cap]() mutable { return ++cap; }; cap = 9; auto l4 = l3; l3(); printf("%d %d %d %d ", l1(), l2(), l3(), l4()); auto l5 = [n = f("ini", 4), &r = cap]() { r++; return n; }; printf("%d ", l5()); { int five = l5(); printf("%d %d ", five, cap); } int (*fp)(int) = [](int q) { static int s = 0; return s += q; }; fp(1); printf("%d ", fp(2)); auto gen = [](auto q) { static int s = 0; return s += q; }; gen(1); gen(1L); printf("%d %d\n", gen(1), (int)gen(1L));
  int arr[3] = {1, 2, 3}, j = 0; j = j++ + 1; arr[j] = j = 2; printf("%d %d %d ", arr[1], arr[2], j); int sh2 = 1; sh2 <<= f("rhs", 3); printf("%d ", sh2); bool bb = 5; bb |= 2; printf("%d ", bb); const N &lr = N("life"); { const N &l2 = (f("t", 0), N("life2")); } N("tmp").v(); N arrn[2] = {"n0", "n1"}; printf("%s\n", lr.s);
  static N st("st"); struct Loc { static int q() { return g3; } }; int x = 1; { int x = x = 2; (void)x; } printf("%d %d ", Loc::q(), x); delete new D0(0); D0 *pd = new D0[2]{0, 0}; delete[] pd; try { new D0(2); } catch (int e) { printf("%d\n", e); }
  return 0;
}
