/* gcc's classifications and quiet comparisons, each at the type it is asked in: a subnormal float is no normal number though its double is one,
   two long doubles one bit apart are not equal though their doubles are, an integer beside a float is a float first, and a name that says a
   type (isinff, finite) converts its operand to it (doc/core/SPEC.md §15.3).
   Judged against gcc's object of this file, linked with object-float-family.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: sort-wide */
/* c2r-mutant: quiet-double */
/* c2r-mutant: class-own */
#define SORTS(x) (!!__builtin_isnan(x) + 2 * !!__builtin_isinf(x) + 4 * !!__builtin_isfinite(x) + 8 * !!__builtin_isnormal(x) + 16 * !!__builtin_signbit(x) \
	+ 32 * (__builtin_isinf_sign(x) + 1) + 128 * __builtin_fpclassify(0, 1, 2, 3, 4, x))
#define PAIR(x, y) (!!__builtin_isless(x, y) + 2 * !!__builtin_islessequal(x, y) + 4 * !!__builtin_isgreater(x, y) + 8 * !!__builtin_isgreaterequal(x, y) \
	+ 16 * !!__builtin_islessgreater(x, y) + 32 * !!__builtin_isunordered(x, y))
int sorts_f(float x) { return SORTS(x); }
int sorts_d(double x) { return SORTS(x); }
int sorts_l(const long double *x) { return SORTS(*x); }
int named_f(double x) { return !!__builtin_isinff(x) + 2 * !!__builtin_isnanf(x) + 4 * !!__builtin_finitef(x) + 8 * !!__builtin_signbitf(x); }
int named_l(double x) { return !!__builtin_isinfl(x) + 2 * !!__builtin_isnanl(x) + 4 * !!__builtin_finitel(x) + 8 * !!__builtin_signbitl(x); }
int named_d(const long double *x) { return !!__builtin_finite(*x); }
int pair_f(float x, float y) { return PAIR(x, y); }
int pair_fd(float x, double y) { return PAIR(x, y); }
int pair_fi(float x, int y) { return PAIR(x, y); }
int pair_id(long x, double y) { return PAIR(x, y); }
int pair_l(const long double *x, const long double *y) { return PAIR(*x, *y); }
int pair_ld(const long double *x, double y) { return PAIR(*x, y); }
int pair_il(long x, const long double *y) { return PAIR(x, *y); }
