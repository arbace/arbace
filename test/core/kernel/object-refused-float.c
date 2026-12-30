/* What c2r refuses by name of long doubles, the types Rust has none for, and floating values, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a long double or complex value to or from the C function sinl */
/* c2r-refused: the address of the C function sinl, of long double or complex values */
/* c2r-refused: a complex value through a C function's ... */
/* c2r-refused: type float128 */
/* c2r-refused: type :float16 */
/* c2r-refused: type dec32 */
/* c2r-refused: a float constant out of an integer's range */
/* c2r-refused: __builtin_nan of no string literal */
/* c2r-refused: fetestexcept, which asks for the floating exceptions */
/* c2r-refused: a constant division by zero */
extern long double sinl(long double);
extern int fetestexcept(int), printed(const char *, ...);
int calls(double x) { return sinl(x) > 1; }
long double (*names(void))(long double) { return sinl; }
__float128 quad(__float128 x) { return x + 1; }
_Float16 half(_Float16 x) { return x * 2; }
_Decimal32 decimal(_Decimal32 a) { return a; }
int far(void) { return (int)1e20; }
double payload(const char *b) { return __builtin_nan(b); }
int asks(double a, double b) { a /= b; return fetestexcept(4) + (a > 1); }
int by_zero(void) { return 5 / 0; }
int passes(_Complex double z) { return printed("", z); }
