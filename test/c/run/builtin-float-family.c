/* ci-run verdict: exit 0. gcc's classification builtins and quiet comparisons at the type they are asked in: a subnormal float or _Float16 is no
   normal number, though the double that holds it is one (isnormal said 1, fpclassify FP_NORMAL), two long doubles that differ past a double's 53 bits are
   not equal, and an integer beside a float is a float first. Checks itself against gcc's answers; the program prints the cases that differ. */
#include <stdio.h>

#define SORT(x) (!!__builtin_isnormal(x) * 10 + __builtin_fpclassify(0, 1, 2, 3, 4, x))
#define PAIR(x, y) (!!__builtin_isless(x, y) + 2 * !!__builtin_islessequal(x, y) + 4 * !!__builtin_isgreater(x, y) + 8 * !!__builtin_isgreaterequal(x, y) \
	+ 16 * !!__builtin_islessgreater(x, y) + 32 * !!__builtin_isunordered(x, y))

static int bad;
static void want(const char *what, int i, int got, int is) { if (got != is) { printf("%s %d: %d, not %d\n", what, i, got, is); bad = 1; } }

int main(void)
{
	static volatile _Float16 hs[] = { 0, 0x1p-14f16, 0x1.ff8p-15f16, -0x1p-24f16, 65504, 1 };
	static volatile float fs[] = { -0.0f, 0x1p-126f, 0x1.fffffcp-127f, -0x1p-149f, 0x1.fffffep127f, __builtin_inff(), -__builtin_inff(), __builtin_nanf("") };
	static volatile double ds[] = { 0, 0x1p-126, 0x1p-150, 0x1p-1022, 0x1p-1023, -0x1p-1074, __builtin_inf(), __builtin_nan("") };
	static volatile long double ls[] = { 0, 0x1p-1074L, 0x1p-1075L, 0x1p-16382L, 0x1p-16383L, 0x1p1024L, __builtin_infl(), __builtin_nanl("") };
	static const int h[] = { 4, 12, 3, 3, 12, 12 }, f[] = { 4, 12, 3, 3, 12, 1, 1, 0 }, d[] = { 4, 12, 12, 12, 3, 3, 1, 0 }, l[] = { 4, 12, 12, 12, 3, 12, 1, 0 };
	for (int i = 0; i < 6; i++) want("_Float16", i, SORT(hs[i]), h[i]);
	for (int i = 0; i < 8; i++) want("float", i, SORT(fs[i]), f[i]), want("double", i, SORT(ds[i]), d[i]), want("long double", i, SORT(ls[i]), l[i]);

	volatile long double one = 1, more = 0x1.0000000000000002p0L, big = 0x1p1024L;
	volatile float f24 = 0x1p24f; volatile double d53 = 0x1p53; volatile int i24 = 16777217; volatile long l53 = 9007199254740993;
	want("beyond a double's bits", 0, PAIR(one, more), 19);
	want("beyond a double's bits", 1, PAIR(more, 1.0), 28);
	want("beyond a double's range", 0, PAIR(big, big * 2), 19);
	want("beyond a double's range", 1, PAIR(big, __builtin_inf()), 19);
	want("an integer", 0, PAIR(f24, i24), 10);
	want("an integer", 1, PAIR(l53, d53), 10);
	want("an integer", 2, PAIR(l53, (long double)d53), 28);
	return bad;
}
