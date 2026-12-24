/* ci-run verdict: exit 0. gcc gives a bit-field narrower than its declared type a type of its own of as many bits (c-decl.cc's
   finish_struct), or the standard type of that width: the 40 bits of `unsigned long long b : 40` in `~s.b`, `(s.b - 3) * 2`,
   `(0, s.b) - 3`, `one ? -1 : s.b`, a `case -1`, `typeof(s.b + 0)`. ci did so for an operand that is the field itself and lost it in
   every result (c-silent-4-1223). Each expression's type by _Generic, its size and value; the lines are gcc 15.2's own run's.
   Checks itself. */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
static const char *const want[] = {
  "s.b                          other   2", "+s.b                         other   size 8  2", "s.b + 0                      other   size 8  2",
  "-s.b                         other   size 8  fffffffffe", "~s.b                         other   size 8  fffffffffd",
  "s.i + 0                      other   size 8  fffffffffffffffb", "s.l + 0                      other   size 8  3",
  "s.w + 0                      ullong  size 8  4", "s.u33 + s.b                  other   size 8  7",
  "s.u20 - 7                    int     size 4  ffffffffffffffff", "s.q - 8                      ub60    size 8  fffffffffffffff",
  "s.x + 0                      other   size 16  fffffffffffffff8", "s.y - 10                     other   size 16  ffffffffffffffff",
  "s.e - 1                      other   size 8  ffffffff", "s.o - 2                      int     size 4  ffffffffffffffff",
  "!s.b                         int     size 4  0", "s.b - 3                      other   size 8  ffffffffff",
  "s.b - 3u                     other   size 8  ffffffffff", "s.b - 3l                     long    size 8  ffffffffffffffff",
  "s.b - 3ll                    llong   size 8  ffffffffffffffff", "s.b - 3ull                   ullong  size 8  ffffffffffffffff",
  "s.i - 3u                     other   size 8  fffffffffffffff8", "s.b - (unsigned _BitInt(40))3 other   size 8  ffffffffff",
  "s.b - (_BitInt(40))3         other   size 8  ffffffffff", "s.b - (unsigned _BitInt(50))3 other   size 8  3ffffffffffff",
  "s.b - (unsigned _BitInt(33))3 other   size 8  ffffffffff", "s.b + s.i                    other   size 8  fffffffffd",
  "s.i + s.b                    other   size 8  fffffffffd", "s.b << 39                    other   size 8  0",
  "s.b << 45 % 40               other   size 8  40", "1 << s.b                     int     size 4  4",
  "s.i >> 1                     other   size 8  fffffffffffffffd", "(s.b = 5)                    other   size 8  5",
  "(s.b = 5) - 9                other   size 8  fffffffffc", "s.b += 1                     other   size 8  6",
  "(s.b -= 9) + 0               other   size 8  fffffffffd", "s.b++                        other   size 8  fffffffffd",
  "s.b++ - 9                    other   size 8  fffffffff5", "++s.b                        other   size 8  0",
  "--s.b - 9                    other   size 8  fffffffff6", "one ? s.b : 0                other   size 8  2",
  "one ? s.b - 3 : 0            other   size 8  ffffffffff", "one ? -1 : s.b               other   size 8  ffffffffff",
  "one ? s.b : -1l              long    size 8  2", "one ? s.b : s.i              other   size 8  2", "(0, s.b)                     other   size 8  2",
  "(0, s.b) - 3                 other   size 8  ffffffffff", "({ s.b; })                   other   size 8  2",
  "({ s.b; }) - 3               other   size 8  ffffffffff", "({ s.b - 3; })               other   size 8  ffffffffff",
  "(s.b)                        other   2", "(s.b) - 3                    other   size 8  ffffffffff",
  "p->b - 3                     other   size 8  ffffffffff", "(typeof(s.b + 0))-1          other   size 8  ffffffffff",
  "s.b ?: -1                    other   size 8  2", "s.b - 3 ?: 1                 other   size 8  ffffffffff",
  "t                            other   size 8  ffffffffff", "t + 1                        other   size 8  0",
  "t - 1                        other   size 8  fffffffffe", "t + 1u                       other   size 8  0",
  "t + 1l                       long    size 8  10000000000", "*tp + 1                      other   size 8  0",
  "t                            other   size 8  1", "t                            other   size 8  0",
  "t                            other   size 8  ffffffffff", "ar[0] + 1                    other   size 8  0",
  "sizeof ar                    ulong   size 8  10", "_Alignof(typeof(t))          ulong   size 8  8",
  "z                            other   size 8  ffffffffff", "z + 5                        other   size 8  4",
  "y                            other   size 8  2", "y - 3                        other   size 8  ffffffffff",
  "cz + 5                       other   size 8  4", "__builtin_choose_expr(1, s.b - 3, 0) other   size 8  ffffffffff",
  "_Generic(s.b - 3, default: s.b - 3) + 5 other   size 8  4", "s.b == -1                    int     size 4  0",
  "(s.b = -1) == -1             int     size 4  1", "s.b - 3 == -1                int     size 4  1", "s.b - 3 > 0xffffffffffull    int     size 4  0",
  "s.b - 3 == 0xffffffffffull   int     size 4  1", "s.i - 6 < s.b                int     size 4  0", "s.i < 1u                     int     size 4  1",
  "va ffffffffff 7", "va ffffffffff 8", "pf ffffffffff ffffffffff", "lf(s.b - 3)                  long    size 8  ffffffffff",
  "1.09951e+12 1.09951e+12", "(int)(s.b - 3)               int     size 4  ffffffffffffffff", "(S)(s.b - 3)                 llong   size 8  ffffffffff",
  "(_Bool)(s.b - 2)             other   size 1  0", "(unsigned _BitInt(39))(s.b - 3) other   size 8  7fffffffff",
  "(U)(char)(s.b - 3)           ullong  size 8  ffffffffffffffff", "big                          ullong  size 8  10000000000",
  "si                           int     size 4  0", "si                           int     size 4  ffffffffffffffff", "1.09951e+12",
  "s.i                          other   ffffffffffffffff", "s.b                          other   fffffffffe",
  "__builtin_add_overflow(s.b, 5, &r) other   size 1  0", "r                            ullong  size 8  10000000003",
  "__builtin_add_overflow_p(s.b, 1, (U)0) other   size 1  0", "__builtin_popcountll(s.b - s.b - 1) int     size 4  28",
  "__builtin_clzll(s.b)         int     size 4  18", "__builtin_clzg(s.b)          int     size 4  0", "__builtin_clzg(s.b + 0)      int     size 4  0",
  "__builtin_popcountg(s.b + 0) int     size 4  27", "__builtin_types_compatible_p(typeof(s.b + 0), U) int     size 4  0",
  "__builtin_types_compatible_p(typeof(s.b + 0), typeof(s.b + 1)) int     size 4  1",
  "__builtin_types_compatible_p(typeof(s.b + 0), typeof(s.l + 1)) int     size 4  1", "arr[s.b]                     ullong  size 8  c",
  "*(arr + s.b)                 ullong  size 8  c", "*(arr + 3 - (s.b - 1))       ullong  size 8  c", "arr[s.b - 3 + 2]             ullong  size 8  b",
  "(long)((char *)0 + (s.b - 3)) long    size 8  ffffffffff", "(long)(void *)(s.b - 3)      long    size 8  ffffffffff", "case -1", "wrapped 2",
  "k                            other   size 8  fffffffffe", "s.b - 3 && 1                 int     size 4  1",
  "s.x << 1                     other   size 16  fffffffffffffff0", "s.x * s.x                    other   size 16  40",
  "s.y << 99                    other   size 16  0", "s.y * 2                      other   size 16  12",
  "(U)(s.y - 10 >> 90)          ullong  size 8  3ff", "s.y + s.x                    other   size 16  1",
  "s.y + (unsigned __int128)1   u128    size 16  a", "s.u33 * s.y                  other   size 16  2d", "4 4", "4 4", "3 4", "1 9", "4 8", "4 9",
  "4 7", "2 8", "2 9", "2 7", "2 8", "2 9", "1", "-(0, s.u20)                  int     size 4  fffffffffffffff7",
  "~(0, s.u20)                  int     size 4  fffffffffffffff6", "(0, s.u20) << 18             int     size 4  240000",
  "(0, s.u20) - (0, s.u20) - 1  int     size 4  ffffffffffffffff", "+(0, s.u20)                  int     size 4  9",
  "-(s.u20 = 7)                 int     size 4  fffffffffffffff9", "~({ s.u20; })                int     size 4  fffffffffffffff8",
  "s.b - (unsigned _BitInt(40))3 other   size 8  ffffffffff", "(unsigned _BitInt(40))3 - s.b other   size 8  1",
  "_Generic(s.b + (unsigned _BitInt(40))1, unsigned _BitInt(40): 1, default: 0) int     size 4  0",
  "_Generic((unsigned _BitInt(40))1 + s.b, unsigned _BitInt(40): 1, default: 0) int     size 4  0",
};
static int line, bad;
static void out(const char *f, ...) { char b[300]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
  const char *w = line < (int)(sizeof want / sizeof *want) ? want[line] : ""; line++;
  if (strcmp(b, w)) { bad++; printf("%d: %s, not %s\n", line, b, w); } }
typedef unsigned long long U; typedef long long S;
struct s { U b:40; S i:40; unsigned long l:40; U w:64; U u33:33; U u20:20; unsigned _BitInt(60) q:40; __int128 x:70; unsigned __int128 y:100; enum e { A = 0x100000000 } e:40; _Bool o:1; };
#define G(x) _Generic((x), int:"int", unsigned:"uint", long:"long", unsigned long:"ulong", long long:"llong", unsigned long long:"ullong", _BitInt(40):"b40", unsigned _BitInt(40):"ub40", unsigned _BitInt(60):"ub60", __int128:"i128", unsigned __int128:"u128", default:"other")
#define P(x) out("%-28s %-7s size %d  %llx", #x, G(x), (int)sizeof(typeof(x)), (U)(x))
#define Q(x) out("%-28s %-7s %llx", #x, G(x), (U)(x))
int va(int n, ...) { va_list a; va_start(a, n); U u = va_arg(a, U); int k = va_arg(a, int); va_end(a); out("va %llx %d", u, k); return 0; }
long lf(long x) { return x; } double df(double x) { return x; }
static int f(struct s *p, int n) { p->b = 2; switch (p->b - n) { case -1: return 1; case -9 ... -5: return 2; case 0: return 3; default: return 4; } }
static int g(struct s *p, int n) { p->b = 2; if (n > 3) goto in;
  switch (p->b - n) { case -1: for (;;) { n--; if (n < 0) return 10 + n; case 5: in: n -= 2; } default: return 4; } }
static int h(struct s *p) { switch (p->i + p->b) { case -3: return 1; default: return 0; } }
int main(void) { struct s s = {2, -5, 3, 4, 5, 6, 7, -8, 9, A, 1}; struct s *p = &s; volatile int one = 1;
 Q(s.b); P(+s.b); P(s.b + 0); P(-s.b); P(~s.b); P(s.i + 0); P(s.l + 0); P(s.w + 0); P(s.u33 + s.b); P(s.u20 - 7); P(s.q - 8); P(s.x + 0); P(s.y - 10); P(s.e - 1); P(s.o - 2); P(!s.b);
 P(s.b - 3); P(s.b - 3u); P(s.b - 3l); P(s.b - 3ll); P(s.b - 3ull); P(s.i - 3u); P(s.b - (unsigned _BitInt(40))3); P(s.b - (_BitInt(40))3); P(s.b - (unsigned _BitInt(50))3); P(s.b - (unsigned _BitInt(33))3); P(s.b + s.i); P(s.i + s.b);
 P(s.b << 39); P(s.b << 45 % 40); P(1 << s.b); P(s.i >> 1); P((s.b = 5)); P((s.b = 5) - 9); P(s.b += 1); P((s.b -= 9) + 0); P(s.b++); P(s.b++ - 9); P(++s.b); P(--s.b - 9); s.b = 2;
 P(one ? s.b : 0); P(one ? s.b - 3 : 0); P(one ? -1 : s.b); P(one ? s.b : -1l); P(one ? s.b : s.i); P((0, s.b)); P((0, s.b) - 3); P(({ s.b; })); P(({ s.b; }) - 3); P(({ s.b - 3; })); Q((s.b)); P((s.b) - 3); P(p->b - 3); P((typeof(s.b + 0))-1); P(s.b ?: -1); P(s.b - 3 ?: 1);
 typeof(s.b + 0) t = -1; P(t); P(t + 1); P(t - 1); P(t + 1u); P(t + 1l); typeof(t) *tp = &t; P(*tp + 1); *tp += 2; P(t); t = -1; t++; P(t); t--; P(t); typeof(t) ar[2] = {-1, 2}; P(ar[0] + 1); P(sizeof ar); P(_Alignof(typeof(t)));
 __auto_type z = s.b - 3; P(z); P(z + 5); auto y = s.b; P(y); P(y - 3); const auto cz = s.b - 3; P(cz + 5);
 P(__builtin_choose_expr(1, s.b - 3, 0)); P(_Generic(s.b - 3, default: s.b - 3) + 5); P(s.b == -1); P((s.b = -1) == -1); s.b = 2; P(s.b - 3 == -1); P(s.b - 3 > 0xffffffffffull); P(s.b - 3 == 0xffffffffffull); P(s.i - 6 < s.b); P(s.i < 1u);
 va(0, s.b - 3, 7); va(0, s.b - 3, 8); out("pf %llx %lx", s.b - 3, s.l - 4); P(lf(s.b - 3)); out("%g %g", df(s.b - 3), (float)(s.b - 3) + 1.5); P((int)(s.b - 3)); P((S)(s.b - 3)); P((_Bool)(s.b - 2)); P((unsigned _BitInt(39))(s.b - 3)); P((U)(char)(s.b - 3));
 U big = 1; big += s.b - 3; P(big); int si = 1; si += s.b - 3; P(si); si = 1; si *= s.b - 3; P(si); double dd = 1; dd += s.b - 3; out("%g", dd); s.i = s.b - 3; Q(s.i); s.b = s.i - 1; Q(s.b);
 U r; P(__builtin_add_overflow(s.b, 5, &r)); P(r); P(__builtin_add_overflow_p(s.b, 1, (U)0)); P(__builtin_popcountll(s.b - s.b - 1)); P(__builtin_clzll(s.b)); P(__builtin_clzg(s.b)); P(__builtin_clzg(s.b + 0)); P(__builtin_popcountg(s.b + 0)); P(__builtin_types_compatible_p(typeof(s.b + 0), U)); P(__builtin_types_compatible_p(typeof(s.b + 0), typeof(s.b + 1))); P(__builtin_types_compatible_p(typeof(s.b + 0), typeof(s.l + 1)));
 U arr[4] = {10, 11, 12, 13}; s.b = 2; P(arr[s.b]); P(*(arr + s.b)); P(*(arr + 3 - (s.b - 1))); P(arr[s.b - 3 + 2]); P((long)((char *)0 + (s.b - 3))); P((long)(void *)(s.b - 3));
 switch (s.b - 3) { case -1: out("case -1"); break; default: out("default"); } switch (s.b) { case 0x10000000002ull: out("wrapped 2"); break; case 3: out("3"); break; default: out("default"); }
 for (typeof(s.b + 0) k = -2, n = 0; k + 1 != 0 && n < 5; k++, n++) P(k); while (s.b - 2) out("no"); if (s.b - 3 + 1) out("yes"); P(s.b - 3 && 1);
 P(s.x << 1); P(s.x * s.x); P(s.y << 99); P(s.y * 2); P((U)(s.y - 10 >> 90)); P(s.y + s.x); P(s.y + (unsigned __int128)1); P(s.u33 * s.y);
 for (int n = 0; n < 12; n++) out("%d %d", f(&s, n), g(&s, n)); s.i = -5; out("%d", h(&s));
 s.u20 = 9; P(-(0, s.u20)); P(~(0, s.u20)); P((0, s.u20) << 18); P((0, s.u20) - (0, s.u20) - 1); P(+(0, s.u20)); P(-(s.u20 = 7)); P(~({ s.u20; }));
 P(s.b - (unsigned _BitInt(40))3); P((unsigned _BitInt(40))3 - s.b); P(_Generic(s.b + (unsigned _BitInt(40))1, unsigned _BitInt(40): 1, default: 0)); P(_Generic((unsigned _BitInt(40))1 + s.b, unsigned _BitInt(40): 1, default: 0));
 return bad ? 1 : 0; }
