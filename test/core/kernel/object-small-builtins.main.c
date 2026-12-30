/* object-small-builtins.c's harness. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
char *strrchr(const char *, int);
struct pieces { unsigned few : 5; int some : 7; unsigned long many : 40; };
int sort_f(float), sort_d(double), sort_l(const long double *), turns(float (*)(void)), counts(int, long, long long), generic(unsigned char, unsigned short, unsigned long, unsigned __int128);
int generic_signed(signed char, short, __int128), in_pieces(const struct pieces *, int (*)(void)), alone(int *, char *);
_Complex double joined(double, double);
extern _Complex float still;
const char *here(void);
static int turn;
static float next(void) { return turn++ ? 0x1p-130f : -__builtin_inff(); }
static int other(void) { turn += 10; return -7; }
int main(void)
{
	const float fs[] = { 0, -0.0f, 1, 0x1p-126f, 0x1p-127f, -0x1p-149f, __builtin_inff(), -__builtin_inff(), __builtin_nanf(""), 0x1.fffffep127f };
	const double ds[] = { 0, 0x1p-127, 0x1p-1022, 0x1p-1023, -0x1p-1074, __builtin_inf(), -__builtin_inf(), __builtin_nan(""), 0x1.fffffffffffffp1023 };
	const long double ls[] = { 0, 0x1p-1074L, __LDBL_MIN__, __LDBL_MIN__ / 2, -__LDBL_DENORM_MIN__, 1e4000L, __builtin_infl(), -__builtin_infl(), __builtin_nanl("") };
	for (int i = 0; i < sizeof fs / sizeof *fs; i++) printf("%d ", sort_f(fs[i]));
	for (int i = 0; i < sizeof ds / sizeof *ds; i++) printf("%d ", sort_d(ds[i]));
	for (int i = 0; i < sizeof ls / sizeof *ls; i++) printf("%d ", sort_l(ls + i));
	printf("%d %d\n", turns(next), turn);
	for (int i = 0; i < 64; i += 7) printf("%d %d ", counts(1u << i % 32, -1L << i, 5LL << i), counts(-(1u << i % 32), 1L << i, ~(5LL << i)));
	printf("%d\n", counts(0, 0, 0));
	printf("%d %d %d ", generic(1, 0, -1, 1), generic(0, 0x4000, 5, (unsigned __int128)3 << 90), generic(200, 1, 0, 0));
	printf("%d %d %d\n", generic_signed(-1, 0, 0), generic_signed(3, -0x8000, (__int128)1 << 100), generic_signed(-128, 6, -1));
	struct pieces a = { 4, -3, 1ul << 39 }, b = { 0, 31, 0 };
	printf("%d %d %d\n", in_pieces(&a, other), in_pieces(&b, other), turn);
	_Complex double z = joined(2, -0.0);
	printf("%g %g %g %g %s %d\n", __real__ z, __imag__ z, __real__ still, __imag__ still, strrchr(here(), '/') ? strrchr(here(), '/') + 1 : here(), alone(&turn, 0));
	return 0;
}
