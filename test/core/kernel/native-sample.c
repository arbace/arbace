/* CR12's pilot's sample (doc/core/BACKEND-PILOT.md): a C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into
   native-sample.nodes, raised into native-sample.core, whose integer functions the pilot runs natively. Its status is a
   checksum of every part. An argument picks a trap in a native function (d: a division by zero, o: INT_MIN / -1, s: a store
   through a null pointer, l: a load from an unmapped address) or a benchmark (b: bench's loops, a call in the innermost;
   k: kernel's, the same work with no call; p: kernel's for about 2.5 s natively (100000 rounds since P7 (b), queue 686),
   CR12-P9's probe, run natively only; f: fbench's float loop, queue 686's step 4).
   aggs: flat.copy and flat.zero (queue 686), inline up to 256 bytes, the step above it and for a copy overlapping forward.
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

int main(int argc, char **argv) {
  if (argc > 1 && argv[1][0] == 'b') return (int)(bench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'k') return (int)(kernel(4000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'f') return (int)((long)fbench(2000) & 0x7f);
  if (argc > 1 && argv[1][0] == 'p') return (int)(kernel(100000) & 0x7f);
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
  return (int)((s ^ (s >> 8)) & 0x7f);
}
