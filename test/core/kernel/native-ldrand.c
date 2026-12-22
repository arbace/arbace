/* The native back end's wide class by random operands (cr12-x87-1222, doc/core/BACKEND-PILOT.md §24): long double's + - * /,
   its conversions to double, float and the integers and back, its compares, and 128-bit and 200-bit integers' operations,
   each result and the floating flags it raised mixed into its line's own hash, so a line names what differs. The operands are
   a fixed generator's, half of them drawn near the edges: equal or neighbouring exponents, the ends of x87's, double's and
   float's ranges, significands of few bits or all ones, zeros, infinities, quiet and signaling NaNs, denormals and
   pseudo-denormals. x87's unsupported encodings (an exponent not 0 with the integer bit 0) are only the line
   "unsupported"'s, arithmetic's alone: compared or converted they are native-x87u's. Built as native-ldconv is; the
   judge is the evaluator and native-ldrand.out. */
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
int __fesetround(int);
typedef unsigned long u64;
typedef unsigned __int128 u128;
typedef unsigned _BitInt(200) u200;
typedef _BitInt(200) i200;
static u64 h, s = 0x9e3779b97f4a7c15ul;
static void mix(u64 v) { h = (h ^ v) * 1099511628211ul; h ^= h >> 29; }
static u64 rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s * 0x2545f4914f6cdd1dul; }
static void say(const char *tag) {
  char b[64]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(h >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
  h = 1469598103934665603ul;
}
union L { long double l; u64 m[2]; };
union D { double d; u64 u; };
union F { float f; unsigned u; };
/* a significand: random, few bits, or all ones but few */
static u64 sig(void) {
  u64 r = rnd(), m = rnd();
  switch (r & 7) {
  case 0: m = 1ul << (r >> 8 & 63); break;
  case 1: m = -(1ul << (r >> 8 & 63)); break;
  case 2: m = 0; break;
  case 3: m = ~0ul >> (r >> 8 & 63); break;
  case 4: m = 1ul << (r >> 8 & 63) | 1ul << (r >> 16 & 63); break;
  }
  return m;
}
static int near;   /* the last exponent drawn */
static long double ld(void) {
  static const short at[] = { 1, 63, 0x3f81, 0x3f6a, 0x3c01, 0x3bcd, 0x407e, 0x43fe, 0x3fff, 0x403e, 0x7ffe, 0x401e };
  union L u; u64 r = rnd(), m = sig() | 1ul << 63; int e;
  switch (r & 15) {
  case 0: case 1: case 2: e = (int)(r >> 8 & 0x7fff); break;
  case 3: case 4: case 5: case 6: e = near + (int)(r >> 8 & 3) - 1; break;
  case 7: case 8: e = near + (int)(r >> 8 & 127) - 64; break;
  case 9: case 10: case 11: case 12: e = at[(r >> 8) % 12] + (int)(r >> 16 & 7) - 3; break;
  case 13: e = 0; if (r >> 8 & 3) m = sig(); break;
  case 14: e = 0x7fff; if (r >> 8 & 1) m = 1ul << 63; break;
  default: e = 0x3fff + (int)(r >> 8 & 127) - 64; break;
  }
  if (e < 0) e = 0;
  if (e > 0x7fff) e = 0x7fff;
  near = e;
  u.m[0] = m; u.m[1] = (u64)e | (r >> 40 & 1) << 15;
  return u.l;
}
static void mixl(long double x, int f) { union L u; u.m[1] = 0; u.l = x; mix(u.m[0]); mix((u.m[1] & 0xffff) | (u64)f << 16); }
static void arith(int n) {
  static const char *const tag[] = { "add", "sub", "mul", "div" };
  for (int op = 0; op < 4; op++) {
    for (int m = 0; m < 4; m++) {
      __fesetround(m << 10);
      for (int i = 0; i < n; i++) {
        long double a = ld(), b = ld(), c;
        feclearexcept(63);
        switch (op) { case 0: c = a + b; break; case 1: c = a - b; break; case 2: c = a * b; break; default: c = a / b; }
        mixl(c, fetestexcept(63));
      }
    }
    __fesetround(0);
    say(tag[op]);
  }
}
/* the results at the edge of the normal range, where crt finds a result tiny before its rounding: a product whose exponents'
   sum leaves the smallest normal number's place, of significands near all ones */
static void tiny(int n) {
  for (int m = 0; m < 4; m++) {
    __fesetround(m << 10);
    for (int i = 0; i < n; i++) {
      union L a, b; u64 r = rnd();
      a.m[0] = ~0ul << (r & 1) & ~(r >> 8 & 1); a.m[1] = 0x2000; b.m[0] = (r >> 2 & 1) ? 1ul << 63 | (r >> 16 & 3) : ~0ul - (r >> 16 & 3); b.m[1] = 0x1ffe + (r >> 4 & 1);
      feclearexcept(63); long double c = a.l * b.l; mixl(c, fetestexcept(63));
      /* the smallest normal double's and float's */
      a.m[0] = ~0ul << (r >> 20 & 63); a.m[1] = 0x3c00 | (r >> 5 & 1) << 15;
      feclearexcept(63); union D d; d.d = (double)a.l; mix(d.u ^ (u64)fetestexcept(63) << 32);
      a.m[1] = 0x3f80 | (r >> 5 & 1) << 15;
      feclearexcept(63); union F f; f.f = (float)a.l; mix(f.u | (u64)fetestexcept(63) << 32);
    }
  }
  __fesetround(0);
  say("tiny");
}
static void unsupported(int n) {
  for (int i = 0; i < n; i++) {
    union L a, b; a.l = ld(); b.l = ld();
    if (i & 1) a.m[0] &= ~0ul >> 1; else b.m[0] &= ~0ul >> 1;
    feclearexcept(63); mixl(a.l + b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l - b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l * b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l / b.l, fetestexcept(63));
  }
  say("unsupported");
}
/* two NaNs, half of one significand (of either sign: crt takes the first for + and *, the second for - and /) */
static void nans(int n) {
  for (int i = 0; i < n; i++) {
    union L a, b; u64 r = rnd();
    a.m[0] = sig() | 1ul << 63 | 1; b.m[0] = r & 4 ? sig() | 1ul << 63 | 2 : a.m[0]; a.m[1] = 0x7fff | (r & 1) << 15; b.m[1] = 0x7fff | (r >> 1 & 1) << 15;
    feclearexcept(63); mixl(a.l + b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l - b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l * b.l, fetestexcept(63));
    feclearexcept(63); mixl(a.l / b.l, fetestexcept(63));
  }
  say("nans");
}
static void compare(int n) {
  for (int i = 0; i < n; i++) {
    long double a = ld(), b = i % 7 == 0 ? a : i % 7 == 1 ? -a : ld();
    unsigned r = 0, f = 0;
    feclearexcept(63); r |= a == b; f |= fetestexcept(63);
    feclearexcept(63); r |= (a != b) << 1; f |= fetestexcept(63) << 6;
    feclearexcept(63); r |= (a < b) << 2; f |= fetestexcept(63) << 12;
    feclearexcept(63); r |= (a <= b) << 3 | (a > b) << 4 | (a >= b) << 5; f |= fetestexcept(63) << 18;
    r |= !a << 6 | (a ? 1 : 0) << 7;
    mix(r | (u64)f << 8);
  }
  say("compare");
}
static void narrow(int n) {
  for (int m = 0; m < 4; m++) {
    __fesetround(m << 10);
    for (int i = 0; i < n; i++) {
      long double x = ld(); union D d; union F f;
      feclearexcept(63); d.d = (double)x; int fd = fetestexcept(63);
      feclearexcept(63); f.f = (float)x; int ff = fetestexcept(63);
      mix(d.u); mix(f.u | (u64)(fd | ff << 6) << 32);
    }
  }
  __fesetround(0);
  say("narrow");
}
static void widen(int n) {
  for (int i = 0; i < n; i++) {
    union D d; union F f; u64 r = rnd();
    d.u = sig() >> 12 | (r & 3 ? r << 52 : (r >> 2 & 1 ? 0x7fful : 0) << 52) | r >> 3 << 63;
    f.u = (unsigned)(sig() >> 41) | (unsigned)(r >> 8 & 3 ? r >> 16 & 511 : 0xff) << 23;
    feclearexcept(63); long double x = d.d; mixl(x, fetestexcept(63));
    feclearexcept(63); x = f.f; mixl(x, fetestexcept(63));
    mixl((long double)(long)sig(), 0); mixl((long double)sig(), 0); mixl((long double)(int)sig(), 0); mixl((long double)(unsigned)sig(), 0);
  }
  say("widen");
}
static void fix(int n) {
  for (int i = 0; i < n; i++) {
    long double x = ld(); union L u; u.m[0] = sig() | 1ul << 63; u.m[1] = 0x3ffd + rnd() % 70 | (rnd() & 1) << 15;
    if (i & 3) x = u.l;
    mix((u64)(long)x); mix((u64)x); mix((u64)(int)x); mix((u64)(unsigned)x);
    mix((u64)(short)x); mix((u64)(unsigned short)x); mix((u64)(signed char)x); mix((u64)(unsigned char)x); mix((u64)(_Bool)x);
  }
  say("fix");
}
static u128 r128(void) { u64 r = rnd(); u128 x = (u128)sig() << 64 | sig(); if (!(r & 3)) x >>= r >> 8 & 127; if (!(r >> 2 & 3)) x = -x; return x; }
static void mixq(u128 x) { mix((u64)x); mix((u64)(x >> 64)); }
static void int128(int n) {
  for (int i = 0; i < n; i++) {
    u128 a = r128(), b = r128(); __int128 c = (__int128)a, d = (__int128)b; int k = (int)(rnd() & 127);
    if (i % 5 == 0) b = a, d = c;
    mixq(a + b); mixq(a - b); mixq(a * b); mixq(-a); mixq(~a); mixq(a & b); mixq(a | b); mixq(a ^ b);
    mixq(a << k); mixq(a >> k); mixq((u128)(c >> k));
    mix((u64)(a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | (c < d) << 6 | (c <= d) << 7
        | (c > d) << 8 | (c >= d) << 9 | (!a) << 10 | (a ? 1 : 0) << 11);
    mixq((u128)(long)a); mixq((u64)a);
  }
  say("int128");
}
static void div128(int n) {
  for (int i = 0; i < n; i++) {
    u128 a = r128(), b = r128(); if (i % 3 == 0) b >>= 64; if (i % 7 == 0) a = b * (rnd() >> (i & 63)) - (i & 1); if (!b) b = 1;
    __int128 c = (__int128)a, d = (__int128)b;
    mixq(a / b); mixq(a % b);
    if (d != -1) { mixq((u128)(c / d)); mixq((u128)(c % d)); }
  }
  say("div128");
}
static void mix2(u200 x) { mix((u64)x); mix((u64)(x >> 64)); mix((u64)(x >> 128)); mix((u64)(x >> 192)); }
static void int200(int n) {
  for (int i = 0; i < n; i++) {
    u200 a = (u200)r128() << 72 | r128(), b = (u200)r128() << 72 | r128(); i200 c = (i200)a, d = (i200)b; int k = (int)(rnd() % 200);
    if (i % 5 == 0) b = a, d = c;
    mix2(a + b); mix2(a - b); mix2(a * b); mix2(-a); mix2(~a); mix2(a & b); mix2(a | b); mix2(a ^ b);
    mix2(a << k); mix2(a >> k); mix2((u200)(c >> k)); mix2((u200)(c * d)); mix2((u200)(c + d));
    mix((u64)(a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | (c < d) << 6 | (c <= d) << 7
        | (c > d) << 8 | (c >= d) << 9 | (!a) << 10);
    mix2((u200)(i200)(__int128)a); mixq((u128)a); mixq((u128)(__int128)c);
  }
  say("int200");
}
int main(void) {
  h = 1469598103934665603ul;
  arith(400); tiny(100); unsupported(150); nans(60);
  compare(700); narrow(300); widen(500); fix(700);
  int128(300); div128(500); int200(150);
  return 0;
}
