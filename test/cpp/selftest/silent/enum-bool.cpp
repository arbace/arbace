// C++'s `enum E : bool` (cpp-enum-bool-1224): a value is first converted to bool, [expr.static.cast]/10 with CWG 2338, so (E)2 and (E)256 are
// true. The output is clang++ 23.1.5's (-O0 and -O2); g++ 15.2 keeps the low bit, as Arbace did ((E)256 0, though a constant one was 1),
// and refuses the static_asserts. A floating value is truncated, as both do ((E)0.5 is F); from 2 on it is undefined, so none is here.
extern "C" int printf(const char *, ...);
enum E : bool { F, T }; enum class C : bool { no, yes };
int n = 3, h = 256; long long w = 1ll << 40; __int128 q = (__int128)1 << 80; enum G : int {}; G g = (G)4; double d = 0.5; int *np = &n;
static E cast(int v) { return (E)v; }
static C scast(int v) { return static_cast<C>(v); }
static E list(bool b) { return E{b}; }
struct S { E e; C c; E b : 1; C k : 1; };
static void enters() {
  printf("%d %d %d %d\n", cast(n), cast(h), cast(0), cast(-256));
  printf("%d %d %d\n", (int)scast(n), (int)scast(h), (int)scast(0));
  printf("%d %d %d %d\n", (E)2, (E)256, (int)(C)2, (int)static_cast<C>(256));
  printf("%d %d %d\n", (E)d, (E)0.25, (int)static_cast<C>(d));
  printf("%d %d\n", (int)E(n), (int)C(h));
  printf("%d %d\n", (int)C{true}, (int)list(n));
  S s = {(E)n, (C)h, (E)h, (C)n}; printf("%d %d %d %d\n", (int)s.e, (int)s.c, (int)s.b, (int)s.k);
  E a[3] = {(E)n, (E)h}; printf("%d %d %d\n", a[0], a[1], a[2]);
  E x = T; x = (E)h; printf("%d %d\n", x, x + 1); x = (E)(x + n); printf("%d\n", x);
  printf("%d %d %d %d\n", (E)w, (E)q, (E)g, (E)(C)h); printf("%d %d %d\n", (E)'\x80', (E)h, (E)(unsigned char)h);
  bool b = x; printf("%d %d %d %d\n", b, x == T, !x, (int)sizeof x);
}
constexpr E k1 = (E)2, k2 = (E)256; constexpr C k3 = static_cast<C>(6);
static_assert(k1 == T && k2 == T && k3 == C::yes); static_assert((int)k2 == 1);
constexpr E fold(int v) { return (E)v; }
static_assert(fold(4) == T && fold(0) == F);
E g1 = (E)512, g2 = (E)n; C g3 = (C)n;
template <class T> T to(int v) { return static_cast<T>(v); }
template <E e> int nt() { return e; }
static int o(int) { return 1; } static int o(bool) { return 2; }
static int sw(E e) { switch (e) { case F: return 10; case T: return 20; } return 30; }
static void floats() { double v[] = {0.5, 1.0, -0.25, 0.0}; for (double x : v) printf("%d", (E)x); printf(" %d %d\n", (E)0.5, (E)1.5f); }
constexpr E half = (E)0.5; static_assert(half == F);
int main() {
  enters(); floats();
  printf("%d %d %d\n", k1, k2, (int)k3);
  printf("%d %d %d\n", g1, g2, (int)g3);
  printf("%d %d %d\n", to<E>(256), (int)to<C>(n), to<bool>(256));
  printf("%d %d\n", nt<(E)2>(), nt<(E)0>());
  printf("%d %d\n", o(g1), o((bool)g2));
  printf("%d %d %d\n", sw((E)n), sw((E)256), sw((E)0));
  C c = C::no; C &r = c; r = (C)256; printf("%d\n", (int)c);
  printf("%d\n", (int)(__underlying_type(E))g2);
  E e = n ? (E)n : F; printf("%d\n", e); printf("%d\n", e == (E)8 ? 1 : 0);
  auto l = [](int v) { return (E)v; }; printf("%d\n", l(256));
}
