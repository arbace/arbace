/* ci-run verdict: exit 0. C23's enumeration of fixed underlying type bool (enum-bool-1224): a value enters it as a _Bool, 0 when it
   equals 0 and else 1 (6.3.1.2; 6.7.3.3: its compatible type is bool), and not as the byte that holds it. cgo and c2r cut the value to the
   byte everywhere (2 stayed 2, 256 became 0), ci a constant's cast to its low bit. Beside it enumerations of other narrow types, which do cut. */
#include <stdio.h>
#include <string.h>
enum eb : _Bool { F, T };
typedef enum eb eb;
enum uc : unsigned char { UC0, UC1 };
enum sc : signed char { SC0 };
enum us : unsigned short { US0 };
enum later : _Bool;
struct s { eb a; eb b : 1; eb v[2]; unsigned c : 3; eb d : 1; };
union u { eb e; unsigned char c; };
static int bad;
#define IS(x, y) do { long long x_ = (x); if (x_ != (y)) { printf("%d: %s: %lld\n", __LINE__, #x, x_); bad++; } } while (0)
static eb g2 = 2, gd = 0.5, gz = 0, ga[3] = {4, 0, 256}, gp = (eb)8;
static struct s gs = {4, 6, {8, 0.5}, 7, 2};
static int n = 2, z = 0;
static double d = 0.25, dz = -0.0;
static float f = 0.5f;
static long double ld = 0.125L;
static _Complex double cd = 2.0i;
static unsigned long w = 1ul << 40;
static __int128 x128 = (__int128)1 << 100;
static eb ret(int x) { return x; }
static eb retd(double x) { return x; }
static int arg(eb x) { return x + 1; }
static struct s mk(int x) { return (struct s){x, x, {x, x}, x, x}; }
static int sel(eb x) { switch (x) { case F: return 10; case T: return 11; } return 12; }
static int calls;
static int two(void) { calls++; return 2; }
static int kind_b(_Bool *p) { return *p + 1; }

/* where a value enters: an initializer, an assignment, a cast, an argument, a return */
static void enters(void) {
  eb l = n; IS(l + 1, 2);
  l = w; IS(l, 1); l = d; IS(l, 1); l = dz; IS(l, 0); l = f; IS(l, 1); l = ld; IS(l, 1); l = cd; IS(l, 1); l = x128; IS(l, 1); l = z; IS(l, 0);
  l = &n; IS(l, 1); l = (int *)0; IS(l, 0); l = n == 2; IS(l, 1); l = !n; IS(l, 0);
  IS((eb)n + 1, 2); IS((eb)w + 1, 2); IS((eb)d + 1, 2); IS((eb)x128, 1); IS((eb)&n, 1); IS((eb)(n - 2), 0); IS((eb)(n, w), 1);
  IS((eb)2 + 1, 2); IS((eb)256, 1); IS((eb)0.5, 1); IS((eb)-0.0, 0); IS((eb)(1ull << 63), 1); IS((eb)0, 0); IS((enum later)6, 1);
  IS(ret(n) + 1, 2); IS(ret(256), 1); IS(ret(z), 0); IS(retd(d), 1); IS(arg(n), 2); IS(arg(256), 2); IS(arg(0.5), 2);
  int (*fp)(eb) = arg; IS(fp(n), 2); IS(fp(512), 2);
}
/* compound literals, read and changed */
static void literals(void) {
  IS((eb){2} + 1, 2); IS((eb){n} + 1, 2); IS((eb){0.5}, 1); IS((eb){two()} + 1, 2); IS(calls, 1);
  eb *p = &(eb){7}; IS(*p + 1, 2); *p = 256; IS(*p, 1); *p = 0; IS(*p, 0); IS((const eb){512}, 1);
}
/* members, bit-fields, elements */
static void members(void) {
  struct s s = {n, n, {n, w}, n, n}; IS(s.a, 1); IS(s.b, 1); IS(s.v[0], 1); IS(s.v[1], 1); IS(s.c, 2); IS(s.d, 1);
  s.a = 256; s.b = 256; s.v[1] = d; s.d = 0.5; IS(s.a, 1); IS(s.b, 1); IS(s.v[1], 1); IS(s.d, 1);
  s.b = z; s.d = n = 2; IS(s.b, 0); IS(s.d, 1); IS(s.c, 2);
  IS(mk(2).a + 1, 2); IS(mk(256).b, 1); IS(mk(256).v[1], 1); IS(mk(0).d, 0);
  eb a[4] = {n, [2] = 256}; IS(a[0], 1); IS(a[1], 0); IS(a[2], 1); a[n + 1] = w; IS(a[3], 1);
  union u u = {n}; IS(u.c, 1); u.e = 256; IS(u.c, 1);
}
/* objects of static storage */
static void statics(void) {
  IS(g2, 1); IS(gd, 1); IS(gz, 0); IS(ga[0], 1); IS(ga[1], 0); IS(ga[2], 1); IS(gp, 1);
  IS(gs.a, 1); IS(gs.b, 1); IS(gs.v[0], 1); IS(gs.v[1], 1); IS(gs.c, 7); IS(gs.d, 1);
  static eb sl = 4; IS(sl + 1, 2); static struct s ss = {.v = {2, 2}, .d = 1}; IS(ss.v[1], 1); IS(ss.d, 1);
  constexpr eb ce = T; IS(ce, 1);
}
/* updates */
static void updates(void) {
  eb l, a[2] = {0}, *p = &(eb){0}; struct s s = {1};
  l = 0; l |= n; IS(l, 1); l = 1; l += 1; IS(l, 1); l -= 1; IS(l, 0); l -= 1; IS(l, 1); l *= 6; IS(l, 1); l <<= 3; IS(l, 1); l ^= 1; IS(l, 0); l += 256; IS(l, 1);
  l &= 2; IS(l, 0); l += 0.5; IS(l, 1); l /= 2; IS(l, 0); l = 0; l++; IS(l, 1); l++; IS(l, 1); l--; IS(l, 0); l--; IS(l, 1);
  l = 0; IS(++l, 1); IS(l++, 1); IS(--l, 0); IS(l--, 0); IS(l, 1); IS(l += 2, 1); IS((l = 4) + 1, 2);
  s.a++; IS(s.a, 1); s.b = 0; s.b--; IS(s.b, 1); s.b += 2; IS(s.b, 1); a[1] += 2; IS(a[1], 1); *p |= 8; IS(*p, 1);
}
/* qualified ones */
static void qualified(void) {
  volatile eb v = n; IS(v + 1, 2); v = 256; IS(v, 1); v += 2; IS(v, 1); v--; IS(v, 0); const eb k = n; IS(k + 1, 2);
}
static void generic(void) {
  eb l = 1;
  IS(_Generic(l, _Bool: 1, default: 2), 1); IS(_Generic((eb)2, _Bool: 1, default: 2), 1); IS(_Generic(+l, int: 1, default: 2), 1);
}
/* its value's type: an int where C promotes it; its compatible type's place */
static void types(void) {
  eb l = 1;
  IS(sizeof(eb), 1); IS(sizeof(l + l), sizeof(int)); IS(l + l, 2); IS(~l, -2); IS(-l, -1); IS(!l, 0); IS(l << 3, 8);
  _Bool b = n; eb *pb = &b; *pb = 256; IS(b, 1); IS(kind_b(&l), 2); b = l; IS(b, 1); l = b; IS(l, 1);
  typeof(l) tl = n; IS(tl + 1, 2); typeof((eb)0) tc = 256; IS(tc, 1); IS((typeof(l))n + 1, 2); auto au = (eb)n; IS(au + 1, 2);
  char buf[16]; snprintf(buf, sizeof buf, "%d %d", (eb)n, l); IS(strcmp(buf, "1 1"), 0);
}
/* conditions, ?:, a comma, a switch */
static void conditions(void) {
  eb l = 1;
  IS((eb)n ? 5 : 6, 5); IS((n ? (eb)n : F) + 1, 2); IS((eb)n == T, 1); IS(l && (eb)w, 1); IS(((void)0, (eb)n) + 1, 2);
  IS(sel(n), 11); IS(sel(256), 11); IS(sel(z), 10); switch ((eb)n) { case T: break; default: IS(0, 1); } switch ((eb)4) { case 1: break; default: IS(0, 1); }
}
/* enumerations of other narrow types are cut to their width */
static void narrow(void) {
  enum uc uc = 256; IS(uc, 0); uc = 257; IS(uc, 1); uc = w; IS(uc, 0); IS((enum uc)n, 2); IS((enum uc)258, 2); IS((enum uc){n + 256} + 1, 3); uc = 255; uc++; IS(uc, 0); IS((enum uc)0.5, 0);
  enum sc sc = 200; IS(sc, -56); IS((enum sc)255, -1); IS((enum sc){n + 254} - 1, -1); sc = 127; sc += 1; IS(sc, -128);
  enum us us = 65536 + 7; IS(us, 7); IS((enum us)-1, 65535); us = 65535; us += 2; IS(us, 1); IS((enum us){65538}, 2);
  switch ((enum uc)258) { case 2: break; default: IS(0, 1); }
}
int main(void) {
  enters(); literals(); members(); statics(); updates(); qualified(); types(); generic(); conditions(); narrow();
  printf("%d wrong\n", bad);
  return bad != 0;
}
