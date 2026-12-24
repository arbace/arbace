/* The executable's software floating point (cr12-exe2-1222, doc/core/BACKEND-PILOT.md §29.3): IEEE 754's binary128 and x87's
   extended format where the machine has no instruction (binary128 everywhere, x87's on arm64). Written for Arbace from the
   standard's rules, no code vendored; crt's bodies (go/arbace/crt/wide.ae) are over Go's math/big, so no unit of the core can be
   made of them. The answers are gcc's on x86-64: a tiny result is judged after its rounding, a NaN's sign and payload are
   kept and it is made quiet, of two NaNs the one of the larger significand wins, the default NaN is negative.

   A unit of the core of its own: softfp.nodes by `CI_NO_MUSL=1 bin/ci nodes` of this text and `int main(void) { return 0; }`
   after it, softfp.core raised from it; its functions are compiled by the program's own templates, each only when a program
   reaches it. No static, no table, no floating operation,
   and no integer wider than 128 bits, so every ISA's templates take it.

   env: env[0] the flags raised (FE_*'s bits: 1 invalid, 4 by zero, 8 overflow, 16 underflow, 32 inexact), env[1] the rounding
   direction (0 nearest, 1 down, 2 up, 3 to zero). A format: 0 binary128, 1 x87's, 2 double, 3 float, 4 binary16. A value is at
   its address in the format's own bytes, a wide one in two limbs. */
typedef unsigned long u64;
typedef unsigned __int128 u128;
typedef __int128 i128;

/* a value apart: cls 0 zero, 1 finite (sig's bit 127 set, the value sig / 2^127 * 2^e), 2 infinity, 3 NaN (sig its fraction
   with the quiet bit at 126), 4 a signaling NaN, 5 an encoding x87 does not support */
struct un { long neg, cls, e; u128 sig; };

static long prec(long f) { return f == 0 ? 113 : f == 1 ? 64 : f == 2 ? 53 : f == 3 ? 24 : 11; }
static long bias(long f) { return f < 2 ? 16383 : f == 2 ? 1023 : f == 3 ? 127 : 15; }
static long lead(u128 v) { u64 h = v >> 64; return h ? __builtin_clzl(h) : 64 + __builtin_clzl((u64)v); }
/* v >> n, the bits lost kept as the lowest one */
static u128 jam(u128 v, long n) { return n == 0 ? v : n > 127 ? v != 0 : v >> n | (v << (128 - n) != 0); }

static void take(struct un *r, const void *p, long f) {
  u128 frac; long ex, b = bias(f), pr = prec(f);
  if (f < 2) {
    const u64 *w = p; u64 hi = w[1];
    ex = f ? hi & 0x7fff : hi >> 48 & 0x7fff; r->neg = f ? hi >> 15 & 1 : hi >> 63;
    if (f) {
      u64 m = w[0]; frac = (u128)(m << 1) << 64;
      if (ex != 0 && m >> 63 == 0) { r->cls = 5; return; }
      if (ex == 0) { if (m == 0) { r->cls = 0; return; } long z = __builtin_clzl(m); r->cls = 1; r->e = 1 - b - z; r->sig = (u128)(m << z) << 64; return; }
    } else frac = ((u128)(hi & 0xffffffffffff) << 64 | w[0]) << 16;
  } else {
    u64 v = f == 2 ? *(const u64 *)p : f == 3 ? *(const unsigned *)p : *(const unsigned short *)p;
    long eb = f == 2 ? 11 : f == 3 ? 8 : 5;
    ex = v >> (pr - 1) & ((1l << eb) - 1); r->neg = v >> (pr - 1 + eb) & 1; frac = (u128)v << (129 - pr);
  }
  /* frac: the fraction's bits from bit 127 down */
  if (ex == 2 * b + 1) { r->cls = frac == 0 ? 2 : frac >> 127 ? 3 : 4; r->sig = frac >> 1; return; }
  if (ex == 0) {
    if (frac == 0) { r->cls = 0; return; }
    long z = lead(frac); r->cls = 1; r->e = -b - z; r->sig = frac << z; return;
  }
  r->cls = 1; r->e = ex - b; r->sig = frac >> 1 | (u128)1 << 127;
}

/* the bits of a sign, a biased exponent and the prec(f) - 1 fraction bits m */
static void give(void *p, long f, long neg, long ex, u128 m) {
  long pr = prec(f);
  if (f == 0) { u64 *w = p; w[0] = m; w[1] = (u64)(m >> 64) | (u64)ex << 48 | (u64)neg << 63; }
  else if (f == 1) { u64 *w = p; w[0] = (u64)m | (u64)(ex != 0) << 63; w[1] = ex | neg << 15; }
  else {
    long eb = f == 2 ? 11 : f == 3 ? 8 : 5; u64 v = (u64)m | (u64)ex << (pr - 1) | (u64)neg << (pr - 1 + eb);
    if (f == 2) *(u64 *)p = v; else if (f == 3) *(unsigned *)p = v; else *(unsigned short *)p = v;
  }
}
static void inf(void *p, long f, long neg) { give(p, f, neg, 2 * bias(f) + 1, 0); }
static void nan(void *p, long f, long neg, u128 sig) { long pr = prec(f); give(p, f, neg, 2 * bias(f) + 1, (sig | (u128)1 << 126) >> (128 - pr)); }

/* the rounding of the low bits lo (half the unit in the last place), odd the last bit kept: 1 to add one */
static long up(long mode, long neg, u128 lo, u128 half, long odd) {
  return mode == 0 ? lo > half || (lo == half && odd) : mode == 1 ? neg && lo != 0 : mode == 2 ? !neg && lo != 0 : 0;
}
/* the finite value sig / 2^127 * 2^e (sig's bit 127 set, its lowest bit sticky) rounded into f */
static void round(u64 *env, void *p, long f, long neg, long e, u128 sig) {
  long pr = prec(f), b = bias(f), mode = env[1]; u128 half = (u128)1 << (127 - pr), mask = half * 2 - 1;
  long tiny = 0;
  if (e < 1 - b) {
    /* tiny, unless its rounding without a bound on the exponent reaches the least normal one */
    tiny = !(e == -b && (sig | mask) == ~(u128)0 && up(mode, neg, sig & mask, half, 1));
    sig = jam(sig, 1 - b - e); e = 1 - b;
  }
  u128 lo = sig & mask, m = sig >> (128 - pr);
  if (up(mode, neg, lo, half, (long)m & 1)) { m++; if (m >> pr) { m >>= 1; e++; } }
  if (e > b) {
    env[0] |= 40;
    if (mode == 0 || (mode == 1 && neg) || (mode == 2 && !neg)) inf(p, f, neg); else give(p, f, neg, 2 * b, ((u128)1 << (pr - 1)) - 1);
    return;
  }
  if (lo != 0) env[0] |= tiny ? 48 : 32;
  long ex = m >> (pr - 1) ? e + b : 0;
  give(p, f, neg, ex, m & (((u128)1 << (pr - 1)) - 1));
}

/* the NaN of an operation: first when a wins a tie */
static void nans(u64 *env, u64 *d, long f, struct un *a, struct un *b, long first) {
  long an = a->cls == 3 || a->cls == 4, bn = b->cls == 3 || b->cls == 4;
  if (a->cls > 3 || b->cls > 3) env[0] |= 1;
  if (a->cls == 5 || b->cls == 5) { nan(d, f, 1, 0); return; }
  if (f == 1) first = !a->neg; /* x87's tie, which the SDM leaves open: the processor takes the positive one */
  if (!bn || (an && (a->sig > b->sig || (a->sig == b->sig && first)))) nan(d, f, a->neg, a->sig); else nan(d, f, b->neg, b->sig);
}

static void addsub(u64 *env, u64 *d, long f, struct un *a, struct un *b) {
  if (a->cls == 2 || b->cls == 2) {
    if (a->cls == 2 && b->cls == 2 && a->neg != b->neg) { env[0] |= 1; nan(d, f, 1, 0); } else inf(d, f, a->cls == 2 ? a->neg : b->neg);
    return;
  }
  if (a->cls == 0 && b->cls == 0) { give(d, f, a->neg == b->neg ? a->neg : env[1] == 1, 0, 0); return; }
  if (a->cls == 0 || (b->cls != 0 && (b->e > a->e || (b->e == a->e && b->sig > a->sig)))) { struct un *t = a; a = b; b = t; }
  /* |a| >= |b|: one bit of room above, the bits below the unit in the last place kept or jammed */
  u128 x = a->sig >> 1, y = b->cls ? jam(b->sig >> 1, a->e - b->e) : 0; long e = a->e + 1;
  if (a->neg == b->neg) x += y; else x -= y;
  if (x == 0) { give(d, f, env[1] == 1, 0, 0); return; }
  long z = lead(x); round(env, d, f, a->neg, e - z, x << z);
}

static void mul(u64 *env, u64 *d, long f, struct un *a, struct un *b) {
  long neg = a->neg ^ b->neg;
  if (a->cls == 2 || b->cls == 2) { if (a->cls == 0 || b->cls == 0) { env[0] |= 1; nan(d, f, 1, 0); } else inf(d, f, neg); return; }
  if (a->cls == 0 || b->cls == 0) { give(d, f, neg, 0, 0); return; }
  u64 al = a->sig, ah = a->sig >> 64, bl = b->sig, bh = b->sig >> 64;
  u128 ll = (u128)al * bl, lh = (u128)al * bh, hl = (u128)ah * bl, hh = (u128)ah * bh;
  u128 mid = (ll >> 64) + (u64)lh + (u64)hl, hi = hh + (lh >> 64) + (hl >> 64) + (mid >> 64);
  u64 mi = mid, lo = ll; long e = a->e + b->e + 1;
  if (hi >> 127 == 0) { hi = hi << 1 | mi >> 63; mi <<= 1; e--; }
  round(env, d, f, neg, e, hi | (mi != 0 || lo != 0));
}

static void quot(u64 *env, u64 *d, long f, struct un *a, struct un *b) {
  long neg = a->neg ^ b->neg;
  if (a->cls == 2 && b->cls == 2 || a->cls == 0 && b->cls == 0) { env[0] |= 1; nan(d, f, 1, 0); return; }
  if (a->cls == 2 || b->cls == 0) { if (a->cls != 2) env[0] |= 4; inf(d, f, neg); return; }
  if (a->cls == 0 || b->cls == 2) { give(d, f, neg, 0, 0); return; }
  /* a bit at a time: the significands' low bits are 0 (at most 113 are not), so the remainder has room */
  u128 r = a->sig >> 1, y = b->sig >> 1, q = 0; long e = a->e - b->e, n = prec(f) + 3;
  if (r < y) { r <<= 1; e--; }
  for (long i = 0; i < n; i++) { q <<= 1; if (r >= y) { r -= y; q |= 1; } r <<= 1; }
  round(env, d, f, neg, e, q << (128 - n) | (r != 0));
}

/* *d = *a op *b in the format f (0 or 1): op 0 +, 1 -, 2 *, 3 / */
void sf_bin(u64 *env, u64 *d, const u64 *a, const u64 *b, long op, long f) {
  struct un x, y; take(&x, a, f); take(&y, b, f);
  if (x.cls > 2 || y.cls > 2) { nans(env, d, f, &x, &y, op != 1 && op != 3); return; }
  if (op == 1) y.neg ^= 1;
  if (op < 2) addsub(env, d, f, &x, &y); else if (op == 2) mul(env, d, f, &x, &y); else quot(env, d, f, &x, &y);
}

/* a op b: 0 ==, 1 !=, 2 <, 3 <=, 4 >, 5 >=; an unordered one false but !=, invalid when ordered or for a signaling NaN */
long sf_cmp(u64 *env, const u64 *a, const u64 *b, long op, long f) {
  struct un x, y; take(&x, a, f); take(&y, b, f);
  if (x.cls > 2 || y.cls > 2) { if (op > 1 || x.cls > 3 || y.cls > 3) env[0] |= 1; return op == 1; }
  long c;
  if (x.cls == 0 && y.cls == 0) c = 0;
  else if (x.cls == 0) c = y.neg ? 1 : -1;
  else if (y.cls == 0 || x.neg != y.neg) c = x.neg ? -1 : 1;
  else {
    if (x.cls != y.cls) c = x.cls > y.cls ? 1 : -1;
    else if (x.cls == 2) c = 0;
    else c = x.e != y.e ? (x.e > y.e ? 1 : -1) : x.sig == y.sig ? 0 : x.sig > y.sig ? 1 : -1;
    if (x.neg) c = -c;
  }
  return op == 0 ? c == 0 : op == 1 ? c != 0 : op == 2 ? c < 0 : op == 3 ? c <= 0 : op == 4 ? c > 0 : c >= 0;
}

/* a != 0, invalid for a signaling NaN */
long sf_true(u64 *env, const u64 *a, long f) { struct un x; take(&x, a, f); if (x.cls > 3) env[0] |= 1; return x.cls != 0; }

/* *d of the format t = *a of the format f */
void sf_conv(u64 *env, void *d, const void *a, long f, long t) {
  struct un x; take(&x, a, f);
  if (x.cls > 2) { if (x.cls > 3) env[0] |= 1; if (x.cls == 5) nan(d, t, 1, 0); else nan(d, t, x.neg, x.sig); }
  else if (x.cls == 2) inf(d, t, x.neg);
  else if (x.cls == 0) give(d, t, x.neg, 0, 0);
  else round(env, d, t, x.neg, x.e, x.sig);
}

/* *d of the format t = the integer of n limbs at a, signed or not */
void sf_ofint(u64 *env, void *d, const u64 *a, long n, long sign, long t) {
  long neg = sign && a[n - 1] >> 63, top = -1, low = 0; u128 m = 0;
  /* its magnitude's highest limb not 0, the 128 bits from its top bit, the rest jammed */
  u64 c = neg;
  for (long i = 0; i < n; i++) {
    u64 v = neg ? ~a[i] + c : a[i]; c = c && v == 0;
    if (v) top = i;
  }
  if (top < 0) { give(d, t, 0, 0, 0); return; }
  c = neg; u64 l2 = 0, l1 = 0, l0 = 0;
  for (long i = 0; i <= top; i++) { u64 v = neg ? ~a[i] + c : a[i]; c = c && v == 0; low |= l2 != 0; l2 = l1; l1 = l0; l0 = v; }
  long z = __builtin_clzl(l0); m = (u128)l0 << 64 | l1;
  if (z) { m = m << z | l2 >> (64 - z); low |= l2 << z != 0; } else low |= l2 != 0;
  round(env, d, t, neg, top * 64 + 63 - z, m | (low != 0));
}

/* the n limbs at d = *a truncated toward zero to an integer of bits bits, signed or not, sign- or zero-extended; out of range (a
   NaN, an infinity): invalid, and the nearest one as gcc's soft-fp (a NaN as an infinity of its sign) */
void sf_toint(u64 *env, u64 *d, const void *a, long f, long n, long bits, long sign) {
  struct un x; take(&x, a, f); long out = 0;
  if (x.cls > 1) out = 1;
  else if (x.cls == 1 && x.e >= 0) {
    long most = sign ? bits - 1 : bits;
    if (x.neg && !sign) out = 1;
    else if (x.e >= most) out = !(x.neg && x.e == most && (most > 127 ? x.sig << 1 : x.sig << 1 >> (128 - most)) == 0);
  }
  if (out) {
    env[0] |= 1;
    for (long i = 0; i < n; i++) {
      long k = bits - i * 64; u64 all = k >= 64 ? ~0ul : k <= 0 ? 0 : (1ul << k) - 1;
      if (sign) { u64 max = i * 64 + 63 < bits - 1 ? ~0ul : i * 64 > bits - 1 ? 0 : (1ul << (bits - 1 - i * 64)) - 1; d[i] = x.neg ? ~max : max; }
      else d[i] = x.neg ? 0 : all;
    }
    return;
  }
  long e = x.cls == 1 ? x.e : -1; u64 c = x.neg;
  if (x.cls == 1 && (e < 0 || (e < 127 && x.sig << (e + 1) != 0))) env[0] |= 32;
  for (long i = 0; i < n; i++) {
    /* the bits [64 i, 64 i + 64) of sig * 2^(e - 127) */
    long s = 127 - e + i * 64; u64 v = e < 0 || s > 127 || s <= -64 ? 0 : s >= 0 ? (u64)(x.sig >> s) : (u64)x.sig << -s;
    if (x.neg) { v = ~v + c; c = c && v == 0; }
    d[i] = v;
  }
}

/* x87's fistp of *a under truncation to a signed integer of bits 16, 32 or 64, its indefinite value -2^(bits - 1) and invalid out
   of range (a NaN, an infinity, an encoding x87 does not support); bits 0 gcc's unsigned 64-bit sequence: a >= 2^63 ? fistp (a -
   2^63) xor 2^63 : fistp (a) (go/arbace/crt/wide.ae's Fist and FistU64) */
static u64 fistp(u64 *env, const u64 *a, long bits) {
  struct un x; take(&x, a, 1);
  if (bits == 0) {
    if (!x.neg && (x.cls == 2 || (x.cls == 1 && x.e > 62))) { if (x.cls == 1 && x.e == 63) return x.sig >> 64;
      /* a - 2^63 is inexact from 2^127 up, but for 2^127 itself */
      env[0] |= x.cls == 1 && (x.e > 127 || (x.e == 127 && x.sig << 1 != 0)) ? 33 : 1; return 0; }
    bits = 64;
  }
  u64 f = 0, r; sf_toint(&f, &r, a, 1, 1, bits, 1); env[0] |= f;
  return f & 1 ? ~0ul << (bits - 1) : r;
}

/* *d = *a, binary128 (f 0) or x87's (f 1), as an integer of w bits, signed or not, extended: gcc's -O0 code's on x86-64
   (go/arbace/ci/expr.ae's WFix and X87Fix): the conversion to bits, whose low w are the value; binary128's libgcc's to 32 or
   64, signed or not, x87's fistp */
void sf_fix(u64 *env, u64 *d, const u64 *a, long f, long bits, long w, long sign) {
  u64 r; if (f) r = fistp(env, a, bits); else sf_toint(env, &r, a, 0, 1, bits, sign);
  long s = 64 - w; *d = sign ? (u64)((long)(r << s) >> s) : r << s >> s;
}

/* *d = *a, x87's, as an integer of 128 bits: libgcc's __fixxfti and __fixunsxfti, x87's arithmetic (crt's fixxfti, fixunsxfti):
   unsigned, a negative one 0, else fistp (a / 2^64) the high word, the rest's added (or its negation's subtracted); signed,
   a negative one the negation of its negation's */
void sf_fix128(u64 *env, u64 *d, const u64 *a, long sign) {
  u64 b[2], k[2], q[2], r[2], v[2]; struct un x; take(&x, a, 1);
  long neg = x.neg && x.cls != 0 && x.cls < 3; u128 o = 0;
  b[0] = a[0]; b[1] = neg ? a[1] ^ 0x8000 : a[1]; k[0] = 1ul << 63; k[1] = 16383 + 64;
  if (!neg || sign) {
    sf_bin(env, q, b, k, 3, 1); v[0] = 0; v[1] = fistp(env, q, 0); o = (u128)v[1] << 64;
    sf_ofint(env, q, v, 2, 0, 1); sf_bin(env, r, b, q, 1, 1);
    take(&x, r, 1);
    if (x.neg && x.cls != 0 && x.cls < 3) { r[1] ^= 0x8000; o -= fistp(env, r, 0); } else o += fistp(env, r, 0);
    if (neg) o = -o;
  }
  d[0] = o; d[1] = o >> 64;
}

/* the n limbs at d = a / b, or a % b when rem: integers of n limbs, signed or not, truncated toward zero, a bit at a time (the
   divisions arm64's templates leave); by 0 the machine's division by it */
void sw_div(u64 *d, const u64 *a, const u64 *b, long n, long sign, long rem) {
  u64 q[16], r[17], y[16], any = 0; long an = sign && a[n - 1] >> 63, bn = sign && b[n - 1] >> 63; u64 ac = an, bc = bn;
  for (long i = 0; i < n; i++) {
    u64 v = an ? ~a[i] + ac : a[i]; ac = ac && v == 0; q[i] = v; r[i] = 0;
    v = bn ? ~b[i] + bc : b[i]; bc = bc && v == 0; y[i] = v; any |= v;
  }
  if (any == 0) any = 1 / any;
  for (long k = n * 64; k > 0; k--) {
    u64 c = 0, t; long ge;
    for (long i = 0; i < n; i++) { t = q[i] >> 63; q[i] = q[i] << 1 | c; c = t; }
    for (long i = 0; i < n; i++) { t = r[i] >> 63; r[i] = r[i] << 1 | c; c = t; }
    ge = 1;
    if (c == 0) for (long i = n - 1; i >= 0; i--) if (r[i] != y[i]) { ge = r[i] > y[i]; break; }
    if (ge) {
      c = 0; q[0] |= 1;
      for (long i = 0; i < n; i++) { t = r[i] - y[i] - c; c = r[i] < y[i] || (r[i] == y[i] && c); r[i] = t; }
    }
  }
  u64 c = rem ? an : an != bn; long g = c;
  for (long i = 0; i < n; i++) { u64 v = rem ? r[i] : q[i]; if (g) { v = ~v + c; c = c && v == 0; } d[i] = v; }
}

/* the n limbs at d = a * b modulo 2^bits, the bits above in the top limb its sign's or 0 */
void sw_mul(u64 *d, const u64 *a, const u64 *b, long n, long bits, long sign) {
  u64 r[16];
  for (long i = 0; i < n; i++) r[i] = 0;
  for (long i = 0; i < n; i++) {
    u64 c = 0;
    for (long j = 0; i + j < n; j++) { u128 t = (u128)a[i] * b[j] + r[i + j] + c; r[i + j] = t; c = t >> 64; }
  }
  long s = n * 64 - bits;
  if (s) r[n - 1] = sign ? (u64)((long)(r[n - 1] << s) >> s) : r[n - 1] << s >> s;
  for (long i = 0; i < n; i++) d[i] = r[i];
}
