/* Our own writing: arithmetic, comparisons and conversions of floating values in a program's object, and what the flags and the rounding of the machine say of it.
 * nobj-with: --hosted --regs body
 * nobj-mutant: zero-kept
 * nobj-mutant: held-xmm
 * nobj-mutant: whole-frame
 * (no entry clears thousands of words: what has no value there needs none)
 * nobj-no-line: movl.[$]4[0-9]{3}, %ecx
 * nobj-mutant: fclex-kept
 * nobj-mutant-arm64: float-as-double
 * nobj-mutant-arm64: quad-turned
 * nobj-mutant-arm64: quad-unordered
 * (an x87 value of 2^63 or more that becomes an unsigned long leaves FE_INVALID raised, gcc's code doesn't: LIMITS.md. The caller leaves that one out there.)
 */
extern void out(const char *what, unsigned long bits);
extern double theirs(double x);
extern void smudge(void);
extern float mix(float a, float b);
static unsigned long bits(double x) { union { double d; unsigned long l; } u = { .d = x }; return u.l; }
static unsigned long bits32(float x) { union { float d; unsigned l; } u = { .d = x }; return u.l; }

double sums(const double *a, int n) { double s = 0, p = 1; for (int i = 0; i < n; i++) { s += a[i] * i; p = p * 1.5 - a[i] / (i + 1); } return s - p; }
float narrow(float a, float b) { float c = a * b; c += 0.1f; return c / 3 - a; }
int order(double a, double b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | !a << 6 | (a && b) << 7 | (a > 0) << 8 | (b < 0) << 9; }
/* a comparison with zero behind a call that leaves something in every register */
int sign(double x) { double y = theirs(x); smudge(); return y > 0 ? 1 : y < 0 ? -1 : y == 0 ? 0 : 2; }
int truth(double x) { smudge(); return x ? 3 : 4; }
long to_long(double x) { return (long) x; }
int to_int(double x) { return (int) x; }
unsigned to_unsigned(double x) { return (unsigned) x; }
unsigned long to_ulong(double x) { return (unsigned long) x; }
unsigned char to_byte(double x) { return (unsigned char) (int) x; }
_Bool to_bool(double x) { return x; }
double of_ulong(unsigned long x) { return x; }
float f_of_ulong(unsigned long x) { return x; }
double of_int(int x) { return x; }
long double wide(long double a, double b) { long double c = a * b + 1; return c / 7 - (long double) (int) b; }
int wide_order(long double a, long double b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | !a << 6; }
unsigned long wide_ulong(long double x) { return (unsigned long) x; }
int wide_int(long double x) { return (int) x; }
double wide_double(long double x) { return x; }
float wide_float(long double x) { return x; }
double chosen(int k, double a, double b) { double r; switch (k) { case 0: r = a; break; case 1: r = b; break; case 2: r = a > b ? a : -b; break; default: r = k; } return r; }
double deep(int n, double x) { return n ? x + deep(n - 1, x * 0.5) * theirs(n) : x; }
static double memory[8];
double kept(int i, double x) { double *p = &memory[i & 7]; *p += x; double old = *p; p[0] *= -1; return old - *p; }
/* a big array that nothing gave a value, and many values of the compiler's own beside it */
float spread(float x, int n) {
  double digits[4000]; int k = 0;
  for (int i = 0; i < n; i++) digits[k++] = mix(x, i);
  float a = mix(x, 1), b = mix(a, x), c = mix(b, a), d = mix(mix(c, a), mix(b, 2)), e = mix(mix(d, c), mix(a, b)), f = mix(mix(e, 3), d);
  while (k) f += digits[--k];
  return f + e;
}
/* the exceptions that were raised before stay: nothing here clears them */
long double third(long double x) { return x / 3; }
int whole(long double x) { return (int) x; }

void ours(void) {
  static const double v[] = { 0, -0.0, 1, -1.5, 1e300, -1e-310, 4294967296.5, 9.3e18, 1.0 / 0.0, 0.0 / 0.0, 2147483648.0, -2147483649.0, 255.9 };
  int n = sizeof v / sizeof *v;
  out("sums", bits(sums(v + 2, 3)));
  for (int i = 0; i < n; i++) {
    double x = v[i];
    out("theirs", bits(theirs(x))); out("sign", sign(x)); out("truth", truth(x)); out("bool", to_bool(x)); out("float", bits32((float) x)); out("narrow", bits32(narrow(x, 2.5f)));
    out("chosen", bits(chosen(i % 4, x, 7.25)));
    if (x == x && x < 9e18 && x > -9e18) { out("long", to_long(x)); out("wide", bits((double) wide(x, x < 1e9 && x > -1e9 ? x : 3))); }
    if (x > -1 && x < 1e19) { out("ulong", to_ulong(x)); out("wide ulong", wide_ulong(x)); }
    if (x > -2147483649.0 && x < 2147483648.0) { out("int", to_int(x)); out("byte", to_byte(x)); out("wide int", wide_int(x)); }
    if (x > -1 && x < 4294967296.0) out("unsigned", to_unsigned(x));
    out("wide double", bits(wide_double((long double) x * 1.0000001L)) & (x == x ? ~0UL : 0x7ff0000000000000UL)); out("wide float", bits32(wide_float(x)));
    for (int j = 0; j < n; j++) { out("order", order(x, v[j])); out("wide order", wide_order(x, v[j])); }
  }
  out("of", bits(of_ulong(~0UL))); out("of", bits(of_ulong(12345))); out("of", bits32(f_of_ulong(0x8000008000000001UL))); out("of", bits(of_int(-7)));
  out("spread", bits32(spread(1.25f, 9))); out("deep", bits(deep(5, 3.75))); out("kept", bits(kept(3, 2.5))); out("kept", bits(kept(11, 1)));
}
