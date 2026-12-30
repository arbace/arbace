/* object-float-family.c's harness: a line a value, its sorts and its comparisons with every other. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int sorts_f(float), sorts_d(double), sorts_l(const long double *), named_f(double), named_l(double), named_d(const long double *), pair_f(float, float), pair_fd(float, double);
int pair_fi(float, int), pair_id(long, double), pair_l(const long double *, const long double *), pair_ld(const long double *, double), pair_il(long, const long double *);
static const float fs[] = { 0.0f, -0.0f, 1, -1, 0x1.000002p0f, 0x1p-126f, 0x1.fffffcp-127f, -0x1p-127f, 0x1p-149f, -0x1p-149f, 0x1p24f, 0x1.fffffep127f, -0x1.fffffep127f,
	__builtin_inff(), -__builtin_inff(), __builtin_nanf(""), -__builtin_nanf("") };
static const double ds[] = { 0.0, -0.0, 1, 0x1.0000000000001p0, 0x1.000001p0, 0x1p-126, 0x1p-150, 0x1p-1022, 0x1.ffffffffffffep-1023, -0x1p-1074, 0x1p24, 0x1p53, 0x1.fffffep127, 0x1p128, -0x1p1023,
	0x1.fffffffffffffp1023, __builtin_inf(), -__builtin_inf(), __builtin_nan(""), -__builtin_nan("") };
static const long double ls[] = { 0.0L, -0.0L, 1, 0x1.0000000000000002p0L, 0x1.0000000000001p0L, 0x1p53L, 0x1.00000000000008p53L, 0x1.fffffffffffffffep62L, 0x1p-149L, 0x1p-1074L, 0x1p-1075L, -0x1p-1075L,
	0x1p-16382L, 0x1p-16383L, -0x1p-16445L, 0x1p1023L, 0x1p1024L, 0x1.8p1024L, -0x1p1024L, 0x1p16383L, __builtin_infl(), -__builtin_infl(), __builtin_nanl(""), -__builtin_nanl("") };
static const long is[] = { 0, 1, -1, 16777216, 16777217, 9007199254740992, 9007199254740993, 0x7fffffffffffffff, -0x7fffffffffffffff - 1 };
#define N(a) (int)(sizeof (a) / sizeof *(a))
#define ALL(a, call) for (int j = 0; j < N(a); j++) printf(" %d", call)
int main(void)
{
	for (int i = 0; i < N(fs); i++) { printf("f%d: %d", i, sorts_f(fs[i])); ALL(fs, pair_f(fs[i], fs[j])); printf(" d"); ALL(ds, pair_fd(fs[i], ds[j])); printf(" i"); ALL(is, pair_fi(fs[i], (int)is[j])); printf("\n"); }
	for (int i = 0; i < N(ds); i++) printf("d%d: %d %d %d\n", i, sorts_d(ds[i]), named_f(ds[i]), named_l(ds[i]));
	for (int i = 0; i < N(ls); i++) { printf("l%d: %d %d", i, sorts_l(ls + i), named_d(ls + i)); ALL(ls, pair_l(ls + i, ls + j)); printf(" d"); ALL(ds, pair_ld(ls + i, ds[j])); printf("\n"); }
	for (int i = 0; i < N(is); i++) { printf("i%d:", i); ALL(ds, pair_id(is[i], ds[j])); printf(" l"); ALL(ls, pair_il(is[i], ls + j)); printf("\n"); }
	return 0;
}
