/* The executable's own part (cr12-exe-1222, doc/core/BACKEND-PILOT.md §27): what a static executable runs by the machine or by
   its runtime where the native image under Go steps. A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   ops.nodes, raised into ops.core (arbace.kernel.cstruct/flat-text, unit name ops); its output through write(2), a line a part.
   Judged by ops.out, gcc 15.2.0's (but the line overlap, undefined in C, the evaluator's) and by the evaluator (but floats). An argument picks a fault: d a division by 0, w one of 200 bits,
   n a call through NULL, r a store into read-only data, s a recursion without end, t __builtin_trap. */
typedef unsigned long u64;
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
int __fesetround(int);
typedef unsigned long sjbuf[25];
int setjmp(sjbuf);
void longjmp(sjbuf, int);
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
/* divisions of more than 128 bits: random limbs, few or many bits, both signs, a divisor's top bit set */
#define DIV(NAME, T, N) static void NAME(int n) { for (int i = 0; i < n; i++) { T a = 0, b = 0; \
  for (int k = 0; k < N; k += 64) { a = a << 63 << 1 | rnd(); b = b << 63 << 1 | rnd(); } \
  u64 r = rnd(); b >>= r % N; if (r >> 20 & 1) a >>= (r >> 21) % N; if (r >> 40 & 1) b = -b; if (b == 0) b = 7; \
  T q = a / b, m = a % b; for (int k = 0; k < N; k += 60) { mix((u64)(q >> k)); mix((u64)(m >> k)); } mix(q * b + m == a); } }
DIV(divu200, unsigned _BitInt(200), 200)
DIV(divs200, _BitInt(200), 200)
DIV(divu256, unsigned _BitInt(256), 256)
DIV(divs700, _BitInt(700), 700)
/* copies and fills past the inline sizes, by value, returned, overlapping both ways */
struct Big { u64 v[700]; };
struct Mid { u64 v[40]; };
union Over { struct { u64 pad[3]; struct Mid m; } hi; struct { struct Mid m; u64 pad[3]; } lo; u64 all[43]; };
static struct Big fill(u64 k) { struct Big b = {0}; for (int i = 0; i < 700; i += 7) b.v[i] = k * i; return b; }
static u64 sum(struct Big b, int from) { u64 r = 0; b.v[0]++; for (int i = from; i < 700; i++) r = r * 31 + b.v[i]; return r; }
static void copies(void) {
  struct Big a = fill(3), b = a;
  mix(sum(a, 0)); mix(sum(fill(5), 9)); a.v[0] = 77; mix(sum(b, 0) + a.v[0]);
}
/* C leaves an overlapping assignment undefined; ci's Move is memmove's, so the evaluator alone judges this line */
static void overlap(void) {
  union Over o; struct Mid *volatile p, *volatile q;
  for (int i = 0; i < 43; i++) o.all[i] = i * 0x0101010101010101ul;
  p = &o.hi.m; q = &o.lo.m; *p = *q; for (int i = 0; i < 43; i++) mix(o.all[i]);
  for (int i = 0; i < 43; i++) o.all[i] = i * 0x1001001001001ul;
  *q = *p; for (int i = 0; i < 43; i++) mix(o.all[i]);
  p = &o.hi.m; *p = *p; mix(o.all[9]);
}
/* setjmp and longjmp across frames with float and wide areas of their own, a buffer used twice, VLAs below */
static sjbuf jb, jb2;
static volatile int depth;
static double leaf(double x, unsigned __int128 w, int k) { char v[k + 9]; v[k] = (char)k; if (k == 0) longjmp(depth & 1 ? jb : jb2, depth); double y = leaf(x * 1.5, w * 3, k - 1); return y + v[k]; }
static void jumps(void) {
  double keep = 2.5; unsigned __int128 wide = (unsigned __int128)7 << 90; long double ld = 1.25L; volatile int n = 0;
  int r = setjmp(jb);
  mix(r); mix((u64)(keep * 8)); mix((u64)(wide >> 80)); mix((u64)(ld * 4));
  if (n < 5) { n++; depth = 2 * n - 1; if (setjmp(jb2) == 0) { if (n == 3) depth = 6; leaf(1.5, wide, n + 3); } else { mix(77 + n); longjmp(jb, -n); } }
  mix(n);
  if (setjmp(jb) == 0) longjmp(jb, 0); else mix(4242);
}
/* goto *e in a function called natively; a call through a pointer with more arguments than the callee takes */
static long steps(const char *p, long v) {
  static void *const op[] = { &&add, &&mul, &&neg, &&end };
  goto *op[*p++ - 'a'];
add: v += 7; goto *op[*p++ - 'a'];
mul: v *= 3; goto *op[*p++ - 'a'];
neg: v = -v; goto *op[*p++ - 'a'];
end: return v;
}
static int none(void) { return 5; }
static int two(int a, int b) { return a * 10 + b; }
static int (*volatile fp)(int, int);
static void control(void) {
  mix(steps("abcabd", 2)); mix(steps("d", 9)); mix(steps("bbbbbaccd", -4));
  fp = two; mix(fp(3, 4)); fp = (int (*)(int, int))none; mix(fp(3, 4));
}
static void bitops(void) {
  for (int i = 0; i < 200; i++) {
    u64 v = rnd() >> (rnd() & 63); unsigned w = (unsigned)(rnd() >> (32 + (rnd() & 31)));
    if (i == 0) v = 0, w = 0;
    if (v) { mix(__builtin_clzl(v)); mix(__builtin_ctzl(v)); }
    if (w) { mix(__builtin_clz(w)); mix(__builtin_ctz(w)); }
    mix(__builtin_popcountl(v)); mix(__builtin_popcount(w)); mix(__builtin_parityl(v)); mix(__builtin_parity(w));
    mix(__builtin_clrsbl(v)); mix(__builtin_clrsb(w)); mix(__builtin_clrsbl(~v)); mix(__builtin_clrsb(~w));
    mix(__builtin_bswap64(v)); mix(__builtin_bswap32(w)); mix(__builtin_bswap16((unsigned short)w));
  }
}
/* the hardware's floating flags, NaNs and rounding directions, where ci's SSE operations raise nothing and round to nearest
   (P65): the evaluator does not judge this line. A sum or product of two NaNs is left out: gcc's allocator picks the first */
static void floats(void) {
  union { double d; u64 u; } a, b, c; volatile double x, y;
  static const u64 v[] = { 0x7ff8000000000123ul, 0xfff8000000000456ul, 0x7ff0000000000001ul, 0x3ff0000000000000ul, 0, 0x7ff0000000000000ul, 0x0010000000000000ul };
  for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) {
    a.u = v[i]; b.u = v[j]; x = a.d; y = b.d;
    feclearexcept(61); c.d = x + y; if (i > 2 || j > 2) mix(c.u); c.d = x - y; mix(c.u); c.d = x * y; if (i > 2 || j > 2) mix(c.u); mix(fetestexcept(61));
    feclearexcept(61); c.d = x / y; mix(c.u); mix(fetestexcept(61));
  }
  for (int m = 0; m < 4; m++) {
    __fesetround(m << 10);
    x = 1; y = 3; c.d = x / y; mix(c.u); y = -3; c.d = x / y; mix(c.u);
    long double l = x; l /= 3; c.d = (double)l; mix(c.u); x = 1e300; c.d = x * x; mix(c.u);
  }
  __fesetround(0);
}
static const u64 constant[600] = { 1, 2, 3 };
static u64 forever(u64 *p) { u64 a[64]; a[0] = p ? *p : 0; a[63] = 1; return forever(a) + a[63]; }
int main(int argc, char **argv) {
  volatile int zero = 0; unsigned _BitInt(200) big = 9; big <<= 150;
  switch (argc > 1 ? argv[1][0] : 0) {
  case 'd': return 7 / zero;
  case 'w': return (int)(big / (unsigned _BitInt(200))zero);
  case 'n': fp = 0; return fp(1, 2);
  case 'r': *(volatile u64 *)&constant[599] = 1; return 3;
  case 's': return (int)forever(0);
  case 't': __builtin_trap();
  }
  h = 1469598103934665603ul;
  divu200(300); say("divu200"); divs200(300); say("divs200"); divu256(300); say("divu256"); divs700(40); say("divs700");
  copies(); say("copies"); overlap(); say("overlap"); jumps(); say("jumps"); control(); say("control"); bitops(); say("bitops"); floats(); say("floats");
  return 41;
}
