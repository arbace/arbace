/* Arithmetic on bit-fields wider than int (doc/core/SPEC.md §15.28; c2r-left-2-1223): gcc gives such a field a type of its own
   width, so an operation of one and a narrower operand, or of two, is computed at the greater width. Every line is gcc 15.2's.
   Not here, since ci, which this fixture's run is held to, computes them at the declared type (c2r has gcc's): an operation on
   the result of another where its type shows, `(s.b - 3) * 2`, `p->b - 8 + 8`, `(l + s.b) / 2` of a long l; `~s.b`; one after a
   comma, in a statement expression or in an arm of ?:; `case -1` of an unsigned field: c2r-nbit-nested.c. The last lines are repr/rust's: a cast at the right end of the left operand of < and <<, which rustc reads as
   the start of generic arguments. Control nbit-wide. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
typedef unsigned long long U; typedef long long S;
struct s { U a : 2; U b : 40; U c : 22; S i : 40; U u33 : 33; U u41 : 41; S i50 : 50; unsigned long l : 63; };
#define P(x) printf("%s %llx\n", #x, (U)(x))
#define C(x) printf("%s %d\n", #x, (x) != 0)
#define D(x) printf("%s %g\n", #x, (double)(x))
static struct s g = {1, 2, 3, -5, 0x1ffffffffULL, 7, -9, 1};
static U id(U x) { return x; }
int main(void) {
  volatile int one = 1, eight = 8, m1 = -1; volatile unsigned u7 = 7, umax = 0xffffffffu; volatile U big = 0x123456789abcdefULL;
  struct s s = g, *p = &s; int x; unsigned w; U q; long l = 7; double d;
  P(s.b - 8); P(s.b - eight); P((U)(s.b - 8) + 8); P(-s.b); P(+s.b); P(-s.i); P(~s.i);
  P(s.u33 + 1); P(s.u33 + one); P(s.u33 * s.u33); P(s.u33 * s.u41); P(s.u33 + s.b); P(s.b - s.u41); P(s.u33 << 3); P(s.u33 << eight >> 4); P(s.b << 39); P(s.i << 2); P(s.i >> 1); P(s.b >> one);
  P(s.b / -1); P(-1 / s.b); P(m1 % s.b); P(s.u33 / m1); P(s.i / 2); P(s.i % 3); P(s.i / s.i50); P(s.b / 3u); P(s.i / u7); P(s.i + umax); P(s.i * m1);
  P(s.b | m1); P(s.b & m1); P(s.b ^ m1); P(s.i | 0x10); P(s.i ^ s.b); P(s.b & umax);
  C(s.b - 8 > 0); C(s.b - 3 < 0); C(m1 == s.b); C(m1 > s.b); C((s.b = 0xffffffffffULL) == m1); C(s.b == -1); C(s.i < s.b); C(s.i < u7); C(s.i > s.i50); C(s.b + 1); C(!(s.b + 1)); C(s.b + 1 == 0); C(s.u33 + 1 || 0);
  s.b = 2;
  P(s.b - big); P(big - s.b); P(s.b + 1ull); P(s.i + 1ll); P(s.b * 3l); P(big / s.i); P(s.l * 4); P(s.l - 2);
  P(id(s.b - 3)); P((s.b - 3) / 2); P((s.b - 3) >> 1); P((s.b - 3) % 10);
  P(one ? s.b - 3 : 0); P(one ? s.b : 5); P((s.b = -1) + 1); P((s.b += 3) - 3); s.b = 2;
  x = -6; x /= s.b; printf("x/= %d\n", x); x = -6; x += s.b; printf("x+= %d\n", x); x = -6; x %= s.u33; printf("x%%= %d\n", x); w = 5; w -= s.b; printf("w-= %u\n", w); x = 40; x >>= s.b; printf("x>>= %d\n", x);
  d = 0; d -= l - s.b; D(d); P(s.i + s.u33); D(s.i + s.u33); C(s.i + s.u33 < 0); P((s.i + s.u33) / 3); P((__int128)(l - s.b) >> 64); P((__int128)(s.b - 3) >> 32); P((U)(l - s.b)); D((float)(l - s.b)); P((int)(s.b - 3)); P((_Bool)(s.b - 2));
  l = -7; P(l / s.b); P(l % s.b); C(l < s.b); C(l > s.b); P(l / s.u33); P(s.b / l); C((U)l < s.b); P((U)l / s.b); D(l - s.b); D(s.b * 1.5); D(s.b / 4.f); C(s.b < 1.5); D(one ? s.b - 3 : 2.5); P(one ? l : s.b); s.b *= 1.5; P(s.b); s.b = 2; P("abcdef"[s.b]); P(*("abcdef" + s.b + 1)); P(s.u33 ? 7 : 8); P(s.b && s.i); P(7 << s.b); P(1ull << (s.b + 3)); P((__int128)5 - s.b >> 64); P((short)s.b - 5); P((U)s.b - 5);
  l = -7; l /= s.b; printf("l/= %ld\n", l); q = 5; q -= s.b; q -= s.b; q -= s.b; printf("q-= %llx\n", q); d = 1; d -= s.b; printf("d-= %g %g\n", d, (double)(s.b - 3));
  P(s.b /= -1); s.b = 100; P(s.b %= -7); s.b = 100; P(s.b >>= 2); P(s.b <<= 38); P(s.b *= m1); P(s.b |= m1); P(s.b ^= 1); P(s.b &= m1); P(++s.b); P(s.b++); P(s.b--); P(--s.b); P(s.b - 1); P(s.i /= 2); P(s.i /= u7); P(s.i -= 9); P(--s.u33); P(s.u33 += 2);
  s.b = 0xffffffffffULL; switch (s.b) { case 0xffffffffffULL: puts("switch u40 max"); break; default: puts("switch other"); }
  switch (s.b + 1) { case 0: puts("switch 0"); break; default: puts("switch other"); }
  for (x = 0; x < 3; x++) { s.b += s.b + x; P(s.b - x); }
  if (s.b - s.b) puts("if"); else puts("else"); while (s.u33 - s.u33) puts("never");
  { enum E : unsigned long { A }; struct { enum E e : 40; } t = {2}; t.e += eight - 8; P(t.e - 8); C(t.e - 8 > 0x10000000000ull); }
  C((big ^ (U)u7) < big); P((big + (U)u7) << 3); P(big << (U)one << 2); C((u7 ^ (U)one << 1) < (U)umax);
  printf("sz %d %lx %llx\n", (int)sizeof(id(s.b)), (unsigned long)(s.b + 7), (U)(int)(s.b - 1));
  return 0;
}
