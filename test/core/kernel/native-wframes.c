/* Wide parameters and results in natively called frames (queue 819, CR12-P36 (b), doc/core/BACKEND-PILOT.md §20), review
   819's probe p2.c, committed: a C program built without musl with C17's unprototyped calls (CI_NO_MUSL=1 bin/ci nodes
   -std=c17) into native-wframes.nodes, raised into native-wframes.core (arbace.kernel.cstruct/flat-text, unit name
   native-wframes); its output through write(2). argv[1]: none or '-', every part once (native-wframes.out, the evaluator's
   output, status 0); 'L' N: the leak loop N thousand times (a longjmp out of a natively called frame's wide step: j2 calls
   jumper through a pointer with a long double, jumper longjmps; review 819's M1: wfr kept one entry a longjmp); 'R' N: the
   reuse loop N thousand times. bin/core-kernel native-sample runs the parts and L 120 (its live heap bounded). */
long __syscall3(long, long, long, long);
typedef long sjbuf[8];
int setjmp(sjbuf);
void longjmp(sjbuf, int);
static void say(const char *tag, unsigned long v) {
  char b[48];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long bits(long double v) {
  union { long double l; unsigned long m[2]; } u;
  u.m[1] = 0; u.l = v;
  return u.m[0] ^ ((u.m[1] & 0xffff) * 0x9e3779b97f4a7c15ul);
}
static unsigned long b128(unsigned __int128 v) { return (unsigned long)v * 3 ^ (unsigned long)(v >> 64); }
/* 1. parameter types: long double, __float128, _BitInt(128), _BitInt(129) (3 limbs: no native entry), _BitInt(100)
   signed, _BitInt(24) signed (4 bytes, 1 limb), __int128 */
static unsigned long pld(long double v) { return bits(v * 3); }
static unsigned long pf128(__float128 v) { union { __float128 f; unsigned __int128 u; } w; w.f = v * 3; return b128(w.u); }
static unsigned long pb128(_BitInt(128) v) { return b128((unsigned __int128)(v * 3)); }
static unsigned long pb129(_BitInt(129) v) { return b128((unsigned __int128)(v * 3)) ^ (unsigned long)(v >> 128); }
static unsigned long pb100(signed _BitInt(100) v) { return b128((unsigned __int128)(v * 3 - 1)); }
static unsigned long pb24(signed _BitInt(24) v) { return (unsigned long)(long)(v * 3 - 1); }
static unsigned long pi128(__int128 v, long double s) { return b128((unsigned __int128)(v * 5)) ^ bits(s); }
/* 2. an unprototyped call: the argument's limbs not the parameter's (the limb-count rule) */
static unsigned long kr();
/* 3. wide returns: _BitInt(256) (no native entry), a struct of two long doubles (an aggregate's), _BitInt(100), __int128,
   _BitInt(24), and a long double from a stepped value (inf/NaN), from an scf.if of two types' yields */
static _BitInt(256) r256(int i) { return ((_BitInt(256))(i + 5) << 190) - i; }
struct LL { long double a, b; };
static struct LL rll(long double x) { struct LL r = { x * 2, x - 1 }; return r; }
static signed _BitInt(100) r100(int i) { return ((signed _BitInt(100))(-i - 1) << 70) + i; }
static __int128 r128(long i) { return ((__int128)i << 90) - i; }
static signed _BitInt(24) r24(int i) { return (signed _BitInt(24))(-i * 1000); }
static long double rdiv(long double a, long double b) { return a / b; }
static long double rsel(int c, long double a) { return c ? a * 2 : (long double)c - 1; }
static long double rcall(int i) { return i > 0 ? rsel(i & 1, rdiv(i, i - 3)) : 0.0L; }
/* 4. mixed arguments: more than 8 integers and 8 floats besides long doubles */
static long double many(long a1, double d1, long double l1, int a2, float f1, long a3, double d2, long a4, long double l2,
                        long a5, double d3, long a6, double d4, long a7, double d5, long a8, double d6, long a9, double d7,
                        long double l3, long a10, double d8, double d9, long a11, long double l4) {
  return l1 * a1 + l2 * d1 - l3 * a2 + f1 + a3 + d2 + a4 + a5 * d3 + a6 + d4 + a7 + d5 + a8 + d6 + a9 + d7 + a10 + d8 + d9
         + a11 + l4 / 7;
}
/* 5. depth: a recursion whose frames hold Go's value (a _BitInt(256) call result) at different depths, and a sibling of the
   same shape at the same addresses */
static unsigned long h256(_BitInt(256) v) { return (unsigned long)v ^ (unsigned long)(v >> 190); }
static unsigned long hold(int d, long double x) {
  _BitInt(256) w = r256(d);            /* Go's value: the frame's area cannot hold it */
  unsigned long s = 0;
  if (d > 0) s = hold(d - 1, x * 1.5L);
  return s * 31 + h256(w) + bits(x);   /* read after the inner frames returned */
}
static unsigned long sib(int d, long double x) {
  _BitInt(256) w = ((_BitInt(256))d << 200) | 7;
  unsigned long s = 0;
  if (d > 0) s = sib(d - 1, x - 0.5L);
  return s * 37 + h256(w) + bits(x);
}
/* 6. longjmp out of natively called frames, one holding Go's value, through a wide step (an indirect call of a long double) */
static sjbuf jb;
static long double jumper(long double v) { if (v > 2) longjmp(jb, 3); return v + 1; }
static long double (*volatile fp)(long double) = jumper;
static long double j2(long double v, int i) { _BitInt(256) w = r256(i); return fp(v) + (long double)(long)(w >> 190); }
static long double j1(long double v, int i) { return j2(v * 2, i) + 1; }
static unsigned long jumps(int n) {
  volatile unsigned long h = 0;
  volatile int i = 0;
  int r = setjmp(jb);
  h = h * 31 + r;
  while (i < n) {
    int k = i++;
    h = h * 31 + bits(j1(k % 3, k));
  }
  return h;
}
int main(int argc, char **argv) {
  int n = 0;
  if (argc > 2) for (const char *p = argv[2]; *p; p++) n = n * 10 + (*p - '0');
  if (argc > 1 && argv[1][0] == 'L') { say("leak", jumps(n * 1000)); return 0; }
  if (argc > 1 && argv[1][0] == 'R') { unsigned long h = 0; for (int i = 0; i < n * 1000; i++) h = h * 3 + hold(i % 9, i) + sib(i % 7, i); say("reuse", h); return 0; }
  unsigned long h = 0;
  for (int i = -20; i < 20; i++) {
    long double x = i * 0.37L + (i == 3 ? 1e4000L : 0);
    __int128 q = ((__int128)i << 99) - i * 77;
    h = h * 31 + pld(x);
    h = h * 31 + pf128((__float128)x);
    h = h * 31 + pb128((_BitInt(128))q);
    h = h * 31 + pb129(((_BitInt(129))q << 20) - 1);
    h = h * 31 + pb100((signed _BitInt(100))q);
    h = h * 31 + pb24((signed _BitInt(24))(i * 12345));
    h = h * 31 + pi128(q, x);
  }
  say("params", h);
  h = 0;
  for (int i = -5; i < 5; i++) {
    unsigned __int128 u = ((unsigned __int128)(i + 7) << 80) + i;
    h = h * 31 + kr(u);                       /* u128 into _BitInt(37) */
    h = h * 31 + kr((long double)i * 1.5L);   /* q80 into _BitInt(37) */
    h = h * 31 + kr((_BitInt(37))i);          /* the parameter's own */
  }
  say("unproto", h);
  h = 0;
  for (int i = 0; i < 12; i++) {
    struct LL l = rll(i * 0.5L);
    h = h * 31 + h256(r256(i));
    h = h * 31 + bits(l.a) + bits(l.b);
    h = h * 31 + b128((unsigned __int128)r100(i));
    h = h * 31 + b128((unsigned __int128)r128(i));
    h = h * 31 + (unsigned long)(long)r24(i);
    h = h * 31 + bits(rcall(i)) + bits(rdiv(i, 0)) + bits(rdiv(0, 0));
  }
  say("returns", h);
  h = 0;
  for (int i = 0; i < 9; i++)
    h = h * 31 + bits(many(i, i * 0.5, i * 0.25L, -i, i / 3.0f, 3, 4.5, 5, -1.5L * i, 6, 7.5, 8, 9.5, 10, 11.5, 12, 13.5,
                           14, 15.5, i * 1e10L, 16, 17.5, 18.5, 19, i * 1e-5L));
  say("many", h);
  say("hold0", hold(0, 1.0L));
  say("hold40", hold(40, 0.5L));
  say("sib40", sib(40, 0.5L));
  say("hold1500", hold(1500, 0.5L));
  h = 0;
  for (int d = 0; d < 30; d++) h = h * 7 + hold(d % 11, d) + sib((d * 5) % 13, d);
  say("depths", h);
  say("jumps", jumps(50));
  return (int)(h & 0x3f);
}
static unsigned long kr(_BitInt(37) v) { return (unsigned long)(long)(v * 7 + 1); }
