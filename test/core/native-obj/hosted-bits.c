/* Our own writing: what gcc's builtins read in a floating value's bits, each at its operand's own type, and the library's functions that a builtin of their names calls.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: bits-double
 * nobj-mutant: x87-wide-read
 * nobj-no-line: movzwl.%ax, %eax
 * nobj-mutant-arm64: bits-double
 */
#define SEVEN(name, type) \
int name(type x) { \
  return !!__builtin_isnan(x) | !!__builtin_isinf(x) << 1 | (__builtin_isinf_sign(x) + 1) << 2 | !!__builtin_isfinite(x) << 4 | !!__builtin_isnormal(x) << 5 \
    | !!__builtin_signbit(x) << 6 | __builtin_fpclassify(0, 1, 2, 3, 4, x) << 7; }
SEVEN(seven, double)
SEVEN(sevenf, float)
SEVEN(sevenl, long double)
double mag(double x) { return __builtin_fabs(x); }
float magf(float x) { return __builtin_fabsf(x); }
long double magl(long double x) { return __builtin_fabsl(x); }
long double magdl(double x) { return __builtin_fabsl(x); }
double as(double x, double y) { return __builtin_copysign(x, y); }
float asf(float x, float y) { return __builtin_copysignf(x, y); }
long double asl(long double x, long double y) { return __builtin_copysignl(x, y); }
extern double fabs(double);
extern float fabsf(float);
double plain(double x) { return fabs(x) + fabsf((float) x); }
double calls(double x, char *to) { __builtin_sprintf(to, "%s %.3f", "calls", x); return __builtin_sqrt(x) + __builtin_floorf((float) x) + __builtin_pow(x, 2) + __builtin_lrint(x); }
void out(int n) { if (n > 3) __builtin_abort(); __builtin_puts("out"); }
long steps; double next(double x) { steps++; return x; }
int once(double x) { return __builtin_isnormal(next(x)) + !!__builtin_isinf(next(x)) + (__builtin_fabs(next(x)) > 1); }
