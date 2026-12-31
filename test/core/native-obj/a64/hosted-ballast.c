/* Our own writing: AAPCS64's aggregates of floats behind arguments that fill the vector registers: one with a member aligned to 16 stands on the stack at a multiple of 16, wherever in it the
 * member is, whatever holds it; one whose own type alone says aligned (16), or whose member asks 8, stands at the next word. Both ways across the call, and by a va_list. A barge's load, its
 * stations and weights. What stands in main.c is gcc's: their_keel their_quad their_hold their_plain their_either their_row their_wide their_eight their_late their_inner their_longs their_pressed their_part their_mixed their_list.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant-arm64: vec-even
 */
struct keel { _Alignas(16) double a; double b; }; struct quad { _Alignas(16) float a; float b, c, d; }; struct hold { struct keel k; }; struct plain { double a, b; } __attribute__((aligned(16)));
union either { _Alignas(16) double a; double b[2]; }; struct row { _Alignas(16) double a[2]; }; struct wide { _Alignas(32) double a; double b, c, d; }; struct eight { _Alignas(8) double a; double b; };
struct late { float a, b, c, d; } ; struct inner { struct { double a, b; } __attribute__((aligned(16))) k; }; struct longs { long double a; double pad[0]; }; struct pressed { _Alignas(16) double a; double b; } __attribute__((packed));
#define EIGHT double a, double b, double c, double d, double e, double f, double g, double h
#define EIGHTH double x1, double x2, double x3, double x4, double x5, double x6, double x7, double x8
#define SUM2(s) ((s).a + (s).b * 2)
#define SUM4(s) ((s).a + (s).b * 2 + (s).c * 4 + (s).d * 8)
#define SUMK(s) ((s).k.a + (s).k.b * 2)
#define SUMR(s) ((s).a[0] + (s).a[1] * 2)
#define SUME(s) ((s).a + (s).b[1] * 2)
#define SUML(s) ((s).a)
#define TAKES(X) X(keel, struct keel, SUM2) X(quad, struct quad, SUM4) X(hold, struct hold, SUMK) X(plain, struct plain, SUM2) X(either, union either, SUME) X(row, struct row, SUMR) X(wide, struct wide, SUM4) \
  X(eight, struct eight, SUM2) X(late, struct late, SUM4) X(inner, struct inner, SUMK) X(longs, struct longs, SUML) X(pressed, struct pressed, SUM2)
#define ASKS(X, Y) Y(keel, struct keel, SUM2) Y(quad, struct quad, SUM4) X(hold, struct hold, SUMK) Y(plain, struct plain, SUM2) Y(either, union either, SUME) X(row, struct row, SUMR) Y(wide, struct wide, SUM4) \
  Y(eight, struct eight, SUM2) Y(late, struct late, SUM4) X(inner, struct inner, SUMK) Y(longs, struct longs, SUML) Y(pressed, struct pressed, SUM2)
#define DECLARE(name, type, sum) double name(EIGHT, double, type, double, type, float), their_##name(EIGHT, double, type, double, type, float), ask_##name(double);
TAKES(DECLARE)
double part(double, double, double, double, double, struct keel, struct quad, double, struct keel), their_part(double, double, double, double, double, struct keel, struct quad, double, struct keel), ask_part(double);
double mixed(long, long, long, long, long, long, long, long, int, EIGHTH, struct keel, int, struct quad, struct wide, char), their_mixed(long, long, long, long, long, long, long, long, int, EIGHTH, struct keel, int, struct quad, struct wide, char), ask_mixed(int);
double list(int, ...), their_list(int, ...), ask_list(int);
#define TAKE(name, type, sum) double name(EIGHT, double i, type s, double j, type u, float k) { return (a + h) * 0.5 + i + (sum(s)) * 3 + j * 1000 + (sum(u)) * 7 + k * 100000; }
TAKES(TAKE)
/* with registers left: one that still goes there, one that no longer fits and takes the rest with it */
double part(double a, double b, double c, double d, double e, struct keel s, struct quad u, double j, struct keel w) { return a + b + c + d + e + SUM2(s) * 3 + SUM4(u) * 5 + j * 1000 + SUM2(w) * 11; }
/* beside words of the integers', on the stack too */
double mixed(long a, long b, long c, long d, long e, long f, long g, long h, int i, EIGHTH, struct keel s, int j, struct quad u, struct wide v, char k) {
  return a + h + i * 10 + x1 + x8 + SUM2(s) * 100 + j * 1000 + SUM4(u) * 10000 + SUM2(v) * 100000 + k; }
double list(int n, ...) {
  __builtin_va_list l; __builtin_va_start(l, n); double r = 0;
  while (n--) r += __builtin_va_arg(l, double);
  struct keel s = __builtin_va_arg(l, struct keel); r = r * 3 + SUM2(s); r = r * 3 + __builtin_va_arg(l, double); struct quad u = __builtin_va_arg(l, struct quad); r = r * 3 + SUM4(u);
  r = r * 3 + __builtin_va_arg(l, int); struct plain p = __builtin_va_arg(l, struct plain); r = r * 3 + SUM2(p); struct wide w = __builtin_va_arg(l, struct wide); r = r * 3 + SUM2(w); __builtin_va_end(l); return r; }
#define ASK(name, type, sum) double ask_##name(double k) { type s = { { k, k + 1 } }, u = { { k + 2, k + 4 } }; return their_##name(1, 2, 3, 4, 5, 6, 7, k, k * 2, s, k + 7, u, (float) k); }
#define ASKF(name, type, sum) double ask_##name(double k) { type s = { k, k + 1 }, u = { k + 2, k + 4 }; return their_##name(1, 2, 3, 4, 5, 6, 7, k, k * 2, s, k + 7, u, (float) k); }
ASKS(ASK, ASKF)
double ask_part(double k) { struct keel s = { k, 2 }, w = { 5, k * 3 }; struct quad u = { 1, k, 3, 4 }; return their_part(1, k, 3, 4, 5, s, u, k + 6, w); }
double ask_mixed(int k) { struct keel s = { k, 2 }; struct quad u = { 1, k, 3, 4 }; struct wide v = { k + 1, 7 }; return their_mixed(1, 2, 3, 4, 5, 6, 7, 8, k, 1, 2, 3, 4, 5, 6, 7, 8, s, k + 1, u, v, 'a'); }
double ask_list(int k) { struct keel s = { k, 2 }; struct quad u = { 1, k, 3, 4 }; struct plain p = { k, 9 }; struct wide w = { k + 1, 7 }; return their_list(9, 1., 2., 3., 4., 5., 6., 7., 8., 9., s, 12., u, k, p, w) + their_list(2, 1., 2., s, 3., u, k, p, w); }
