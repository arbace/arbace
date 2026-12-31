/* Our own writing: long double on AArch64, which is binary128 and whose arithmetic is libgcc's: its operations, comparisons and conversions, as arguments, results and
 * parts of aggregates, in registers, on the stack and behind `...`; and conversions of a double that the integer's type cannot hold, which say what fcvtzs and fcvtzu do.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant-arm64: quad-turned
 * nobj-mutant-arm64: quad-unordered
 * nobj-mutant-arm64: f2i-signed
 * nobj-mutant-arm64: vec-half
 * nobj-mutant-arm64: vec-narrow
 */
#include <stdarg.h>
typedef long double L; struct q2 { L a, b; }; struct mix { int i; L q; }; struct hd { double x; }; struct hf3 { float a, b, c; };
struct big { long a[5]; }; struct di { double d; int i; }; union uf { float f; float g[2]; };
L arith(L a, L b) { return (a + b) * (a - b) / (b + 0.1L); }
int cmp(L a, L b) { return (a < b) | (a <= b) << 1 | (a > b) << 2 | (a >= b) << 3 | (a == b) << 4 | (a != b) << 5 | !a << 6; }
L fromi(int a, unsigned b, long c, unsigned long d, __int128 e, unsigned __int128 f) { return (L)a + b * 2.0L + c * (L)d + e - (L)f; }
int toi(L x) { return x; } unsigned tou(L x) { return x; } long tol(L x) { return x; } unsigned long toul(L x) { return x; } short tos(L x) { return x; } _Bool tob(L x) { return x; } __int128 toti(L x) { return x; }
float tof(L x) { return x; } double tod(L x) { return x; } L ofd(double x) { return x; } L off(float x) { return x; }
L neg(L x) { return -x; } L pick(int c, L a, L b) { return c ? a : b; }
struct q2 q2swap(struct q2 v) { struct q2 r = { v.b, v.a + 1 }; return r; }
struct mix mixer(struct mix m, L z) { m.i += z; m.q *= z; return m; }
L stack(int a, L b, L c, L d, L e, L f, L g, L h, L i, char p, L j, struct q2 k, double l) { return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + p + 10 * j + 11 * k.a + 12 * k.b + 13 * l; }
L cstack(L x) { struct q2 k = { x, x * x }; return stack(1, x, x + 1, x + 2, x + 3, x + 4, x + 5, x + 6, x + 7, 9, x + 8, k, 5); }
int icall(L x, int (*f)(L, int), int n) { return f(x, n) + 1; }
void vcall(L x, void (*f)(L)) { f(x); f(x * 2); }
double dcall(L x, double (*f)(L, double)) { return f(x, 2) + f(x, 3); }
L sum(const char *f, ...) {
  va_list ap, aq; L s = 0; double w = 1; va_start(ap, f); va_copy(aq, ap);
  for (int pass = 0; pass < 2; pass++, f -= 0) {
    va_list *p = pass ? &aq : &ap;
    for (const char *c = f; *c; c++, w += 1) switch (*c) {
      case 'i': s += w * va_arg(*p, int); break;
      case 'l': s += w * va_arg(*p, long); break;
      case 'd': s += w * va_arg(*p, double); break;
      case 'q': s += w * va_arg(*p, L); break;
      case 'h': { struct hf3 v = va_arg(*p, struct hf3); s += w * (v.a + 2 * v.b + 3 * v.c); break; }
      case 'H': { struct hd v = va_arg(*p, struct hd); s += w * v.x; break; }
      case 'Q': { struct q2 v = va_arg(*p, struct q2); s += w * (v.a + 2 * v.b); break; }
      case 'm': { struct mix v = va_arg(*p, struct mix); s += w * (v.i + 2 * v.q); break; }
      case 'D': { struct di v = va_arg(*p, struct di); s += w * (v.d + 2 * v.i); break; }
      case 'b': { struct big v = va_arg(*p, struct big); s += w * (v.a[0] + 2 * v.a[4]); break; }
      case 'x': s += w * (long)va_arg(*p, __int128); break;
    }
  }
  va_end(ap); va_end(aq); return s; }
L vsum(int n, va_list ap) { L s = 0; while (n--) s += va_arg(ap, double) + va_arg(ap, int); return s; }
L sum2(int n, double z, ...) { va_list ap; va_start(ap, z); L s = vsum(n, ap); va_end(ap); return s + z; }
L csum(void) {
  struct hf3 h = { 1, 2, 3 }; struct hd H = { 4 }; struct q2 Q = { 5, 6 }; struct mix m = { 7, 8 }; struct di D = { 9, 10 }; struct big b = { { 11, 0, 0, 0, 12 } };
  return sum("idqhHQmDbxlixddddqhHiilldD", 1, 2.0, 3.0L, h, H, Q, m, D, b, (__int128)13, 14L, 15, (__int128)16, 1.5, 2.5, 3.5, 4.5, 5.5L, h, H, 17, 18, 19L, 20L, 21.5, D); }
unsigned char d_uc(double d) { return d; } signed char d_sc(double d) { return d; } unsigned short d_us(double d) { return d; } short d_ss(float d) { return d; }
unsigned d_ui(double d) { return d; } int d_si(double d) { return d; } unsigned long d_ul(double d) { return d; } long d_sl(double d) { return d; } unsigned long f_ul(float d) { return d; }
float fl(long x) { return x; } float ful(unsigned long x) { return x; }
/* static objects of binary128: of integers, of doubles, of what no double holds, an aggregate with one, and one no initializer says */
static const long double consts[] = { 1.5L, -0.0L, 3, -7, 0.1L, 1.18973149535723176508575932662800702e4932L, 18446744073709551615ULL, -9223372036854775807L - 1, 0x1.8p-1000, 1 / 3.0L };
static struct { char c; long double q; _Complex long double z; double d; } mixed = { 'q', 2.25L, 4.5L, 0.5L }; long double unsaid[2];
long double from_static(int i) { return i < 10 ? consts[i] : i == 10 ? mixed.q + mixed.c : i == 11 ? __real__ mixed.z + mixed.d : unsaid[i & 1]; }
double narrowed = (double) 0.1L, single = (float) 1e10L;
