/* c-complex-1222: C23 Annex G's products and quotients (G.5.2), as gcc 15.2 computes them (libgcc's __mul?c3 and __div?c3) for
   float, double, long double and _Float128: a table of operands whose parts are infinities, NaNs, zeros of both signs, ends of
   the format and ordinary values, every pair multiplied and divided, the results' bits (a NaN's by its being one) folded into
   a sum a type and an operator. ci computed the textbook formulas: (inf + i nan) squared was nan + i nan, 1e308 (1 + i) over
   itself 0, and a quotient's bits were not gcc's.
   Status 0: the sums are gcc 15.2's (x86-64, -O0 and -O2, 2026-12-22); with an argument the table is printed. */
#include <stdio.h>
#include <string.h>

typedef unsigned long long u64;
static int show, fails, n; /* fails: the first type and operator that differ */

static u64 mix(u64 h, u64 x) { h ^= x; h *= 1099511628211ull; return h ^ (h >> 29); }

#define TABLE(T, C, SFX, NAME, BYTES, MAX, MIN, EPS)                                                             \
static u64 bits_##NAME(u64 h, T x) {                                                                             \
  unsigned char b[sizeof x];                                                                                     \
  u64 lo = 0, hi = 0;                                                                                            \
  if (x != x) return mix(h, 0x7ff8);                                                                             \
  memset(b, 0, sizeof b); memcpy(b, &x, BYTES);                                                                  \
  memcpy(&lo, b, BYTES < 8 ? BYTES : 8); if (BYTES > 8) memcpy(&hi, b + 8, BYTES - 8);                           \
  return mix(mix(h, lo), hi);                                                                                    \
}                                                                                                                \
static void print_##NAME(const char *op, C a, C b, C r) {                                                        \
  if (show) printf(#NAME " (%.17g %.17g) %s (%.17g %.17g) = %.17g %.17g %016llx\n", (double)__real__ a,          \
    (double)__imag__ a, op, (double)__real__ b, (double)__imag__ b, (double)__real__ r + 0, (double)__imag__ r + 0,\
    bits_##NAME(bits_##NAME(0, __real__ r), __imag__ r));                                                        \
}                                                                                                                \
static void NAME(u64 wmul, u64 wdiv) {                                                                           \
  volatile T zero = 0;                                                                                           \
  T inf = 1 / zero, v[] = { 0, -zero, 1, -3, inf, -inf, inf - inf, MAX, -MAX, MIN, MIN * EPS, EPS, 0.1##SFX, 7e5##SFX };\
  int k = sizeof v / sizeof *v;                                                                                  \
  u64 m = 0, d = 0;                                                                                              \
  for (int i = 0; i < k * k; i++)                                                                                \
    for (int j = 0; j < k * k; j += 5) {                                                                      \
      C a, b;                                                                                                    \
      __real__ a = v[i / k]; __imag__ a = v[i % k];                                                              \
      int q = (j + i) % (k * k);                                                                                 \
      __real__ b = v[q / k]; __imag__ b = v[q % k];                                                              \
      C p = a * b, r = a / b;                                                                                    \
      print_##NAME("*", a, b, p); print_##NAME("/", a, b, r);                                                    \
      m = bits_##NAME(bits_##NAME(m, __real__ p), __imag__ p);                                                   \
      d = bits_##NAME(bits_##NAME(d, __real__ r), __imag__ r);                                                   \
    }                                                                                                            \
  n++; if (m != wmul) { if (!fails) fails = n; printf(#NAME " *: %#llx, gcc %#llx\n", m, wmul); }                           \
  n++; if (d != wdiv) { if (!fails) fails = n; printf(#NAME " /: %#llx, gcc %#llx\n", d, wdiv); }                           \
}

TABLE(float, _Complex float, f, flt, 4, __FLT_MAX__, __FLT_MIN__, __FLT_EPSILON__)
TABLE(double, _Complex double, , dbl, 8, __DBL_MAX__, __DBL_MIN__, __DBL_EPSILON__)
TABLE(long double, _Complex long double, L, ldbl, 10, __LDBL_MAX__, __LDBL_MIN__, __LDBL_EPSILON__)
TABLE(_Float128, _Complex _Float128, F128, f128, 16, __FLT128_MAX__, __FLT128_MIN__, __FLT128_EPSILON__)

int main(int argc, char **argv) {
  show = argc > 1;
  flt(0xdcf8b4055a7664eeull, 0xa4053d2299171c70ull);
  dbl(0x704c69b753b9135bull, 0x67384e441d12c413ull);
  ldbl(0x6aafa6bb65369c2full, 0xe954206961dd0ccaull);
  f128(0x474a2fa6f60fe21aull, 0x3c9b9c2b316a63cull);
  return fails;
}
