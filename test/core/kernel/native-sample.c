/* CR12's pilot's sample (doc/core/BACKEND-PILOT.md): a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   native-sample.nodes, raised into native-sample.core, whose integer functions the pilot runs natively. Its status is a
   checksum of every part. An argument picks a trap in a native function (d: a division by zero, o: INT_MIN / -1, s: a store
   through a null pointer, l: a load from an unmapped address) or a benchmark (b: bench's loops, a call in the innermost;
   k: kernel's, the same work with no call; p: kernel's for about 2.5 s natively (100000 rounds since P7 (b), queue 686),
   CR12-P9's probe, run natively only; f: fbench's float loop, queue 686's step 4; w: wbench's wide loop of __int128s
   and c: cbench's calls of a function with floats, queue 692).
   aggs: flat.copy and flat.zero (queue 686), inline up to 256 bytes, the step above it and for a copy overlapping forward.
   wides: the wide class w (queue 692). fcalls: native calls with float parameters and results (queue 692): fmix calls
   fhalf natively, fq's 0 / 0 is its step in a natively called frame, a signaling NaN to a float parameter stays signaling.
   fctl: control of class f and w (queue 692): compound assignments and conditionals of double, float, long double,
   __int128 and unsigned _BitInt(100), their values copied (long double's sum a step, its yield copied after it).
   vsum: va_start and va_arg (queue 692): integers, doubles and long longs read from the varargs area.
   bits: bit-fields (queue 692; B: bitsneg's signed field of -1): signed and unsigned fields of char, short, int and long long units read, written and
   compared, a 64-bit field, and a packed struct's fields.
   vlas: VLAs and alloca (queue 692): an array of i ints a loop's iteration, an alloca beside it, the array read after.
   igo: GNU's goto *e (queue 692) over three labels, a back edge's goto between.
   ldops: long double's arithmetic, compares and truncations (queue 737): x87's addition, subtraction and multiplication
   native calls of the runtime's routines (crt's fast paths: finite normal operands and results, to nearest), their compares
   and truncations templates; a zero result, a denormal, an infinity, a NaN or another rounding direction the operation's
   step (L: ldround's rounded bits; FE_INEXACT and the rounding directions are judged by a program with musl, the queue's
   probe, since this one has no <fenv.h>).
   bigs: wide values of more than 128 bits (queue 737, the three-word scheme extended): _BitInt(256), unsigned _BitInt(200)
   and _BitInt(130) in the native area, their constants, loads, stores, carries, compares, conversions and conditional
   yields natively (Q: bigq's 256-bit carries).
   sjs: setjmp and longjmp (queue 805, CR12-P32): two setjmp statements (a switch's and an if's), longjmps from two
   natively called frames below (sjleaf, sjthrow) to either and one from within the second's region to the first; each
   longjmp enters sjs's code again at its capture's entry (J: sjs alone).
   dvs: division of the wide class (queue 805): long double's quotients (x87's routine, crt's xdiv), __int128's, unsigned
   __int128's, _BitInt(100)'s and _BitInt(40)'s quotients and remainders of both signs, by divisors below 2^32, of 2^32 or
   more (a dividend below 2^64 natively, else the step) and of 2^64 or more (the step), MIN / -1 (V: dvs alone). Review 805's
   M1: dividends of 2^64 or more by 2^32-1 (the template's three udivs) and by 2^32, 2^32+1 and 2^33-1 (the step), the
   template's threshold on both sides, signed and unsigned; every quotient and remainder whole in dvh (L1: J and V print
   their sums and dvh through write(2), __syscall3, so the judge compares 64-bit values, not a 7-bit status).
   ldcalls: calls of a function with a wide value (queue 819, CR12-P36 (b): each natively called frame its own wide area in
   the arena): ldh's long double parameter and ldfact's long double result natively, ldchain's recursion through natively
   called frames with a long double parameter, lddiv's division by zero (xdiv's slow path, its step in a natively called
   frame), and w256via's _BitInt(256) call result, too wide for its frame's area (its stride 3), held by Go across its frame's
   exits (coreflat's nwide).
   A trap's run calls trap twice, so that the trap is met in a natively called frame (queue 686, a native call within the
   unit: the first call of a function is Go's, which checks it). */
static int table[64];
static unsigned char bytes[300];
static long counter = 3;
static const short shorts[5] = { -3, 7, -11, 13, 32767 };

static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }

static unsigned mix(unsigned a, unsigned b) {
  a ^= b << 7; a += b >> 3; a *= 2654435761u; return a ^ (a >> 16);
}

static long widths(long x) {
  signed char c = (signed char)x; unsigned char uc = (unsigned char)x;
  short s = (short)(x * 3); unsigned short us = (unsigned short)(x * 5);
  int i = (int)(x * 7); unsigned u = (unsigned)(x * 11);
  long l = x * 13; unsigned long ul = (unsigned long)x * 17u;
  return c + uc + s + us + i + (long)u + l + (long)(ul >> 1) + (i >> 3) + (u >> 5) + (c < uc) + (u > 7u) + (l <= -3);
}

static int divs(int a, int b, unsigned ua, unsigned ub) {
  return a / b + a % b + (int)(ua / ub) + (int)(ua % ub) + (int)((long)a / (b | 1)) + (-a) % 7;
}

static int classify(int v) {
  switch (v) {
    case 0: return 1;
    case 1: case 2: return 2;
    case 3 ... 9: return 3;
    case -5: return 4;
    default: if (v > 100) return 5; break;
  }
  return 6;
}

static int loops(int n) {
  int s = 0, i, j;
  for (i = 0; i < n; i++) {
    if (i % 3 == 0) continue;
    if (i > 40) break;
    for (j = 0; j < i; j++) s += j & i;
  }
  i = 0;
  do { s += i++; } while (i < 5);
  while (n-- > 0 && s < 100000) s += n;
  return s;
}

static int gotos(int n) {
  int s = 0;
again:
  s += n;
  if (--n > 0) goto again;
  if (s > 10) goto out;
  s = -1;
out:
  return s;
}

static long arrays(int n) {
  int local[32];
  long s = 0;
  for (int i = 0; i < 32; i++) local[i] = i * n;
  for (int i = 0; i < 64; i++) table[i] = local[i & 31] - i;
  for (int i = 0; i < 300; i++) bytes[i] = (unsigned char)(i * 7);
  for (int i = 0; i < 64; i++) s += table[i] * (i & 1 ? 1 : -1);
  for (int i = 0; i < 300; i += 3) s += bytes[i];
  for (int i = 0; i < 5; i++) s += shorts[i];
  int *p = &local[5];
  s += *p + p[3] + (int)(&local[9] - p);
  counter += s & 15;
  return s + counter;
}

static int logic(int a, int b) {
  int r = (a && b) + (a || b) * 2 + (!a) * 4 + (a ?: b) * 8 + (a > b ? a - b : b - a);
  return r;
}

static int trap(char k, int z) {
  volatile int *p = 0;
  switch (k) {
    case 'd': return 100 / z;
    case 'o': return (z - 2147483647 - 1) / (z - 1);
    case 's': *p = z; return 1;
    case 'l': return *(volatile int *)(long)(0x7f00000000L + z);
  }
  return 0;
}

struct S16 { long a, b; };
struct S40 { int v[10]; };
struct S21 { char c[21]; };
struct Big { long v[40]; };
static const struct S40 rodata40 = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } };
static struct S21 g21;

static long aggs(int n) {
  struct S16 a = { n, n * 3 }, b;
  struct S40 c = { { 0 } }, d;
  struct Big big = { { 0 } }, big2;
  struct S21 e = { { 0 } };
  unsigned char buf[64];
  b = a;
  d = rodata40;
  c = d;
  for (int i = 0; i < 21; i++) e.c[i] = (char)(i * n);
  g21 = e;
  big.v[39] = n;
  big2 = big;
  for (int i = 0; i < 64; i++) buf[i] = (unsigned char)i;
  *(struct S21 *)(buf + 5) = *(struct S21 *)buf;
  *(struct S21 *)(buf + 30) = *(struct S21 *)(buf + 39);
  long s = b.a + b.b + big2.v[39] + big2.v[3];
  for (int i = 0; i < 10; i++) s += c.v[i] * (i + 1);
  for (int i = 0; i < 21; i++) s += g21.c[i] + buf[i] * 3 + buf[i + 30] * 5;
  return s;
}

static unsigned bench(int rounds) {
  unsigned h = 0;
  int sieve[1000];
  for (int r = 0; r < rounds; r++) {
    for (int i = 0; i < 1000; i++) sieve[i] = 1;
    for (int i = 2; i < 1000; i++)
      if (sieve[i])
        for (int j = i + i; j < 1000; j += i) sieve[j] = 0;
    for (int i = 0; i < 1000; i++) h = mix(h, (unsigned)sieve[i] + (unsigned)i);
    h += (unsigned)fib(12);
  }
  return h;
}

static unsigned kernel(int rounds) {
  unsigned h = 0;
  int sieve[1000];
  for (int r = 0; r < rounds; r++) {
    for (int i = 0; i < 1000; i++) sieve[i] = 1;
    for (int i = 2; i < 1000; i++)
      if (sieve[i])
        for (int j = i + i; j < 1000; j += i) sieve[j] = 0;
    for (int i = 0; i < 1000; i++) {
      unsigned b = (unsigned)sieve[i] + (unsigned)i;
      h ^= b << 7; h += b >> 3; h *= 2654435761u; h ^= h >> 16;
    }
  }
  return h;
}

static double dtab[16];
static float ftab[16];

/* flts: class f (queue 686, step 4): double and float arithmetic, conversions both ways, comparisons, float memory; a NaN
   and an out-of-range conversion (their steps). */
static long flts(int n) {
  double acc = 0.5, zero = n - n;
  float f = 1.25f;
  long s = 0;
  for (int i = 0; i < 16; i++) {
    dtab[i] = i * 0.75 - 3.0;
    ftab[i] = (float)i / 3.0f;
  }
  for (int i = 0; i < n * 4; i++) {
    double d = dtab[i & 15];
    acc = acc * 0.5 + d / 7.0 - (double)ftab[(i * 5) & 15];
    f = f * 1.5f - ftab[i & 15];
    if (acc < -1.0) s += 1;
    if (acc >= 2.0) s += 2;
    if (d == 0.0) s += 4;
    if (!(f > 0.0f)) s += 8;
    s += (long)(acc * 100.0) + (int)f + (unsigned char)(d * 9.0) + (_Bool)acc;
    s += (unsigned)(-d * 3.0) + (unsigned long)(acc * acc * 1000.0) + (short)(d * 4096.0);
    ftab[(i + 3) & 15] = -f * 0.25f;
    dtab[(i + 7) & 15] = (double)(i * 3 - 20) + (float)s;
  }
  double nan = zero / zero;
  if (nan != nan) s += 16;
  s += (int)(acc * 1e30) & 1023;
  s += (long)(unsigned long)(1e19 + acc) >> 40;
  return s;
}

/* fbench: a float loop with no call (the f benchmark). */
static double fbench(int n) {
  double x = 0.0, y = 1.0;
  for (int r = 0; r < n; r++)
    for (int i = 0; i < 1000; i++) {
      x = x * 0.999 + y * 0.001 + (double)i;
      y = y - x / 1e6;
      if (x > 1e6) x = x - 1e6;
    }
  return x + y;
}

static __int128 w128[4];
static long double ldt[4];

/* wides: the wide class w (queue 692, BACKEND-PILOT.md §16). __int128 and _BitInt arithmetic, shifts by constants, compares
   and conversions, through memory; long double loads, stores, constants, negation, truth and conversions from a double (a
   normal one native, zero, a subnormal, an infinity and a NaN their steps). Division and long double's arithmetic, compares
   and conversions to double stay their steps. */
static long wides(int n) {
  __int128 a = (__int128)n * 1000000007 * 1000000009, b = -(__int128)n << 70;
  unsigned __int128 u = ~(unsigned __int128)0 / (unsigned)(n + 3);
  long s = 0;
  for (int i = 0; i < 4; i++) {
    w128[i] = a * (i + 1) - b + (__int128)i;
    a = (a ^ (b >> 3)) | (__int128)i << 64;
    b = (b & a) + ~a;
    u = u * 3 + (u >> 65) + (u << 7) - (u >> 64);
    s += (w128[i] < a) + 2 * (w128[i] >= b) + 4 * (u > (unsigned __int128)a) + 8 * (a == b) + 16 * (a != 0)
         + 32 * (u <= (unsigned __int128)b);
    s += (long)(w128[i] >> 64) ^ (long)w128[i] ^ (long)(u >> 100) ^ (unsigned)u ^ (int)-a;
  }
  _BitInt(100) x = (_BitInt(100))n * -123456789123456789;
  unsigned _BitInt(70) y = (unsigned _BitInt(70))x + 5;
  x = x * x + (x << 3) - (_BitInt(100))y;
  s += (long)(x >> 20) + (long)y + (x < 0) + (y > 1000) + (long)(y >> 66);
  double zero = n - n;
  double ds[5] = { 1.5 * n, zero, 4e-320, 1.0 / zero, zero / zero };
  for (int i = 0; i < 5; i++) ldt[i & 3] = ds[i];
  long double l = ldt[0] + 0.0L, m = -l, k = 2.5L;
  if (l) s += 64;
  if (!ldt[1]) s += 128;
  s += (long)(double)(m * k + l);
  s += (ldt[3] > l) * 256 + (ldt[0] != ldt[0]) * 512;
  long double li = (long double)(n - 7), lu = (long double)(unsigned long)(n * 3), lz = (long double)(n - n);
  s += (long)(double)li + (long)(float)lu + (long)(float)ldt[0] + (lz ? 1024 : 0) + (long)li;
  return s;
}

/* fcalls: functions with floats called natively (queue 692). */
static float fhalf(float x) { return x * 0.5f; }
static double fq(double a, double b) { return a / b; }
static unsigned fbits(float x) { union { float f; unsigned u; } v; v.f = x; return v.u; }
static double fmix(double a, float b, int k) {
  double r = a * b + k;
  if (k > 3) r = r - fhalf(b);
  return r;
}
static long fcalls(int n) {
  double acc = 0.0; float g = 1.25f; long s = 0;
  for (int i = 0; i < n; i++) { acc = acc + fmix(acc * 0.5 + i, g, i % 7); g = fhalf(g) + 1.0f; }
  s += (long)(acc * 1000.0) + (long)(g * 1000.0f);
  s += (long)fq(7.0, 2.0) + (fbits(1.5f) == 0x3fc00000u); /* their first calls Go's (it checks them), then native */
  double z = fq(0.0, 0.0);
  s += z != z;
  union { unsigned long long u; double d; } sn; sn.u = 0x7ff0000020000000ull;
  s += fbits(sn.d) == 0x7f800001u;
  return s;
}

/* fctl: control of class f and w (queue 692). */
static long fctl(int n) {
  double r = 0.5; float g = 2.0f; long double L = 1.5L; __int128 w = 3; unsigned _BitInt(100) u = 7;
  long s = 0; __int128 v0 = 0;
  for (int i = 0; i < n; i++) {
    r += i * 0.25; g *= 1.5f; L += r; w += i; u -= (unsigned)i;
    double t = (i & 1) ? r * 2 : r - 1;
    __int128 v = (i & 2) ? w << 1 : w - 5;
    v0 += v - ((__int128)1 << 64);
    long double m = (i & 4) ? L : -L;
    s += (long)t + (long)(v & 0xffff) + (long)m + (long)(u >> 90);
  }
  return s + (long)r + (long)g + (long)L + (long)(w & 0xfff) + (long)(w >> 64) + (long)(v0 >> 64);
}

/* vsum: va_start and va_arg (queue 692). */
static double vsum(int n, ...) {
  __builtin_va_list ap;
  __builtin_va_start(ap, n);
  double s = 0;
  for (int i = 0; i < n; i++) {
    int k = __builtin_va_arg(ap, int);
    double d = __builtin_va_arg(ap, double);
    long long q = __builtin_va_arg(ap, long long);
    s += k * d + (double)q;
  }
  __builtin_va_end(ap);
  return s;
}

/* bits: bit-fields (queue 692). */
struct bf { unsigned char a : 3; signed char b : 4; unsigned short c : 9; short d : 5; int e : 17; unsigned f : 13;
            long long g : 40; unsigned long long h : 64; };
struct __attribute__((packed)) bp { unsigned long long x : 60; unsigned long long y : 10; };
static struct bf bfs[3];
static struct bp bps;
static long bits(int n) {
  long s = 0;
  for (int i = 0; i < n; i++) {
    struct bf *p = &bfs[i % 3];
    p->a = i * 3; p->b = i - 4; p->c = i * 77; p->d = -i; p->e = i * -5000; p->f = i * 1234;
    p->g = (long long)i * -123456789; p->h = ~(unsigned long long)i;
    s += p->a + p->b + p->c + p->d + p->e + p->f + (long)(p->g >> 3) + (long)(p->h >> 60) + (p->b < 0) + (p->e > -9000);
    s += (p->c = i * 99) + (p->b = i);
  }
  bps.x = 0xfffffffffffffffull; bps.y = n * 37;
  return s + (long)bps.y + (long)(bps.x >> 40);
}
/* bitsneg (argument B): a signed field of -1 read back, -1 & 0x7f, the bits-unsigned control's run. */
static int bitsneg(void) { bfs[1].b = -1; return bfs[1].b & 0x7f; }

/* vlas: VLAs and alloca (queue 692). */
static long vlas(int n) {
  long s = 0;
  for (int i = 1; i <= n; i++) {
    int a[i];
    for (int j = 0; j < i; j++) a[j] = j * i + 1;
    char *p = __builtin_alloca(i * 8);
    for (int j = 0; j < i * 8; j++) p[j] = (char)(i + j);
    s += a[0] + a[i - 1] + p[i];
  }
  return s;
}

/* igo: GNU's goto *e (queue 692). */
static int igo(int n) {
  void *tab[3] = { &&a, &&b, &&c };
  int s = 0, i = 0;
top:
  if (i >= n) return s;
  goto *tab[i++ % 3];
a: s += 1; goto top;
b: s += 10; goto top;
c: s += 100; goto top;
}

/* ctl (argument X and a letter, queue 692): each semantic control's own run, its status the evaluator's only when the
   template under test computes it (a 7-bit checksum of the whole run may let a wrong value collide): W a wide step's
   operand made natively (no-wsync), F a signaling NaN to a float parameter (f32-fcvt), Y a float conditional's yield
   (no-ycopy), V va_arg's second argument (no-va-store), S an array read after an alloca (no-vla-sp), G goto *e (igoto-first);
   main calls ctl too (W), so that it is loaded, and its words checked, in the default run. */
static int vsecond(int n, ...) {
  __builtin_va_list ap; __builtin_va_start(ap, n);
  int a = __builtin_va_arg(ap, int), b = __builtin_va_arg(ap, int);
  __builtin_va_end(ap);
  return n == 2 ? b : a;
}
/* ldops, ldround (queue 737): long double's software arithmetic natively. */
static long double ldv[4];
static long ldh(long double v) {
  union { long double l; unsigned long long m[2]; } u;
  u.m[1] = 0; u.l = v;
  return (long)(u.m[0] ^ (u.m[0] >> 29) ^ (u.m[0] >> 50) ^ (u.m[1] & 0xffff) * 31);
}
static long ldops(int n) {
  long s = 0;
  long double x = 1.0L + n, y = 0.1L * n, t = 1.0L;
  for (int i = 0; i < 12; i++) {
    x = x * 1.1L + y;
    y = y - x * 0.01L;
    ldv[i & 3] = x;
    s += (x > y) + 2 * (x < y) + 4 * (x == y) + 8 * (x != y) + 16 * (x >= y) + 32 * (x <= y) + 64 * (-x < y);
    s += (long)x ^ (long)(y * 1000) ^ (long)(unsigned long)(x * 3) ^ ldh(x) ^ ldh(y);
  }
  for (int d = 0; d < 140; d += 3) {
    s += ldh(1.5L + t) * 3 + ldh(1.5L - t) + ldh(-t - 1.75L) + ldh(t * 0.75L);
    t = t * 0.5L;
  }
  long double z = x - x, inf = 1.0L / z, nan = z / z;
  s += ldh(z) + ldh(-z * x) + ldh(inf + x) + ldh(inf * z) + (nan < x) + (nan != nan) + (inf > x) + (long)nan + (long)inf;
  s += ldh(1e-4930L * 1e-10L) + ldh(1e4930L * 1e10L) + (long)(1e30L * x);
  return s;
}
static int ldround(int x) {
  long double v = 1.0L + x;
  unsigned s = 0;
  for (int i = 0; i < 24; i++) { v = v * 1.1L + 0.3L; s += (unsigned)ldh(v); }
  return (int)((s ^ (s >> 7) ^ (s >> 14)) & 0x7f);
}
/* bigs, bigq (queue 737): wide values of more than 128 bits natively. */
static _BitInt(256) b256[3];
static unsigned _BitInt(200) u200[2];
static long bigs(int n) {
  _BitInt(256) a = (_BitInt(256))n * 0x123456789abcdef0123456789abcdefwb, b = -a + 7;
  unsigned _BitInt(200) u = (unsigned _BitInt(200))~0ull << 3;
  _BitInt(130) c = (_BitInt(130))-n;
  long s = 0;
  for (int i = 0; i < 6; i++) {
    a = a + b; b = (b ^ a) - (_BitInt(256))c; u = u + (unsigned _BitInt(200))a; u = ~u & (u | 0x55);
    b256[i % 3] = a; u200[i & 1] = u;
    c = (_BitInt(130))b - c;
    _BitInt(256) m = (i & 1) ? a : -b;
    s += (a < b) + 2 * (a >= b) + 4 * (u > (unsigned _BitInt(200))b) + 8 * (a == b256[0]) + 16 * (u != 0) + 32 * (c < 0);
    s += (long)m ^ (long)(a >> 0) ^ (long)u ^ (long)c ^ (long)(_BitInt(64))b256[(i + 1) % 3] ^ (long)(unsigned long)u200[0];
    s += (long)(__int128)a + (b ? 1 : 0) + (!c ? 2 : 0);
  }
  return s;
}
static int bigq(int x) {
  _BitInt(256) a = (_BitInt(256))~0ull, b = (_BitInt(256))x;
  for (int i = 0; i < 5; i++) { a = a + a + b; b = b - a; }
  return (int)(((long)(a >> 64) ^ (long)(a >> 128) ^ (long)(a >> 192) ^ (long)(b >> 70)) & 0x7f);
}
static double ysel(int i) { double r = 1.0; double t = (i & 1) ? r * 3 : r - 7; return t; }
static int ctl(int k, int x) {
  switch (k) {
  /* W: w / 7 a template (queue 805), w % (x * 2^64 + 7) the step reading w (a divisor of 2^64 or more): no-wsync's control */
  case 'W': { __int128 w = (__int128)x * 3 + 1; return (int)(((w / 7) + w % (((__int128)x << 64) | 7)) & 0x7f); }
  case 'F': { union { unsigned long long u; double d; } sn; sn.u = 0x7ff0000020000000ull;
              return fbits(1.5f) == 0x3fc00000u && fbits(sn.d) == 0x7f800001u ? 1 : 2; }
  case 'Y': return (int)ysel(x);
  case 'V': return vsecond(2, 5, 9);
  case 'S': { int a[x]; a[0] = 1; char *p = __builtin_alloca(32); for (int j = 0; j < 32; j++) p[j] = 7; return a[0]; }
  case 'G': return igo(3) & 0x7f;
  case 'L': return ldround(x);
  case 'Q': return bigq(x);
  }
  return 0;
}

/* wbench and cbench: the w and c benchmarks (queue 692). */
static long wbench(int n) {
  __int128 a = 1, b = 3; long s = 0;
  for (int r = 0; r < n; r++)
    for (int i = 0; i < 1000; i++) {
      a = a * 6364136223846793005 + b; b ^= a >> 17;
      if (a > b) s += (long)(a >> 100) & 7;
    }
  return s + (long)(b & 0x7fff);
}
static double fstep(double a, float b) { return a * 0.999 + b; }
static double cbench(int n) {
  double x = 0;
  for (int r = 0; r < n; r++)
    for (int i = 0; i < 1000; i++) x = fstep(x, (float)i);
  return x;
}

/* fill6, copy200, bits63 and wmask127: the review of 714's edges (queue 745). fill6: a 6-byte zero fill, its 2-byte piece
   amd64's movw $0 (MOV16mi). copy200: a 200-byte copy, its overlap test amd64's cmpq $199, %rax (CMP64i32, the templates'
   test's finding). bits63: a 63-bit field stored (amd64's mask of 1 << 63) and read as u63, shifted and divided (the bodies'
   mask (1 << 63) - 1). wmask127: an unsigned _BitInt(127) constant (its high limb's mask of 63 bits, arm64's). */
struct S6 { short a, b, c; };
struct S200 { char c[200]; };
static struct S200 g200;
struct b63 { unsigned long long a : 63; };
static struct b63 b63s;
static long fill6(int n) { struct S6 z = { 0 }; z.b = (short)n; return z.a + z.b * 3 + z.c; }
static long copy200(int n) {
  struct S200 a;
  for (int i = 0; i < 200; i++) a.c[i] = (char)(i * n);
  g200 = a;
  return g200.c[7] + g200.c[199] * 3;
}
static long bits63(int n) {
  b63s.a = (unsigned long long)n * 0x123456789abcdefull;
  return (long)(b63s.a >> n) + (long)(b63s.a / (unsigned)n) + (long)(b63s.a >> 60);
}
static long wmask127(int n) {
  unsigned _BitInt(127) x = (unsigned _BitInt(127))n * 0x7fffffffffffffffffffffffffffffffuwb;
  return (long)(x >> 100) + (long)(x & 0xff);
}

typedef long sjbuf[8];
int setjmp(sjbuf);
void longjmp(sjbuf, int);
static sjbuf sja, sjb;
static long sjlog;
static void sjthrow(int which, int v) {
  sjlog = sjlog * 3 + v;
  if (which) longjmp(sjb, v);
  longjmp(sja, v);
}
static long sjleaf(int k) {
  if (k % 3) sjthrow(k & 1, k);
  return k * 5;
}
static long sjs(int n) {
  volatile long acc = 0;
  volatile int round = 0;
  switch (setjmp(sja)) {
  case 0: acc = 1; break;
  case 4: acc = acc * 7 + 4; break;
  default: acc = acc * 5 + sjlog % 97; break;
  }
  round++;
  if (round < n) {
    if (setjmp(sjb) == 0) {
      acc += sjleaf(round);
      acc += 1000;
    } else {
      acc += 50;
    }
    longjmp(sja, round + 10);
  }
  return acc + sjlog;
}
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long dvh;
static void dvmix(unsigned __int128 v) { dvh = (dvh * 1000003u) ^ (unsigned long)v ^ ((unsigned long)(v >> 64) * 31u); }
static long dvs(int n) {
  long s = 0;
  long double x = 1.0L + n, y = 3.0L;
  for (int i = 0; i < 40; i++) {
    long double q = x / y, r = y / x;
    s += ldh(q) ^ ldh(r) ^ (long)(q * 1000);
    x = x * 1.7L + (long double)i / 3.0L;
    y = y * 0.9L - 0.01L * i;
  }
  unsigned __int128 ua = ((unsigned __int128)(n + 1) << 90) + 12345u;
  unsigned long w = 0x123456789abcdefull * (unsigned)n;
  for (int i = 1; i < 30; i++) {
    __int128 a = (__int128)ua, dv = (i & 1) ? -(__int128)(i * 7919) : (__int128)1 << (i * 2 + 7);
    __int128 sw = (__int128)w, na = -a;
    s += (long)(a / dv) ^ (long)(a % dv) ^ (long)(na / dv) ^ (long)(na % dv) ^ (long)((a / dv) >> 64);
    s += (long)(sw / dv) ^ (long)(sw % dv) ^ (long)(-sw / dv);
    s += (long)(ua / (unsigned __int128)dv) ^ (long)(ua % (unsigned __int128)dv);
    _BitInt(100) b = (_BitInt(100))(a >> 30), bd = (_BitInt(100))(i * 3 - 40);
    s += (long)(b / bd) ^ (long)(b % bd);
    _BitInt(40) c = (_BitInt(40))(long)(w >> 30) - 7, cd = (_BitInt(40))(i - 15);
    if (cd != 0) s += (long)(c / cd) ^ (long)(c % cd);
    ua = ua * 3u + (unsigned)i;
    w = w * 5u + (unsigned)i;
  }
  volatile int m1 = -1;
  __int128 mn = (__int128)((unsigned __int128)1 << 127);
  s += (long)((mn / m1) >> 100) + (long)(mn % m1);
  /* the template's threshold (review 805's M1): a dividend of 2^64 or more by 2^32-1 (three udivs), by 2^32, 2^32+1 and
     2^33-1 (the step: a divisor of 2^32 or more); n - 7 is 0 for V, a value the front end cannot fold */
  unsigned long long bd[4] = { 0xffffffffull, 0x100000000ull, 0x100000001ull, 0x1ffffffffull };
  unsigned __int128 top = ((unsigned __int128)~0ull << 64) | ~0ull;
  for (int i = 0; i < 4; i++) {
    unsigned __int128 ud = (unsigned __int128)bd[i] + (unsigned)(n - 7);
    unsigned __int128 u1 = (unsigned __int128)~0ull * 0xffffffffull, u2 = top - (unsigned)i, u3 = ((unsigned __int128)1 << 64) + (unsigned)n;
    __int128 sd = (__int128)ud, s1 = (__int128)u1, s3 = (__int128)u3;
    dvmix(u1 / ud); dvmix(u1 % ud); dvmix(u2 / ud); dvmix(u2 % ud); dvmix(u3 / ud); dvmix(u3 % ud);
    dvmix((unsigned __int128)(s1 / sd)); dvmix((unsigned __int128)(s1 % sd));
    dvmix((unsigned __int128)(-s1 / sd)); dvmix((unsigned __int128)(-s1 % sd));
    dvmix((unsigned __int128)(s1 / -sd)); dvmix((unsigned __int128)(-s3 % -sd));
    s += (long)(u1 / ud) + (long)(u2 % ud) + (long)(-s1 / sd);
  }
  return s;
}
/* ldcalls (queue 819, CR12-P36 (b)): calls of functions with wide values natively */
static long double ldfact(int n) { return n <= 1 ? 1.0L : n * ldfact(n - 1); }
static long double lddiv(long double v, long double w) { long double q = v / w; return q != q ? -1.0L : q; }
static long ldchain(long double v, int n) {
  if (n == 0) return ldh(lddiv(v, 3.0L) + lddiv(v, 0.0L));
  return ldchain(v * 1.5L - 0.25L, n - 1) ^ ldh(v);
}
static _BitInt(256) w256mk(int i) { return ((_BitInt(256))(i + 3) << 150) - i; }
static long w256h(_BitInt(256) v) { return (long)v ^ (long)(v >> 150) ^ (long)(v >> 200); }
static long w256via(int i) { return w256h(w256mk(i)) + i; }
static long ldcalls(int n) {
  long s = 0;
  for (int i = 0; i < n; i++) s = s * 31 + ldh(ldfact(i + 1)) + ldchain(0.5L * i, i % 7) + w256via(i);
  return s;
}
int main(int argc, char **argv) {
  if (argc > 1 && argv[1][0] == 'b') return (int)(bench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'k') return (int)(kernel(4000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'f') return (int)((long)fbench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'p') return (int)(kernel(100000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'w') return (int)(wbench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'c') return (int)((long)cbench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'B') return bitsneg();
  if (argc > 1 && argv[1][0] == 'X') return ctl(argv[1][1], 3);
  if (argc > 1 && argv[1][0] == 'J') { long v = sjs(6); say("sjs", (unsigned long)v); say("sjlog", (unsigned long)sjlog); return (int)(v & 0x7f); }
  if (argc > 1 && argv[1][0] == 'V') { long v = dvs(7); say("dvs", (unsigned long)v); say("dvh", dvh); return (int)(v & 0x7f); }
  if (argc > 1) { trap('x', 0); return trap(argv[1][0], 0); }
  long s = 0;
  s += fib(15);
  s += mix(12345u, 678u) & 0xffff;
  for (long x = -9; x < 9; x += 4) s += widths(x * 1000003);
  s += divs(-91, 7, 4000000000u, 13u) + divs(77, -5, 9u, 4u);
  for (int v = -6; v < 12; v++) s += classify(v) * v;
  s += classify(500);
  s += loops(60) + gotos(5) + gotos(1);
  s += arrays(3);
  s += logic(0, 5) + logic(3, 0) + logic(2, 9);
  s += bench(2) + kernel(2);
  s += aggs(7);
  s += flts(9) + (long)fbench(3);
  s += wides(5);
  s += fcalls(9);
  s += fctl(9);
  s += bits(7) + bitsneg();
  s += vlas(9);
  s += igo(8);
  s += wbench(1) + (long)cbench(1);
  s += ctl('W', 3);
  s += fill6(5) + copy200(3) + bits63(7) + wmask127(9);
  s += ldops(5) + ldround(2);
  s += bigs(5) + bigq(4);
  s += sjs(6);
  s += dvs(7);
  s += ldcalls(9);
  s += (long)vsum(3, 2, 1.5, 7ll, -3, 0.25, 1000000000000ll, 5, -2.0, -9ll);
  /* both variadic functions run (the wrong-word controls of va_start's area take the image's first, which may be either),
     and the sum printed whole, say's code run (review 805's L1) */
  s += vsecond(2, 5, 9);
  say("main", (unsigned long)s);
  return (int)((s ^ (s >> 8)) & 0x7f);
}
